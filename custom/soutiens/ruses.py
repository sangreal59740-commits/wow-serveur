# Voleur : Maître des ruses (soutien, validé le 25/11), remplace l'arbre Finesse (onglet 183, ligne de grimoire 39).
from arbres import *

ROGUE = 4
RG = Gen(8, [29, 32, 33, 34, 35] + list(range(43, 64)), 47200, 47299)
MR = Spe(RG, ROGUE, 8, 39)
RENAME_SKILL[39] = "Maître des ruses"
GROUPES = [('Ruses poisons', [])]

H = {}
H['ficelles'] = MR.cache('h_ficelles', 6673, "Ficelles du métier", tooltip="Dégâts infligés augmentés.", dur=10000, SpellIconID=icon(1966),
                         **merge(AUR(1, 79, 127, 8, target=25), OFF(2, 3)))
H['menace'] = MR.cache('h_menace', 6673, "Ficelles du métier", tooltip="Votre menace revient à un allié.", dur=10000, SpellIconID=icon(1966),
                       **merge(AUR(1, 4, 0, 1, target=25), OFF(2, 3)))
H['affaibli'] = MR.cache('h_affaibli', 6673, "Poison affaiblissant", tooltip="Dégâts infligés réduits de 8 %.", dur=12000, school=3,
                         SpellIconID=icon(3409), **merge(AUR(1, 79, 127, -8, target=6), OFF(2, 3)), Dispel=4)
H['paralyse'] = MR.cache('h_paralyse', 6673, "Poison paralysant", tooltip="Incantation et attaques ralenties.", dur=10000, school=3,
                         SpellIconID=icon(5760), **merge(AUR(1, 65, 0, -20, target=6), AUR(2, 138, 0, -10, target=6), OFF(3)), Dispel=4)
H['partage'] = MR.cache('h_partage', 6673, "Partage des ombres", tooltip="Chances de coup critique augmentées.", dur=10000,
                        SpellIconID=icon(14183), **merge(AUR(1, 52, 0, 2, target=25), AUR(2, 57, 0, 2, target=25), OFF(3)))
H['fumee'] = MR.cache('h_fumee', 6673, "Bombe fumigène", tooltip="Dégâts subis réduits de 15 %.", dur=-1, SpellIconID=icon(1856),
                      **merge(AUR(1, 87, 127, -15, target=25), OFF(2, 3)))
H['croc'] = MR.cache('h_croc', 1776, "Croc-en-jambe", tooltip="Renversé.", dur=2000, SpellIconID=icon(1776),
                     **merge(AUR(1, 12, 0, 0, target=6), OFF(2, 3)), Mechanic=12)
H['coup'] = MR.cache('h_coup', 1752, "Coup d'ombre", school=0, SpellIconID=icon(1752),
                     **merge(nE(1, 2, 6), FIX(1, 1), OFF(2, 3)), DmgClass=2, PreventionType=0)
H['ombre'] = MR.cache('h_ombre', 1784, "Ombre complice", tooltip="Camouflé.", dur=3000, SpellIconID=icon(1856),
                      **merge(AUR(1, 16, 0, 0, target=25), OFF(2, 3)))
H['trouble'] = MR.cache('h_trouble', 6673, "Présence trouble", tooltip="Chances de toucher réduites.", dur=2000, SpellIconID=icon(14278),
                        **merge(AUR(1, 54, 0, -1, target=6), AUR(2, 55, 0, -1, target=6), OFF(3)))
H['nuee'] = MR.cache('h_nuee', 6673, "Nuée d'ombres", tooltip="Deux doubles d'ombre copient vos attaques.", dur=30000,
                     SpellIconID=icon(14278), **merge(AUR(1, 4, 0, 1, target=25), OFF(2, 3)))
H['execution'] = MR.cache('h_execution', 1752, "Exécution", SpellIconID=icon(14278), **merge(MELEE, WPCT(1, 400), OFF(2, 3)))

S = {}
S['vicieux'] = MR.sort('coup_vicieux', 1752, 10, "Coup vicieux",
                       "Frappe la cible (dégâts de l'arme + 40) et lui ajoute 1 point de combo. La cible subit 2 % de dégâts en plus "
                       "par Coup vicieux (3 fois au plus) pendant 10 s.", energy=40, icon_sid=14251, dur=10000, StackAmount=3,
                       tooltip="Dégâts subis augmentés de $s3 % par application.",
                       **merge(MELEE, WEAP(1, 40, 10), merge(nE(2, 80, 6), FIX(2, 1)), AUR(3, 87, 127, 2, target=6)))
S['ficelles'] = MR.sort('ficelles', 2983, 12, "Ficelles du métier",
                        "Sur le tank : votre menace lui revient pendant 10 s. Sur un autre allié : ses dégâts augmentent de 8 % pendant "
                        "10 s, et les vôtres aussi.", cd=30000, energy=15, icon_sid=1966, rng=30, **merge(DUMMY(1, target=21), OFF(2, 3)))
