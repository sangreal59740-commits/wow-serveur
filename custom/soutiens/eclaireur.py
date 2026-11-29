# Sniper : 4e spé Éclaireur (soutien, validé le 26/11) : onglet 428, ligne de grimoire 920, maître 901.
from arbres import *

SNIPER = 10
EG = Gen(9, [], 47500, 47599)              # famille chasseur : bits pris par le Pisteur, les talents passent par le module
EC = Spe(EG, SNIPER, 512, 920, trainer_tpl=901)
SKILLS.append((920, "Éclaireur", 905, 512))
RANGED = {'RangeIndex': RANGE[(8, 35)], 'DmgClass': 3, 'PreventionType': 2}
SNIPER_ASPECTS = [62526, 62603, 62604, 62816]
GROUPES = [('Eclaireur aspects', [])]
BALLES = {'feu': list(range(62536, 62551, 2)), 'eau': list(range(62552, 62563, 2)), 'givre': list(range(62564, 62573, 2)),
          'magie': [62618]}

H = {}
H['feu'] = EC.cache('h_ts_feu', 6673, "Balle de soutien : feu", tooltip="Dégâts infligés augmentés.", dur=10000, SpellIconID=icon(13795),
                    **merge(AUR(1, 79, 127, 5, target=25), OFF(2, 3)))
H['eau'] = EC.cache('h_ts_eau', 139, "Balle de soutien : eau", tooltip="Récupère des points de vie.", dur=10000, SpellIconID=icon(10497),
                    **merge(AUR(1, 8, 0, 1, target=25, amp=2000), OFF(2, 3)))
H['eau_i'] = EC.cache('h_ts_eau_i', 2050, "Balle de soutien : eau", school=3, SpellIconID=icon(10497), **merge(nE(1, 10, 21), FIX(1, 1), OFF(2, 3)))
H['givre'] = EC.cache('h_ts_givre', 6673, "Balle de soutien : givre", tooltip="Dégâts subis réduits.", dur=10000, SpellIconID=icon(116),
                      **merge(AUR(1, 87, 127, -6, target=25), OFF(2, 3)))
H['magie'] = EC.cache('h_ts_magie', 6673, "Balle de soutien : magique", tooltip="Hâte augmentée.", dur=10000, SpellIconID=icon(13165),
                      **merge(AUR(1, 138, 0, 5, target=25), AUR(2, 65, 0, 5, target=25), AUR(3, 140, 0, 5, target=25)))
H['laser'] = EC.cache('h_laser', 1130, "Désignation laser", tooltip="Désigné : dégâts subis augmentés.", dur=15000, SpellIconID=icon(1130),
                      **merge(AUR(1, 87, 127, 5, target=6), OFF(2, 3)))
H['mun_feu'] = EC.cache('h_mun_feu', 133, "Munitions incendiaires", school=2, SpellIconID=icon(13795),
                        **merge(DMG(1, 60, 60, 20, 0.0), OFF(2, 3)), CastingTimeIndex=1)
H['munitions'] = EC.cache('h_mun', 6673, "Munitions incendiaires", tooltip="Vos coups ont une chance d'infliger des dégâts de Feu.",
                          dur=1800000, SpellIconID=icon(13795), ProcFlags=0x4 | 0x10 | 0x40 | 0x100, ProcChance=10,
                          **merge(AUR(1, 42, 0, 0, target=25, trig=H['mun_feu']), OFF(2, 3)))
H['ravit'] = EC.cache('h_ravit', 2050, "Caisse de ravitaillement", school=3, SpellIconID=icon(19801), **merge(nE(1, 10, 21), FIX(1, 1), OFF(2, 3)))
H['ravit_m'] = EC.cache('h_ravit_m', 2687, "Caisse de ravitaillement", SpellIconID=icon(19801), **merge(nE(1, 30, 21, misc=0), FIX(1, 1), OFF(2, 3)))
H['repli'] = EC.cache('h_repli', 6673, "Repli organisé", tooltip="Vitesse augmentée, dégâts subis réduits.", dur=4000, SpellIconID=icon(1953),
                      **merge(AUR(1, 31, 0, 50, target=25), AUR(2, 87, 127, -20, target=25), OFF(3)))
H['obus'] = EC.cache('h_obus', 133, "Obus", school=2, SpellIconID=icon(2120), **merge(nE(1, 2, 6), FIX(1, 1), OFF(2, 3)), CastingTimeIndex=1)
H['etourdi'] = EC.cache('h_etourdi', 5246, "Barrage final", tooltip="Étourdi.", dur=2000, SpellIconID=icon(2120),
                        **merge(AUR(1, 12, 0, 0, target=6), OFF(2, 3)), Mechanic=12)
