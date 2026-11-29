# Chasseur : Pisteur (soutien, validé le 25/11), remplace l'arbre Survie (onglet 362, ligne de grimoire 51).
from arbres import *

HUNTER = 3
HG = Gen(9, [59, 60, 61, 62, 63], 47100, 47199)        # famille chasseur : 5 bits libres seulement
PS = Spe(HG, HUNTER, 4, 51)
RENAME_SKILL[51] = "Pisteur"
RANGED = {'RangeIndex': RANGE[(8, 35)], 'DmgClass': 3, 'PreventionType': 2}
GROUPES = [('Pisteur aspects', [])]                     # groupe exclusif : l'aspect avec les aspects du chasseur

# ---------------------------------------------------------------- auras et effets posés par le module
H = {}
H['marque'] = PS.cache('h_marque', 1130, "Marque du traqueur", tooltip="Traqué : dégâts subis augmentés.", dur=120000,
                       SpellIconID=icon(1130), **merge(AUR(1, 68, 0, 0, target=6), AUR(2, 87, 127, 4, target=6), OFF(3)))
H['proie'] = PS.cache('h_proie', 5116, "La Grande Traque", tooltip="Proie : ralentie.", dur=30000, SpellIconID=icon(19574),
                      **merge(AUR(1, 33, 0, -30, target=6), OFF(2, 3)))
H['curee'] = PS.cache('h_curee', 6673, "Curée", tooltip="Dégâts infligés augmentés de 10 %.", dur=8000, SpellIconID=icon(19434),
                      **merge(AUR(1, 79, 127, 10, target=25), OFF(2, 3)))
H['fusee'] = PS.cache('h_fusee', 6673, "Fusée du pisteur", tooltip="Chances de toucher augmentées.", dur=-1, SpellIconID=icon(1543),
                      **merge(AUR(1, 54, 0, 2, target=25), AUR(2, 55, 0, 2, target=25), OFF(3)))
H['instinct'] = PS.cache('h_instinct', 6673, "Instinct de meute", tooltip="Un familier encaisse une part de vos dégâts.", dur=10000,
                         SpellIconID=icon(136), **merge(AUR(1, 4, 0, 1, target=25), OFF(2, 3)))
H['soin'] = PS.cache('h_soin', 2050, "Trousse de survie", school=3, SpellIconID=icon(746), **merge(nE(1, 10, 21), FIX(1, 1), OFF(2, 3)))
H['leurre'] = PS.cache('h_leurre', 355, "Leurre", tooltip="Attiré.", dur=4000, SpellIconID=icon(20736),
                       **merge(nE(1, 114, 6), FIX(1, 0), AUR(2, 11, 0, 0, target=6), OFF(3)))
H['pet_pv'] = PS.cache('h_pet_pv', 6673, "Instinct de survie", dur=-1, SpellIconID=icon(19574), **merge(AUR(1, 133, 0, 2, target=25), OFF(2, 3)))
H['coup_fam'] = PS.cache('h_coup_fam', 14278, "Morsure de la meute", SpellIconID=icon(19574),
                         **merge(MELEE, WPCT(1, 150), OFF(2, 3)))
H['curee_fin'] = PS.cache('h_curee_fin', 19434, "Curée", school=0, SpellIconID=icon(19434),
                          **merge(RANGED, nE(1, 2, 6), FIX(1, 1), OFF(2, 3)), CastingTimeIndex=1)

# ---------------------------------------------------------------- sorts
S = {}
S['marque'] = PS.sort('marque', 1130, 10, "Marque du traqueur",
                      "Marque la cible pendant 2 min : elle subit 4 % de dégâts en plus de tout le groupe et reste visible même "
                      "camouflée. Une seule cible marquée à la fois.", mpct=3, icon_sid=1130, rng=100, **merge(DUMMY(1, target=6), OFF(2, 3)))
