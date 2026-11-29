# Générateur incrémental des spés soutien (29/11/2026).
# Part des fichiers installés (patch-3.MPQ du client, DBC du serveur) et n'ajoute ou ne remplace que ses propres lignes :
#   sorts 47000-47799, talents 48000-48799, sorts d'apprentissage 48800-48999, talents (Talent.dbc) 3600+,
#   onglets 164 (Fureur), 362 (Survie), 183 (Finesse), 201 (Discipline) remplacés, 427 (Animiste), 428 (Éclaireur) ajoutés.
# Chaque sort est cloné d'un sort vanilla (Spell.dbc d'origine du serveur) puis modifié par nom de colonne SQL :
# une ligne spell_template (serveur) et une ligne Spell.dbc (client) par sort.
import os, sys, struct
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'outils'))
from dbc import DBC, fbits, sint

GEN = os.environ.get('GEN_DIR', '/home/claude/gen')
SRV = GEN + '/srv_dbc/'          # DBC du serveur tels qu'installés (Spell.dbc = données d'origine en anglais)
CLI = GEN + '/cli/'              # fichiers extraits du patch-3.MPQ installé

SQLCOLS = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'spell_template_cols.txt')).read().split()
SQLIDX = {c: i for i, c in enumerate(SQLCOLS)}
FLOAT_SQL = {'Speed', 'EffectDicePerLevel1', 'EffectDicePerLevel2', 'EffectDicePerLevel3', 'EffectRealPointsPerLevel1',
             'EffectRealPointsPerLevel2', 'EffectRealPointsPerLevel3', 'EffectMultipleValue1', 'EffectMultipleValue2',
             'EffectMultipleValue3', 'EffectPointsPerComboPoint1', 'EffectPointsPerComboPoint2', 'EffectPointsPerComboPoint3',
             'DmgMultiplier1', 'DmgMultiplier2', 'DmgMultiplier3', 'EffectBonusCoefficient1', 'EffectBonusCoefficient2',
             'EffectBonusCoefficient3', 'EffectBonusCoefficientFromAP1', 'EffectBonusCoefficientFromAP2', 'EffectBonusCoefficientFromAP3'}
SERVER_ONLY = {'EffectBonusCoefficient1', 'EffectBonusCoefficient2', 'EffectBonusCoefficient3', 'EffectBonusCoefficientFromAP1',
               'EffectBonusCoefficientFromAP2', 'EffectBonusCoefficientFromAP3', 'IsServerSide'}


def dbc_col(name):
    """colonne Spell.dbc 1.12 pour un nom de colonne spell_template"""
    i = SQLIDX[name]
    if i <= 115:
        return i
    if 116 <= i <= 118:            # SpellIconID, ActiveIconID, SpellPriority (le DBC a 2 visuels)
        return i + 1
    m = {'ManaCostPercentage': 156, 'StartRecoveryCategory': 157, 'StartRecoveryTime': 158, 'MaxTargetLevel': 159,
         'SpellFamilyName': 160, 'MaxAffectedTargets': 163, 'DmgClass': 164, 'PreventionType': 165, 'StanceBarOrder': 166,
         'DmgMultiplier1': 167, 'DmgMultiplier2': 168, 'DmgMultiplier3': 169, 'MinFactionId': 170, 'MinReputation': 171,
         'RequiredAuraVision': 172}
    return m.get(name)


def esc(s):
    return s.replace('\\', '\\\\').replace("'", "\\'")


SPELL0 = DBC(SRV + 'Spell.dbc')
SPR = SPELL0.by_id()


def icon(sid):
    return SPR[sid][117]


def visual(sid):
    return SPR[sid][115]


def _index(fname, col, conv=sint):
    d = DBC(SRV + fname)
    out = {}
    for r in sorted(d.rows, key=lambda r: r[0]):
        out.setdefault(conv(r[col]), r[0])
    return out


DUR = _index('SpellDuration.dbc', 1)
DUR[-1] = 21
DUR[0] = 21
CAST = _index('SpellCastTimes.dbc', 1)
CAST[0] = 1
from dbc import ffloat
RADIUS = {int(round(k)): v for k, v in _index('SpellRadius.dbc', 1, ffloat).items()}
RANGE = {0: 1, 5: 2, 20: 3, 30: 4, 40: 5, 100: 6, 10: 7, 15: 11, 25: 34, 35: 35, 45: 36, 50: 37, (8, 25): 95, (8, 30): 74,
         (8, 35): 114, (8, 40): 94}


