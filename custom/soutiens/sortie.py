# Génère les fichiers des spés soutien à partir des fichiers installés :
#   out/patch-3.MPQ (client), out/srv/*.dbc (serveur), out/soutiens.sql (base du monde),
#   out/reset_soutiens.sql (base des personnages), modules/classes/src/SoutiensData.h (constantes du module).
import os, sys, re, importlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from arbres import *
import arbres

SPES = ['seigneur', 'pisteur', 'ruses', 'oracle', 'animiste', 'eclaireur']
MODS = [importlib.import_module(m) for m in SPES]
GENS = [getattr(m, n) for m in MODS for n in dir(m) if isinstance(getattr(m, n), Gen) and getattr(m, n) not in (TALG, TEACHG)]
GENS = list(dict.fromkeys(GENS))
BANNIERES = [b for m in MODS for b in getattr(m, 'BANNIERES', [])]
TALENT_CONST = [t for m in MODS for t in getattr(m, 'TALENT_CONST', [])]
NEW_TABS = {t[0] for t in TABS}
OUT = GEN + '/out/'
os.makedirs(OUT + 'srv', exist_ok=True)
FIRST, LAST = 47000, 48999

for g in GENS + [TALG, TEACHG]:
    g.resolve()
ALL = [s for g in GENS + [TALG, TEACHG] for s in g.spells]
ids = [s['id'] for s in ALL]
assert len(ids) == len(set(ids)), 'identifiants en double'
assert all(FIRST <= i <= LAST for i in ids)

# ======================================================================== Spell.dbc (client)
spell = DBC(CLI + 'Spell.dbc')
spell.rows = [r for r in spell.rows if not FIRST <= r[0] <= LAST]
for s in ALL:
    spell.rows.append(dbc_row(s, spell))
spell.rows.sort(key=lambda r: r[0])


# ======================================================================== talents, onglets, grimoire (client et serveur)
def talents_et_onglets(src, out_dir, old_tal):
    tal = DBC(src + 'Talent.dbc')
    tal.rows = [r for r in tal.rows if r[1] not in NEW_TABS and r[0] < 3600] + [list(r) for r in TALENTS]
    tal.save(out_dir + 'Talent.dbc')
    tab = DBC(src + 'TalentTab.dbc')
    byid = tab.by_id()
    for tab_id, name, ic, cm, order, bg in TABS:
        r = list(byid.get(tab_id) or byid[164])
        r[0] = tab_id
        for c in range(1, 9):
            r[c] = 0
        r[1] = tab.add(name)
        r[10], r[11], r[12], r[13] = ic, 511, cm, order
        r[14] = tab.add(bg)
        tab.put(r)
    tab.save(out_dir + 'TalentTab.dbc')
    sla = DBC(src + 'SkillLineAbility.dbc')
    sla.rows = [r for r in sla.rows if r[0] < 22000 and not FIRST <= r[2] <= LAST]
    for i, (skill, sid, cm) in enumerate(SLA):
        sla.rows.append([22000 + i, skill, sid, 0, cm, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0])
    sla.save(out_dir + 'SkillLineAbility.dbc')
    sl = DBC(src + 'SkillLine.dbc')
    slr = sl.by_id()
    for sid_, nom in RENAME_SKILL.items():
        r = slr[sid_]
        for c in range(3, 11):
            r[c] = 0
        r[3] = sl.add(nom)
    for sid_, nom, modele, cm in SKILLS:
        r = list(slr[modele])
        r[0] = sid_
        for c in range(3, 11):
            r[c] = 0
        r[3] = sl.add(nom)
        sl.put(r)
    sl.save(out_dir + 'SkillLine.dbc')
    srci = DBC(src + 'SkillRaceClassInfo.dbc')
    have = {r[1] for r in srci.rows}
    nxt = max(r[0] for r in srci.rows) + 1
    for skill, cm in [(918, 32)] + [(s[0], s[3]) for s in SKILLS]:
        if skill not in have:
            srci.rows.append([nxt, skill, 511, cm, 1040, 0, 0, 0])
            nxt += 1
    srci.save(out_dir + 'SkillRaceClassInfo.dbc')


OLD_TAL = [r for r in DBC(SRV + 'Talent.dbc').rows if r[1] in NEW_TABS]
os.makedirs(OUT + 'cli', exist_ok=True)
talents_et_onglets(CLI, OUT + 'cli/', OLD_TAL)
talents_et_onglets(SRV, OUT + 'srv/', OLD_TAL)
spell.save(OUT + 'cli/Spell.dbc')