S['entrave'] = PS.sort('entrave', 3044, 12, "Tir d'entrave",
                       "Tire sur la cible : 300 à 340 points de dégâts (au niveau 60), et la ralentit de 40 % pendant 6 s.",
                       cd=8000, mpct=6, icon_sid=5116, dur=6000, school=0, tooltip="Ralenti de $s2 %.",
                       **merge(RANGED, DMG(1, 300, 340, 12, 0.0), AUR(2, 33, 0, -40, target=6), OFF(3),
                               {'EffectBonusCoefficientFromAP1': 0.1}))
S['horde'] = PS.sort('aspect_horde', 13159, 14, "Aspect de la horde",
                     "Les membres du groupe à 30 m gagnent 3 % de hâte. Un seul aspect actif à la fois.", mpct=4, icon_sid=24604,
                     dur=-1, tooltip="Hâte augmentée de $s1 %.",
                     **merge(AUR(1, 138, 0, 3, radius=30, effect=35), AUR(2, 140, 0, 3, radius=30, effect=35),
                             AUR(3, 65, 0, 3, radius=30, effect=35)))
S['trousse'] = PS.sort('trousse', 2053, 16, "Trousse de survie",
                       "Soigne un allié de 15 % de ses points de vie et lui retire 1 poison et 1 maladie. Le chasseur en profite aussi.",
                       cd=60000, mpct=5, icon_sid=746, rng=30,
                       **merge(DUMMY(1, target=21), merge(nE(2, 38, 21, misc=4), FIX(2, 1)), merge(nE(3, 38, 21, misc=3), FIX(3, 1))))
S['faucon'] = PS.sort('faucon', 1243, 20, "Appel du faucon",
                      "Lie un faucon à un allié pendant 30 min : chances de coup critique augmentées de 2 %. Le chasseur en profite aussi.",
                      mpct=4, icon_sid=13165, rng=30, dur=1800000, tooltip="Chances de coup critique augmentées.",
                      **merge(AUR(1, 52, 0, 2, target=21), AUR(2, 57, 0, 2, target=21), AUR(3, 138, 0, 0, target=21)))
S['goudron'] = PS.sort('goudron', 26573, 24, "Piège de goudron",
                       "Répand du goudron sur 8 m autour de vous pendant 20 s : les ennemis y sont ralentis de 50 % et subissent 5 % "
                       "de dégâts en plus.", cd=20000, mpct=5, icon_sid=13810, dur=20000, school=0, tooltip="Englué.",
                       **merge(AUR(1, 33, 0, -50, target=18, tb=16, radius=8, effect=27, amp=1000),
                               AUR(2, 87, 127, 5, target=18, tb=16, radius=8, effect=27, amp=1000), OFF(3)))
S['dissuasif'] = PS.sort('dissuasif', 3044, 28, "Tir dissuasif", "Interrompt l'incantation de la cible et la réduit au silence pendant 3 s.",
                         cd=20000, mpct=4, icon_sid=19503, dur=3000, tooltip="Réduit au silence.",
                         **merge(RANGED, nE(1, 68, 6), FIX(1, 0), AUR(2, 27, 0, 0, target=6), OFF(3)), Mechanic=9)
S['fusee'] = PS.sort('fusee', 1543, 32, "Fusée du pisteur",
                     "Lance une fusée sur une zone de 10 m pendant 20 s : les ennemis camouflés sont révélés, les ennemis perdent 10 % "
                     "d'esquive et les membres du groupe dans la zone gagnent 2 % de chances de toucher.", cd=30000, mpct=3,
                     icon_sid=1543, dur=20000, RangeIndex=RANGE[35],
                     **merge({'EffectRadiusIndex1': RADIUS[10], 'EffectRadiusIndex2': RADIUS[10]},
                             AUR(3, 49, 0, -10, target=28, radius=10, effect=27)))
S['leurre'] = PS.sort('leurre', 1243, 36, "Leurre",
                      "Votre familier attire sur lui les 3 ennemis les plus proches pendant 4 s (le chasseur à défaut de familier).",
                      cd=45000, mpct=3, icon_sid=20736, **merge(DUMMY(1), OFF(2, 3)))
S['instinct'] = PS.sort('instinct', 1243, 40, "Instinct de meute",
                        "Lie votre familier à un allié pendant 10 s : 20 % des dégâts qu'il subit passent sur le familier.",
                        cd=60000, mpct=3, icon_sid=136, rng=30, **merge(DUMMY(1, target=21), OFF(2, 3)))