S['p_affaiblissant'] = MR.sort('poison_aff', 2983, 14, "Poison affaiblissant",
                               "Enduit vos armes pendant 30 min : vos coups ont 30 % de chances de réduire de 8 % les dégâts infligés par "
                               "la cible pendant 12 s. Un seul poison à la fois.", energy=0, icon_sid=3409, dur=1800000,
                               tooltip="Armes empoisonnées.", ProcFlags=0x4 | 0x10, ProcChance=30,
                               **merge(AUR(1, 42, 0, 0, trig=H['affaibli']), OFF(2, 3)))
S['briser'] = MR.sort('briser_garde', 8647, 16, "Briser la garde",
                      "Coup de grâce : réduit l'armure de la cible de 3 % par point de combo (15 % au plus) pendant 30 s.",
                      energy=25, icon_sid=8647, dur=30000, tooltip="Armure réduite.",
                      **merge(AUR(1, 101, 1, 0, target=6), {'EffectPointsPerComboPoint1': -3.0}, OFF(2, 3)))
S['partage'] = MR.sort('partage', 2983, 20, "Partage des ombres",
                       "Coup de grâce sur un allié : ses chances de coup critique augmentent de 2 % par point de combo (10 % au plus) "
                       "pendant 10 s. Le voleur en profite aussi.", energy=25, icon_sid=14183, rng=30, **merge(DUMMY(1, target=21), OFF(2, 3)))
S['fumee'] = MR.sort('fumee', 2983, 24, "Bombe fumigène",
                     "Lâche une bombe fumigène sur 8 m pendant 8 s : les alliés dans la fumée subissent 15 % de dégâts en moins.",
                     cd=120000, icon_sid=1856, **merge(DUMMY(1), OFF(2, 3)))
S['diversion'] = MR.sort('diversion', 355, 28, "Diversion", "L'ennemi se tourne vers vous pendant 4 s.",
                         cd=30000, energy=10, icon_sid=1966, dur=4000, rng=30, tooltip="Distrait par un voleur.",
                         **merge(nE(1, 114, 6), FIX(1, 0), AUR(2, 11, 0, 0, target=6), OFF(3)))
S['p_paralysant'] = MR.sort('poison_par', 2983, 32, "Poison paralysant",
                            "Enduit vos armes pendant 30 min : vos coups ont 20 % de chances de ralentir les incantations de la cible "
                            "de 20 % et ses attaques de 10 % pendant 10 s. Un seul poison à la fois.", icon_sid=5760, dur=1800000,
                            tooltip="Armes empoisonnées.", ProcFlags=0x4 | 0x10, ProcChance=20,
                            **merge(AUR(1, 42, 0, 0, trig=H['paralyse']), OFF(2, 3)))
S['croc'] = MR.sort('croc', 1776, 36, "Croc-en-jambe",
                    "Renverse la cible pendant 2 s : la prochaine attaque de chaque allié contre elle inflige le double de dégâts.",
                    cd=45000, energy=30, icon_sid=1776, **merge(MELEE, DUMMY(1, target=6), OFF(2, 3)))
S['ombre'] = MR.sort('ombre_complice', 2983, 40, "Ombre complice",
                     "Vous et un allié vous camouflez pendant 3 s et perdez toute la menace.", cd=120000, icon_sid=1856, rng=30,
                     **merge(DUMMY(1, target=21), OFF(2, 3)))
S['larcin'] = MR.sort('larcin', 1752, 44, "Larcin", "Vole un effet magique bénéfique de la cible et vous le pose.",
                      cd=20000, energy=20, icon_sid=921, **merge(MELEE, DUMMY(1, target=6), OFF(2, 3)))
S['evasion'] = MR.sort('evasion_c', 5277, 50, "Évasion collective",
                       "Les membres du groupe à 10 m gagnent 25 % d'esquive pendant 6 s.", cd=180000, icon_sid=5277, dur=6000,
                       tooltip="Esquive augmentée de $s1 %.", **merge(AUR(1, 49, 0, 25, target=20, radius=10), OFF(2, 3)))
S['embrouille'] = MR.sort('embrouille', 2094, 30, "Embrouille",
                          "Les ennemis à 10 m sont désorientés pendant 3 s. Les dégâts les réveillent.", cd=60000, energy=25,
                          icon_sid=2094, dur=3000, teach=False, tooltip="Désorienté.", AuraInterruptFlags=0x2,
                          **merge(AUR(1, 5, 0, 0, target=22, tb=15, radius=10), OFF(2, 3)), Mechanic=1)
S['nuee'] = MR.sort('nuee', 2983, 40, "Nuée d'ombres",
                    "Pendant 20 s, deux doubles d'ombre copient chacune de vos attaques à 50 % ; vos coups de grâce ne coûtent pas "
                    "de points de combo ; Briser la garde touche tous les ennemis à 8 m et Partage des ombres tout le groupe. À la "
                    "fin, Exécution : 400 % des dégâts de l'arme, +100 % par point de combo.", cd=300000, icon_sid=14278, teach=False,
                    **merge(DUMMY(1), OFF(2, 3)))
