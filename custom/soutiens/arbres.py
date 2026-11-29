# Talents, sorts d'apprentissage et sorties (DBC client et serveur, SQL, constantes C++) des spés soutien.
from base import *

PASSIVE_BASE = 17810                 # talent passif vanilla servant de modèle
TEACH_BASE = 1296                    # sort d'apprentissage vanilla (effet 36)

TALG = Gen(0, [], 48000, 48799)      # sorts des talents (famille de la spé posée à la main)
TEACHG = Gen(0, [], 48800, 48999)    # sorts d'apprentissage vendus par les maîtres de classe

TABS = []            # (onglet, nom, icône, masque de classe, ordre, fond)
TALENTS = []         # lignes Talent.dbc
AFFECT = []          # (sort, effet, masque) -> spell_affect
PROCS = []           # (sort, famille, masque, procFlags, procEx) -> spell_proc_event
TID = {}             # (onglet, talent) -> sorts des rangs (lus par le module)
TRAIN = []           # (classe, sort d'apprentissage, coût, niveau, gabarit de maître ou None)
SLA = []             # (ligne de compétence, sort, masque de classe)
SKILLS = []          # (ligne, nom, ligne modèle, masque de classe) : nouvelles lignes du grimoire
RENAME_SKILL = {}    # ligne existante -> nouveau nom
CONST = []           # (nom C++, [valeurs])
DUMMY_TAL = []         # talents dont l'effet est codé dans le module


def kmask(gen, keys):
    m = 0
    for k in keys:
        m |= k if isinstance(k, int) else gen.mask(k)
    return m


def talent_spell(gen, name, rk, nranks, effects, desc, icon_sid):
    sets = {'SpellIconID': icon(icon_sid), 'DurationIndex': DUR[-1], 'SpellLevel': 10, 'BaseLevel': 10, 'MaxLevel': 0,
            'ManaCost': 0, 'ManaCostPercentage': 0, 'RecoveryTime': 0, 'Category': 0, 'CategoryRecoveryTime': 0,
            'ProcFlags': 0, 'ProcChance': 101, 'ProcCharges': 0, 'SpellFamilyName': gen.family, 'SpellFamilyFlags': 0,
            'EquippedItemClass': -1, 'EquippedItemSubClassMask': 0}
    for i in range(3):
        sets.update(OFF(i + 1))
    sid = TALG.nid()
    for i, e in enumerate(effects):
        n = i + 1
        if e[0] == 'mod':            # ('mod', opération, en %, clés, valeur)
            _, typ, pct, keys, v = e
            sets.update(merge(nE(n, 6, 1, aura=108 if pct else 107, misc=typ), FIX(n, v)))
            AFFECT.append((sid, i, kmask(gen, keys)))
        elif e[0] == 'aura':         # ('aura', aura, misc, valeur)
            _, a, misc, v = e
            sets.update(AUR(n, a, misc, v))
        elif e[0] == 'area':         # ('area', aura, misc, valeur, rayon) : aura de groupe autour du joueur
            _, a, misc, v, rad = e
            sets.update(AUR(n, a, misc, v, radius=rad, effect=35))
        elif e[0] == 'proc':         # ('proc', sort déclenché, chance, procFlags[, famille, masque, procEx])
            trig, chance, flags = e[1], e[2], e[3]
            sets.update(merge(nE(n, 6, 1, aura=42, trig=trig), FIX(n, 0)))
            sets.update({'ProcFlags': flags, 'ProcChance': chance})
            if len(e) > 4:
                PROCS.append((sid, e[4], e[5], flags, e[6]))
        elif e[0] == 'dummy':
            sets.update(merge(nE(n, 6, 1, aura=4), FIX(n, 1)))
        elif e[0] == 'learn':        # ('learn', sort) : appris avec le talent, retiré à la remise à zéro
            sets.update(merge(nE(n, 36, 1, trig=e[1]), FIX(n, 0)))
        elif e[0] == 'sets':
            sets.update(e[1])
    TALG.add(PASSIVE_BASE, name, desc, "Rang %d" % (rk + 1) if nranks > 1 else "", family=False, sets=sets, sid=sid)
    return sid


def P(v):
    return lambda r: v * r


def mod(typ, pct, keys, per):
    return lambda r: [('mod', typ, pct, keys, per(r) if callable(per) else per * r)]


def aura(a, misc, per):
    return lambda r: [('aura', a, misc, per * r)]