H['tempete_m'] = EC.cache('h_tempete_m', 6673, "Opération Tempête", tooltip="Dégâts subis augmentés.", dur=20000, StackAmount=5,
                          SpellIconID=icon(2120), **merge(AUR(1, 87, 127, 2, target=6), OFF(2, 3)))
H['perfo'] = EC.cache('h_perfo', 3044, "Tir perforant", school=0, SpellIconID=icon(19434), **merge(nE(1, 2, 6), FIX(1, 1), OFF(2, 3)),
                      DmgClass=1)

S = {}
S['aspect'] = EC.sort('aspect_ecl', 13165, 10, "Aspect de l'éclaireur",
                      "Aspect : votre menace est réduite de 30 % et vous pouvez tirer vos balles de soutien sur vos alliés. Un seul "
                      "aspect actif à la fois.", mpct=4, icon_sid=19879, dur=-1, tooltip="Menace réduite de 30 %.",
                      **merge(AUR(1, 10, 127, -30), AUR(2, 4, 0, 1), OFF(3)))
S['soutien'] = EC.sort('tir_soutien', 1243, 12, "Tir de soutien",
                       "Tire votre balle active sur un allié : 10 s d'effet de soutien, pour lui et pour vous. Feu : dégâts +5 %. "
                       "Eau : 3 % des points de vie et régénération. Givre : dégâts subis -6 %. Magique : hâte +5 %. "
                       "Demande l'Aspect de l'éclaireur.", cd=6000, mpct=3, icon_sid=19801, rng=35, **merge(DUMMY(1, target=21), OFF(2, 3)))
S['laser'] = EC.sort('laser', 1130, 14, "Désignation laser",
                     "Désigne la cible pendant 15 s : elle subit 5 % de dégâts en plus de tout le groupe.", cd=15000, mpct=3,
                     icon_sid=1130, rng=100, **merge(DUMMY(1, target=6), OFF(2, 3)))
S['eclairante'] = EC.sort('eclairante', 1543, 16, "Fusée éclairante",
                          "Éclaire une zone de 10 m pendant 15 s : les ennemis camouflés sont révélés et les ennemis perdent 5 % de "
                          "chances de toucher.", cd=30000, mpct=3, icon_sid=1543, dur=15000, RangeIndex=RANGE[35],
                          **merge({'EffectRadiusIndex1': RADIUS[10], 'EffectRadiusIndex2': RADIUS[10]},
                                  AUR(3, 54, 0, -5, target=28, radius=10, effect=27)))
S['munitions'] = EC.sort('munitions', 1243, 20, "Caisse de munitions",
                         "Distribue des munitions incendiaires aux membres du groupe à 30 m pendant 30 min : leurs coups ont 10 % de "
                         "chances d'infliger 60 points de dégâts de Feu.", cd=120000, mpct=6, icon_sid=13795, **merge(DUMMY(1), OFF(2, 3)))
S['couverture'] = EC.sort('couverture', 3044, 24, "Tir de couverture",
                          "4 tirs de 150 points de dégâts en 4 s (au niveau 60) ; la cible est ralentie de 40 % et inflige 15 % de dégâts "
                          "en moins.", cd=30000, mpct=6, icon_sid=1510, dur=4000, school=0, tooltip="Sous le feu : ralenti, dégâts réduits.",
                          **merge(RANGED, merge(nE(1, 6, 6, aura=3, amp=1000), nV(1, 150, 24)), AUR(2, 33, 0, -40, target=6),
                                  AUR(3, 79, 127, -15, target=6)))
S['drone'] = EC.sort('drone', 1130, 28, "Drone de repérage",
                     "Envoie un drone sur la cible pendant 2 min : son armure est réduite de 10 % et elle reste visible même camouflée.",
                     cd=60000, mpct=4, icon_sid=12749, rng=100, dur=120000, tooltip="Repéré : armure réduite.",
                     **merge(AUR(1, 68, 0, 0, target=6), AUR(2, 101, 1, -10, target=6), OFF(3)))
S['flash'] = EC.sort('flash', 2120, 32, "Grenade flash", "Les ennemis dans une zone de 8 m sont désorientés pendant 3 s.",
                     cd=45000, mpct=4, icon_sid=2094, dur=3000, CastingTimeIndex=1, tooltip="Désorienté.", AuraInterruptFlags=0x2,
                     **merge(AUR(1, 5, 0, 0, target=16, radius=8), OFF(2, 3)), Mechanic=1, RangeIndex=RANGE[35])
