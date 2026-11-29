# Guerrier : Seigneur de guerre (soutien, validé le 25/11), remplace l'arbre Fureur (onglet 164, ligne de grimoire 256).
from arbres import *

WARRIOR = 1
WG = Gen(4, [33] + list(range(36, 64)), 47000, 47099)
SG = Spe(WG, WARRIOR, 1, 256)
RENAME_SKILL[256] = "Seigneur de guerre"
CAT_ETENDARD = 1301               # recharge partagée des étendards (10 s)
BANNER = {'guerre': 990600, 'fer': 990601, 'vent': 990602, 'roi': 990603}
BANNIERES = []                    # (entrée, nom, échelle) : créatures créées par sortie.py (modèle d'étendard de bataille)

# ---------------------------------------------------------------- auras posées par le module (valeurs recalculées)
H = {}
H['guerre'] = SG.cache('h_guerre', 6673, "Étendard de guerre", tooltip="Dégâts infligés augmentés.", dur=-1,
                       SpellIconID=icon(22996), **merge(AUR(1, 79, 127, 5, target=25), OFF(2, 3)))
H['fer'] = SG.cache('h_fer', 6673, "Étendard de fer", tooltip="Dégâts subis réduits.", dur=-1,
                    SpellIconID=icon(23005), **merge(AUR(1, 87, 127, -5, target=25), OFF(2, 3)))
H['vent'] = SG.cache('h_vent', 6673, "Étendard du vent", tooltip="Hâte et vitesse de déplacement augmentées.", dur=-1,
                     SpellIconID=icon(23235), **merge(AUR(1, 138, 0, 3, target=25), AUR(2, 65, 0, 3, target=25), AUR(3, 140, 0, 3, target=25)))
H['vent2'] = SG.cache('h_vent2', 6673, "Étendard du vent", tooltip="Vitesse de déplacement augmentée.", dur=-1,
                      SpellIconID=icon(23235), **merge(AUR(1, 31, 0, 15, target=25), OFF(2, 3)))
H['ordre'] = SG.cache('h_ordre', 6673, "Frappe d'ordre", tooltip="Hâte augmentée.", dur=10000, SpellIconID=icon(20575),
                      **merge(AUR(1, 138, 0, 4, target=25), AUR(2, 65, 0, 4, target=25), AUR(3, 140, 0, 4, target=25)))
H['charge'] = SG.cache('h_charge', 6673, "Ordre : Charge !", tooltip="Prochaine attaque ou prochain sort : +30 % de dégâts.",
                       dur=10000, SpellIconID=icon(100), **merge(AUR(1, 79, 127, 30, target=25), OFF(2, 3)))
H['intercept'] = SG.cache('h_intercept', 6673, "Interception", tooltip="Un guerrier encaisse la moitié de vos dégâts.", dur=6000,
                          SpellIconID=icon(20252), **merge(AUR(1, 4, 0, 1, target=25), OFF(2, 3)))
H['soin'] = SG.cache('h_soin', 2050, "Cri de ralliement", school=1, SpellIconID=icon(22888),
                     **merge(nE(1, 10, 21), FIX(1, 1), OFF(2, 3)))
H['hot'] = SG.cache('h_hot', 139, "Cri de ralliement", tooltip="Récupère des points de vie.", dur=10000, school=1,
                    SpellIconID=icon(22888), **merge(AUR(1, 8, 0, 1, target=21, amp=2000), OFF(2, 3)))
H['etourdi'] = SG.cache('h_etourdi', 5246, "Cri de victoire", tooltip="Étourdi.", dur=2000, SpellIconID=icon(18946),
                        **merge(AUR(1, 12, 0, 0, target=6), OFF(2, 3)), Mechanic=12)
H['rage'] = SG.cache('h_rage', 2687, "Rage", SpellIconID=icon(2687), **merge(nE(1, 30, 21, misc=1), FIX(1, 1), OFF(2, 3)))
H['energie'] = SG.cache('h_energie', 2687, "Énergie", SpellIconID=icon(2687), **merge(nE(1, 30, 21, misc=3), FIX(1, 1), OFF(2, 3)))
H['mana'] = SG.cache('h_mana', 2687, "Mana", SpellIconID=icon(2687), **merge(nE(1, 30, 21, misc=0), FIX(1, 1), OFF(2, 3)))


