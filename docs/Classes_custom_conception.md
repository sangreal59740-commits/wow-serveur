**WoW Classic local : classes custom**

Document de conception et de suivi · client 1.12 · version du 01/11/2026

# Récapitulatif

| Classe | Base technique | Spé 1 | Spé 2 | Spé 3 | Commun | Total |
|---|---|---|---|---|---|---|
| **Nécromancien** | ID de classe libre n°1, stats démoniste | Invocateur : 7 + 5 invocations | Malédiction : 7 | Magicien : 7 | 6 | 32 |
| **Métamorphe** | Remplace le druide, stats chaman | Totémique : 8 | Druidique : 7 | Angélique : 7 | 11 | 33 |
| **Sniper** | ID de classe libre n°2, stats chasseur | Tireur d'élite : 6 | Bestial : 4 | Mécanisme : 7 | 16 | 33 |

## Règles communes

- Toutes les DoT ont un tick d'1 seconde.
- Une même DoT, un même totem ou une même balle ne se cumule pas, sauf mention contraire ou talent.
- Les 3 classes sont jouables par le joueur et par les bots (IA simple dans le module serveur classes).
- Valeurs calibrées pour être au niveau des classes vanilla, en tenant compte des temps de recharge courts.
- Aucun verrou par spé : chaque spé a accès à tous les sorts de base de sa classe. La spé se fait par les talents, qui renforcent ses sorts et brident l'efficacité du reste.
- Les sorts ultimes de chaque spé (transformations, Tir d'élite, Inventeur, Explosion d'énergie...) sont des talents de fin d'arbre, comme les talents à 31 points de vanilla.

## Règles de calcul des valeurs

| Élément | Règle |
|---|---|
| Abréviations | PS = puissance des sorts · PA = puissance d'attaque · Arme = dégâts de l'arme (incluent déjà la PA) |
| Bonus des sorts directs | Temps d'incantation / 3,5 (sort instantané = 43 %, 2 s = 57 %). Sorts de zone : moitié moins |
| Bonus des DoT et HoT | Durée / 15 (10 s = 67 %, 5 s = 33 %) |
| Métamorphe : PA ou PS | Sorts offensifs communs : bonus PA en Druidique / Angélique, bonus PS en Totémique (selon le buff de spé actif). Direct : 15 % PA / 43 % PS · DoT 5 s : 15 % PA / 33 % PS · DoT 10 s : 20 % PA / 67 % PS · Totem : 5 % PA / 15 % PS. Sorts propres au Druidique et à l'Angélique : PA uniquement |
| Invocations et familiers | Stats et capacités évoluent automatiquement à chaque niveau (même formule que les rangs, en continu). Dégâts fixes des capacités : + 10 % de la PA de l'invocation pour les DoT, 15 % pour les coups directs |
| Héritage des stats du joueur | Nécromancien : 30 % endurance, 35 % armure, 15 % PS en PS et 57 % PS en PA. Sniper : 30 % endurance, 35 % armure, 22 % PA distance en PA (système Burning Crusade) |
| Coups et tirs | % des dégâts de l'arme, + bonus fixe qui évolue avec les rangs |
| Rangs | Un nouveau rang tous les 8 niveaux à partir du niveau d'apprentissage, dernier rang au niveau 60. Les buffs en % et les sorts utilitaires n'ont qu'un rang |
| Valeur d'un rang | Valeur au niv. 60 x (0,05 + 0,95 x (niveau du rang / 60) ^ 1,4) |

*Exemple, Trait d'ombre (300-340 au niv. 60) : niv. 1 ≈ 16-18 · niv. 9 ≈ 35-40 · niv. 17 ≈ 64-72 · niv. 25 ≈ 99-112 · niv. 33 ≈ 138-157 · niv. 41 ≈ 182-207 · niv. 49 ≈ 230-260 · niv. 57 ≈ 280-318 · niv. 60 = 300-340.*

# 1. Nécromancien

