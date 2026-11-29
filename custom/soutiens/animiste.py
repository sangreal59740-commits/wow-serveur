# Métamorphe : 4e spé Animiste (soutien, validé le 26/11) : onglet 427, ligne de grimoire 919, maître 902.
from arbres import *

META = 11
MG = Gen(7, [], 47400, 47499)                  # famille druide : plus aucun bit libre, les talents passent par le module
AN = Spe(MG, META, 1024, 919, trainer_tpl=902)
SKILLS.append((919, "Animiste", 573, 1024))
TOTEM = {'rage': 990610, 'garde': 990611, 'vent': 990612, 'serenite': 990613}
BANNIERES = [(TOTEM['rage'], "Totem de rage", 1.0, 5929, 0), (TOTEM['garde'], "Totem de garde", 1.0, 5873, 0),
             (TOTEM['vent'], "Totem du vent vif", 1.0, 5926, 0), (TOTEM['serenite'], "Totem de sérénité", 1.0, 3573, 0),
             (990620, "Loup spectral", 1.0, 3524, 0)]
META_BUFFS = [63052, 63060, 63061]             # buffs de spé exclusifs du Métamorphe
GROUPES = [('Animiste buffs', [])]

H = {}
H['rage'] = AN.cache('h_rage', 6673, "Totem de rage", tooltip="Dégâts infligés augmentés.", dur=-1, SpellIconID=icon(1535),
                     **merge(AUR(1, 79, 127, 4, target=25), OFF(2, 3)))
H['garde'] = AN.cache('h_garde', 6673, "Totem de garde", tooltip="Dégâts subis réduits.", dur=-1, SpellIconID=icon(8071),
                      **merge(AUR(1, 87, 127, -4, target=25), OFF(2, 3)))
H['vent'] = AN.cache('h_vent', 6673, "Totem du vent vif", tooltip="Hâte augmentée.", dur=-1, SpellIconID=icon(8181),
                     **merge(AUR(1, 138, 0, 4, target=25), AUR(2, 65, 0, 4, target=25), AUR(3, 140, 0, 4, target=25)))
H['serenite'] = AN.cache('h_serenite', 6673, "Totem de sérénité", tooltip="Ressource régénérée.", dur=-1, SpellIconID=icon(5394),
                         **merge(AUR(1, 4, 0, 1, target=25), OFF(2, 3)))
H['esprit'] = AN.cache('h_esprit', 6673, "Esprit protecteur", tooltip="Un esprit absorbe parfois des dégâts.", dur=1800000,
                       SpellIconID=icon(20043), **merge(AUR(1, 4, 0, 1, target=25), OFF(2, 3)))
H['griffes_n'] = AN.cache('h_griffes_n', 8921, "Griffes spectrales", school=3, SpellIconID=icon(16827),
                          **merge(DMG(1, 200, 220, 36, 0.2), OFF(2, 3)), CastingTimeIndex=1)
H['affaibli'] = AN.cache('h_affaibli', 6673, "Griffes spectrales", tooltip="Dégâts infligés réduits.", dur=8000, SpellIconID=icon(16827),
                         **merge(AUR(1, 79, 127, -10, target=6), OFF(2, 3)))
H['jugement'] = AN.cache('h_jugement', 6673, "Jugement des esprits", tooltip="Dégâts subis augmentés.", dur=8000, SpellIconID=icon(20271),
                         **merge(AUR(1, 87, 127, 5, target=6), OFF(2, 3)))
H['nature'] = AN.cache('h_nature', 8921, "Ruée des esprits", school=3, SpellIconID=icon(20043), **merge(nE(1, 2, 6), FIX(1, 1), OFF(2, 3)),
                       CastingTimeIndex=1)
H['etourdi'] = AN.cache('h_etourdi', 5246, "Galop des Anciens", tooltip="Étourdi.", dur=2000, SpellIconID=icon(20043),
                        **merge(AUR(1, 12, 0, 0, target=6), OFF(2, 3)), Mechanic=12)