S['grappin'] = EC.sort('grappin', 1243, 36, "Grappin de sauvetage", "Tire un allié jusqu'à vous.", cd=30000, mpct=3,
                       icon_sid=19386, rng=35, **merge(DUMMY(1, target=21), OFF(2, 3)))
S['ravit'] = EC.sort('ravitaillement', 1243, 40, "Caisse de ravitaillement",
                     "Pose une caisse pendant 10 s : les alliés à 8 m récupèrent 2 % de leurs points de vie et de leur mana par seconde.",
                     cd=90000, mpct=6, icon_sid=19801, **merge(DUMMY(1), OFF(2, 3)))
S['perforant'] = EC.sort('perforant', 3044, 44, "Tir perforant",
                         "700 à 800 points de dégâts qui ignorent l'armure (au niveau 60) ; l'armure de la cible est réduite de 5 % "
                         "pendant 15 s (cumulable 2 fois).", cd=10000, mpct=7, icon_sid=19434, dur=15000, StackAmount=2, school=0,
                         tooltip="Armure réduite.", **merge(RANGED, DMG(1, 700, 800, 44, 0.0), AUR(2, 101, 1, -5, target=6), OFF(3),
                                                            {'DmgClass': 1, 'EffectBonusCoefficientFromAP1': 0.15}))
S['balise'] = EC.sort('balise', 1243, 50, "Balise de repli",
                      "Pose une balise. Relancée dans les 15 s, ramène les membres du groupe à 20 m jusqu'à la balise.",
                      cd=180000, mpct=5, icon_sid=1953, **merge(DUMMY(1), OFF(2, 3)))
S['signal'] = EC.sort('signal', 6673, 30, "Tir de signal",
                      "Les membres du groupe à 30 m gagnent 5 % de chances de coup critique pendant 10 s.", cd=60000, mpct=4,
                      icon_sid=1543, teach=False, dur=10000, tooltip="Chances de coup critique augmentées de $s1 %.",
                      **merge(AUR(1, 52, 0, 5, target=20, radius=30), AUR(2, 57, 0, 5, target=20, radius=30), OFF(3)))
S['tempete'] = EC.sort('tempete', 1243, 40, "Opération Tempête",
                       "Pendant 20 s, vos dégâts augmentent de 30 % ; toutes les 2 s, un obus de 500 points de dégâts de Feu frappe la "
                       "cible désignée (zone de 6 m) ; chacun de vos tirs sur elle augmente ses dégâts subis de 2 % (10 % au plus) et "
                       "donne votre balle de soutien active aux alliés à 20 m. À la fin, Barrage final : 3 000 points de dégâts de Feu "
                       "dans une zone de 10 m, ennemis étourdis 2 s.", cd=300000, mpct=8, icon_sid=2120, teach=False, dur=20000,
                       tooltip="Opération Tempête : dégâts augmentés de 30 %.", **merge(AUR(1, 79, 127, 30), OFF(2, 3)))
GROUPES[0][1].extend([S['aspect']] + SNIPER_ASPECTS)