| Élément | Valeur |
|---|---|
| Rôle | DPS : invocations, DoT ou incantation selon la spé |
| Spécialisations | **Invocateur** (armée d'invocations) · **Malédiction** (DoT) · **Magicien** (incantation) |
| Ressource | Mana |
| Caractéristiques | Copie des stats de base et par niveau du démoniste |
| Armure | Tissu |
| Armes | Base démoniste (bâton, dague, épée 1M, baguette). Toutes armes via le talent Maîtrise de l'invocation (palier 20) |
| Races | Humain, Mort-vivant, Troll |
| Sorts de départ | Invocation : Squelette, Trait d'ombre, Armure |
| Spé active | Arbre de talents où le joueur a mis le plus de points (calculé par le serveur) |
| Verrous de spé | **Invocateur** : DoT limitées à Corruption et Mot de l'ombre, pas de Tir d'ombre ni de Tempête du néant · **Malédiction** : 3 points d'invocation max, pas d'Annihilation, pas de Tir d'ombre ni de Tempête du néant · **Magicien** : DoT limitées à Corruption et Mot de l'ombre, pas de Maléfice ni d'Annihilation |

## Points d'invocation

| Niveau | 1 | 20 | 40 | 60 | Invocateur (talents) |
|---|---|---|---|---|---|
| Points de base | 1 | 2 | 3 | 4 | Jusqu'à 7, gagnés progressivement par talents (+3) |

*Une invocation principale contrôlable via la barre de familier, les autres suivent et attaquent la cible du joueur. Les barres d'énergie / rage / mana des invocations sont cosmétiques : seuls les temps de recharge comptent.*

## Invocations permanentes

Valeurs entre parenthèses = temps de recharge.

| Niv. | Invocation | Coût | Type | Puissance | Capacités et valeurs au niv. 60 | Barre |
|---|---|---|---|---|---|---|
| 1 | **Squelette** | 1 | Mêlée | 30 % d'un démon du démoniste | Attaque mêlée · Coup d'épée (2 s) : 100 % arme + 15 · Saignement : 150 sur 10 s | Énergie |
| 10 | **Goule** | 1 | Mêlée | 30 % d'un démon du démoniste | Attaque mêlée · Croc (3 s) : 100 % arme + 25 · Rénovation (5 s) : 250 soins sur 5 s sur la cible la plus blessée | Mana |
| 20 | **Abomination** | 2 | Mêlée / tank | 60 % d'un démon, armure x2 | Crochet (2 s) : 110 % arme · Provocation de masse 10 m (5 s) · Vomi (6 s) : 180-220 nature en cône | Rage |
| 30 | **Squelette de givre** | 1 | Distance | 30 % d'un démon du démoniste | Éclair de givre (2 s) : 180-200 · Bouclier de givre (15 s) : 5 % PV max, invocation et joueur, non cumulable · Blizzard (5 s) : 60 / s pendant 4 s | Mana |
| 40 | **Chien squelettique** | 1 | Mêlée | 30 % d'un démon du démoniste | Attaque mêlée · Morsure (3 s) : 100 % arme + saignement 100 sur 5 s · Cri (10 s) : ennemis -15 % armure, soins et attaque · Charge (25 s) : étourdissement 2 s | Énergie |
| Talent | **Chevalier de la mort** | 2 | Mêlée | 60 % d'un démon du démoniste | Frappe impie (3 s) : 120 % arme + peste 150 sur 6 s (x2) · Givre (15 s) : ralentissement 50 % · Buff 1 h : +10 % caractéristiques · Mort et décomposition (8 s) : 80 / s pendant 5 s | Rage |
| Talent | **Wyrm de givre** | 2 | Distance | 60 % d'un démon du démoniste | Givrefeu (2 s) : 350-400 givre + 80 feu sur 4 s · Souffle (10 s) : 300-350 givre en cône · Buff 1 h : PS +10 % | Mana |

*Puissance d'une invocation : en pourcentage des stats d'un démon du démoniste (Marcheur du Vide / Succube) de même niveau. Avec 4 points (base), l'armée vaut environ 1,2 démon ; avec 7 points (Invocateur), environ 2,1 démons.*

## Sorts du Nécromancien

| Niv. | Sort | Spé | Effet | Valeur au rang max (niv. 60) | Bonus | Incant. | Durée | Rech. | Rangs |
|---|---|---|---|---|---|---|---|---|---|
| 1 | **Armure** | Commun | Buff permanent : armure x1,2 | Armure x1,2 | | Instant | Permanent | | 1 |
| 1 | **Trait d'ombre** | Magicien | Projectile d'ombre sur une cible | 300-340 ombre | 57 % PS | 2 s | | 2 s | 9 |
| 2 | **Mot de l'ombre** | Malédiction | DoT d'ombre | 470 ombre sur 10 s (47 / tick) | 67 % PS | Instant | 10 s | 1 s | 9 |
| 6 | **Explosion de peste** | Invocateur | Dégâts de zone autour de chaque invocation | 120-140 nature par invocation, rayon 8 m | 15 % PS | Instant | | 10 s | 8 |
| 10 | **Corruption** | Malédiction | DoT | 460 ombre sur 10 s (46 / tick) | 67 % PS | Instant | 10 s | 1 s | 8 |
| 12 | **Bouclier** | Commun | Absorbe un montant de dégâts qui augmente avec le niveau | Absorbe 15 x niveau (900 au niv. 60) | 10 % PS | Instant | | 30 s | 1 |
| 14 | **Éclair de givre** | Magicien | Dégâts de givre + ralentissement de 20 % pendant 3 s | 260-300 givre | 57 % PS | 2 s | 3 s | 2 s | 7 |
| 18 | **Vol de vie** | Malédiction | DoT qui draine la vie | 300 ombre sur 10 s, soigne du même montant | 50 % PS | Instant | 10 s | 10 s | 7 |
| 20 | **Résurrection** | Commun | Ressuscite un allié (hors combat) | Ressuscite avec 35 % PV et mana | | 4 s | | 1 s | 1 |
| 22 | **Boule de feu** | Magicien | Dégâts + DoT sur la cible et 2 autres cibles à 5 m | 350-410 feu + 60 feu sur 5 s (3 cibles) | 57 % + 15 % PS | 2 s | 5 s | 10 s | 6 |
| 24 | **Berserk** | Invocateur | Invocations : hâte, puissance des sorts et puissance d'attaque x1,25 | Hâte, PS et PA des invocations x1,25 | | Instant | 10 s | 30 s | 1 |
| 28 | **Explosion de la mort** | Invocateur | Dégâts = 10 % des PV max de chaque invocation, qui perd 10 % de ses PV | 10 % des PV max de chaque invocation | | Instant | | 60 s | 1 |
| 30 | **Rénovation** | Invocateur | Soin sur la durée, uniquement sur les invocations et familiers | 650 soins sur 10 s | 67 % PS | Instant | 10 s | 1 s | 5 |
| 32 | **Peur** | Commun | Fait fuir les ennemis proches (zone, type Cri psychique) | Peur 6 s, rayon 8 m | | Instant | 6 s | 15 s | 1 |
| 36 | **Camouflage** | Commun | Invisibilité du joueur et des invocations, même en mouvement. Se brise à l'attaque | | | Instant | | 1 s | 1 |
| 40 | **Météorite** | Magicien | Zone de dégâts type Blizzard | 140 feu / s par cible (840 sur 6 s), rayon 8 m | 33 % PS | Instant | 6 s | 10 s | 4 |
| 42 | **Trait de la mort** | Malédiction | Applique Mot de l'ombre, Malédiction, Corruption, Vol de vie, Peste et Maudit au rang max (si appris) | Chaque DoT à son rang max | Selon chaque DoT | 2 s | 10 s | 60 s | 1 |
| 44 | **Malédiction** | Malédiction | DoT | 460 ombre sur 10 s | 67 % PS | Instant | 10 s | 1 s | 3 |
| 46 | **Javelot de glace** | Magicien | Dégâts de givre légers | 160-190 givre | 43 % PS | Instant | | 2 s | 3 |
| 48 | **Sang enflammé** | Invocateur | Enflamme les invocations : brûle les ennemis à 5 m + DoT | 60 feu + 120 feu sur 5 s, par invocation, rayon 5 m | 15 % PS | Instant | 5 s | 10 s | 3 |
| 50 | **Chevalier renforcé** | Invocateur | Nécessite un Chevalier de la mort. Absorbe tous les dégâts du groupe / raid, le chevalier passe sous bouclier divin | Absorbe 100 % des dégâts du groupe / raid | | Instant | 5 s | 600 s | 1 |
| 52 | **Tir d'ombre** | Magicien | Trait d'ombre renforcé (x1,25) | 375-425 ombre | 86 % PS | 3 s | | 5 s | 2 |
| 56 | **Peste** | Malédiction | DoT | 500 ombre sur 10 s | 67 % PS | Instant | 10 s | 1 s | 2 |
| 60 | **Annihilation** | Invocateur | Invoque 6 squelettes, 5 goules, 6 chiens squelettiques, 5 squelettes de givre, 2 abominations, 1 chevalier de la mort et 1 wyrm (si appris), à 50 % de leur puissance | Invocations à 50 % de leur puissance | | Instant | 5 s | 300 s | 1 |
| 60 | **Maléfice** | Malédiction | Les DoT tiquent toutes les 0,5 s avec les dégâts d'un tick d'1 s (dégâts doublés). Toutes les DoT actives sont remises à leur durée max (talents inclus). Puissance des sorts x1,25 | Tick toutes les 0,5 s (dégâts d'1 s par tick) + PS x1,25 | | Instant | 15 s | 300 s | 1 |
| 60 | **Tempête du néant** | Magicien | Trait d'ombre, Éclair de givre, Boule de feu et Tir d'ombre instantanés, recharges -50 %, dégâts des sorts +20 % | Sorts instantanés, recharges -50 %, dégâts +20 % | | Instant | 15 s | 300 s | 1 |
| 60 | **Relève-toi** | Commun | Résurrection en combat | Ressuscite en combat avec 30 % PV et mana | | 2 s | | 180 s | 1 |

## Arbre de talents : Invocateur

*Structure calquée sur l'arbre Démonologie du démoniste : 7 paliers, un palier tous les 5 points investis, talent ultime à 30 points (niveau 40 minimum).*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent démoniste |
|---|---|---|---|---|
| 1 (10) | **Étreinte de la tombe** | 5 | Endurance +2 % et attaque de mêlée des invocations +1,5 % par rang | Étreinte démoniaque |
| 1 (10) | **Squelettes aguerris** | 3 | Coup d'épée et Saignement du squelette +10 % par rang | Diablotin amélioré |
| 1 (10) | **Rénovation améliorée** | 2 | Soins de Rénovation +10 % par rang | Captation de vie améliorée |
| 2 (15) | **Horde grandissante** | 1 | +1 point d'invocation | --- |
| 2 (15) | **Goule vorace** | 3 | Croc et soin de la goule +10 % par rang | Marcheur du Vide amélioré |
| 2 (15) | **Chair putride** | 5 | Endurance des invocations +3 % par rang | Endurance gangrenée |
| 3 (20) | **Maîtrise de l'invocation** | 1 | Permet de porter toutes les armes | --- |
| 3 (20) | **Abomination améliorée** | 3 | Armure et Vomi de l'abomination +10 % par rang | Succube améliorée |
| 3 (20) | **Réanimation rapide** | 1 | La prochaine invocation dans les 15 s est instantanée, recharge 5 min | Domination gangrenée |
| 4 (25) | **Armée des morts** | 1 | +1 point d'invocation. Nécessite Horde grandissante | --- |
| 4 (25) | **Pouvoir impie** | 5 | Dégâts des invocations +3 % par rang | Puissance impie |
| 4 (25) | **Maître invocateur** | 2 | Temps d'invocation -2 s et coût -20 % par rang | Maître invocateur |
| 5 (30) | **Invocation : Chevalier de la mort** | 1 | Débloque le Chevalier de la mort (2 points). Nécessite Pouvoir impie 5/5 | Sacrifice démoniaque (même palier) |
| 5 (30) | **Chiens de la crypte** | 3 | Étourdissement de la Charge +0,5 s par rang (2 s → 3,5 s). Cri d'affaiblissement -3 % d'armure de plus par rang (-15 % → -24 %) | --- |
| 5 (30) | **Givre éternel** | 2 | Bouclier du squelette de givre +1 % PV max et Blizzard +15 % par rang | --- |
| 6 (35) | **Légion** | 1 | +1 point d'invocation. Nécessite Armée des morts | --- |
| 6 (35) | **Maître nécromancien** | 5 | Par type d'invocation différent actif : +0,3 % dégâts infligés et -0,3 % dégâts subis par rang, pour le joueur et l'armée (≈ 7,5 % max à 5 types) | Maître démonologue |
| 6 (35) | **Berserk amélioré** | 2 | Durée de Berserk +2 s par rang | --- |
| 7 (40) | **Invocation : Wyrm de givre** | 1 | Débloque le Wyrm de givre (2 points) | Talent ultime |
| 7 (40) | **Annihilation prolongée** | 2 | Durée d'Annihilation +1,5 s par rang (5 s → 8 s) | --- |
| 7 (40) | **Lien des morts** | 1 | 20 % des dégâts subis par le joueur sont transférés à l'invocation principale | Lien d'âme |

*Total : 50 points dans l'arbre. Points d'invocation : +1 (palier 2), +1 (palier 4), +1 (palier 6) = 7 au niveau 60. Talents sans valeur chiffrée finale : à ajuster en jeu.*

## Arbre de talents : Malédiction

*Calqué sur l'arbre Affliction du démoniste.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent démoniste |
|---|---|---|---|---|
| 1 (10) | **Emprise** | 5 | Chance de toucher des DoT et sorts d'ombre +2 % par rang | Suppression |
| 1 (10) | **Corruption améliorée** | 5 | Dégâts de Corruption +4 % par rang | Corruption améliorée |
| 2 (15) | **Mot de l'ombre amélioré** | 3 | Dégâts de Mot de l'ombre +5 % par rang | --- |
| 2 (15) | **Vol de vie amélioré** | 5 | Dégâts de Vol de vie +2 % et soin +10 % par rang | Drain de vie amélioré |
| 2 (15) | **Récolte d'âme** | 2 | Tuer une cible affectée par une de tes DoT rend 5 % du mana max par rang | Connexion améliorée |
| 3 (20) | **Malédiction améliorée** | 3 | Dégâts de Malédiction +5 % par rang | Malédiction d'agonie améliorée |
| 3 (20) | **Concentration funeste** | 4 | Incantation de Trait de la mort -0,5 s par rang (instantané au rang 4/4) | Concentration gangrenée |
| 3 (20) | **Amplification** | 1 | Sort : la prochaine DoT fait +50 % de dégâts, recharge 3 min | Malédiction amplifiée |
| 4 (25) | **Portée sinistre** | 1 | Portée des DoT +10 % | Allonge sinistre |
| 4 (25) | **Crépuscule** | 4 | Chaque tick de Corruption ou Mot de l'ombre a 2 % de chance par rang (8 % max) de rendre le prochain Trait d'ombre instantané | Crépuscule |
| 4 (25) | **Peste améliorée** | 2 | Dégâts de Peste +7 % par rang | --- |
| 5 (30) | **Maudit** | 1 | Débloque le sort Maudit : DoT 500 ombre sur 10 s (67 % PS), recharge 10 s | Siphon de vie (même palier) |
| 5 (30) | **Fléau rampant** | 1 | Peste ralentit la cible de 30 % | Malédiction d'épuisement |
| 5 (30) | **Contagion** | 4 | À la mort d'une cible, 25 % de chance par rang que ses DoT se propagent à l'ennemi le plus proche (10 m) | --- |
| 6 (35) | **Maîtrise de l'ombre** | 5 | Dégâts d'ombre +2 % par rang | Maîtrise de l'ombre |
| 6 (35) | **Trait de la mort amélioré** | 2 | Recharge de Trait de la mort -10 s par rang (60 s → 40 s) | --- |
| 7 (40) | **Fléau double** | 1 | Les DoT posées par Trait de la mort se cumulent avec la DoT d'origine (2 max par cible). Nécessite Maîtrise de l'ombre 5/5 | Pacte noir (talent ultime) |
| 7 (40) | **Maléfice amélioré** | 2 | Recharge de Maléfice -30 s par rang (300 s → 240 s) | --- |

*Total : 51 points.*

## Arbre de talents : Magicien

*Calqué sur l'arbre Destruction du démoniste.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent démoniste |
|---|---|---|---|---|
| 1 (10) | **Trait d'ombre amélioré** | 5 | Un critique de Trait d'ombre ou Tir d'ombre augmente les dégâts d'ombre subis par la cible de 4 % par rang, pour les 4 sorts suivants | Trait de l'ombre amélioré |
| 1 (10) | **Cataclysme** | 5 | Coût en mana des sorts Magicien -2 % par rang | Cataclysme |
| 2 (15) | **Fléau** | 5 | Incantation -0,1 s par rang pour Trait d'ombre, Éclair de givre et Boule de feu (2 s → 1,5 s), -0,2 s par rang pour Tir d'ombre (3 s → 2 s) | Fléau |
| 2 (15) | **Morsure du froid** | 5 | Ralentissement d'Éclair de givre +4 % par rang (20 % → 40 %) | Contrecoup |
| 3 (20) | **Dévastation** | 5 | Chance de critique des sorts +1 % par rang | Dévastation |
| 3 (20) | **Synergie givrée** | 2 | Javelot de glace augmente les dégâts du prochain Éclair de givre de 15 % par rang | --- |
| 3 (20) | **Synergie gelée** | 2 | Dégâts de Javelot de glace +12,5 % et d'Éclair de givre +5 % par rang (x1,25 et x1,1 au rang 2/2) | --- |
| 4 (25) | **Intensité** | 2 | Recul des sorts quand le joueur subit des dégâts -35 % par rang | Intensité |
| 4 (25) | **Portée destructrice** | 1 | Portée des sorts +10 % | Allonge destructrice |
| 4 (25) | **Boule de feu améliorée** | 5 | DoT de Boule de feu +10 % par rang | Douleur brûlante améliorée |
| 5 (30) | **Pyroclasme** | 2 | Météorite a 13 % de chance par rang d'étourdir 3 s | Pyroclasme |
| 5 (30) | **Tir d'ombre amélioré** | 3 | Recharge de Tir d'ombre -1 s par rang (5 s → 2 s) | --- |
| 5 (30) | **Ruine** | 1 | Dégâts critiques des sorts x2 au lieu de x1,5. Nécessite Dévastation 5/5 | Ruine |
| 6 (35) | **Tempête élémentaire** | 5 | Dégâts de feu, givre et ombre +2 % par rang | Tempête ardente |
| 7 (40) | **Explosion d'énergie** | 1 | Débloque le sort : Trait d'ombre, Éclair de givre et Boule de feu à 80 %, incant. 4 s, recharge 120 s | Conflagration (talent ultime) |
| 7 (40) | **Néant prolongé** | 2 | Durée de Tempête du néant +2,5 s par rang (15 s → 20 s) | --- |

*Total : 51 points.*

# 2. Métamorphe

| Élément | Valeur |
|---|---|
| Emplacement technique | Remplace le druide (classe 11), système de formes réutilisé. Le druide disparaît du jeu |
| Spécialisations | **Totémique** (heal) · **Druidique** (DPS mêlée) · **Angélique** (tank) |
| Inspirations | Totems du chaman, transformations du druide, tank du paladin |
| Ressource | Mana pour les 3 spés |
| Caractéristiques | Copie des stats de base et par niveau du chaman |
| Armure | Cuir, puis maille au niveau 40 (comme le chaman) |
| Armes | Toutes, avec maniement de deux armes (requis pour Massacre) |
| Races | Humain, Nain, Elfe de la nuit, Gnome, Orc, Troll, Tauren, Mort-vivant |
| Buffs de spé | Exclusifs : Bouclier d'eau (Totémique), Renforcement (Druidique), Armure massive (Angélique). Jugement applique l'effet de la spé active |
| Transformations | Talents ultimes, une par spé : Centaure (Totémique), Ours du berceau (Druidique), Golem (Angélique) |
| Totems | 4 emplacements du jeu : feu, eau, roche, givre |
| DPS et tank | Basés sur la mêlée et la puissance d'attaque, y compris Éclair lunaire et Feu stellaire |
| Sorts de soin | Valeurs de base basses (1/3) et recharges longues pour toutes les spés. Le 1er talent Totémique multiplie les soins et absorptions par 2,5 et réduit leurs recharges de 50 %, seulement si aucun buff de spé DPS ou tank (Renforcement, Armure massive) n'est actif. Les valeurs marquées * sont celles avec ce talent. Le Druidique et l'Angélique ne peuvent donc pas vraiment soigner |
| Bonus des sorts communs | PA en Druidique / Angélique, PS en Totémique, selon le buff de spé actif |

## Sorts du Métamorphe

| Niv. | Sort | Spé | Effet | Valeur au rang max (niv. 60) | Bonus | Incant. | Durée | Rech. | Rangs |
|---|---|---|---|---|---|---|---|---|---|
| 1 | **Horion de terre** | Commun | Dégâts + interruption. Recharge partagée avec Horion de feu | 480-510 nature + interruption 2 s | 15 % PA / 43 % PS | Instant | | 10 s | 9 |
| 1 | **Remous** | Totémique | Soin sur la durée | 250 soins sur 10 s (625 *) | 67 % PS | Instant | 10 s | 3 s (1,5 s *) | 9 |
| 2 | **Lien spirituel** | Commun | Endurance pour tout le groupe / raid (type Robustesse) | Endurance +54 | | Instant | 2 h | | 9 |
| 4 | **Tonnerre** | Commun | DoT + armure de la cible -10 % | 300 nature sur 10 s + armure -10 % | 20 % PA / 67 % PS | Instant | 10 s | 1 s | 8 |
| 6 | **Horion de feu** | Druidique | Dégâts + DoT. Recharge partagée avec Horion de terre | 280-300 feu + 200 feu sur 10 s | 15 % + 20 % PA | Instant | 10 s | 10 s | 8 |
| 8 | **Cri perçant** | Angélique | Provocation sur une cible | Provocation 3 s | | Instant | | 3 s | 1 |
| 10 | **Cri d'appel** | Angélique | Ennemis à moins de 20 m : -10 % puissance d'attaque | PA des ennemis -10 % | | Instant | 6 s | 15 s | 1 |
| 10 | **Totem de feu** | Commun | Nova de feu en zone toutes les 3 s | 55-65 feu par nova, rayon 10 m | 5 % PA / 15 % PS par nova | Instant | 60 s | 1 s | 8 |
| 12 | **Récupération** | Totémique | Soin direct + soin sur la durée | 320-360 + 85 sur 5 s (800-900 + 213 *) | 57 % + 33 % PS | 2 s | 5 s | 3 s (1,5 s *) | 7 |
| 14 | **Armure massive** | Angélique | Buff de spé permanent : menace doublée (dégâts et sorts), armure x1,1 | Menace x2, armure x1,1 | | Instant | Permanent | | 1 |
| 16 | **Éclair lunaire** | Druidique | Dégâts + DoT cumulable 2 fois + hâte +5 % cumulable 3 fois (10 s). Basé sur la puissance d'attaque | 100-115 arcanes + 100 sur 10 s (cumul x2) | 7,5 % + 20 % PA | Instant | 10 s | 3 s | 7 |
| 18 | **Renforcement** | Druidique | Buff de spé permanent : puissance d'attaque, hâte et puissance des sorts x1,2 | PA, hâte et PS x1,2 | | Instant | Permanent | | 1 |
| 20 | **Totem d'eau** | Totémique | Soigne chaque allié toutes les 3 s + soin sur la durée 5 s non cumulable | 10 par allié toutes les 3 s + 33 sur 5 s, rayon 30 m (25 + 83 *) | 4 % + 10 % PS | Instant | 60 s | 3 s (1,5 s *) | 6 |
| 22 | **Bouclier d'eau** | Totémique | Buff de spé permanent : intelligence x1,25, régénération de mana x1,25 en incantation et en combat, puissance des soins x1,25 | Intelligence, régén. mana et PS soins x1,25 | | Instant | Permanent | | 1 |
| 22 | **Épuration** | Totémique | Retire malédictions, poisons, maladies et effets magiques | Retire 1 effet de chaque type | | Instant | | Aucune | 1 |
| 24 | **Feu stellaire** | Druidique | Dégâts + DoT + dégâts +10 % pendant 5 s. Basé sur la puissance d'attaque | 384-432 arcanes + 156 sur 5 s, dégâts +10 % 5 s | 15 % + 15 % PA | Instant | 5 s | 12 s | 6 |
| 26 | **Coup de bouclier** | Angélique | Dégâts de zone devant soi. Nécessite un bouclier | 280-320 physique en cône + menace élevée | 15 % PA | Instant | | 6 s | 6 |
| 26 | **Coup de tonnerre** | Angélique | Dégâts de zone sur 10 m. Recharge 7 s via un talent Angélique | 180-210 nature, rayon 10 m | 10 % PA | Instant | | 12 s | 6 |
| 30 | **Appel totémique** | Commun | Pose tous les totems appris : eau, feu, roche, givre | | | Instant | | 1 s | 1 |
| 30 | **Renvoi totémique** | Commun | Retire les totems et rend 75 % de leur coût en mana | Rend 75 % du mana des totems | | Instant | | 1 s | 1 |
| 32 | **Salve de guérison** | Totémique | Soin rebondissant sur 4 cibles : 100 / 75 / 50 / 25 %. Incantation 2,5 s via un talent Totémique | 215-240 soins, puis 75 / 50 / 25 % (538-600 *) | 100 % PS | 3,5 s | | 18 s (9 s *) | 5 |
| 34 | **Enragé** | Druidique | Arme embrasée : +20 % dégâts de mêlée | Dégâts de mêlée +20 % | | Instant | 15 s | 300 s | 1 |
| 36 | **Bouclier élémentaire** | Totémique | Bouclier absorbant + affaiblissement de 20 s sur la cible | Absorbe 335 dégâts (838 *) | 10 % PS | Instant | 8 s | 6 s (3 s *) | 4 |
| 38 | **Courroux protecteur** | Angélique | Vie max +30 %, armure +30 %, résistances aux éléments augmentées | Vie +30 %, armure +30 %, résistances +60 | | Instant | 15 s | 180 s | 1 |
| 40 | **Totem de roche** | Commun | Armure x1,1, soins reçus x1,25, force augmentée | Armure x1,1, soins reçus x1,25, force +60 | | Instant | 60 s | 1 s | 4 |
| 42 | **Colère** | Druidique | Coup d'arme électrique + ralentissement de 20 % | 50 % arme + 150 nature, ralentissement 20 % | Arme + 10 % PA | Instant | 6 s | 6 s | 4 |
| 42 | **Entrave** | Commun | Étourdissement | Étourdissement 3 s | | Instant | 3 s | 15 s | 1 |
| 44 | **Jugement** | Commun | Dégâts + effet de la spé active. Totémique : rend le mana du sort, esprit x1,25. Druidique : dégâts x1,4. Angélique : soin sur la durée + menace x1,25 | 350-400 sacré + effet de spé (Druidique : x1,4) | 15 % PA ou 43 % PS | Instant | 5 s | 15 s | 3 |
| 46 | **Pluie de guérison** | Totémique | Cercle de 20 m, tick toutes les 2 s. Chaque tick pose un soin sur la durée de 5 s cumulable 2 fois | 30-35 par tick (5 ticks) + 17 sur 5 s par cumul (x2) (75-88 + 43 *) | 15 % PS par tick | 2 s | 10 s | 60 s (30 s *) | 3 |
| 50 | **Totem de givre** | Commun | Dégâts de givre légers toutes les 3 s + DoT 5 s cumulable 3 fois + ralentissement 10 % | 20-25 givre toutes les 3 s + 38 sur 5 s par cumul (x3), ralentissement 10 % | 5 % PA / 15 % PS | Instant | 60 s | 1 s | 3 |
| 52 | **Massacre** | Druidique | Frappe avec les 2 armes à 100 % des dégâts de chacune (125 % via un talent Druidique). Utilisable avec une arme à une main et un bouclier, qui compte comme deuxième frappe | 100 % de chaque arme (125 % avec talent) | Arme | Instant | | 12 s | 1 |
| 56 | **Consécration** | Angélique | Identique au paladin | 384 sacré sur 8 s (comme paladin) | Comme paladin | Comme paladin | Comme paladin | Comme paladin | 2 |
| 60 | **Don des esprits** | Commun | Buff de groupe / raid : +30 force, intelligence, agilité et endurance | +30 force, intelligence, agilité et endurance | | Instant | 2 h | | 1 |

## Arbre de talents : Totémique

*Calqué sur l'arbre Restauration du chaman.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent chaman |
|---|---|---|---|---|
| 1 (10) | **Esprit guérisseur** | 1 | Soins et absorptions x2,5, recharges des soins -50 %, uniquement si ni Renforcement ni Armure massive n'est actif | --- |
| 1 (10) | **Salve améliorée** | 5 | Incantation de Salve de guérison -0,2 s par rang (3,5 s → 2,5 s) | Vague de soins améliorée |
| 1 (10) | **Concentration des marées** | 5 | Coût en mana des soins -1 % par rang | Focalisation des marées |
| 2 (15) | **Guérison ancestrale** | 3 | Après un soin critique, armure de la cible +8 % par rang pendant 15 s | Guérison ancestrale |
| 2 (15) | **Focalisation totémique** | 5 | Coût en mana des totems -5 % par rang | Focalisation totémique |
| 2 (15) | **Remous amélioré** | 2 | Soins de Remous +5 % par rang | --- |
| 3 (20) | **Focalisation des soins** | 5 | Recul des soins quand le joueur subit des dégâts -14 % par rang | Focalisation des soins |
| 3 (20) | **Maîtrise totémique** | 2 | Rayon des totems +25 % par rang | Maîtrise totémique |
| 3 (20) | **Grâce curative** | 2 | Menace générée par les soins -7,5 % par rang | Grâce curative |
| 4 (25) | **Totems restaurateurs** | 5 | Soins du Totem d'eau +5 % par rang | Totems restaurateurs |
| 4 (25) | **Maîtrise des marées** | 5 | Chance de critique des soins +1 % par rang | Maîtrise des marées |
| 5 (30) | **Voie de la guérison** | 3 | Chaque Récupération augmente de 6 % par rang les Récupérations suivantes sur la même cible (cumul 3 fois, 15 s) | Voie de la guérison |
| 5 (30) | **Rapidité de la nature** | 1 | Sort : le prochain soin à incantation est instantané, recharge 3 min | Rapidité de la nature |
| 6 (35) | **Purification** | 5 | Soins +2 % par rang | Purification |
| 6 (35) | **Vague salvatrice** | 1 | Sort de soin d'urgence : 1 200 soins instantanés sur une cible (+43 % PS), recharge 60 s. Non affecté par Esprit guérisseur | --- |
| 7 (40) | **Totem suprême** | 1 | Centaure 20 s : régénération de mana x1,5, coût des sorts -50 %, soins x1,5, hâte x1,5. Recharge 600 s. Nécessite Purification 5/5 | Totem de vague de mana (talent ultime) |

*Total : 51 points.*

## Arbre de talents : Druidique

*Calqué sur l'arbre Amélioration du chaman.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent chaman |
|---|---|---|---|---|
| 1 (10) | **Savoir ancestral** | 5 | Mana max +1 % par rang | Savoir ancestral |
| 1 (10) | **Guidance de l'esprit** | 3 | Chance de toucher +1 % par rang | Guidance de la nature |
| 2 (15) | **Frappes tonitruantes** | 5 | Chance de critique +1 % par rang | Frappes tonitruantes |
| 2 (15) | **Totems de guerre** | 2 | Dégâts des totems de feu et de givre +12,5 % par rang (+25 % au max) | --- |
| 2 (15) | **Fougue lunaire** | 3 | Hâte par cumul d'Éclair lunaire +1 % par rang (5 % → 8 %) | Bouclier de foudre amélioré |
| 3 (20) | **Force de l'esprit** | 3 | 33 % de l'intelligence convertie en force par rang (100 % au rang 3/3 : 1 intelligence = 1 force = 2 PA) | --- |
| 3 (20) | **Totems renforçants** | 2 | Bonus de force du Totem de roche +15 % par rang | Totems d'amélioration |
| 3 (20) | **Spécialisation ambidextre** | 5 | Dégâts de la main gauche +5 % par rang | --- |
| 4 (25) | **Rafale** | 5 | Après un critique, vitesse d'attaque +4 % par rang pour les 3 coups suivants (+20 % au max) | Rafale |
| 4 (25) | **Robustesse** | 5 | Armure +2 % par rang | Robustesse |
| 5 (30) | **Massacre amélioré** | 1 | Massacre passe à 125 % des dégâts de chaque arme | --- |
| 5 (30) | **Armes élémentaires** | 4 | Dégâts de Colère, Éclair lunaire et Feu stellaire +3 % par rang | Armes élémentaires |
| 5 (30) | **Parade** | 1 | Permet de parer | Parade |
| 6 (35) | **Maîtrise des armes** | 5 | Dégâts de mêlée +1 % par rang | Maîtrise des armes |
| 7 (40) | **Monstre totémique** | 1 | Ours du berceau 20 s : PA, agilité, force et hâte x1,5, Massacre à 4 s de recharge. Recharge 600 s. Nécessite Massacre amélioré | Frappe-tempête (talent ultime) |
| 7 (40) | **Enragé amélioré** | 2 | Recharge d'Enragé -60 s par rang (300 s → 180 s) | --- |

*Total : 51 points.*

## Arbre de talents : Angélique

*Calqué sur l'arbre Protection du paladin.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent paladin |
|---|---|---|---|---|
| 1 (10) | **Redoute** | 5 | Après un blocage, chance de bloquer +6 % par rang pendant 10 s ou 5 blocages | Redoute |
| 1 (10) | **Précision** | 3 | Chance de toucher +1 % par rang | Précision |
| 2 (15) | **Robustesse** | 5 | Armure +2 % par rang | Robustesse |
| 2 (15) | **Défense anticipée** | 5 | Esquive +1 % par rang | Anticipation (chaman) |
| 2 (15) | **Cri d'appel amélioré** | 1 | Baisse de PA de Cri d'appel +5 % (10 % → 15 %) | Faveur du gardien |
| 3 (20) | **Force de l'esprit** | 3 | 33 % de l'intelligence convertie en force par rang (1 intelligence = 1 force = 2 PA au rang 3/3) | --- |
| 3 (20) | **Armure céleste** | 1 | Permet de porter des plaques à partir du niveau 40 | --- |
| 3 (20) | **Spécialisation bouclier** | 3 | Montant bloqué par le bouclier +10 % par rang | Spécialisation bouclier |
| 3 (20) | **Coup de tonnerre amélioré** | 2 | Recharge de Coup de tonnerre -2,5 s par rang (12 s → 7 s) | Fureur vertueuse améliorée |
| 4 (25) | **Entrave améliorée** | 2 | Recharge d'Entrave -1 s par rang (15 s → 13 s) | Marteau de la justice amélioré |
| 4 (25) | **Bouclier de récupération** | 1 | Sort : dégâts subis -50 % pendant 5 s + soin sur la durée de Récupération (85 sur 5 s, +33 % PS). Recharge 45 s | --- |
| 4 (25) | **Courroux protecteur amélioré** | 3 | Recharge de Courroux protecteur -20 s par rang (180 s → 120 s) | Aura de concentration améliorée |
| 4 (25) | **Jugement du gardien** | 2 | Soin sur la durée de Jugement (Angélique) +25 % par rang | --- |
| 5 (30) | **Aura du sanctuaire** | 1 | Sort de groupe, 10 min : dégâts subis par coup -24, et 35 dégâts sacrés à l'attaquant quand le joueur bloque | Bénédiction du sanctuaire |
| 5 (30) | **Riposte** | 2 | Après un blocage, 10 % / 20 % de chance de gagner une attaque supplémentaire | Rétribution |
| 5 (30) | **Égide angélique** | 3 | Quand les PV du joueur passent sous 35 %, bouclier de 3 / 6 / 10 % des PV max. Une fois toutes les 60 s | --- |
| 6 (35) | **Spécialisation arme à une main** | 5 | Dégâts avec une arme à une main +2 % par rang | Spécialisation arme à une main |
| 6 (35) | **Sol consacré** | 1 | Dégâts et menace de Consécration +20 % | --- |
| 7 (40) | **Bouclier totémique** | 1 | Golem 20 s : dégâts subis -60 %, vie x1,5, agilité et force x1,5. Recharge 600 s. Nécessite Aura du sanctuaire | Bouclier sacré (talent ultime) |
| 7 (40) | **Golem renforcé** | 2 | Durée de Bouclier totémique +2,5 s par rang (20 s → 25 s) | --- |

*Total : 51 points.*


# 3. Sniper

| Élément | Valeur |
|---|---|
| Emplacement technique | 2e ID de classe libre du client 1.12 |
| Spécialisations | **Tireur d'élite** (tous les tirs à distance, portée augmentée) · **Bestial** (mêlée, jusqu'à 3 familiers) · **Mécanisme** (distance, maximum d'invocations méca, sorts à incantation : bombes, dynamite) |
| Commun | Les 5 balles et les sorts de base profitent à toutes les spés |
| Ressource | Mana (choix d'Alexis) |
| Caractéristiques | Copie des stats de base et par niveau du chasseur |
| Armure | Toutes (tissu, cuir, maille, plaques) |
| Armes | Distance : fusil uniquement. Mêlée : toutes |
| Races | Nain, Orc |
| Munitions | Conservées (balles) |
| Zone morte (8 m) | Conservée. Supprimée par un talent Bestial pour tirer au corps à corps |
| Familiers | 1 familier pour toutes les spés. Bestial : jusqu'à 3 via 2 talents, les familiers en plus à 30 % des stats (un principal contrôlable, les autres suivent). Mécanisme : joue à distance derrière la menace de son familier. Tireur d'élite : talent qui augmente ses dégâts s'il joue sans familier |
| Invocations de bêtes | Utilisables par les 3 spés. Recharge partagée de 60 s : invoquer une bête met toutes les invocations en recharge. Les talents Bestial renforcent familiers et invocations |
| Aspects | Un seul actif à la fois (Fauve, Animal, Méca), sauf pendant Triple aspect |
| Balles | Une seule active à la fois, sauf Balle magique. Recharge partagée de 30 s entre les 4 balles. Chaque spé a un talent qui réduit à 15 s la recharge de sa balle : Tireur d'élite = feu (20 s), Bestial = eau, Mécanisme = givre. Lancer une autre balle annule Balle magique |

## Sorts du Sniper

| Niv. | Sort | Spé | Effet | Valeur au rang max (niv. 60) | Bonus | Incant. | Durée | Rech. | Rangs |
|---|---|---|---|---|---|---|---|---|---|
| 1 | **Tir des arcanes** | Commun | Tir d'arcanes | 170 arcanes | 15 % PA distance | Instant | | 5 s | 9 |
| 2 | **Marque** | Commun | Marque du chasseur (ciblage) | PA distance +110 contre la cible | | Instant | | 1 s | 9 |
| 4 | **Tir saignant** | Commun | Dégâts légers + DoT | 50 % arme + 180 sur 5 s | Arme, DoT 5 % PA | Instant | 5 s | 6 s | 8 |
| 6 | **Recul** | Commun | Saut en arrière de 5 m | Saut de 5 m | | Instant | | 3 s | 1 |
| 8 | **Aspect du fauve** | Tireur d'élite | Aspect permanent : puissance d'attaque x1,1 + dégâts x1,1 + menace des familiers x1,5 | PA et dégâts x1,1, menace des familiers x1,5 | | Instant | Permanent | | 1 |
| 10 | **Balle de feu** | Commun | Dégâts x1,25 + chaque tir pose une DoT de feu de 5 s cumulable 3 fois | Dégâts x1,25 + 60 feu sur 5 s par cumul (x3) | DoT 5 % PA | Instant | 10 s | 30 s (partagée) | 8 |
| 10 | **Dompter une bête** | Commun | Identique au chasseur, sans quête | | | Comme chasseur | | | 1 |
| 12 | **Sanglier** | Commun | Sanglier du niveau du perso. Sorts : Charge (10 s), Morsure (2 s) | Stats d'un familier de chasseur du même niveau | Comme familier | 2 s | 10 s | 60 s (partagée) | 1 |
| 14 | **Piège de glace** | Mécanisme | Gèle la cible instantanément, les dégâts ne brisent pas la glace | Gel 1 s | | Instant | 1 s | 10 s | 1 |
| 18 | **Tir long** | Tireur d'élite | Gros dégâts + DoT | 120 % arme + 550 + 200 sur 5 s | Arme + 15 % PA, DoT 5 % PA | 4 s | 5 s | 10 s | 7 |
| 20 | **Balle d'eau** | Commun | Chaque tir : vol de vie de 10 % des dégâts + DoT légère 5 s non cumulable qui soigne aussi de 10 % de ses dégâts | Vol de vie 10 % + 120 sur 5 s (soigne 10 %) | DoT 5 % PA | Instant | 10 s | 30 s (partagée) | 6 |
| 22 | **Feindre la mort** | Commun | Identique au chasseur | | | Instant | | Comme chasseur | 1 |
| 22 | **Aspect méca** | Mécanisme | Aspect permanent : incantations -0,5 s, dégâts des invocations méca x1,25, armure x1,25, menace du familier x2 | Incant. -0,5 s, invoc. méca x1,25, armure x1,25 | | Instant | Permanent | | 1 |
| 24 | **Tourelle** | Mécanisme | Tourelle : dégâts légers toutes les 0,5 s | 40-50 par tir, 20 tirs | 3 % PA par tir | 2 s | 10 s | 60 s | 6 |
| 26 | **Tigre blanc** | Commun | Niveau du perso. Sorts : Griffe (1,5 s), Cri félin (10 s) : hâte x1,25 pour l'invocation et les familiers pendant 10 s | Stats d'un familier de chasseur du même niveau | Comme familier | 2 s | 10 s | 60 s (partagée) | 1 |
| 28 | **Aspect animal** | Bestial | Aspect permanent : dégâts des familiers x1,15, armure des familiers x1,25, menace des familiers x1,5 | Dégâts familiers x1,15, armure x1,25, menace x1,5 | | Instant | Permanent | | 1 |
| 30 | **Balle de givre** | Commun | Chaque tir : ralentissement 30 % pendant 3 s + DoT de givre cumulable 3 fois | Ralentissement 30 % + 50 givre sur 5 s par cumul (x3) | DoT 5 % PA | Instant | 10 s | 30 s (partagée) | 5 |
| 32 | **Canon à boulets** | Mécanisme | Canon : un tir toutes les 2 s pendant 10 s, chaque tir pose une DoT cumulable 5 fois | 140 par tir (5 tirs) + 50 sur 5 s par cumul (x5) | 3 % PA | 2,5 s | 10 s | 30 s | 5 |
| 34 | **Bombe méca** | Mécanisme | Explosion de zone 20 m, ciblée au sol comme Blizzard | 220-280 feu, rayon 20 m | 10 % PA | 1 s | | 10 s | 5 |
| 34 | **Triple aspect** | Tireur d'élite | Cumule les 3 aspects | Les 3 aspects cumulés | | Instant | 15 s | 180 s | 1 |
| 36 | **Tir multiple** | Tireur d'élite | Toutes les cibles devant soi sur 20 m : 70 % des dégâts de l'arme + DoT | 70 % arme par cible + 80 sur 5 s | Arme, DoT 5 % PA | Instant | 5 s | 6 s | 4 |
| 38 | **Cri bestial** | Bestial | Ennemis : armure -15 % pendant 6 s + dégâts de zone 20 m + DoT légère 5 s | 150-180 + 80 sur 5 s, rayon 20 m, armure -15 % | 10 % PA, DoT 3 % PA | Instant | 6 s | 10 s | 4 |
| 42 | **Tir de précision** | Tireur d'élite | 140 % des dégâts de l'arme + saignement. Instantané via un talent Tireur d'élite | 140 % arme + 200 sur 5 s | Arme | 3 s | 5 s | 15 s | 4 |
| 44 | **Ours brun** | Commun | Niveau du perso. Sorts : Morsure (2 s), Cri d'ours (8 s) : provocation de masse 20 m + -20 % puissance d'attaque et armure de la cible 4 s | Stats d'un familier de chasseur du même niveau | Comme familier | 2 s | 10 s | 60 s (partagée) | 1 |
| 46 | **Tir bestial** | Bestial | 70 % des dégâts de l'arme + DoT cumulable 3 fois. Amélioré par les talents Bestial | 70 % arme + 60 sur 5 s par cumul (x3) | Arme | Instant | 5 s | 5 s | 3 |
| 48 | **Tir méca** | Mécanisme | 60 % des dégâts de l'arme + dégâts légers + 3 robots du niveau du perso autour de la cible. Sorts : mêlée, Électrocution (ralentit 20 %, cumulable 3 fois, 3 s) | 60 % arme + 80-100 + 3 robots à 35 % des stats d'un familier | Arme + 10 % PA | 2 s | 10 s | 20 s | 3 |
| 50 | **Appel animal** | Commun | Invoque Sanglier, Tigre, Ours brun, Dinosaure et Griffon (si appris), à 50 % de leurs stats | Chaque bête à 50 % de ses stats | Comme familier | Instant | 10 s | 300 s | 1 |
| 50 | **Balle de roche** | Commun | Chaque tir : 25 % de chance d'étourdir + dégâts x1,1 + DoT de terre cumulable 3 fois | Étourdissement 1 s (25 %), dégâts x1,1, 100 terre sur 5 s par cumul (x3) | DoT 5 % PA | Instant | 10 s | 30 s (partagée) | 3 |
| 52 | **Tir explosif** | Tireur d'élite | 100 % des dégâts sur la cible + bombe de 2 s qui explose en zone 20 m : dégâts légers + DoT de feu 5 s | 100 % arme + bombe 120-150 + 100 feu sur 5 s | Arme + 10 % PA, DoT 5 % PA | Instant | 2 s / 5 s | 10 s | 2 |
| 54 | **Dynamite** | Mécanisme | Zone d'explosion : 100 % des dégâts de l'arme sur toutes les cibles + DoT de feu 5 s | 100 % arme sur chaque cible + 100 feu sur 5 s | Arme, DoT 5 % PA | 2 s | 5 s | 30 s | 2 |
| 58 | **Ordre** | Bestial | Familiers enragés (taille x1,25, teinte rouge) : dégâts, hâte, puissance d'attaque et endurance x1,25 | Dégâts, hâte, PA et endurance des familiers x1,25 | | Instant | 20 s | 300 s | 1 |
| 60 | **Balle magique** | Commun | Cumule les effets des balles de feu, eau, givre et roche. Lancer une autre balle l'annule | Effets des 4 balles cumulés | | Instant | 10 s | 600 s | 1 |
| 60 | **Dinosaure** | Commun | Niveau du perso. Sorts : Arrachage (1,5 s) + saignement 5 s, Cri du dinosaure (10 s) : puissance d'attaque x1,25 pour l'invocation et les familiers pendant 10 s | Stats d'un familier de chasseur du même niveau | Comme familier | Instant | 10 s | 60 s (partagée) | 1 |

## Arbre de talents : Bestial

*Calqué sur l'arbre Maîtrise des bêtes du chasseur.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent chasseur |
|---|---|---|---|---|
| 1 (10) | **Endurance des bêtes** | 5 | PV des familiers et invocations +3 % par rang | Entraînement d'endurance |
| 1 (10) | **Instinct sauvage** | 5 | Chaque tir a 1 % de chance par rang d'augmenter la vitesse de tir de 30 % pendant 12 s | Aspect du faucon amélioré |
| 2 (15) | **Cuir épais** | 3 | Armure des familiers +10 % par rang | Peau épaisse |
| 2 (15) | **Meute** | 1 | +1 familier permanent, à 30 % des stats du familier principal | --- |
| 2 (15) | **Tir au contact** | 1 | Supprime la zone morte de 8 m : le joueur peut tirer au corps à corps | --- |
| 2 (15) | **Balle d'eau maîtrisée** | 1 | Balle d'eau a sa propre recharge de 15 s (hors recharge partagée) et sa DoT passe de 5 % à 10 % PA | --- |
| 3 (20) | **Fureur déchaînée** | 5 | Dégâts des familiers et invocations +1,5 % par rang | Fureur déchaînée |
| 3 (20) | **Tir bestial amélioré** | 2 | Tir bestial : +10 % d'arme et -1 s de recharge par rang (70 % / 5 s → 90 % / 3 s) | --- |
| 3 (20) | **Cri bestial amélioré** | 3 | Baisse d'armure de Cri bestial +3 % par rang (15 % → 24 %) | --- |
| 4 (25) | **Férocité** | 5 | Critique des familiers +2 % par rang | Férocité |
| 4 (25) | **Instinct partagé** | 3 | Durée des invocations de bêtes +2 s par rang (10 s → 16 s) | --- |
| 5 (30) | **Lien animal** | 2 | Le joueur et ses familiers récupèrent 1 % des PV max par rang toutes les 10 s | Lien spirituel |
| 5 (30) | **Intimidation** | 1 | Sort : le familier principal étourdit la cible 3 s, recharge 60 s | Intimidation |
| 5 (30) | **Discipline bestiale** | 2 | Recharge des invocations de bêtes -5 s par rang (60 s → 50 s) | Discipline bestiale |
| 6 (35) | **Frénésie** | 5 | Un critique d'un familier a 20 % de chance par rang d'augmenter sa vitesse d'attaque de 30 % pendant 8 s | Frénésie |
| 6 (35) | **Grande meute** | 1 | +1 familier permanent, à 30 % des stats. Nécessite Meute | --- |
| 6 (35) | **Combattant sauvage** | 3 | Dégâts de mêlée du Sniper +1 % par rang | --- |
| 7 (40) | **Invocation : Griffon** | 1 | Débloque le Griffon : Coup d'aile + saignement, Attraper (300 sur 10 s qui soigne le joueur, les invocations et les familiers) | Courroux bestial (talent ultime) |
| 7 (40) | **Ordre amélioré** | 2 | Recharge d'Ordre -60 s par rang (300 s → 180 s) | --- |

*Total : 51 points.*

## Arbre de talents : Tireur d'élite

*Calqué sur l'arbre Précision du chasseur.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent chasseur |
|---|---|---|---|---|
| 1 (10) | **Efficacité** | 5 | Coût en mana des tirs -2 % par rang | Efficacité |
| 1 (10) | **Marque améliorée** | 5 | Bonus de PA distance de Marque +3 % par rang | Marque du chasseur améliorée |
| 2 (15) | **Tirs létaux** | 5 | Chance de critique des tirs +1 % par rang | Tirs mortels |
| 2 (15) | **Balle de feu maîtrisée** | 1 | Balle de feu a sa propre recharge de 20 s (hors recharge partagée) et sa DoT passe de 5 % à 10 % PA | --- |
| 2 (15) | **Tir des arcanes amélioré** | 2 | Recharge de Tir des arcanes -0,5 s par rang (5 s → 4 s) | Tir des arcanes amélioré |
| 3 (20) | **Œil de faucon** | 3 | Portée des tirs +4 m par rang | Œil de faucon |
| 3 (20) | **Tir saignant amélioré** | 5 | Dégâts de la DoT de Tir saignant +5 % par rang | Morsure de serpent améliorée |
| 4 (25) | **Tirs dévastateurs** | 5 | Dégâts critiques des tirs +3 % par rang | Tirs mortels |
| 4 (25) | **Tireur solitaire** | 5 | Sans familier permanent, dégâts des tirs +4 % par rang (+20 % au max) | --- |
| 5 (30) | **Visée parfaite** | 1 | Tir de précision devient instantané | Visée |
| 5 (30) | **Barrage** | 3 | Dégâts de Tir multiple et Tir explosif +5 % par rang | Barrage |
| 5 (30) | **Tir de dispersion** | 1 | Sort : désoriente la cible 4 s, recharge 30 s | Flèche de dispersion |
| 6 (35) | **Spécialisation armes à feu** | 5 | Dégâts des tirs +1 % par rang | Spécialisation armes à distance |
| 6 (35) | **Triple aspect amélioré** | 2 | Recharge de Triple aspect -30 s par rang (180 s → 120 s) | --- |
| 7 (40) | **Tir d'élite** | 1 | Tir long, Tir de précision, Tir saignant et Tir des arcanes en un tir à 75 % (DoT à 100 %) + Concentré (hâte et PA x1,2 pendant 15 s). Incant. 4 s, recharge 300 s | Aura de précision (talent ultime) |
| 7 (40) | **Tir d'élite amélioré** | 2 | Recharge de Tir d'élite -30 s par rang (300 s → 240 s) | --- |

*Total : 51 points.*

## Arbre de talents : Mécanisme

*Calqué sur l'arbre Survie du chasseur, avec un thème ingénierie.*

| Palier (niv.) | Talent | Rangs | Effet | Équivalent chasseur |
|---|---|---|---|---|
| 1 (10) | **Pièges ingénieux** | 3 | Durée de Piège de glace +0,5 s par rang (1 s → 2,5 s) | Pièges ingénieux |
| 1 (10) | **Mécanique de précision** | 5 | Dégâts des invocations méca (tourelle, robots) +3 % par rang | --- |
| 2 (15) | **Piégeage** | 5 | Bombe méca et Dynamite ont 5 % de chance par rang d'immobiliser 4 s | Piégeage |
| 2 (15) | **Balle de givre maîtrisée** | 1 | Balle de givre a sa propre recharge de 15 s (hors recharge partagée) et sa DoT passe de 5 % à 10 % PA | --- |
| 2 (15) | **Survivant** | 5 | PV max +2 % par rang | Survivant |
| 3 (20) | **Mécanique avancée** | 3 | Recharge de Tourelle -10 s par rang (60 s → 30 s) | --- |
| 3 (20) | **Dissuasion** | 1 | Sort : esquive et parade +25 % pendant 10 s, recharge 5 min | Dissuasion |
| 3 (20) | **Canon renforcé** | 3 | Dégâts par tir du Canon à boulets +5 % par rang | --- |
| 4 (25) | **Mécafusil** | 1 | Sort : arme et invocations méca, hâte et dégâts x1,25 pendant 15 s, recharge 120 s | --- |
| 4 (25) | **Maîtrise des explosifs** | 3 | Dégâts de Bombe méca, Dynamite et Tir méca +5 % par rang | Maîtrise des pièges |
| 4 (25) | **Pied sûr** | 3 | Chance de toucher +1 % par rang | Pied sûr |
| 5 (30) | **Instinct de tueur** | 3 | Chance de critique +1 % par rang | Instinct de tueur |
| 5 (30) | **Robots améliorés** | 3 | Stats des robots de Tir méca +5 % par rang (35 % → 50 %) | --- |
| 5 (30) | **Contre-attaque** | 1 | Après une esquive, sort qui immobilise la cible 5 s, recharge 5 s | Contre-attaque |
| 6 (35) | **Réflexes éclair** | 5 | Agilité +2 % par rang | Réflexes éclair |
| 6 (35) | **Familier blindé** | 3 | Menace et armure du familier +10 % par rang | --- |
| 7 (40) | **Inventeur** | 1 | Robot 20 s : armure x2, incantations -1 s, recharges -50 %, endurance x1,5. Invoque 6 mini-robots (mêlée + Pincement électrique : DoT 90 sur 10 s cumulable 3 fois) et 1 tourelle à 50 %. Recharge 480 s | Piqûre de wyverne (talent ultime) |
| 7 (40) | **Inventeur amélioré** | 2 | Recharge d'Inventeur -90 s par rang (480 s → 300 s) | --- |

*Total : 51 points.*

# 4. Donjons

## Modes niveau 40 et 50

- Concerne les 13 donjons de moins de 40. Rien pour les donjons de niveau 40 et plus.
- Un PNJ à l'entrée (Gardien des épreuves) propose Normal, Niveau 40 ou Niveau 50. Monstres et boss remontés au niveau choisi (boss final = niveau choisi + 1), stats, dégâts des sorts, expérience et argent du niveau. Choix réservé au chef de groupe, verrouillé dès le premier monstre tué.
- Le PNJ donne une quête par mode : tuer le boss final. Une fois par personnage et par mode. Récompense : une pièce épique du set, au choix selon l'armure et la variante.
- Bots du groupe : partage de quête. Bots aléatoires : simulation, chance de valider chaque quête en atteignant 40 ou 50 et de recevoir la pièce.

## Sets épiques niveau 40 et niveau 50

*6 sets par niveau : tissu sorts, tissu soins, cuir agilité, maille agilité, maille intelligence, plaques force. 8 pièces par set, 96 pièces au total. Bonus de set en stats à 2, 3, 4 et 5 pièces.*

*Niveau 40 (ilvl 50, apparence T0) : Atours du Sombre-savoir, Vêtements de l'Aube claire, Armure de Crocsombre, Harnais de la Traque, Tenue du Tonnerre, Plates du Rempart. Niveau 50 (ilvl 60, apparence T0.5) : Atours de l'Abîme, Vêtements de la Lumière sereine, Armure du Silence, Harnais du Prédateur, Tenue de l'Ouragan, Plates de la Citadelle. Bonus : 2 pièces endurance, 3 pièces bonus de rôle, 4 pièces caractéristique principale, 5 pièces second bonus de rôle.*

| Donjon | Récompense |
|---|---|
| Les Mortemines | Mains |
| Cavernes des Lamentations | Poignets |
| Donjon d'Ombrecroc | Taille |
| Profondeurs de Brassenoire | Pieds |
| Gnomeregan | Épaules |
| Kraal de Tranchebauge | Jambes |
| Monastère : Cathédrale | Torse |
| Souilles de Tranchebauge | Tête |
| Gouffre de Ragefeu | Collier (hors set) |
| La Prison | Anneau (hors set) |
| Monastère : Cimetière | Cape (hors set) |
| Monastère : Bibliothèque | Bijou (hors set) |
| Monastère : Armurerie | Arme (hors set) |

## Boss élite rare

- Un boss élite rare par donjon, présent à 100 % dans les modes normal, 40 et 50. Stats x1,25 du boss final, sorts du boss final, apparence cohérente avec le donjon, patrouille avec 2 monstres du donjon.
- Butin : or de 50 pa (niveau le plus bas) à 15 po (niveau 60), monture à 10 % parmi toutes les montures vanilla, un seul épique aléatoire du monde au niveau du boss rare. Épiques de bas niveau à créer pour les niveaux où vanilla n'en a pas.

| Donjon | Boss final | Boss rare (nom proposé) | Apparence | Escorte |
|---|---|---|---|---|
| Gouffre de Ragefeu | Taragaman l'Affameur | Garde-flamme Zor'kath | Démon de la Lame ardente | 2 cultistes de la Lame ardente |
| Les Mortemines | Edwin VanCleef | Capitaine Grisebarbe | Pirate défias | 2 pirates défias |
| Cavernes des Lamentations | Mutanus le Dévoreur | Krazzak le Déviant | Raptor déviant géant | 2 druides du Croc |
| Donjon d'Ombrecroc | Archimage Arugal | Lune-Sanglante | Worgen alpha | 2 worgens |
| La Prison | Bazil Thredd | Le Geôlier déchu | Garde de Hurlevent corrompu | 2 prisonniers défias |
| Profondeurs de Brassenoire | Aku'mai | Matriarche Ssith'ra | Sirène naga | 2 nagas |
| Gnomeregan | Mekgénieur Thermojoncteur | Prototype XT-9 | Grand golem mécanique | 2 lépreux gnomes |
| Kraal de Tranchebauge | Charlga Trancheflanc | Seigneur de guerre Grogne-Épine | Huran géant | 2 hurans |
| Monastère : Cimetière | Mage de sang Thalnos | Le Croisé sans repos | Spectre de croisé | 2 esprits sans repos |
| Monastère : Bibliothèque | Arcaniste Doan | Archiviste Valmont | Mage écarlate | 2 adeptes écarlates |
| Monastère : Armurerie | Hérode | Maître d'armes Darnell | Champion écarlate géant | 2 gardes écarlates |
| Monastère : Cathédrale | Haute inquisitrice Blanchetête | Grand Inquisiteur Morvane | Inquisiteur en armure dorée | 2 chevaliers écarlates |
| Souilles de Tranchebauge | Amnennar le Porte-froid | Seigneur-squelette Ossegivre | Huran mort-vivant | 2 squelettes |

## Quêtes et expérience

- Quêtes de donjon existantes : expérience x2, récompenses passées en qualité rare (bleu) avec stats x1,5 au total (bonus général de +50 % inclus).
- 2 nouvelles quêtes par donjon, données par le PNJ à l'entrée, une seule fois par personnage : tuer le boss final, tuer 10 monstres du donjon. Récompenses : expérience (comme une quête de donjon x2) et or, plus un objet bleu adapté à la classe pour la quête du boss final.
- Boss de donjon : expérience x3.

## Butin général

- Chaque boss de donjon donne 2 objets garantis, de qualité rare (bleu) minimum. Boss de raid inchangés.
- Tous les objets du monde : stats, bonus (PS, PA, critique...), armure et dégâts des armes +50 %. Côté serveur, sans patch client (vider le cache du client).
- Compensation : PV et dégâts de tous les monstres du jeu x1,3.

## Mode mythique (M0 à M+10)

- Tous les donjons, monstres et boss au niveau 60. Proposé par le PNJ à l'entrée. Pas de chronomètre : finir un niveau débloque le suivant (meilleur niveau mémorisé par donjon).
- Monstres supplémentaires : clones placés à côté des monstres d'origine. Pour un multiplicateur non entier, chance de clone (x1,6 = 60 % de chance).
- Butin : objets hors set uniquement (les sets de tier restent en raid). Objet tiré d'un lot d'objets hors set existants, puis ilvl et stats ajustés automatiquement au niveau M+. Au-delà de l'ilvl 92, objets mythiques générés à partir d'objets de raid.

| Niveau | Nombre de monstres | PV et dégâts | ilvl du butin |
|---|---|---|---|
| M0 | x1,2 | 120 % | 65 |
| M+1 | x1,6 | 158 % | 70 |
| M+2 | x2,0 | 196 % | 74 |
| M+3 | x2,3 | 234 % | 79 |
| M+4 | x2,7 | 272 % | 83 |
| M+5 | x3,1 | 310 % | 88 |
| M+6 | x3,5 | 348 % | 92 |
| M+7 | x3,9 | 386 % | 97 |
| M+8 | x4,2 | 424 % | 101 |
| M+9 | x4,6 | 462 % | 106 |
| M+10 | x5,0 | 500 % | 110 |

# 5. Raids

- Tous les raids se font à 10 ou 20 joueurs, taille choisie à l'entrée. Boss ajustés à la taille du groupe.
- Sets de tier uniquement en raid.

| Taille | Boss normal | Boss final | Boss légendaire |
|---|---|---|---|
| 10 joueurs | 2 objets | 3 objets | 3 objets |
| 20 joueurs | 3 objets | 4 objets | 4 objets |

- Chaque raid a un boss légendaire qui apparaît 30 s après la mort du boss final. PV et dégâts x1,2 du boss final, sorts du 1er et du 2e boss du raid, apparence liée au raid.
- Chaque boss légendaire donne un fragment à chaque joueur présent, à 100 %. Chaque fragment ne s'obtient qu'une fois par personnage. Son butin pioche dans tout le butin du raid.

| Raid | Boss final | Sorts repris | Boss légendaire (nom proposé) | Apparence | Fragment |
|---|---|---|---|---|---|
| Zul'Gurub | Hakkar | Grande prêtresse Jeklik + Grand prêtre Venoxis | Jin'zakh, Avatar du Sang | Prêtre troll géant | Fragment du Sang d'Hakkar |
| Ruines d'Ahn'Qiraj | Ossirian | Kurinnaxx + Général Rajaxx | Zer'akh, Seigneur des Sables | Grand guerrier qiraji | Fragment des Sables d'Ossirian |
| Cœur du Magma | Ragnaros | Lucifron + Magmadar | Pyrion, Fils de Ragnaros | Seigneur du feu géant | Fragment du Cœur du Magma |
| Repaire d'Onyxia | Onyxia | Onyxia phases 1 et 3 + gardes onyxiens | Matriarche Noirflamme | Grand dragon noir | Fragment d'Onyxia |
| Repaire de l'Aile noire | Nefarian | Tranchetripe l'Indompté + Vaelastrasz | Chromatus l'Ultime | Dragon chromatique | Fragment de l'Aile noire |
| Temple d'Ahn'Qiraj | C'Thun | Le Prophète Skeram + Garde de bataille Sartura | Zhar'thul, Gardien du Vide | Anubisath géant | Fragment de l'Œil de C'Thun |
| Naxxramas | Kel'Thuzad | Anub'Rekhan + Grande veuve Faerlina | Mal'gorath la Liche | Liche géante | Fragment de la Nécropole |

## Arme légendaire (ilvl 120)

- Un PNJ fantôme à Hurlevent et à Orgrimmar donne la quête : rapporter les 7 fragments. Une arme légendaire par personnage.

*Chaque arme a un effet visuel permanent lié à son pouvoir et un modèle agrandi de 10 % (copie du modèle dans le patch client).*

*Valeurs approximatives, +50 % compris : arme à deux mains ≈ 165 dégâts par seconde, arme à une main ≈ 125, arme à distance ≈ 120, bâton ≈ 230 de puissance des sorts.*

| Rôle | Arme | Nom | Effet | Visuel |
|---|---|---|---|---|
| Tank | Épée 1M + bouclier | Rempart de l'Aube + Égide des Sept | Menace supplémentaire à chaque coup. Le bouclier absorbe 10 % des PV max quand le tank passe sous 50 % de vie, une fois par minute | Lumière dorée |
| DPS 2M | Épée à deux mains | Lame des Sept Fragments | 20 % de chance de déclencher une décharge d'ombre et de feu | Flammes d'ombre violettes et orange |
| DPS 2M | Hache à deux mains | Brise-Monde | 20 % de chance de frapper une seconde fois | Éclairs bleus |
| DPS 2M | Masse à deux mains | Marteau du Crépuscule | 20 % de chance d'étourdir et de faire une onde de choc en zone | Ombre violette |
| DPS 2 armes | Paire de dagues | Crocs Jumeaux du Néant | 20 % de chance de poser un poison d'ombre cumulable | Poison vert |
| DPS 2 armes | Paire d'épées | Lames de l'Éclipse | 20 % de chance d'augmenter la vitesse d'attaque de 30 % pendant 10 s | Éclairs bleus |
| DPS 2 armes | Paire de haches | Fendeuses de Rage | 20 % de chance de saignement cumulable | Lueur rouge sang |
| DPS 2 armes | Paire d'armes de pugilat | Griffes du Dévoreur | 20 % de chance de voler de la vie | Ombre violette |
| Distance | Fusil | Le Dernier Mot | 20 % de chance de tirer une balle explosive en zone | Flammes |
| Distance | Arc | Souffle des Sept Vents | 20 % de chance de tirer 3 flèches d'un coup | Vent glacé bleu clair |
| Distance | Arbalète | Carreau du Jugement | 20 % de chance d'infliger un gros tir perçant l'armure | Lumière blanche |
| Lanceurs de sorts | Bâton | Bâton des Sept Âmes | 20 % de chance que le prochain sort soit instantané et gratuit | Arcanes violet et bleu |
| Lanceurs de sorts | Dague + main gauche | Éclat d'Arcane + Orbe des Fragments | 20 % de chance de doubler les dégâts du prochain sort | Arcanes violet et bleu |
| Soigneurs | Bâton | Bâton de l'Aube éternelle | 20 % de chance qu'un soin rebondisse sur un allié blessé | Lumière dorée |
| Soigneurs | Masse 1M + main gauche | Marteau de la Lumière brisée + Lumen | 20 % de chance de rendre du mana et de poser un bouclier sur la cible soignée | Lumière dorée |

## Monde extérieur

- Tableaux de primes dans chaque ville et camp, générés automatiquement à partir des monstres et objets de la zone : 10 quêtes par zone (5 tuer, 4 récupérer, 1 élite). Faits aussi par les bots aléatoires.
- Un boss élite par zone, placé au milieu d'un camp ennemi, d'une grotte ou d'un château de la zone. Niveau max de la zone +2, calibré pour 3 joueurs. Sa quête donne 2 fois plus d'expérience et d'or que les autres quêtes de son niveau, plus un objet bleu adapté à la classe.
- Un boss élite rare par zone, en patrouille, avec une quête dédiée. Niveau max de la zone +3, calibré pour 3 à 5 joueurs, réapparition toutes les 1 à 2 h. Butin : or selon le niveau, un épique aléatoire du monde à son niveau, 5 % de chance d'avoir une monture.

## Métiers

- Les métiers de récolte et de fabrication donnent de l'expérience, uniquement quand l'action fait monter la compétence (environ la moitié de l'expérience d'un monstre du niveau du joueur).
- Nouvelles recettes bleues renforcées (stats x1,4 par rapport à un bleu normal du même niveau), apprises chez le maître de métier, pour les niveaux 10, 20, 30, 35, 40, 45, 50 et 55. 4 recettes par palier (une par rôle), soit 32 par métier. Demande un patch client.

| Métier | Recettes |
|---|---|
| Forge | Plaques et armes de mêlée |
| Travail du cuir | Cuir et maille |
| Couture | Tissu et sacs |
| Ingénierie | Fusils, lunettes et gadgets |
| Alchimie | Potions plus puissantes |
| Enchantement | Enchantements plus puissants |

# 6. Classement face aux classes vanilla (01/11)

*Remplacé par le classement du 24/11 dans Nouvelles_classes_et_soutiens.md (Fureur, Survie, Finesse et Discipline sont devenues des soutiens). Gardé pour l'historique. Base 1,0 = Paladin Vindicte vanilla. ★ = classes custom. ◆ = 4e spé des classes vanilla.*

| # | Classe | Spé | Type | Ratio |
|---|---|---|---|---|
| 1 | ★ Métamorphe | Druidique | Corps à corps | 1,78 |
| 2 | ★ Sniper | Tireur d'élite | Distance | 1,77 |
| 3 | ★ Nécromancien | Invocateur | Distance | 1,77 |
| 4 | ★ Sniper | Mécanisme | Distance | 1,77 |
| 5 | Guerrier | Fureur | Corps à corps | 1,75 |
| 6 | ★ Nécromancien | Malédiction | Distance | 1,75 |
| 7 | Guerrier | ◆ Berserker | Corps à corps | 1,74 |
| 8 | ★ Nécromancien | Magicien | Distance | 1,74 |
| 9 | ★ Sniper | Bestial | Corps à corps | 1,72 |
| 10 | Voleur | Combat | Corps à corps | 1,64 |
| 11 | Paladin | ◆ Soleil | Distance | 1,62 |
| 12 | Voleur | ◆ Fantôme | Corps à corps | 1,60 |
| 13 | Mage | Feu | Distance | 1,58 |
| 14 | Démoniste | Destruction | Distance | 1,58 |
| 15 | Guerrier | Armes | Corps à corps | 1,50 |
| 16 | Voleur | Assassinat | Corps à corps | 1,47 |
| 17 | Chasseur | Précision | Distance | 1,45 |
| 18 | Mage | Arcanes | Distance | 1,42 |
| 19 | Chasseur | Survie | Distance | 1,36 |
| 20 | Mage | Givre | Distance | 1,33 |
| 21 | Démoniste | Affliction | Distance | 1,33 |
| 22 | Voleur | Finesse | Corps à corps | 1,30 |
| 23 | Chasseur | Maîtrise des bêtes | Distance | 1,28 |
| 24 | Prêtre | Ombre | Distance | 1,22 |
| 25 | Démoniste | Démonologie | Distance | 1,20 |
| 26 | Chaman | Élémentaire | Distance | 1,19 |
| 27 | Chaman | Amélioration | Corps à corps | 1,17 |
| 28 | Paladin | Vindicte | Corps à corps | 1,05 |

Soigneurs : Métamorphe Totémique groupe 1,45, Mage ◆ Nature 1,40, Prêtre Sacré 1,35, Paladin Sacré 1,32, Prêtre ◆ Corrompu 1,30, Métamorphe Totémique une cible 1,29, Chaman Restauration 1,27, Chasseur ◆ Infirmier 1,25, Prêtre Discipline 1,12.

Tanks : Métamorphe Angélique 1,41, Chaman ◆ Ruines 1,32, Guerrier Protection 1,30, Démoniste ◆ Transfuge 1,25, Paladin Protection 1,05.

# 6 bis. 4e spécialisation des classes vanilla (validée le 01/11, codée)

*Demandé par Alexis le 01/11/2026. Chaque classe vanilla reçoit un 4e arbre de talents (4e onglet, le client 1.12 en affiche jusqu'à 5). Les 51 points se répartissent entre les 4 arbres. Le 1er talent de chaque nouvel arbre renforce aussi les 3 autres spés de la classe. Les sorts propres à la spé sont débloqués par talents, comme les sorts à 31 points de vanilla. Valeurs au rang max, niveau 60, mêmes règles de calcul que les classes custom. Code : classes/spe4.py.*

*En plus : Chaman jouable par les Nains (maître à Forgefer et au Val d'Est-Gel, totems donnés à la création), Paladin jouable par les Morts-vivants (maître à Fossoyeuse et à la Clairière de Tirisfal).*

| Classe | 4e spé | Rôle | Identité | 1er talent (profite aux 4 spés) |
|---|---|---|---|---|
| Paladin | Soleil | DPS distance | Trait de lumière, Feu sacré, Juger par la lumière à 30 m, Sceau du soleil | Lumière lointaine : Jugement, Marteau de la justice et Horion sacré à 30 m, Sceau du soleil |
| Guerrier | Berserker | DPS corps à corps | Fou de rage, Crachat de rage, Frappe folle | Instinct du berserker : Posture berserker au niveau 10, critique 6 % |
| Démoniste | Transfuge | Tank | Maille et bouclier, Cri démoniaque, Sol éradiqué, Absorption démoniaque | Armure démoniaque renforcée : effets +10 %, menace +25 %, maille et bouclier |
| Chaman | Ruines | Tank | Bouclier de terre, provocation, étourdissement de zone, Appel runique | Bouclier de terre : chaque coup reçu absorbé à 10 %, 5 charges |
| Mage | Nature | Soigneur | Sorts de Feu changés en soins, Biome, Bouclier de nature, Lien de vie | Cœur de la nature : les sorts de Feu deviennent des soins de Nature |
| Voleur | Fantôme | DPS corps à corps | Lames spectrales, DoT d'Ombre, fantômes temporaires, Forme spectrale | Lames spectrales : chaque coup +35 Ombre |
| Chasseur | Infirmier | Soigneur | Posture infirmier : chaque tir de distance devient un soin, Rafale | Postures de campagne : Posture furtive et Posture infirmier |
| Prêtre | Corrompu | Soigneur | Soins corrompus, Sangsue (les DoT soignent), rats qui soignent, démon à la mort | Corruption : apparence d'ombre verte, soins d'Ombre utilisables en Forme d'ombre |

## Paladin : Soleil

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Lumière lointaine** | 1 | Jugement, Marteau de la justice et Horion sacré portent à 30 m. Débloque le Sceau du soleil (profite aux 4 spés) |
| 1 | **Aube intérieure** | 5 | Dégâts et soins du Sacré +2 % par rang |
| 2 | **Résolution** | 5 | Recul des sorts du Sacré quand vous êtes frappé -14 % par rang |
| 2 | **Ferveur** | 5 | Critique des sorts du Sacré +1 % par rang |
| 3 | **Trait de lumière** | 1 | Sort (niveau 20) : 716-890 Sacré puis 268 Sacré en 12 s, incantation 6 s, 30 m. Rangs suivants chez le maître Paladin |
| 3 | **Clarté** | 5 | Coût en mana des sorts du Sacré -2 % par rang |
| 4 | **Trait ardent** | 2 | Dégâts de Trait de lumière +10 % par rang |
| 4 | **Brûlure persistante** | 2 | DoT de Trait de lumière +3 s et +15 % de dégâts par rang |
| 4 | **Trait rapide** | 3 | Incantation de Trait de lumière -0,5 s par rang (prérequis Trait de lumière) |
| 5 | **Feu sacré** | 1 | Sort (niveau 30) : Consécration posée au sol à 30 m (comme Blizzard), 8 m, 461 Sacré en 8 s (1,2 x Consécration), recharge 8 s |
| 5 | **Juger par la lumière** | 1 | Sort : DoT 852 Sacré en 18 s (comme Mot de l'ombre : Douleur), armure de la cible -10 % et toutes ses résistances magiques -20 %, un seul par cible |
| 6 | **Lumière brûlante** | 5 | Dégâts du Sacré +2 % par rang |
| 6 | **Zénith** | 3 | Feu sacré et Juger par la lumière +10 % par rang |
| 7 | **Appel du Soleil** | 1 | Ultime : 20 s, dégâts du Sacré +150 %, hâte des sorts et puissance des sorts x1,25, recharge 3 min |
| 7 | **Soleil prolongé** | 2 | Durée d'Appel du Soleil +2,5 s par rang |

*Pour tous les Paladins : Exorcisme et Colère divine touchent toutes les espèces. Sceau du soleil (30 s) : pas d'effet en mêlée ; le Jugement inflige les dégâts du Jugement d'Autorité +30 % et ne consomme pas le sceau ; incantation de Trait de lumière -0,5 s et recharge d'Exorcisme -5 s tant qu'il est actif. Bénédiction de puissance, des rois et de sagesse (et leurs versions supérieures) durent 60 min.*

## Guerrier : Berserker

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Instinct du berserker** | 1 | Apprend la Posture berserker dès le niveau 10 ; en Posture berserker, critique 6 % au lieu de 3 % (profite aux 4 spés) |
| 1 | **Sang chaud** | 5 | Dégâts physiques +1 % par rang |
| 2 | **Peau épaisse** | 5 | Armure +2 % par rang |
| 2 | **Hargne** | 3 | Vitesse d'attaque +1 % par rang |
| 3 | **Fureur aveugle** | 5 | Sous 50 % de vie : critique +2 % par rang |
| 3 | **Carnage** | 3 | Vos coups vous rendent 1 % des dégâts infligés par rang |
| 4 | **Endurci** | 3 | Sous 50 % de vie : dégâts subis -2 % par rang |
| 4 | **Tourbillon amélioré** | 3 | Dégâts de Tourbillon +10 % par rang |
| 5 | **Fou de rage** | 1 | Buff permanent : rage générée +10 %, critique +2 %, dégâts des coups critiques +20 % |
| 5 | **Soif de carnage** | 3 | Chaque coup critique rend 1 % des PV max par rang |
| 6 | **Crachat de rage** | 1 | Technique (niveau 35) : cône de 10 m, 120 % de l'arme + 150 Feu, ralentit de 30 % pendant 8 s, 25 rage, recharge 10 s |
| 6 | **Crachat de rage amélioré** | 3 | Dégâts de Crachat de rage +5 % par rang |
| 7 | **Frappe folle** | 1 | Ultime (niveau 40) : Frappe héroïque x1,5 instantanée (arme + 236) et saignement 300 en 20 s cumulable 2 fois, 10 rage, recharge 6 s |
| 7 | **Folie sanglante** | 2 | Saignement de Frappe folle +15 % par rang |

## Démoniste : Transfuge

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Armure démoniaque renforcée** | 5 | Effets d'Armure démoniaque +2 % par rang, menace +5 % par rang tant qu'elle est active, port de la maille et du bouclier (profite aux 4 spés) |
| 1 | **Pacte gangrené** | 5 | Endurance +4 % par rang |
| 2 | **Cri démoniaque** | 1 | Sort : provoque la cible 3 s, 20 m, recharge 10 s |
| 2 | **Malveillance** | 5 | Menace +10 % par rang |
| 3 | **Lien gangrené** | 1 | 10 % des dégâts du démon soignent le Démoniste |
| 3 | **Tolérance gangrenée** | 5 | Esquive +1 % par rang |
| 4 | **Lien gangrené amélioré** | 2 | Lien gangrené +5 % par rang (jusqu'à 20 %) |
| 4 | **Résistance démoniaque** | 3 | Toutes les résistances +10 par rang |
| 5 | **Incantation démoniaque** | 1 | Trait de l'ombre, Immolation, Corruption et Feu de l'âme instantanés ; dégâts -50 % (Trait de l'ombre), -25 % (Immolation, Corruption), -75 % (Feu de l'âme) |
| 5 | **Double armure** | 1 | Armure démoniaque cumulable 2 fois |
| 6 | **Sol éradiqué** | 1 | Sort (niveau 35) : Consécration d'Ombre autour du Démoniste, 384 Ombre en 8 s à 8 m, recharge 8 s |
| 6 | **Sol profané** | 3 | Sol éradiqué +10 % par rang |
| 7 | **Absorption démoniaque** | 1 | Ultime (niveau 40) : absorbe le démon ; 20 s de PV max, armure, résistances et dégâts x1,25, dégâts subis -10 %, recharge 3 min |
| 7 | **Absorption prolongée** | 2 | Durée d'Absorption démoniaque +2,5 s par rang |

## Chaman : Ruines

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Bouclier de terre** | 1 | Sort : 5 charges, 10 min, chaque coup reçu absorbe 10 % de ses dégâts et consomme une charge (profite aux 4 spés) |
| 1 | **Armure de pierre** | 5 | Armure +5 % par rang |
| 2 | **Défi tellurique** | 1 | Sort : provoque la cible 3 s, 20 m, recharge 10 s |
| 2 | **Rancune de la terre** | 5 | Menace +5 % par rang |
| 3 | **Peau de pierre améliorée** | 3 | Totem de peau de pierre +20 % par rang |
| 3 | **Économie totémique** | 5 | Coût des totems -10 % par rang |
| 4 | **Fracas de pierre** | 1 | Sort : étourdit 3 s les ennemis à 8 m autour du Chaman, recharge 30 s |
| 4 | **Charges terrestres** | 3 | Bouclier de terre +1 charge par rang (8) |
| 5 | **Chaîne tellurique** | 1 | Chaîne d'éclairs instantanée, dégâts -40 % |
| 5 | **Bouclier double** | 1 | Bouclier de terre et Bouclier de foudre actifs ensemble |
| 6 | **Granit** | 5 | Dégâts subis -1 % par rang |
| 7 | **Appel runique** | 1 | Ultime (niveau 40) : dégâts subis -30 % pendant 15 s, puis 800 PV en 10 s, recharge 3 min |
| 7 | **Runes durables** | 2 | Durée d'Appel runique +2,5 s par rang |

## Mage : Nature

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Cœur de la nature** | 1 | Les sorts de Feu deviennent des soins de Nature (voir tableau) ; reset de talents = retour au Feu |
| 1 | **Sève** | 5 | Soins +2 % par rang |
| 2 | **Armure de nature** | 1 | Sort : armure +20 % et puissance des soins +20 %, exclusif avec les autres armures de mage |
| 2 | **Pollen** | 5 | Critique des soins +1 % par rang |
| 3 | **Biome** | 1 | Sort (niveau 20) : comme Rénovation, 970 PV en 15 s au rang max, rangs suivants chez le maître Mage |
| 3 | **Biome luxuriant** | 5 | Biome +5 % par rang |
| 4 | **Écorce protectrice** | 1 | Vos soins augmentent l'armure de la cible de 10 % pendant 5 s |
| 4 | **Intelligence sylvestre** | 1 | Sur le Mage : Intelligence des arcanes x1,2 et autant d'Esprit |
| 4 | **Concentration naturelle** | 3 | Coût des soins -2 % par rang |
| 5 | **Bouclier de nature** | 1 | Sort (niveau 30) : comme Mot de pouvoir : Bouclier, 942 au rang max, Âme affaiblie 15 s |
| 5 | **Bouclier renforcé** | 3 | Bouclier de nature +10 % par rang |
| 6 | **Harmonie** | 5 | Soins +2 % par rang |
| 7 | **Lien de vie** | 1 | Ultime (niveau 40) : 5 min sur un allié unique, reçoit 10 % de chaque soin du Mage sur les autres |
| 7 | **Lien de vie amélioré** | 2 | Lien de vie +5 % par rang (20 %) |

| Sort de Feu | Devient | Équivalent Prêtre | Soin au rang max |
|---|---|---|---|
| Boule de feu | Boule de vie (3 s) | Soins supérieurs | 1966-2194 |
| Brûlure | Vif-éclat (1,5 s) | Soins rapides | 812-959 |
| Trait de feu | Trait de vie | (aucun) | 446-524, instantané, recharge 8 s |
| Choc de flammes | Floraison | Prière de soins | 1041-1099 à 8 m + 200 en 8 s |
| Explosion pyrotechnique | Explosion vitale | 1,3 x Soins supérieurs | 2560-2850 + 400 en 12 s |
| Vague explosive | Vague de vie | Nova sacrée | 400-460 à 10 m |

## Voleur : Fantôme

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Lames spectrales** | 1 | Sort : buff 30 min, chaque coup +35 Ombre, toutes armes (profite aux 4 spés) |
| 1 | **Froid du néant** | 5 | Dégâts d'Ombre +2 % par rang |
| 2 | **Entaille d'ombre** | 1 | Technique (niveau 15) : 60 % de l'arme + 360 Ombre en 12 s, 1 point de combo, 45 énergie |
| 2 | **Lames affûtées** | 5 | Lames spectrales +5 % par rang |
| 3 | **Spectre** | 1 | Technique (niveau 20) : un fantôme combat 15 s, recharge 2 min |
| 3 | **Murmure d'ombre** | 1 | Technique : DoT 852 Ombre en 18 s (comme Mot de l'ombre : Douleur), 20 m, 30 énergie |
| 3 | **Pas de l'ombre** | 3 | Esquive +1 % par rang |
| 4 | **Supplice** | 1 | Coup de grâce (niveau 25) : DoT d'Ombre 15 s, 400 à 800 selon les points de combo |
| 4 | **Hantise** | 3 | Entaille d'ombre, Murmure d'ombre et Supplice +10 % par rang |
| 5 | **Horde spectrale** | 1 | 3 fantômes pendant 12 s, recharge 2 min |
| 5 | **Pénombre** | 3 | Critique +1 % par rang contre les cibles qui ne vous attaquent pas |
| 6 | **Lien spectral** | 2 | Fantômes +3 s par rang |
| 6 | **Âme errante** | 5 | Dégâts subis -1 % par rang |
| 7 | **Forme spectrale** | 1 | Ultime (niveau 40) : 20 s, dégâts +30 %, Lames spectrales x2, recharge de Spectre remise à zéro, recharge 3 min |
| 7 | **Spectre durable** | 2 | Forme spectrale +2,5 s par rang |

## Chasseur : Infirmier

*Deux postures : Posture furtive (le Chasseur normal) et Posture infirmier, où chaque tir de distance est remplacé par sa version soin sur un allié (Tir automatique compris, munitions consommées). Un tir de soin rend 120 % des dégâts du tir d'origine, PA distance comprise. La Posture infirmier a sa propre barre d'action.*

| Tir de dégâts | Tir de soin | Soin |
|---|---|---|
| Tir automatique | Tir de soin | 120 % des dégâts de l'arme |
| Tir des arcanes | Tir revigorant | 220 + 20 % PA distance |
| Morsure du serpent | Morsure apaisante | 670 + 10 % PA distance en 15 s |
| Tir multiple | Tir de soin multiple | 120 % de (arme + 150) sur la cible et 2 alliés |
| Salve | Salve de soins | 100 PV par seconde pendant 6 s, zone de 8 m |
| Visée | Visée salvatrice | 120 % de (arme + 600) |

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Postures de campagne** | 1 | Posture furtive et Posture infirmier (profite aux 4 spés) |
| 1 | **Puissance de campagne** | 5 | PA distance +2 % par rang |
| 2 | **Trousse de campagne** | 5 | Soins +2 % par rang |
| 2 | **Main sûre** | 3 | Critique des soins +2 % par rang |
| 3 | **Munitions bénies** | 5 | Coût en mana des tirs -2 % par rang |
| 3 | **Familier infirmier** | 1 | Le familier soigne l'allié le plus blessé toutes les 6 s |
| 4 | **Bandage de combat** | 1 | Technique : 450 PV en 9 s à 20 m, recharge 10 s |
| 4 | **Triage** | 3 | Tirs de soin +5 % par rang sur les cibles sous 50 % de vie |
| 5 | **Fusée de soin** | 1 | 320 + 10 % PA distance sur la cible et les alliés à 8 m, recharge 8 s |
| 5 | **Cadence de campagne** | 3 | Vitesse de tir +4 % par rang |
| 6 | **Vocation** | 5 | Intelligence +3 % par rang |
| 7 | **Rafale** | 1 | Ultime (niveau 40) : 3 Tirs multiples d'un coup sur tout le monde à 20 m, soins ou dégâts selon la posture, recharge 3 min |
| 7 | **Rafale améliorée** | 2 | Recharge de Rafale -30 s par rang |

## Prêtre : Corrompu

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | **Corruption** | 1 | Apparence d'ombre verte ; les soins deviennent corrompus (mêmes valeurs, école d'Ombre, utilisables en Forme d'ombre) (profite aux 4 spés) |
| 1 | **Ombre vivifiante** | 5 | Soins +2 % par rang |
| 2 | **Méditation sombre** | 3 | 5 % de régénération de mana en incantation par rang |
| 2 | **Bouclier corrompu** | 3 | Mot de pouvoir : Bouclier +5 % par rang |
| 3 | **Rats affamés** | 1 | Sort (niveau 20) : 2 rats 10 s à 20 % d'un familier, leurs dégâts soignent les alliés blessés à 20 m, recharge 1 min |
| 3 | **Agilité noire** | 5 | Coût des soins -2 % par rang |
| 4 | **Volonté de fer** | 5 | Critique des soins +1 % par rang |
| 4 | **Peste noire** | 3 | Dégâts d'Ombre +2 % par rang |
| 5 | **Sangsue** | 1 | Les DoT soignent l'allié le plus blessé à 20 m de 20 % de leurs dégâts |
| 5 | **Rats durables** | 1 | Rats +5 s |
| 6 | **Sangsue améliorée** | 2 | Sangsue +5 % par rang (30 %) |
| 6 | **Esprit de corruption** | 1 | Comme Esprit de rédemption, mais en démon |
| 7 | **Nuée de rats** | 1 | Ultime (niveau 40) : 5 rats 15 s, 100 % de leurs dégâts soignent tous les alliés à 20 m, recharge 3 min |
| 7 | **Rats enragés** | 2 | Soins des rats +15 % par rang |

# 7. Points ouverts

- Druidique : environ 1,85 en full intelligence, limite haute de l'objectif. Gardé tel quel, à vérifier en jeu.
- Toutes les classes : validation des valeurs chiffrées en jeu.

# 8. Suivi du projet (état au 01/11, voir PASSATION.md pour l'état actuel)

| # | Étape | Qui | Statut | Notes |
|---|---|---|---|---|
| 1 | Conception des sorts : Nécromancien, Métamorphe, Sniper | Alexis + Claude | Fait | Équilibrage par spé fait |
| 1b | Réduction finale des classes custom face aux classes vanilla | Alexis + Claude | Fait | Verrous Nécromancien + nerfs Métamorphe et Sniper. 7 spés DPS entre 1,72 et 1,78 |
| 2 | Détail chiffré de chaque sort | Alexis + Claude | Proposé | À valider et ajuster en jeu |
| 3 | Talents des 3 classes (9 arbres) | Alexis + Claude | Fait | 9 arbres de 51 points (Invocateur 50) |
| 3b | Système de 3 onglets de spé pour toutes les classes (2e onglet niv. 20, 3e niv. 30, chez le maître de classe) | Claude (prépa) / Alexis (test) | En test | Serveur (3 jeux de talents et barres) + interface. Changement : sorts Spécialisation 1/2/3 (appris au déblocage, onglet Général), 5 s d'incantation hors combat. .spe N lance le même sort |
| 4 | Installation SPP Classics V2 (CMaNGOS + playerbots) en 1.12 | Alexis | Fait | Client 1.12.1 (CD) dans C:\wow, WoW_tweaked.exe, caméra 50, compte alexis MJ 3 |
| 4b | Jeu en français | Claude | Fait | Textes serveur (SQL), noms et descriptions des sorts et lieux (patch-3.MPQ). Interface : patch-4 refusé par le client 1.12, à refaire en addon |
| 4c | Étape 1 : réglages globaux | Claude | Fait | Monstres x1,3 (mangosd.conf), objets et bonus +50 %, quêtes de donjon XP x2 et récompenses bleues, boss XP x3 + 2 bleus garantis |
| 4d | Compilation du serveur sur GitHub (sangreal59740-commits/wow-serveur) | Claude | Fait | Sources figées sur le build SPP du 11/10/2026, Windows via GitHub Actions |
| 4e | Addons : PetitesBarres (barres de nom), CadresPlus (valeurs vie/mana, cadres déplaçables) | Claude | Fait | /barres 0.5, Maj + glisser, /cadres reset |
| 5 | Partie test avec bots partant du niveau 1 | Alexis | À faire | |
| 5b | Modes de donjon niveau 40 / 50 (13 donjons, 26 quêtes, 156 épiques, 12 sets) | Claude (prépa) / Alexis (test) | En test | Module serveur donjons + SQL + ItemSet.dbc. Position des PNJ à vérifier |
| 5c | Boss élite rares de donjon | Claude (prépa) / Alexis (test) | À faire | |
| 5d | Mode mythique M0 à M+10 | Claude (prépa) / Alexis (test) | À faire | |
| 5e | Raids 10 / 20 joueurs, boss légendaires, fragments et arme légendaire | Claude (prépa) / Alexis (test) | À faire | |
| 6 | Patch client (DBC classes, création de perso, sorts, talents, icônes) | Claude (prépa) / Alexis (test) | En test | Sorts, onglets du grimoire, 9 arbres de talents (160 talents), tenues et création |
| 7 | Serveur : classes, stats, équipement, entraîneurs, sorts | Claude (prépa) / Alexis (test) | En test | Sorts des 3 classes (spell_template), 16 maîtres de classe + maîtres druides convertis, sorts de départ et barres. Généré par custom/classes/gen_sorts.py |
| 8 | Système de points d'invocation, multi-familiers et IA des invocations | Claude (prépa) / Alexis (test) | En test | Module serveur classes : points d'invocation (1 à 4 + talents), armée, Annihilation, Trait de la mort, Maléfice. Invocations = gardiens (pas de barre de familier) |
| 9 | Bots : classes custom jouées par les bots, druide exclu | Claude | En test | Nécromancien (Humain, Mort-vivant, Troll), Sniper (Nain, Orc), Métamorphe (Elfe de la nuit, Gnome, Tauren, Troll). Talents par arbre imposé (module classes, table custom_bot_arbre) |
| 10 | Système de vagues de bots : 5 vagues de 275 bots niveau 1 (137 Alliance / 138 Horde), spé imposée par bot | Claude (prépa) / Alexis (test) | En test | .bots vague (créer), .bots info, .bots supprimer N (au redémarrage). 5 vagues : 1 375 bots, 300 tanks, 240 soigneurs, 835 DPS |
| 11 | Tests en jeu et équilibrage | Alexis + Claude | À faire | |
| 12 | Graphismes : distance d'affichage, écran large, ReShade, DXVK | Alexis | En cours | Échelle de l'interface réglée, caméra 50 |
| 13 | Graphismes : patchs textures et modèles HD | Alexis + Claude | À faire | Vérifier la compatibilité avec les classes custom |
| 14 | Contenu : quêtes, PNJ et décor dans les zones existantes | Claude (prépa) / Alexis (test) | À faire | Tableaux de primes, boss élite de zone |
| 16 | Contenu : objets et butin (boss, monstres, quêtes) | Claude (prépa) / Alexis (test) | En cours | Étape 1 faite |
| 17 | Contenu : nouvelles recettes de métiers + XP des métiers | Claude (prépa) / Alexis (test) | À faire | Patch client + SQL |
| 18 | Multijoueur : accès pour un ami (Tailscale / ZeroTier) | Alexis | À faire | |
| 19 | IA des bots pour les classes custom | Claude | En test | Rotation simple dans le module classes : invocations, buffs, DoT, sorts de dégâts, soins du Métamorphe |
| 20 | 4e spé des 8 classes vanilla + Nain chaman, Mort-vivant paladin | Alexis + Claude | En test | Arbres validés le 01/11 et codés (spe4.py + module). Bots : 4e spé imposée par les vagues |
| 21 | Races retirées : guerrier (Elfe de la nuit, Troll, Mort-vivant), voleur (Humain, Nain), prêtre (Nain), chasseur (Troll) | Alexis + Claude | En test | Mort-vivant nécromancien ajouté (maîtres à Fossoyeuse et Clairière de Tirisfal) |