def rank_value(v60, level):
    return v60 * (0.05 + 0.95 * (level / 60.0) ** 1.4)


def sc(v60, L0):
    """valeur d'un sort à rang unique appris au niveau L0 : (points de base, points par niveau jusqu'au niveau 60)"""
    v0 = rank_value(v60, L0)
    return int(round(v0)) - 1, (v60 - v0) / float(60 - L0)


def merge(*ds):
    out = {}
    for d in ds:
        out.update(d)
    return out


# ------------------------------------------------------------------------ effets (mêmes conventions que nouvelles.py)
def nE(n, effect, target=6, aura=0, misc=0, radius=None, amp=0, trig=0, chain=0, coef=0.0, tb=0):
    return {'Effect%d' % n: effect, 'EffectImplicitTargetA%d' % n: target, 'EffectImplicitTargetB%d' % n: tb,
            'EffectApplyAuraName%d' % n: aura, 'EffectMiscValue%d' % n: misc, 'EffectAmplitude%d' % n: amp,
            'EffectTriggerSpell%d' % n: trig, 'EffectChainTarget%d' % n: chain, 'EffectBonusCoefficient%d' % n: coef,
            'EffectBonusCoefficientFromAP%d' % n: 0.0, 'EffectRadiusIndex%d' % n: RADIUS[radius] if radius else 0,
            'EffectPointsPerComboPoint%d' % n: 0.0, 'EffectMechanic%d' % n: 0, 'EffectItemType%d' % n: 0}


def FIX(n, v):
    return {'EffectBasePoints%d' % n: int(v) - 1, 'EffectDieSides%d' % n: 1, 'EffectRealPointsPerLevel%d' % n: 0,
            'EffectBaseDice%d' % n: 1, 'EffectDicePerLevel%d' % n: 0}


def nV(n, v60, lv, sides=1):
    b, pl = sc(v60, lv)
    return {'EffectBasePoints%d' % n: b, 'EffectDieSides%d' % n: max(1, int(sides)), 'EffectRealPointsPerLevel%d' % n: pl,
            'EffectBaseDice%d' % n: 1, 'EffectDicePerLevel%d' % n: 0}


def OFF(*ns):
    out = {}
    for n in ns:
        out.update(nE(n, 0, target=0))
        out.update({'EffectBasePoints%d' % n: 0, 'EffectDieSides%d' % n: 0, 'EffectRealPointsPerLevel%d' % n: 0,
                    'EffectBaseDice%d' % n: 0, 'EffectDicePerLevel%d' % n: 0})
    return out


def AUR(n, aura, misc, val, target=1, radius=None, tb=0, effect=6, amp=0, lv=None, trig=0):
    d = nE(n, effect, target, aura=aura, misc=misc, radius=radius, tb=tb, amp=amp, trig=trig)
    d.update(FIX(n, val) if lv is None else nV(n, val, lv))
    return d


def DMG(n, lo, hi, lv, coef, target=6, radius=None, tb=0, chain=0):
    return merge(nE(n, 2, target, radius=radius, tb=tb, chain=chain, coef=coef), nV(n, lo, lv, hi - lo + 1))


def HEAL(n, lo, hi, lv, coef, target=21, chain=0):
    return merge(nE(n, 10, target, chain=chain, coef=coef), nV(n, lo, lv, hi - lo + 1))


def WPCT(n, pct, target=6, radius=None, tb=0):
    return merge(nE(n, 31, target, radius=radius, tb=tb), FIX(n, pct))


def WEAP(n, flat, lv, target=6, radius=None, tb=0):
    return merge(nE(n, 121, target, radius=radius, tb=tb), nV(n, flat, lv))


def DUMMY(n, target=1, radius=None, tb=0):
    return merge(nE(n, 3, target, radius=radius, tb=tb), FIX(n, 1))