GROUPES[0][1].extend([S['p_affaiblissant'], S['p_paralysant']])

tree(RG, 183, "Maître des ruses", 8, 2, "RogueSubtlety", 1966, [
    (1, "Doigts de fée", 5, 13733, ('fx', aura(52, 0, 1)), lambda r: "Augmente vos chances de coup critique de %d %%." % r),
    (1, "Ombre fuyante", 5, 13712, ('fx', aura(49, 0, 1)), lambda r: "Augmente vos chances d'esquiver de %d %%." % r),
    (2, "Garde brisée", 3, 8647, ('fx', mod(3, True, ['briser_garde'], 10)), lambda r: "Briser la garde est %d %% plus efficace." % (10 * r)),
    (2, "Ficelles rapides", 2, 1966, ('fx', mod(11, False, ['ficelles'], -5000)), lambda r: "Réduit la recharge de Ficelles du métier de %d s." % (5 * r)),
    (2, "Poisons concentrés", 3, 3409, ('fx', mod(18, False, ['poison_aff', 'poison_par'], 5)),
     lambda r: "Augmente de %d %% les chances de vos poisons." % (5 * r)),
    (3, "Lame vive", 5, 13715, ('fx', aura(79, 127, 2)), lambda r: "Augmente vos dégâts de %d %%." % (2 * r)),
    (3, "Partage prolongé", 3, 14183, D, lambda r: "Partage des ombres dure %d s de plus." % (2 * r)),
    (3, "Fumée épaisse", 2, 1856, D, lambda r: "Bombe fumigène dure %d s de plus." % (2 * r)),
    (4, "Embrouille", 1, 2094, ('spell', S['embrouille']), "Les ennemis à 10 m sont désorientés 3 s (les dégâts les réveillent). Recharge 1 min."),
    (4, "Souffle du filou", 5, 13750, ('fx', aura(110, 3, 3)), lambda r: "Augmente votre régénération d'énergie de %d %%." % (3 * r)),
    (4, "Diversion améliorée", 2, 1966, ('fx', mod(1, False, ['diversion'], 1000)), lambda r: "Diversion dure %d s de plus." % r),
    (5, "Ficelles doubles", 3, 1966, D, lambda r: "Ficelles du métier augmente les dégâts de %d %% de plus." % (2 * r)),
    (5, "Larcin habile", 2, 921, ('fx', mod(11, False, ['larcin'], -5000)), lambda r: "Réduit la recharge de Larcin de %d s." % (5 * r)),
    (5, "Relance", 3, 14183, D, lambda r: "Chaque point de combo dépensé a %d %% de chances de vous être rendu." % (4 * r)),
    (6, "Présence trouble", 3, 14278, D, lambda r: "Les ennemis à 10 m ont %d %% de chances de toucher en moins." % r),
    (6, "Évasion parfaite", 1, 5277, ('fx', lambda r: [('mod', 1, False, ['evasion_c'], 2000)]),
     "Évasion collective dure 8 s et retire les effets de ralentissement."),
    (7, "Nuée d'ombres", 1, 14278, ('spell', S['nuee']),
     "Ultime : pendant 20 s, deux doubles d'ombre copient vos attaques à 50 %, coups de grâce gratuits, Briser la garde et Partage "
     "des ombres en zone ; à la fin, Exécution. Recharge 5 min."),
    (7, "Nuée prolongée", 2, 14278, D, lambda r: "Nuée d'ombres dure %.1f s de plus et ses doubles frappent à %d %%." % (2.5 * r, 50 + 10 * r),
     "Nuée d'ombres"),
])

CONST += [('MR_FICELLES', [S['ficelles']]), ('MR_BRISER', [S['briser']]), ('MR_PARTAGE', [S['partage']]), ('MR_FUMEE', [S['fumee']]),
          ('MR_CROC', [S['croc']]), ('MR_OMBRE', [S['ombre']]), ('MR_LARCIN', [S['larcin']]), ('MR_EVASION', [S['evasion']]),
          ('MR_NUEE', [S['nuee']]),
          ('MR_H_FICELLES', [H['ficelles']]), ('MR_H_MENACE', [H['menace']]), ('MR_H_PARTAGE', [H['partage']]), ('MR_H_FUMEE', [H['fumee']]),
          ('MR_H_CROC', [H['croc']]), ('MR_H_COUP', [H['coup']]), ('MR_H_OMBRE', [H['ombre']]), ('MR_H_TROUBLE', [H['trouble']]),
          ('MR_H_NUEE', [H['nuee']]), ('MR_H_EXECUTION', [H['execution']])]
TALENT_CONST = [('TR_PARTAGE', 183, "Partage prolongé"), ('TR_FUMEE', 183, "Fumée épaisse"), ('TR_DOUBLES', 183, "Ficelles doubles"),
                ('TR_RELANCE', 183, "Relance"), ('TR_TROUBLE', 183, "Présence trouble"), ('TR_PARFAITE', 183, "Évasion parfaite"),
                ('TR_NUEE', 183, "Nuée prolongée")]