H['rage_r'] = AN.cache('h_rage_r', 2687, "Totem de sérénité", SpellIconID=icon(5394), **merge(nE(1, 30, 21, misc=1), FIX(1, 1), OFF(2, 3)))
H['energie_r'] = AN.cache('h_energie_r', 2687, "Totem de sérénité", SpellIconID=icon(5394), **merge(nE(1, 30, 21, misc=3), FIX(1, 1), OFF(2, 3)))
H['mana_r'] = AN.cache('h_mana_r', 2687, "Totem de sérénité", SpellIconID=icon(5394), **merge(nE(1, 30, 21, misc=0), FIX(1, 1), OFF(2, 3)))


def totem_s(key, slot_effect, lv, name, desc, ic, entry, mpct=4):
    return AN.sort(key, 8190, lv, name, desc, mpct=mpct, icon_sid=ic, dur=120000,
                   **merge(nE(1, slot_effect, 41 + (slot_effect - 87), misc=entry), FIX(1, 1), OFF(2, 3)))


S = {}
S['voix'] = AN.sort('voix', 12042, 10, "Voix des esprits",
                    "Buff de spé : vos totems communs deviennent des totems de soutien, vos sorts infligent 5 % de dégâts en plus et "
                    "votre Jugement fait subir 5 % de dégâts en plus du groupe à la cible. Buff de spé, exclusif.", mpct=5, icon_sid=20043,
                    dur=-1, tooltip="Voix des esprits.", **merge(AUR(1, 79, 126, 5), AUR(2, 4, 0, 1), OFF(3)))
S['rage'] = totem_s('totem_rage', 87, 12, "Totem de rage", "Totem de feu, 2 min : les membres du groupe à 30 m infligent 4 % de dégâts en plus.",
                    1535, TOTEM['rage'])
S['garde'] = totem_s('totem_garde', 88, 16, "Totem de garde", "Totem de roche, 2 min : les membres du groupe à 30 m subissent 4 % de dégâts en moins.",
                     8071, TOTEM['garde'])
S['esprit'] = AN.sort('esprit_prot', 1243, 20, "Esprit protecteur",
                      "Lie un esprit à un allié et au lanceur pendant 30 min : chaque coup subi a 10 % de chances d'être absorbé "
                      "(300 points au niveau 60).", mpct=5, icon_sid=20043, rng=30, **merge(DUMMY(1, target=21), OFF(2, 3)))
S['vent'] = totem_s('totem_vent', 90, 24, "Totem du vent vif", "Totem de givre, 2 min : les membres du groupe à 30 m gagnent 4 % de hâte.",
                    8181, TOTEM['vent'])
S['hurlement'] = AN.sort('hurlement_e', 6673, 28, "Hurlement des esprits",
                         "Les membres du groupe à 30 m infligent 12 % de dégâts en plus pendant 10 s.", cd=90000, mpct=6,
                         icon_sid=24604, dur=10000, tooltip="Dégâts infligés augmentés de $s1 %.",
                         **merge(AUR(1, 79, 127, 12, target=20, radius=30), OFF(2, 3)))
S['serenite'] = totem_s('totem_serenite', 89, 32, "Totem de sérénité",
                        "Totem d'eau, 2 min : toutes les 3 s, les membres du groupe à 30 m récupèrent 1 % de leur mana, 2 points de rage "
                        "ou 2 points d'énergie.", 5394, TOTEM['serenite'])
S['griffes'] = AN.sort('griffes', 1752, 36, "Griffes spectrales",
                       "Frappe pour 160 % des dégâts de l'arme et 200 points de dégâts de Nature (au niveau 60) ; la cible inflige 10 % "
                       "de dégâts en moins pendant 8 s.", cd=8000, mpct=6, icon_sid=16827, **merge(MELEE, WPCT(1, 160), DUMMY(2, target=6), OFF(3)))
S['rappel'] = AN.sort('rappel', 1243, 40, "Totem de rappel", "Ramène tous vos totems à votre position.", cd=10000, mpct=2,
                      icon_sid=1535, **merge(DUMMY(1), OFF(2, 3)))
