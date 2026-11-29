# Prêtre : Oracle (soutien, validé le 25/11), remplace l'arbre Discipline (onglet 201, ligne de grimoire 613).
from arbres import *

PRIEST = 5
PG = Gen(6, [34] + list(range(36, 64)), 47300, 47399)
OR = Spe(PG, PRIEST, 16, 613)
RENAME_SKILL[613] = "Oracle"
HOLY = 1

H = {}
H['pen_d'] = OR.cache('h_pen_d', 589, "Pénitence", tooltip="Dégâts du Sacré.", dur=2000, school=HOLY, SpellIconID=icon(15237),
                      **merge(merge(nE(1, 6, 6, aura=3, amp=666, coef=0.2), nV(1, 280, 12)), OFF(2, 3)))
H['pen_h'] = OR.cache('h_pen_h', 139, "Pénitence", tooltip="Soins.", dur=2000, school=HOLY, SpellIconID=icon(15237),
                      **merge(merge(nE(1, 6, 21, aura=8, amp=666, coef=0.25), nV(1, 400, 12)), OFF(2, 3)))
H['soin'] = OR.cache('h_soin', 2050, "Expiation", school=HOLY, SpellIconID=icon(14523), **merge(nE(1, 10, 21), FIX(1, 1), OFF(2, 3)))
H['barriere'] = OR.cache('h_barriere', 6673, "Mot de pouvoir : Barrière", tooltip="Dégâts subis réduits.", dur=-1, SpellIconID=icon(6346),
                         **merge(AUR(1, 87, 127, -20, target=25), OFF(2, 3)))
H['grace'] = OR.cache('h_grace', 6673, "Grâce", tooltip="Soins reçus augmentés.", dur=10000, SpellIconID=icon(14911),
                      **merge(AUR(1, 118, 0, 2, target=25), OFF(2, 3)))
H['prophetie'] = OR.cache('h_prophetie', 6673, "Prophétie", tooltip="Un bouclier vous protège sous 30 % de vie.", dur=30000,
                          SpellIconID=icon(19236), **merge(AUR(1, 4, 0, 1, target=25), OFF(2, 3)))
H['proph_b'] = OR.cache('h_proph_b', 17, "Prophétie", tooltip="Absorbe des dégâts.", dur=10000, SpellIconID=icon(19236),
                        **merge(AUR(1, 69, 127, 1, target=25), OFF(2, 3)))
H['marque'] = OR.cache('h_marque', 6673, "Marque divine", tooltip="Dégâts subis augmentés.", dur=20000, StackAmount=5,
                       SpellIconID=icon(20711), **merge(AUR(1, 87, 127, 2, target=6), OFF(2, 3)))
H['archange'] = OR.cache('h_archange', 6673, "Archange de jugement", tooltip="Dégâts infligés augmentés de 10 %.", dur=-1,
                         SpellIconID=icon(20711), **merge(AUR(1, 79, 127, 10, target=25), OFF(2, 3)))
H['jugement'] = OR.cache('h_jugement', 585, "Jugement des cieux", school=HOLY, SpellIconID=icon(20711),
                         **merge(nE(1, 2, 6), FIX(1, 1), OFF(2, 3)))
H['etourdi'] = OR.cache('h_etourdi', 5246, "Jugement des cieux", tooltip="Étourdi.", dur=2000, SpellIconID=icon(20711),
                        **merge(AUR(1, 12, 0, 0, target=6), OFF(2, 3)), Mechanic=12)
H['mana'] = OR.cache('h_mana', 2687, "Vision de l'oracle", SpellIconID=icon(14751), **merge(nE(1, 30, 21, misc=0), FIX(1, 1), OFF(2, 3)))

S = {}
S['expiation'] = OR.sort('expiation', 14523, 10, "Expiation",
                         "Passif : 40 % des dégâts de vos sorts soignent l'allié le plus blessé à 30 m.", icon_sid=14523, dur=-1,
                         Attributes=0x40 | 0x10000 | 0x80, **merge(AUR(1, 4, 0, 1), OFF(2, 3)))