tree(EG, 428, "Éclaireur", 512, 3, "HunterSurvival", 19879, [
    (1, "Œil de l'éclaireur", 5, 1130, D, lambda r: "Désignation laser augmente les dégâts subis de %s %% de plus." % ("%.1f" % (0.4 * r)).replace('.', ',')),
    (1, "Économie de munitions", 5, 19801, ('fx', aura(72, 127, -2)), lambda r: "Réduit le coût en mana de vos sorts de %d %%." % (2 * r)),
    (2, "Balles améliorées", 3, 13795, D, lambda r: "Les effets de vos balles de soutien sont augmentés de %d %%." % (10 * r)),
    (2, "Tir rapide", 2, 19801, D, lambda r: "Réduit la recharge de Tir de soutien de %d s." % r),
    (2, "Couverture lourde", 3, 1510, D, lambda r: "Tir de couverture réduit les dégâts infligés de %d %% de plus." % r),
    (3, "Précision mortelle", 5, 19434, ('fx', aura(79, 127, 2)), lambda r: "Augmente vos dégâts de %d %%." % (2 * r)),
    (3, "Drone blindé", 3, 12749, D, lambda r: "Le drone réduit l'armure de %d %% de plus." % r),
    (3, "Caisse pleine", 2, 19801, D, lambda r: "Caisse de ravitaillement dure %d s de plus." % (2 * r)),
    (4, "Tir de signal", 1, 1543, ('spell', S['signal']), "Les membres du groupe à 30 m gagnent 5 % de chances de coup critique pendant 10 s. Recharge 1 min."),
    (4, "Armure de campagne", 5, 12299, ('fx', aura(101, 1, 3)), lambda r: "Augmente votre armure de %d %%." % (3 * r)),
    (4, "Grenade lourde", 2, 2094, D, lambda r: "Grenade flash dure %.1f s de plus." % (0.5 * r)),
    (5, "Tir de soutien double", 3, 19801, D, lambda r: "Tir de soutien touche %d allié%s de plus à 10 m de la cible." % (r, 's' if r > 1 else '')),
    (5, "Grappin rapide", 2, 19386, D, lambda r: "Réduit la recharge de Grappin de sauvetage de %d s." % (5 * r)),
    (5, "Perforation", 3, 19434, D, lambda r: "Tir perforant inflige %d %% de dégâts en plus." % (10 * r)),
    (6, "Présence tactique", 3, 19879, ('fx', lambda r: [('area', 138, 0, r, 30), ('area', 65, 0, r, 30)]),
     lambda r: "Les membres du groupe à 30 m gagnent %d %% de hâte." % r),
    (6, "Repli organisé", 1, 1953, D, "Balise de repli : le groupe ramené gagne 50 % de vitesse et subit 20 % de dégâts en moins pendant 4 s."),
    (7, "Opération Tempête", 1, 2120, ('spell', S['tempete']),
     "Ultime : pendant 20 s, dégâts +30 %, obus sur la cible désignée, tirs qui affaiblissent la cible et donnent votre balle de soutien "
     "au groupe ; à la fin, Barrage final. Recharge 5 min."),
    (7, "Tempête prolongée", 2, 2120, D, lambda r: "Opération Tempête dure %.1f s de plus et sa recharge est réduite de %d s." % (2.5 * r, 30 * r),
     "Opération Tempête"),
])

CONST += [('EC_ASPECT', [S['aspect']]), ('EC_SOUTIEN', [S['soutien']]), ('EC_LASER', [S['laser']]), ('EC_MUNITIONS', [S['munitions']]),
          ('EC_COUVERTURE', [S['couverture']]), ('EC_DRONE', [S['drone']]), ('EC_FLASH', [S['flash']]), ('EC_GRAPPIN', [S['grappin']]),
          ('EC_RAVIT', [S['ravit']]), ('EC_PERFORANT', [S['perforant']]), ('EC_BALISE', [S['balise']]), ('EC_TEMPETE', [S['tempete']]),
          ('EC_H_BALLES', [H['feu'], H['eau'], H['givre'], H['magie']]), ('EC_H_EAU_I', [H['eau_i']]), ('EC_H_LASER', [H['laser']]),
          ('EC_H_MUNITIONS', [H['munitions']]), ('EC_H_MUN_FEU', [H['mun_feu']]), ('EC_H_RAVIT', [H['ravit']]),
          ('EC_H_RAVIT_M', [H['ravit_m']]), ('EC_H_REPLI', [H['repli']]), ('EC_H_OBUS', [H['obus']]), ('EC_H_ETOURDI', [H['etourdi']]),
          ('EC_H_TEMPETE_M', [H['tempete_m']]), ('EC_H_PERFO', [H['perfo']]),
          ('SN_BALLE_FEU', BALLES['feu']), ('SN_BALLE_EAU', BALLES['eau']), ('SN_BALLE_GIVRE', BALLES['givre']),
          ('SN_BALLE_MAGIE', BALLES['magie'])]
TALENT_CONST = [('TE_OEIL', 428, "Œil de l'éclaireur"), ('TE_BALLES', 428, "Balles améliorées"), ('TE_RAPIDE', 428, "Tir rapide"),
                ('TE_COUVERTURE', 428, "Couverture lourde"), ('TE_DRONE', 428, "Drone blindé"), ('TE_CAISSE', 428, "Caisse pleine"),
                ('TE_GRENADE', 428, "Grenade lourde"), ('TE_DOUBLE', 428, "Tir de soutien double"), ('TE_GRAPPIN', 428, "Grappin rapide"),
                ('TE_PERFO', 428, "Perforation"), ('TE_REPLI', 428, "Repli organisé"), ('TE_PROLONGEE', 428, "Tempête prolongée")]