S['curee'] = PS.sort('tir_curee', 3044, 44, "Tir de la curée",
                     "Tir de 600 à 700 points de dégâts (au niveau 60). Si la cible porte votre Marque du traqueur et passe sous "
                     "25 % de vie, le groupe inflige 10 % de dégâts en plus pendant 8 s.", cd=10000, mpct=6, icon_sid=19434, school=0,
                     **merge(RANGED, DMG(1, 600, 700, 44, 0.0), OFF(2, 3), {'EffectBonusCoefficientFromAP1': 0.15}))
S['embuscade'] = PS.sort('embuscade', 5116, 50, "Embuscade",
                         "Piège la cible : elle est étourdie 4 s et les ennemis à côté d'elle sont immobilisés 3 s.",
                         cd=60000, mpct=5, icon_sid=1499, dur=4000, tooltip="Pris au piège.", RangeIndex=RANGE[35],
                         **merge(AUR(1, 12, 0, 0, target=6), merge(nE(2, 6, 6, aura=26, chain=6), FIX(2, 0)), OFF(3)), Mechanic=12)
S['hurlement'] = PS.sort('hurlement', 24604, 30, "Hurlement de la meute",
                         "Les membres du groupe à 30 m infligent 8 % de dégâts en plus pendant 12 s.", cd=120000, mpct=4,
                         icon_sid=24604, dur=12000, teach=False, tooltip="Dégâts infligés augmentés de $s1 %.",
                         **merge(AUR(1, 79, 127, 8, target=20, radius=30), OFF(2, 3)))
S['traque'] = PS.sort('grande_traque', 1243, 40, "La Grande Traque",
                      "Pendant 20 s, la cible marquée devient la Proie : elle subit 12 % de dégâts en plus du groupe et est ralentie de "
                      "30 %. Les coups des alliés sur elle ont 20 % de chances de faire frapper votre familier. Si la Proie meurt, la "
                      "marque saute sur l'ennemi le plus proche et le groupe est soigné de 10 %. À la fin, Curée : 1 500 points de "
                      "dégâts à la Proie, doublés sous 25 % de vie.", cd=300000, mpct=6, icon_sid=19574, teach=False, rng=100,
                      **merge(DUMMY(1, target=6), OFF(2, 3)))

GROUPES[0][1].append(S['horde'])
ASPECTS_VANILLA = [r[0] for r in SPELL0.rows if r[160] == 9 and SPELL0.gs(r[120]).startswith('Aspect of the') and r[0] < 30000]
GROUPES[0][1].extend(ASPECTS_VANILLA)