# ======================================================================== SQL (base du monde)
L = ["-- Spés soutien (généré par custom/soutiens/sortie.py)", "SET NAMES utf8mb4;",
     "DELETE FROM spell_template WHERE Id BETWEEN %d AND %d;" % (FIRST, LAST),
     "DELETE FROM spell_chain WHERE spell_id BETWEEN %d AND %d;" % (FIRST, LAST),
     "DELETE FROM spell_affect WHERE entry BETWEEN %d AND %d;" % (FIRST, LAST),
     "DELETE FROM spell_proc_event WHERE entry BETWEEN %d AND %d;" % (FIRST, LAST),
     "DELETE FROM npc_trainer_template WHERE spell BETWEEN %d AND %d;" % (FIRST, LAST),
     "DELETE FROM npc_trainer WHERE spell BETWEEN %d AND %d;" % (FIRST, LAST)]
L += sql_spells(ALL)
for sid, e, m in AFFECT:
    L.append("INSERT INTO spell_affect (entry, effectId, SpellFamilyMask) VALUES (%d, %d, %d);" % (sid, e, m))
for sid, fam, m, flags, pex in PROCS:
    L.append("INSERT INTO spell_proc_event (entry, SchoolMask, SpellFamilyName, SpellFamilyMask0, SpellFamilyMask1, SpellFamilyMask2, "
             "procFlags, procEx, ppmRate, CustomChance, Cooldown) VALUES (%d, 0, %d, %d, %d, %d, %d, %d, 0, 0, 0);" % (sid, fam, m, m, m, flags, pex))
for cls, tid, cost, lv, tpl in TRAIN:
    if tpl:
        L.append("INSERT IGNORE INTO npc_trainer_template (entry, spell, spellcost, reqskill, reqskillvalue, reqlevel) "
                 "VALUES (%d, %d, %d, 0, 0, %d);" % (tpl, tid, cost, lv))
        continue
    L.append("INSERT IGNORE INTO npc_trainer_template (entry, spell, spellcost, reqskill, reqskillvalue, reqlevel) SELECT DISTINCT "
             "TrainerTemplateId, %d, %d, 0, 0, %d FROM creature_template WHERE TrainerType=0 AND TrainerClass=%d AND TrainerTemplateId>0 "
             "AND TrainerTemplateId NOT BETWEEN 900 AND 909;" % (tid, cost, lv, cls))
    L.append("INSERT IGNORE INTO npc_trainer (entry, spell, spellcost, reqskill, reqskillvalue, reqlevel) SELECT Entry, %d, %d, 0, 0, %d "
             "FROM creature_template WHERE TrainerType=0 AND TrainerClass=%d AND TrainerTemplateId=0;" % (tid, cost, lv, cls))
# étendards (créatures de type totem, modèle d'étendard de bataille de l'Alliance ; le module met celui de la Horde)
if BANNIERES:
    a, b = min(x[0] for x in BANNIERES), max(x[0] for x in BANNIERES)
    L.append("DELETE FROM creature_template WHERE Entry BETWEEN %d AND %d;" % (a, b))
    L.append("DROP TEMPORARY TABLE IF EXISTS tmp_ct;")
    L.append("CREATE TEMPORARY TABLE tmp_ct LIKE creature_template;")
    for b in BANNIERES:
        entry, name, scale = b[:3]
        src = b[3] if len(b) > 3 else 5874
        disp = b[4] if len(b) > 4 else 14541
        dsets = ("DisplayId1=%d, DisplayId2=0, DisplayId3=0, DisplayId4=0, DisplayIdProbability1=100, DisplayIdProbability2=0, "
                 "DisplayIdProbability3=0, DisplayIdProbability4=0, " % disp) if disp else ""
        L.append("INSERT INTO tmp_ct SELECT * FROM creature_template WHERE Entry=%d;" % src)
        L.append("UPDATE tmp_ct SET Entry=%d, Name='%s', SubName='', MinLevel=1, MaxLevel=60, %sScale=%s, ScriptName='', AIName='' "
                 "WHERE Entry=%d;" % (entry, esc(name), dsets, scale, src))
    L.append("INSERT INTO creature_template SELECT * FROM tmp_ct;")
    L.append("DROP TEMPORARY TABLE tmp_ct;")