# ---------------------------------------------------------------- sorts
def etendard(key, lv, name, desc, ic, entry):
    BANNIERES.append((entry, name, 1.0))
    return SG.sort(key, 8190, lv, name, desc, rage=10, icon_sid=ic, dur=120000, cat=CAT_ETENDARD, catcd=10000,
                   tooltip='', **merge(nE(1, 87, 41, misc=entry), FIX(1, 1), OFF(2, 3)))


S = {}
S['guerre'] = etendard('etendard_guerre', 10, "Étendard de guerre",
                       "Plante l'étendard de guerre pendant 2 min : les membres du groupe à 20 m infligent 5 % de dégâts en plus. "
                       "Un seul étendard à la fois.", 22996, BANNER['guerre'])
S['frappe'] = SG.sort('frappe_ordre', 11585, 12, "Frappe d'ordre",
                      "Frappe la cible pour 150 % des dégâts de l'arme. Les membres du groupe à 20 m gagnent 4 % de hâte pendant 10 s.",
                      cd=6000, rage=15, icon_sid=20575, **merge(MELEE, WPCT(1, 150), DUMMY(2), OFF(3)))
S['intercept'] = SG.sort('interception', 6673, 14, "Interception",
                         "Charge vers un allié entre 8 et 25 m et encaisse 50 % des dégâts qu'il subit pendant 6 s.",
                         cd=20000, rage=10, icon_sid=20252, rng=(8, 25), **merge(DUMMY(1, target=21), OFF(2, 3)))
S['fer'] = etendard('etendard_fer', 16, "Étendard de fer",
                    "Plante l'étendard de fer pendant 2 min : les membres du groupe à 20 m subissent 5 % de dégâts en moins. "
                    "Un seul étendard à la fois.", 23005, BANNER['fer'])
S['commandement'] = SG.sort('cri_commandement', 6673, 20, "Cri de commandement",
                            "Augmente les points de vie maximum des membres du groupe à 30 m de 10 % pendant 2 min.",
                            rage=10, icon_sid=22440, dur=120000, tooltip="Points de vie maximum augmentés de $s1 %.",
                            **merge(AUR(1, 133, 0, 10, target=20, radius=30), OFF(2, 3)))
S['assaut'] = SG.sort('ordre_assaut', 6673, 24, "Ordre : à l'assaut !",
                      "Un allié gagne 20 points de rage, 20 points d'énergie ou 5 % de son mana, et 10 % de hâte pendant 8 s. "
                      "Le guerrier en profite aussi.", cd=60000, rage=20, icon_sid=16609, rng=30, dur=8000,
                      tooltip="Hâte augmentée de $s1 %.",
                      **merge(AUR(1, 138, 0, 10, target=21), AUR(2, 65, 0, 10, target=21), DUMMY(3, target=21)))
S['ralliement'] = SG.sort('cri_ralliement', 6673, 28, "Cri de ralliement",
                          "Soigne les membres du groupe à 30 m de 10 % de leurs points de vie, puis de 5 % en 10 s.",
                          cd=120000, rage=20, icon_sid=22888, **merge(DUMMY(1), OFF(2, 3)))
S['vent'] = etendard('etendard_vent', 32, "Étendard du vent",
                     "Plante l'étendard du vent pendant 2 min : les membres du groupe à 20 m gagnent 3 % de hâte et 15 % de vitesse "
                     "de déplacement. Un seul étendard à la fois.", 23235, BANNER['vent'])
S['brise'] = SG.sort('brise_rangs', 12323, 36, "Brise-rangs",
                     "Frappe les ennemis dans un cône de 8 m devant vous pour 180 % des dégâts de l'arme et réduit leur armure de 10 % "
                     "pendant 15 s.", cd=10000, rage=25, icon_sid=7386, dur=15000, tooltip="Armure réduite de $s2 %.",
                     **merge(MELEE, {'RangeIndex': RANGE[0]}, WPCT(1, 180, target=24, radius=8),
                             AUR(2, 101, 1, -10, target=24, radius=8), OFF(3)))
S['ligne'] = SG.sort('tenez_ligne', 6673, 40, "Ordre : tenez la ligne !",
                     "Un allié subit 30 % de dégâts en moins pendant 6 s. Le guerrier en profite aussi.",
                     cd=120000, rage=15, icon_sid=12975, rng=30, dur=6000, tooltip="Dégâts subis réduits de $s1 %.",
                     **merge(AUR(1, 87, 127, -30, target=21), OFF(2, 3)))