S['penitence'] = OR.sort('penitence', 1243, 12, "Pénitence",
                         "Sur un ennemi : 3 éclairs de 280 points de dégâts du Sacré en 2 s. Sur un allié : 3 soins de 400 points de "
                         "vie en 2 s (au niveau 60).", cd=10000, mpct=9, icon_sid=15237, rng=30, **merge(DUMMY(1, target=25), OFF(2, 3)))
S['infusion'] = OR.sort('infusion_p', 10060, 14, "Infusion de puissance",
                        "Un allié et le prêtre infligent 15 % de dégâts et de soins en plus et incantent 10 % plus vite pendant 15 s.",
                        cd=120000, mpct=6, icon_sid=10060, rng=30, dur=15000, tooltip="Dégâts et soins +15 %, incantation +10 %.",
                        **merge(AUR(1, 79, 127, 15, target=21), AUR(2, 136, 127, 15, target=21), AUR(3, 65, 0, 10, target=21)))
S['bouclier'] = OR.sort('bouclier_o', 17, 16, "Bouclier d'oracle",
                        "Bouclier qui absorbe 800 points de dégâts (au niveau 60) pendant 30 s ; tant qu'il tient, la cible inflige "
                        "5 % de dégâts en plus.", cd=6000, mpct=11, icon_sid=17, rng=40, dur=30000, school=HOLY,
                        tooltip="Absorbe des dégâts. Dégâts infligés augmentés de $s2 %.",
                        **merge(AUR(1, 69, 127, 800, target=21, lv=16), {'EffectBonusCoefficient1': 0.1}, AUR(2, 79, 127, 5, target=21), OFF(3)))
S['esprit'] = OR.sort('esprit_div', 27681, 20, "Esprit divin",
                      "Les membres du groupe gagnent 40 points d'Esprit et 5 % de mana maximum pendant 60 min.", mpct=20,
                      icon_sid=14752, dur=3600000, tooltip="Esprit +$s1, mana maximum +$s2 %.",
                      **merge(AUR(1, 29, 4, 40, target=20, radius=100), AUR(2, 132, 0, 5, target=20, radius=100), OFF(3)))
S['vulnera'] = OR.sort('vulnera', 585, 24, "Vulnérabilité sacrée",
                       "500 à 560 points de dégâts du Sacré (au niveau 60) ; la cible subit 5 % de dégâts magiques en plus pendant 15 s.",
                       cd=12000, mpct=9, icon_sid=14914, dur=15000, school=HOLY, CastingTimeIndex=1, tooltip="Dégâts magiques subis augmentés.",
                       **merge(DMG(1, 500, 560, 24, 0.43), AUR(2, 87, 126, 5, target=6), OFF(3)))
S['barriere'] = OR.sort('barriere', 1243, 28, "Mot de pouvoir : Barrière",
                        "Une barrière de 10 m autour de vous pendant 10 s : les alliés dedans subissent 20 % de dégâts en moins.",
                        cd=180000, mpct=10, icon_sid=6346, **merge(DUMMY(1), OFF(2, 3)))
S['vision'] = OR.sort('vision', 1243, 32, "Vision de l'oracle",
                      "Les membres du groupe à 30 m gagnent 5 % de chances de coup critique pendant 15 s ; chacun de leurs critiques "
                      "leur rend 1 % de mana.", cd=120000, mpct=6, icon_sid=14751, dur=15000, tooltip="Chances de coup critique +$s1 %.",
                      **merge(AUR(1, 52, 0, 5, target=20, radius=30), AUR(2, 57, 0, 5, target=20, radius=30), OFF(3)))
S['suppression'] = OR.sort('suppression', 1243, 36, "Suppression de la douleur",
                           "Un allié subit 40 % de dégâts en moins pendant 8 s. Le prêtre en profite aussi.", cd=120000, mpct=6,
                           icon_sid=13908, rng=40, dur=8000, tooltip="Dégâts subis réduits de $s1 %.",
                           **merge(AUR(1, 87, 127, -40, target=21), OFF(2, 3)))