S['eveil'] = AN.sort('eveil', 20484, 44, "Éveil sauvage", "Relève un allié mort, même en combat, avec 30 % de ses points de vie et de son mana.",
                     cd=600000, cast=2000, mpct=20, icon_sid=20484, rng=30,
                     **merge({'Effect1': 18, 'EffectImplicitTargetA1': 0, 'EffectMiscValue1': 0}, FIX(1, 30), OFF(2, 3)))
S['eveil2'] = AN.sort('eveil2', 20484, 44, "Éveil sauvage supérieur", "Relève un allié mort, même en combat, avec 50 % de ses points de vie et de son mana.",
                      cd=300000, cast=2000, mpct=20, icon_sid=20484, rng=30, teach=False,
                      **merge({'Effect1': 18, 'EffectImplicitTargetA1': 0, 'EffectMiscValue1': 0}, FIX(1, 50), OFF(2, 3)))
S['rugissement'] = AN.sort('rugissement', 6673, 50, "Rugissement apaisant",
                           "Les membres du groupe à 30 m sont libérés des peurs, des charmes et des ralentissements, et y sont "
                           "insensibles pendant 4 s.", cd=60000, mpct=6, icon_sid=99, dur=4000, tooltip="Insensible aux peurs, charmes et ralentissements.",
                           **merge(AUR(1, 77, 5, 0, target=20, radius=30), AUR(2, 77, 1, 0, target=20, radius=30),
                                   AUR(3, 77, 11, 0, target=20, radius=30)))
S['meute'] = AN.sort('appel_meute', 1243, 30, "Appel de la meute", "Trois loups spectraux attaquent votre cible pendant 15 s.",
                     cd=120000, mpct=8, icon_sid=24604, teach=False, dur=15000,
                     **merge(nE(1, 42, 1, misc=990620), FIX(1, 3), OFF(2, 3)))
S['cerf'] = AN.sort('cerf', 1243, 40, "Cerf des Anciens",
                    "Transformation, 20 s : points de vie +20 %, vitesse +30 % ; vos 4 totems vous suivent et leurs effets sont doublés ; "
                    "toutes les 4 s, Ruée des esprits (600 points de dégâts de Nature à la cible et aux ennemis proches) ; chaque "
                    "attaque rebondit sur 2 ennemis (50 % en Nature). À la fin, Galop des Anciens : 2 000 points de dégâts de Nature "
                    "aux ennemis à 10 m, étourdis 2 s.", cd=300000, mpct=10, icon_sid=20043, teach=False, dur=20000,
                    tooltip="Cerf des Anciens.", **merge(AUR(1, 56, 3816, 0), AUR(2, 133, 0, 20), AUR(3, 31, 0, 30)))
GROUPES[0][1].extend([S['voix']] + META_BUFFS)