# groupes exclusifs (aspects...) : 910 et suivants
GROUPES = [g for m in MODS for g in getattr(m, 'GROUPES', [])]
L.append("DELETE FROM spell_group_spell WHERE Id BETWEEN 910 AND 929;")
L.append("DELETE FROM spell_group WHERE Id BETWEEN 910 AND 929;")
for gid, (gname, gids) in enumerate(GROUPES, 910):
    L.append("INSERT INTO spell_group (Id, Rule, Name) VALUES (%d, 2, '%s');" % (gid, esc(gname)))
    for sid in gids:
        L.append("INSERT INTO spell_group_spell (Id, SpellId) VALUES (%d, %d);" % (gid, sid))
L.append("SELECT 'Spes soutien installees' AS resultat;")
open(OUT + 'soutiens.sql', 'w', encoding='utf-8').write("\n".join(L) + "\n")

# ======================================================================== remise à zéro des talents remplacés (base des personnages)
old_spells = set()
for r in OLD_TAL:
    for sid in r[4:13]:
        if not sid:
            continue
        old_spells.add(sid)
        row = SPR.get(sid)
        if not row:
            continue
        nom0, fam0 = SPELL0.gs(row[120]), row[160]                 # sort actif donné par le talent : tous ses rangs
        old_spells.update(x[0] for x in SPELL0.rows if x[160] == fam0 and SPELL0.gs(x[120]) == nom0)
        for k in range(3):
            if row[61 + k] == 36 and row[109 + k]:          # sort appris par le talent, et ses rangs suivants
                learned = SPR.get(row[109 + k])
                if learned:
                    nom, fam = SPELL0.gs(learned[120]), learned[160]
                    old_spells.update(x[0] for x in SPELL0.rows if x[160] == fam and SPELL0.gs(x[120]) == nom)
R = ["-- Remise à zéro des talents des arbres remplacés par les spés soutien (les points sont rendus à la connexion).",
     "DELETE FROM character_spell WHERE spell BETWEEN %d AND %d;" % (FIRST, LAST),
     "DELETE FROM custom_spec_talent WHERE spell BETWEEN %d AND %d;" % (FIRST, LAST)]
if old_spells:
    lst = ",".join(str(x) for x in sorted(old_spells))
    R.append("DELETE FROM character_spell WHERE spell IN (%s);" % lst)
    R.append("DELETE FROM custom_spec_talent WHERE spell IN (%s);" % lst)
R.append("SELECT 'Talents remis a zero' AS resultat;")
open(OUT + 'reset_soutiens.sql', 'w', encoding='utf-8').write("\n".join(R) + "\n")

# ======================================================================== constantes du module
H = ["// Généré par custom/soutiens/sortie.py : ne pas modifier à la main.", "#pragma once", "#include <cstdint>", "",
     "namespace soutiens_data", "{"]
def arr(name, vals):
    H.append("    static const uint32_t %s[] = { %s };" % (name, ", ".join(str(v) for v in vals)))
    H.append("    static const uint32_t %s_N = %d;" % (name, len(vals)))
for name, vals in CONST:
    arr(name, vals)
for cname, tab, tname in TALENT_CONST:
    arr(cname, TID[(tab, tname)])
H += ["}", ""]
open(os.path.join(HERE, '..', '..', 'modules', 'classes', 'src', 'SoutiensData.h'), 'w', encoding='utf-8').write("\n".join(H))

# ======================================================================== patch-3.MPQ
sys.path.insert(0, os.path.join(HERE, '..', 'outils'))
lst = [n for n in open(CLI + '(listfile)', 'rb').read().decode().split('\r\n') if n]
changed = {'Spell.dbc', 'Talent.dbc', 'TalentTab.dbc', 'SkillLineAbility.dbc', 'SkillLine.dbc', 'SkillRaceClassInfo.dbc'}
files = []
for n in lst:
    base_n = n.split('\\')[-1]
    p = OUT + 'cli/' + base_n if base_n in changed else CLI + base_n
    files.append((n, open(p, 'rb').read()))
ns = {'__file__': os.path.join(HERE, '..', 'outils', 'mpq_ecriture.py')}
exec(open(os.path.join(HERE, '..', 'outils', 'mpq_ecriture.py'), encoding='utf-8').read(), ns)
ns['ecrire'](OUT + 'patch-3.MPQ', files + [('(listfile)', ('\r\n'.join(lst) + '\r\n').encode())])

print("sorts", len(ALL), "talents", len(TALENTS), "onglets", len(TABS), "grimoire", len(SLA), "maîtres", len(TRAIN),
      "affect", len(AFFECT), "procs", len(PROCS))
print("talents codés dans le module :", len(DUMMY_TAL))