S['chatiment'] = OR.sort('chatiment', 585, 40, "Châtiment ardent",
                         "800 à 900 points de dégâts du Sacré (au niveau 60). Expiation soigne le double avec ce sort.", cd=8000,
                         cast=2000, mpct=11, icon_sid=585, school=HOLY, **merge(DMG(1, 800, 900, 40, 0.57), OFF(2, 3)))
S['prophetie'] = OR.sort('prophetie', 1243, 44, "Prophétie",
                         "Pendant 30 s, si l'allié passe sous 30 % de vie, un bouclier de 30 % de ses points de vie maximum le protège. "
                         "Le prêtre en profite aussi.", cd=60000, mpct=5, icon_sid=19236, rng=40, **merge(DUMMY(1, target=21), OFF(2, 3)))
S['destin'] = OR.sort('voix_destin', 1243, 50, "Voix du destin", "Retire 2 effets négatifs à chaque membre du groupe à 30 m.",
                      cd=60000, mpct=12, icon_sid=988, **merge(DUMMY(1), OFF(2, 3)))
S['jumelle'] = OR.sort('jumelle', 585, 30, "Lumière jumelle",
                       "600 points de dégâts du Sacré à la cible et autant de soin sur l'allié le plus blessé à 30 m (au niveau 60).",
                       cd=30000, mpct=8, icon_sid=15237, school=HOLY, teach=False, CastingTimeIndex=1,
                       **merge(DMG(1, 600, 640, 30, 0.43), OFF(2, 3)))
S['archange'] = OR.sort('archange', 1243, 40, "Archange de jugement",
                        "Pendant 20 s : Pénitence sans recharge et sur 2 ennemis de plus ; chaque sort pose une Marque divine sur la cible "
                        "(dégâts subis +2 % par Marque, 5 au plus) ; le groupe inflige 10 % de dégâts en plus. À la fin, Jugement des "
                        "cieux : 2 500 points de dégâts du Sacré plus 30 % des dégâts du Sacré faits pendant l'ultime, la cible est "
                        "étourdie 2 s et les ennemis à 8 m en subissent la moitié. Aucun soin pendant l'ultime.", cd=300000, mpct=10,
                        icon_sid=20711, teach=False, dur=20000, tooltip="Archange de jugement.", **merge(AUR(1, 4, 0, 1), OFF(2, 3)))