tree(MG, 427, "Animiste", 1024, 3, "DruidRestoration", 20043, [
    (1, "Voix des anciens", 5, 20043, D, lambda r: "Augmente de %d %% les effets de vos totems de soutien." % (10 * r)),
    (1, "Peau d'esprit", 5, 16929, ('fx', aura(137, 2, 2)), lambda r: "Augmente votre Endurance de %d %%." % (2 * r)),
    (2, "Hurlement amélioré", 3, 24604, D, lambda r: "Hurlement des esprits augmente les dégâts de %d %% de plus." % r),
    (2, "Totems robustes", 2, 8071, D, lambda r: "Vos totems de soutien durent %d min de plus%s." % (r, " et ne peuvent pas être ciblés" if r >= 2 else "")),
    (2, "Esprit protecteur amélioré", 3, 20043, D, lambda r: "Esprit protecteur absorbe %d %% de dégâts de plus." % (10 * r)),
    (3, "Griffes acérées", 5, 16827, ('fx', aura(79, 127, 2)), lambda r: "Augmente vos dégâts de %d %%." % (2 * r)),
    (3, "Griffes affaiblissantes", 3, 16827, D, lambda r: "Griffes spectrales réduit les dégâts infligés de %d %% de plus." % r),
    (3, "Grand cercle", 2, 1535, D, lambda r: "Augmente de %d m le rayon de vos totems de soutien." % (5 * r)),
    (4, "Appel de la meute", 1, 24604, ('spell', S['meute']), "Trois loups spectraux attaquent votre cible pendant 15 s. Recharge 2 min."),
    (4, "Sagesse des esprits", 5, 14521, ('fx', aura(134, 0, 5)), lambda r: "%d %% de votre régénération de mana continue en combat." % (5 * r)),
    (4, "Jugement des esprits", 2, 20271, D, lambda r: "Jugement fait subir %d %% de dégâts en plus à la cible." % r),
    (5, "Lien partagé", 3, 20043, D, lambda r: "Esprit protecteur peut lier %d allié%s de plus." % (r, 's' if r > 1 else '')),
    (5, "Rappel instantané", 2, 1535, D, lambda r: "Réduit la recharge de Totem de rappel de %d s." % (5 * r)),
    (5, "Sérénité profonde", 3, 5394, D, lambda r: "Totem de sérénité rend %s %% de mana de plus." % ("%.1f" % (0.5 * r)).replace('.', ',')),
    (6, "Aura des anciens", 3, 20043, ('fx', lambda r: [('area', 54, 0, r, 30), ('area', 55, 0, r, 30)]),
     lambda r: "Les membres du groupe à 30 m gagnent %d %% de chances de toucher." % r),
    (6, "Éveil rapide", 1, 20484, ('spell', S['eveil2']), "Vous apprenez Éveil sauvage supérieur : relève à 50 %, recharge 5 min."),
    (7, "Cerf des Anciens", 1, 20043, ('spell', S['cerf']),
     "Ultime, transformation de 20 s : vos totems vous suivent et doublent, Ruée des esprits, attaques en rebond ; à la fin, Galop des "
     "Anciens. Recharge 5 min."),
    (7, "Anciens prolongés", 2, 20043, D, lambda r: "Cerf des Anciens dure %.1f s de plus et sa recharge est réduite de %d s." % (2.5 * r, 30 * r),
     "Cerf des Anciens"),
])

CONST += [('AN_VOIX', [S['voix']]), ('AN_ESPRIT', [S['esprit']]), ('AN_HURLEMENT', [S['hurlement']]), ('AN_GRIFFES', [S['griffes']]),
          ('AN_RAPPEL', [S['rappel']]), ('AN_RUGISSEMENT', [S['rugissement']]), ('AN_CERF', [S['cerf']]), ('AN_MEUTE', [S['meute']]),
          ('AN_TOTEMS', [TOTEM['rage'], TOTEM['garde'], TOTEM['vent'], TOTEM['serenite']]),
          ('AN_H_TOTEMS', [H['rage'], H['garde'], H['vent'], H['serenite']]),
          ('AN_H_ESPRIT', [H['esprit']]), ('AN_H_GRIFFES_N', [H['griffes_n']]), ('AN_H_AFFAIBLI', [H['affaibli']]),
          ('AN_H_JUGEMENT', [H['jugement']]), ('AN_H_NATURE', [H['nature']]), ('AN_H_ETOURDI', [H['etourdi']]),
          ('AN_H_RAGE', [H['rage_r']]), ('AN_H_ENERGIE', [H['energie_r']]), ('AN_H_MANA', [H['mana_r']]),
          ('META_JUGEMENT', [63097, 63098, 63099])]
TALENT_CONST = [('TA_ANCIENS', 427, "Voix des anciens"), ('TA_HURLEMENT', 427, "Hurlement amélioré"), ('TA_ROBUSTES', 427, "Totems robustes"),
                ('TA_ESPRIT', 427, "Esprit protecteur amélioré"), ('TA_GRIFFES', 427, "Griffes affaiblissantes"),
                ('TA_CERCLE', 427, "Grand cercle"), ('TA_JUGEMENT', 427, "Jugement des esprits"), ('TA_LIEN', 427, "Lien partagé"),
                ('TA_RAPPEL', 427, "Rappel instantané"), ('TA_SERENITE', 427, "Sérénité profonde"), ('TA_PROLONGES', 427, "Anciens prolongés")]