# ---------------------------------------------------------------- arbre (onglet 362, à la place de Survie)
tree(HG, 362, "Pisteur", 4, 2, "HunterSurvival", 1130, [
    (1, "Œil du pisteur", 5, 1130, D, lambda r: "Marque du traqueur augmente les dégâts subis de %s %% de plus." % ("%.1f" % (0.4 * r)).replace('.', ',')),
    (1, "Pas du chasseur", 5, 13163, ('fx', aura(49, 0, 1)), lambda r: "Augmente vos chances d'esquiver de %d %%." % r),
    (2, "Entrave améliorée", 3, 5116, ('fx', mod(12, False, ['entrave'], -5)), lambda r: "Tir d'entrave ralentit de %d %% de plus." % (5 * r)),
    (2, "Trousse garnie", 2, 746, D, lambda r: "Trousse de survie soigne %d %% des points de vie de plus." % (5 * r)),
    (2, "Faucon aguerri", 3, 13165, D, lambda r: "Votre faucon donne aussi %d %% de hâte." % r),
    (3, "Adresse", 5, 19434, ('fx', aura(79, 1, 2)), lambda r: "Augmente vos dégâts physiques de %d %%." % (2 * r)),
    (3, "Goudron épais", 3, 13810, ('fx', mod(12, False, ['goudron'], 1)), lambda r: "Piège de goudron augmente les dégâts subis de %d %% de plus." % r),
    (3, "Pièges rapides", 2, 1499, ('fx', mod(11, False, ['goudron', 'embuscade'], -4000)),
     lambda r: "Réduit la recharge de Piège de goudron et d'Embuscade de %d s." % (4 * r)),
    (4, "Hurlement de la meute", 1, 24604, ('spell', S['hurlement']),
     "Les membres du groupe à 30 m infligent 8 % de dégâts en plus pendant 12 s. Recharge 2 min."),
    (4, "Instinct de survie", 5, 19574, ('fx', aura(133, 0, 2)), lambda r: "Augmente vos points de vie maximum et ceux de votre familier de %d %%." % (2 * r)),
    (4, "Fusée persistante", 2, 1543, D, lambda r: "Les alliés gardent le bonus de Fusée du pisteur %d s de plus." % (5 * r)),
    (5, "Familier gardien", 3, 136, D, lambda r: "Instinct de meute transfère %d %% des dégâts de plus." % (5 * r)),
    (5, "Volée de faucons", 2, 13165, D, lambda r: "Appel du faucon peut lier %d allié%s de plus." % (r, 's' if r > 1 else '')),
    (5, "Mise à mort", 3, 19434, ('fx', mod(0, True, ['tir_curee'], 10)),
     lambda r: "Tir de la curée inflige %d %% de dégâts en plus et son bonus de groupe dure %d s de plus." % (10 * r, r)),
    (6, "Traque implacable", 3, 14325, D, lambda r: "Le groupe inflige %d %% de dégâts en plus à la cible marquée." % r),
    (6, "Embuscade parfaite", 1, 1499, D, "Embuscade peut être lancée deux fois de suite (une fois par minute)."),
    (7, "La Grande Traque", 1, 19574, ('spell', S['traque']),
     "Ultime : la cible marquée devient la Proie pendant 20 s (dégâts subis +12 %, ralentie, votre familier frappe avec le groupe) ; "
     "à la fin, Curée. Recharge 5 min."),
    (7, "Traque prolongée", 2, 19574, ('fx', mod(11, False, ['grande_traque'], -30000)),
     lambda r: "La Grande Traque dure %.1f s de plus et sa recharge est réduite de %d s." % (2.5 * r, 30 * r), "La Grande Traque"),
])

CONST += [('PS_MARQUE', [S['marque']]), ('PS_TROUSSE', [S['trousse']]), ('PS_FAUCON', [S['faucon']]), ('PS_FUSEE', [S['fusee']]),
          ('PS_LEURRE', [S['leurre']]), ('PS_INSTINCT', [S['instinct']]), ('PS_CUREE', [S['curee']]), ('PS_EMBUSCADE', [S['embuscade']]),
          ('PS_TRAQUE', [S['traque']]),
          ('PS_H_MARQUE', [H['marque']]), ('PS_H_PROIE', [H['proie']]), ('PS_H_CUREE', [H['curee']]), ('PS_H_FUSEE', [H['fusee']]),
          ('PS_H_INSTINCT', [H['instinct']]), ('PS_H_SOIN', [H['soin']]), ('PS_H_LEURRE', [H['leurre']]), ('PS_H_PET_PV', [H['pet_pv']]),
          ('PS_H_COUP_FAM', [H['coup_fam']]), ('PS_H_CUREE_FIN', [H['curee_fin']])]
TALENT_CONST = [('TP_OEIL', 362, "Œil du pisteur"), ('TP_TROUSSE', 362, "Trousse garnie"), ('TP_FAUCON', 362, "Faucon aguerri"),
                ('TP_SURVIE', 362, "Instinct de survie"), ('TP_FUSEE', 362, "Fusée persistante"), ('TP_GARDIEN', 362, "Familier gardien"),
                ('TP_VOLEE', 362, "Volée de faucons"), ('TP_MISE', 362, "Mise à mort"), ('TP_IMPLACABLE', 362, "Traque implacable"),
                ('TP_PARFAITE', 362, "Embuscade parfaite"), ('TP_PROLONGEE', 362, "Traque prolongée")]