S['grondement'] = SG.sort('grondement', 12323, 44, "Grondement de guerre",
                          "Les ennemis à 10 m voient leurs incantations interrompues et sont réduits au silence pendant 2 s.",
                          cd=30000, rage=15, icon_sid=5246, dur=2000, tooltip="Réduit au silence.",
                          **merge(nE(1, 68, 22, tb=15, radius=10), FIX(1, 0), AUR(2, 27, 0, 0, target=22, tb=15, radius=10),
                                  OFF(3)), Mechanic=9)
S['debout'] = SG.sort('debout_soldat', 20484, 50, "Debout, soldat !",
                      "Relève un allié mort, même en combat, avec 20 % de ses points de vie et de son mana.",
                      cd=600000, rage=30, icon_sid=20484, rng=30,
                      **merge({'Effect1': 18, 'EffectImplicitTargetA1': 0, 'EffectMiscValue1': 0}, FIX(1, 20), OFF(2, 3)))
S['charge'] = SG.sort('ordre_charge', 6673, 30, "Ordre : Charge !",
                      "Les membres du groupe à 20 m gagnent 40 % de vitesse de déplacement pendant 4 s ; leur prochaine attaque ou "
                      "leur prochain sort inflige 30 % de dégâts en plus.", cd=60000, rage=10, icon_sid=100, dur=4000,
                      tooltip="Vitesse de déplacement augmentée de $s1 %.", teach=False,
                      **merge(AUR(1, 31, 0, 40, target=20, radius=20), DUMMY(2), OFF(3)))
S['roi'] = SG.sort('etendard_roi', 8190, 60, "L'Étendard du roi",
                   "Plante l'Étendard du roi pendant 20 s : les trois étendards à la fois, effets doublés. Chaque coup critique d'un allié "
                   "dans la zone rend 5 points de rage et prolonge l'étendard de 0,5 s (5 s au plus). Un allié qui prendrait un coup "
                   "mortel dans la zone reste à 1 point de vie (une fois par allié). À la fin, le groupe est soigné de 20 % et les "
                   "ennemis à 10 m sont étourdis 2 s.", cd=300000, rage=0, icon_sid=18946, dur=20000, teach=False,
                   SpellLevel=40, BaseLevel=40, **merge(nE(1, 87, 41, misc=BANNER['roi']), FIX(1, 1), OFF(2, 3)))
BANNIERES.append((BANNER['roi'], "L'Étendard du roi", 2.5))