D = ('dummy', None)


def tree(gen, tab_id, tab_name, classmask, order, bg, icon_sid, talents):
    """talents : (palier, nom, rangs, icône, effet, description[, prérequis]) ;
    effet : D (codé dans le module), ('spell', sort appris), ('fx', fonction rang -> effets)"""
    TABS.append((tab_id, tab_name, icon(icon_sid), classmask, order, bg))
    col, tid_of = {}, {}
    for t in talents:
        tier, name, ranks, ic, spec, desc = t[:6]
        prereq = t[6] if len(t) > 6 else None
        c = col.get(tier, 0)
        col[tier] = c + 1
        ids = []
        for rk in range(ranks):
            if spec[0] == 'spell':
                effs = [('learn', spec[1])]
            elif spec[0] == 'dummy':
                effs = [('dummy',)]
            else:
                effs = spec[1](rk + 1)
            ids.append(talent_spell(gen, name, rk, ranks, effs, desc(rk + 1) if callable(desc) else desc, ic))
        if spec[0] == 'dummy':
            DUMMY_TAL.append((tab_name, name))
        talent_id = 3600 + len(TALENTS)
        tid_of[name] = (talent_id, ranks)
        pre = tid_of.get(prereq) if prereq else None
        TALENTS.append([talent_id, tab_id, tier - 1, c] + (ids + [0] * 9)[:9] +
                       [pre[0] if pre else 0, 0, 0, (pre[1] - 1) if pre else 0, 0, 0, 0, 0])
        TID[(tab_id, name)] = ids


class Spe:
    """une spé soutien : ses sorts (Gen de la famille de la classe), sa ligne de grimoire, son maître"""
    def __init__(self, gen, cls, classmask, skill, trainer_tpl=None):
        self.g, self.cls, self.cm, self.skill, self.tpl = gen, cls, classmask, skill, trainer_tpl
        self.sorts = {}

    def sort(self, key, base, lv, name, desc, cd=0, cast=0, rage=0, energy=0, mpct=0, icon_sid=None, tooltip='', dur=None,
             rng=None, school=None, teach=True, cat=None, catcd=0, **sets):
        s = dict(BASE)
        s.update({'SpellLevel': lv, 'BaseLevel': lv, 'MaxLevel': 60, 'CastingTimeIndex': CAST[cast], 'RecoveryTime': cd,
                  'PowerType': 1 if rage else (3 if energy else 0), 'ManaCost': rage * 10 if rage else energy,
                  'ManaCostPercentage': 0 if (rage or energy) else mpct})
        if cat:
            s.update({'Category': cat, 'CategoryRecoveryTime': catcd})
        if dur is not None:
            s['DurationIndex'] = DUR[dur]
        if rng is not None:
            s['RangeIndex'] = RANGE[rng]
        if school is not None:
            s['School'] = school
        if icon_sid:
            s['SpellIconID'] = icon(icon_sid)
        s.update(sets)
        sid = self.g.add(base, name, desc, "", tooltip=tooltip, key=key, sets=s)
        self.sorts[key] = sid
        SLA.append((self.skill, sid, self.cm))
        if teach:
            tid = TEACHG.add(TEACH_BASE, name, desc, "", family=False,
                             sets={'EffectTriggerSpell1': sid, 'SpellLevel': lv, 'BaseLevel': lv, 'MaxLevel': 0,
                                   'SpellIconID': s.get('SpellIconID', icon(base))})
            TRAIN.append((self.cls, tid, max(10, 9 * lv * lv), lv, self.tpl))
        return sid

    def cache(self, key, base, name, tooltip='', dur=None, school=None, **sets):
        """sort caché, lancé par le module (pas dans le grimoire)"""
        s = dict(BASE)
        s.update({'SpellLevel': 0, 'BaseLevel': 0, 'MaxLevel': 60, 'ManaCost': 0, 'ManaCostPercentage': 0, 'PowerType': 0,
                  'RecoveryTime': 0, 'CastingTimeIndex': 1, 'StartRecoveryTime': 0, 'StartRecoveryCategory': 0})
        if dur is not None:
            s['DurationIndex'] = DUR[dur]
        if school is not None:
            s['School'] = school
        s.update(sets)
        sid = self.g.add(base, name, "", "", tooltip=tooltip, key=key, sets=s)
        self.sorts[key] = sid
        return sid