tree(PG, 201, "Oracle", 16, 0, "PriestDiscipline", 10060, [
    (1, "Ferveur divine", 5, 14523, ('fx', aura(79, 2, 2)), lambda r: "Augmente les dégâts de vos sorts du Sacré de %d %%." % (2 * r)),
    (1, "Esprit lucide", 5, 14767, ('fx', aura(132, 0, 2)), lambda r: "Augmente votre mana maximum de %d %%." % (2 * r)),
    (2, "Expiation améliorée", 3, 14523, D, lambda r: "Expiation soigne %d %% des dégâts au lieu de 40 %%." % (40 + 5 * r)),
    (2, "Pénitence rapide", 2, 15237, ('fx', mod(11, False, ['penitence'], -1000)), lambda r: "Réduit la recharge de Pénitence de %d s." % r),
    (2, "Boucliers renforcés", 3, 17, ('fx', mod(3, True, ['bouclier_o'], 10)), lambda r: "Bouclier d'oracle absorbe %d %% de dégâts en plus." % (10 * r)),
    (3, "Concentration de l'oracle", 5, 14751, ('fx', aura(57, 0, 1)), lambda r: "Augmente les chances de coup critique de vos sorts de %d %%." % r),
    (3, "Infusion améliorée", 3, 10060, ('fx', mod(11, False, ['infusion_p'], -10000)), lambda r: "Réduit la recharge d'Infusion de puissance de %d s." % (10 * r)),
    (3, "Barrière renforcée", 2, 6346, D, lambda r: "Mot de pouvoir : Barrière réduit les dégâts de %s %% de plus." % ["2,5", "5"][r - 1]),
    (4, "Lumière jumelle", 1, 15237, ('spell', S['jumelle']), "600 points de dégâts du Sacré à la cible et autant de soin sur un allié. Recharge 30 s."),
    (4, "Méditation", 5, 14521, ('fx', aura(134, 0, 5)), lambda r: "%d %% de votre régénération de mana continue pendant l'incantation." % (5 * r)),
    (4, "Vulnérabilité profonde", 2, 14914, ('fx', mod(12, False, ['vulnera'], 1)), lambda r: "Vulnérabilité sacrée augmente les dégâts magiques subis de %d %% de plus." % r),
    (5, "Suppression améliorée", 3, 13908, ('fx', mod(11, False, ['suppression'], -20000)), lambda r: "Réduit la recharge de Suppression de la douleur de %d s." % (20 * r)),
    (5, "Prophétie certaine", 2, 19236, D, lambda r: "Le bouclier de Prophétie absorbe %d %% des points de vie maximum." % (30 + 5 * r)),
    (5, "Châtiment purificateur", 3, 585, D, lambda r: "Châtiment ardent a %d %% de chances de remettre à zéro la recharge de Pénitence." % (10 * r)),
    (6, "Grâce", 3, 14911, D, lambda r: "Les cibles de vos boucliers et de vos soins reçoivent %d %% de soins en plus pendant 10 s." % (2 * r)),
    (6, "Vision partagée", 1, 14751, ('fx', lambda r: [('mod', 1, False, ['vision'], 5000)]), "Vision de l'oracle dure 20 s et rend 2 % de mana par critique."),
    (7, "Archange de jugement", 1, 20711, ('spell', S['archange']),
     "Ultime : pendant 20 s, Pénitence sans recharge et en rebond, Marques divines, groupe +10 % de dégâts ; à la fin, Jugement des "
     "cieux. Recharge 5 min."),
    (7, "Ailes prolongées", 2, 20711, ('fx', lambda r: [('mod', 1, False, ['archange'], 2500 * r)]),
     lambda r: "Archange de jugement dure %.1f s de plus et Jugement des cieux reprend %d %% des dégâts au lieu de 30 %%." % (2.5 * r, 30 + 10 * r),
     "Archange de jugement"),
])

CONST += [('OR_EXPIATION', [S['expiation']]), ('OR_PENITENCE', [S['penitence']]), ('OR_INFUSION', [S['infusion']]),
          ('OR_BOUCLIER', [S['bouclier']]), ('OR_BARRIERE', [S['barriere']]), ('OR_VISION', [S['vision']]),
          ('OR_SUPPRESSION', [S['suppression']]), ('OR_CHATIMENT', [S['chatiment']]), ('OR_PROPHETIE', [S['prophetie']]),
          ('OR_DESTIN', [S['destin']]), ('OR_JUMELLE', [S['jumelle']]), ('OR_ARCHANGE', [S['archange']]),
          ('OR_H_PEN_D', [H['pen_d']]), ('OR_H_PEN_H', [H['pen_h']]), ('OR_H_SOIN', [H['soin']]), ('OR_H_BARRIERE', [H['barriere']]),
          ('OR_H_GRACE', [H['grace']]), ('OR_H_PROPHETIE', [H['prophetie']]), ('OR_H_PROPH_B', [H['proph_b']]),
          ('OR_H_MARQUE', [H['marque']]), ('OR_H_ARCHANGE', [H['archange']]), ('OR_H_JUGEMENT', [H['jugement']]),
          ('OR_H_ETOURDI', [H['etourdi']]), ('OR_H_MANA', [H['mana']])]
TALENT_CONST = [('TO_EXPIATION', 201, "Expiation améliorée"), ('TO_BARRIERE', 201, "Barrière renforcée"),
                ('TO_PROPHETIE', 201, "Prophétie certaine"), ('TO_PURIF', 201, "Châtiment purificateur"), ('TO_GRACE', 201, "Grâce"),
                ('TO_VISION', 201, "Vision partagée"), ('TO_AILES', 201, "Ailes prolongées")]