# ---------------------------------------------------------------- arbre (onglet 164, à la place de Fureur)
tree(WG, 164, "Seigneur de guerre", 1, 1, "WarriorFury", 22996, [
    (1, "Commandant aguerri", 5, 22996, D, lambda r: "Augmente de %d %% les effets de vos étendards." % (10 * r)),
    (1, "Discipline de fer", 5, 12297, ('fx', lambda r: [('aura', 49, 0, r), ('aura', 47, 0, r)]),
     lambda r: "Augmente vos chances d'esquiver et de parer de %d %%." % r),
    (2, "Frappe d'ordre améliorée", 3, 20575, D, lambda r: "La hâte donnée par Frappe d'ordre est augmentée de %d %%." % r),
    (2, "Interception rapide", 2, 20252, ('fx', mod(11, False, ['interception'], -5000)),
     lambda r: "Réduit la recharge d'Interception de %d s." % (5 * r)),
    (2, "Rage contagieuse", 2, 12880, D,
     lambda r: "Frappe d'ordre rend aux membres du groupe à 20 m %d points de rage, %d points d'énergie ou %d %% de leur mana." % (3 * r, 3 * r, r)),
    (3, "Maître d'armes", 5, 12163, ('fx', aura(79, 127, 2)), lambda r: "Augmente vos dégâts de %d %%." % (2 * r)),
    (3, "Cri de commandement amélioré", 3, 22440, ('fx', mod(3, False, ['cri_commandement'], 2)),
     lambda r: "Cri de commandement augmente les points de vie maximum de %d %% de plus." % (2 * r)),
    (3, "Étendard planté", 3, 23005, D,
     lambda r: "Augmente de %d m le rayon de vos étendards.%s" % (5 * min(r, 2), " Votre étendard vous suit." if r >= 3 else "")),
    (4, "Ordre : Charge !", 1, 100, ('spell', S['charge']),
     "Les membres du groupe à 20 m gagnent 40 % de vitesse pendant 4 s ; leur prochaine attaque ou leur prochain sort inflige 30 % de "
     "dégâts en plus. Recharge 1 min."),
    (4, "Carrure de chef", 5, 12299, ('fx', aura(133, 0, 2)), lambda r: "Augmente vos points de vie maximum de %d %%." % (2 * r)),
    (4, "Ralliement amélioré", 2, 22888, D, lambda r: "Le soin de Cri de ralliement est augmenté de %d %% des points de vie." % (5 * r)),
    (5, "Ligne inébranlable", 3, 12975, ('fx', mod(3, False, ['tenez_ligne'], -3)),
     lambda r: "Ordre : tenez la ligne ! réduit les dégâts subis de %d %% de plus." % (3 * r)),
    (5, "Brise-rangs profond", 2, 7386, ('fx', mod(12, False, ['brise_rangs'], lambda r: [-2, -5][r - 1])),
     lambda r: "Brise-rangs réduit l'armure de %s %% de plus." % ["2,5", "5"][r - 1]),
    (5, "Sang du meneur", 3, 12292, D, lambda r: "Vos coups critiques ont %d %% de chances de remettre à zéro la recharge de Frappe d'ordre." % (10 * r)),
    (6, "Présence du seigneur", 3, 20217, ('fx', lambda r: [('area', 87, 127, -r, 20)]),
     lambda r: "Les membres du groupe à 20 m subissent %d %% de dégâts en moins." % r),
    (6, "Vétéran des champs", 1, 20484, ('fx', lambda r: [('mod', 3, False, ['debout_soldat'], 20), ('mod', 11, False, ['debout_soldat'], -300000)]),
     "Debout, soldat ! relève à 40 % des points de vie, et sa recharge est réduite à 5 min."),
    (7, "L'Étendard du roi", 1, 18946, ('spell', S['roi']),
     "Ultime : pendant 20 s, les trois étendards à la fois et à effets doublés ; les critiques des alliés rendent de la rage et "
     "prolongent l'étendard ; un coup mortel laisse à 1 point de vie (une fois par allié) ; à la fin, soin du groupe de 20 % et "
     "étourdissement des ennemis à 10 m. Recharge 5 min."),
    (7, "Règne prolongé", 2, 18946, ('fx', lambda r: [('mod', 1, False, ['etendard_roi'], 2500 * r), ('mod', 11, False, ['etendard_roi'], -30000 * r)]),
     lambda r: "L'Étendard du roi dure %.1f s de plus et sa recharge est réduite de %d s." % (2.5 * r, 30 * r), "L'Étendard du roi"),
])

CONST += [('SG_ET_GUERRE', [S['guerre']]), ('SG_ET_FER', [S['fer']]), ('SG_ET_VENT', [S['vent']]), ('SG_ET_ROI', [S['roi']]),
          ('SG_FRAPPE', [S['frappe']]), ('SG_INTERCEPT', [S['intercept']]), ('SG_ASSAUT', [S['assaut']]),
          ('SG_RALLIEMENT', [S['ralliement']]), ('SG_LIGNE', [S['ligne']]), ('SG_CHARGE', [S['charge']]),
          ('SG_COMMANDEMENT', [S['commandement']]),
          ('SG_H_GUERRE', [H['guerre']]), ('SG_H_FER', [H['fer']]), ('SG_H_VENT', [H['vent']]), ('SG_H_VENT2', [H['vent2']]),
          ('SG_H_ORDRE', [H['ordre']]), ('SG_H_CHARGE', [H['charge']]), ('SG_H_INTERCEPT', [H['intercept']]),
          ('SG_H_SOIN', [H['soin']]), ('SG_H_HOT', [H['hot']]), ('SG_H_ETOURDI', [H['etourdi']]), ('SG_H_RAGE', [H['rage']]),
          ('SG_H_ENERGIE', [H['energie']]), ('SG_H_MANA', [H['mana']]),
          ('SG_BANNER', [BANNER['guerre'], BANNER['fer'], BANNER['vent'], BANNER['roi']])]
TALENT_CONST = [('TS_COMMANDANT', 164, "Commandant aguerri"), ('TS_FRAPPE_AM', 164, "Frappe d'ordre améliorée"),
                ('TS_RAGE_CONT', 164, "Rage contagieuse"), ('TS_PLANTE', 164, "Étendard planté"),
                ('TS_RALLIEMENT_AM', 164, "Ralliement amélioré"), ('TS_MENEUR', 164, "Sang du meneur")]