BASE = {'Stances': 0, 'StancesNot': 0, 'Category': 0, 'CategoryRecoveryTime': 0, 'Reagent1': 0, 'ReagentCount1': 0,
        'Reagent2': 0, 'ReagentCount2': 0, 'Totem1': 0, 'Totem2': 0, 'RequiresSpellFocus': 0, 'CasterAuraState': 0,
        'TargetAuraState': 0, 'ManaCostPerlevel': 0, 'ManaPerSecond': 0, 'ManaPerSecondPerLevel': 0, 'ModalNextSpell': 0,
        'TargetCreatureType': 0, 'StackAmount': 0, 'ProcFlags': 0, 'ProcChance': 101, 'ProcCharges': 0,
        'EquippedItemClass': -1, 'EquippedItemSubClassMask': 0, 'EquippedItemInventoryTypeMask': 0,
        'StartRecoveryCategory': 133, 'StartRecoveryTime': 1500, 'MaxAffectedTargets': 0, 'RequiredAuraVision': 0}
MELEE = {'DmgClass': 2, 'PreventionType': 2, 'RangeIndex': RANGE[5], 'EquippedItemClass': 2,
         'EquippedItemSubClassMask': 173555, 'InterruptFlags': 0}


class Gen:
    """sorts d'une famille (bits de famille attribués à la demande pour les talents)"""
    def __init__(self, family, free_bits, first, last):
        self.family, self.free_bits, self.next, self.first, self.last = family, list(free_bits), first, first, last
        self.masks, self.spells, self.by_key = {}, [], {}

    def mask(self, key):
        if key not in self.masks:
            assert self.free_bits, 'plus de bit de famille libre (%d)' % self.family
            self.masks[key] = 1 << self.free_bits.pop(0)
        return self.masks[key]

    def nid(self):
        sid = self.next
        self.next += 1
        assert sid <= self.last, 'plage pleine'
        return sid

    def add(self, base, name, desc='', rank='', tooltip='', key=None, sets=None, family=True, sid=None):
        sid = sid or self.nid()
        sets = dict(sets or {})
        if family:
            sets.setdefault('SpellFamilyName', self.family)
            sets.setdefault('SpellFamilyFlags', 0)
        self.spells.append(dict(id=sid, base=base, name=name, desc=desc, rank=rank, tooltip=tooltip, sets=sets,
                                key=(key or name) if family else None))
        if key:
            self.by_key.setdefault(key, []).append(sid)
        return sid

    def resolve(self):
        for s in self.spells:
            if s.get('key') and s['key'] in self.masks:
                s['sets']['SpellFamilyFlags'] = self.masks[s['key']]


def sql_spells(spells):
    L = ["DROP TEMPORARY TABLE IF EXISTS tmp_sp;", "CREATE TEMPORARY TABLE tmp_sp LIKE spell_template;"]
    for s in spells:
        L.append("INSERT INTO tmp_sp SELECT * FROM spell_template WHERE Id=%d;" % s['base'])
        sets = ["Id=%d" % s['id'], "SpellName='%s'" % esc(s['name']), "Rank1='%s'" % esc(s['rank'])]
        for k, v in s['sets'].items():
            if k in FLOAT_SQL:
                sets.append("%s=%s" % (k, repr(float(v))))
            else:
                sets.append("%s=%d" % (k, int(v)))
        L.append("UPDATE tmp_sp SET %s WHERE Id=%d;" % (", ".join(sets), s['base']))
    L.append("INSERT INTO spell_template SELECT * FROM tmp_sp;")
    L.append("DROP TEMPORARY TABLE tmp_sp;")
    return L


def dbc_row(s, cli):
    """ligne Spell.dbc du client (chaînes ajoutées au bloc de chaînes de cli)"""
    r = list(SPR[s['base']])
    r[0] = s['id']
    for k, v in s['sets'].items():
        if k in SERVER_ONLY:
            continue
        if k == 'SpellFamilyFlags':
            r[161] = int(v) & 0xffffffff
            r[162] = (int(v) >> 32) & 0xffffffff
            continue
        c = dbc_col(k)
        if c is None:
            continue
        r[c] = fbits(v) if k in FLOAT_SQL else int(v) & 0xffffffff
    for c in range(120, 156):
        if c not in (128, 137, 146, 155):
            r[c] = 0
    r[120] = cli.add(s['name'])
    r[129] = cli.add(s['rank'])
    r[138] = cli.add(s['desc'])
    r[147] = cli.add(s['tooltip'])
    return r
