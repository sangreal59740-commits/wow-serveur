**WoW Classic local : nouvelles classes, rôle soutien et groupes de 6**

Décisions d'Alexis du 23/11/2026 · en conception

# Décisions

- **Groupes de donjon à 6** : raid de 6 autorisé dans les donjons à 5 (le client 1.12 ne gère pas un groupe classique de 6), donjons recalibrés pour 6, affichage façon groupe pour les raids de 6, bots capables de former des raids de 6. Composition type : 1 tank, 1 soigneur, 1 soutien, 3 DPS.
- **Nouveau rôle : soutien.** Chaque classe aura 4 spés.
- **Spés transformées en soutien** : Prêtre Discipline, Chasseur Survie, Guerrier Fureur, Voleur Finesse.
- **4e spé soutien ajoutée** : Nécromancien, Métamorphe, Sniper, Fossoyeur (Passeur).
- **3 nouvelles classes** (IDs 12, 13, 14 : essai technique de la classe 12 à faire de nuit, quand Alexis le dit) :

| Classe | Races | Ressource | Spé 1 | Spé 2 | Spé 3 | Spé 4 |
|---|---|---|---|---|---|---|
| Tisserand de vie | Elfe de la nuit, Troll, Tauren | Mana | Trame (soin) | Lien (soutien) | Fil tranchant (DPS distance) | Moire (DPS cac, orientée mort) |
| Fossoyeur | Humain, Gnome, Mort-vivant | Mana, énergie en Posture du profanateur | Profanateur (DPS cac) | Requiem (DPS distance) | Charnier (DPS familier) | Passeur (soutien) |
| Martyr | Nain, Humain, Orc, Troll | Énergie, et sa vie pour les sorts de sang | Bastion (tank) | Saignée (DPS cac) | Offrande (soin) | Hémophage (DPS PvP, drain de vie) |

# Tableau des classes après refonte

| Classe | Spé 1 | Spé 2 | Spé 3 | Spé 4 |
|---|---|---|---|---|
| Guerrier | Armes (DPS cac) | Fureur → **soutien** | Protection (tank) | Berserker (DPS cac) |
| Paladin | Sacré (soin) | Protection (tank) | Vindicte (DPS cac) | Soleil (DPS distance) |
| Chasseur | Maîtrise des bêtes (DPS distance) | Précision (DPS distance) | Survie → **soutien** | Infirmier (soin) |
| Voleur | Assassinat (DPS cac) | Combat (DPS cac) | Finesse → **soutien** | Fantôme (DPS cac) |
| Prêtre | Discipline → **soutien** | Sacré (soin) | Ombre (DPS distance) | Corrompu (soin) |
| Chaman | Élémentaire (DPS distance) | Amélioration (DPS cac) | Restauration (soin) | Ruines (tank) |
| Mage | Arcanes | Feu | Givre (DPS distance) | Nature (soin) |
| Démoniste | Affliction | Démonologie | Destruction (DPS distance) | Transfuge (tank) |
| Nécromancien | Invocateur | Malédiction | Magicien (DPS) | **Nécropole** (tank) |
| Métamorphe | Totémique (soin) | Druidique (DPS cac) | Angélique (tank) | **Soutien** (à concevoir) |
| Sniper | Tireur d'élite | Bestial | Mécanisme (DPS) | **Soutien** (à concevoir) |
| Tisserand de vie | Trame (soin) | Lien (**soutien**) | Fil tranchant (DPS distance) | Moire (DPS cac, mort) |
| Fossoyeur | Profanateur (DPS cac) | Requiem (DPS distance) | Charnier (DPS familier) | Passeur (**soutien**) |
| Martyr | Bastion (tank) | Saignée (DPS cac) | Offrande (soin) | Hémophage (DPS PvP drain de vie) |

Soutiens : 9 (Fureur, Survie, Finesse, Discipline, Nécromancien, Métamorphe, Sniper, Lien, Passeur).

Les 4es spés des classes vanilla (Soleil, Berserker, Transfuge, Ruines, Nature, Fantôme, Infirmier, Corrompu) ont déjà leurs sorts, codés dans classes/spe4.py.

# Tisserand de vie (conception terminée)

Tisse des fils de vie : les noue sur ses alliés pour soigner et renforcer, les rend tranchants pour blesser, ou mortels pour les tuer à petit feu. Stats : copie du prêtre. Armure : tissu. Armes : bâton, dague, masse 1M, baguette.

**Fils** : certains sorts posent des Fils (cumulables 5 fois). Sur un allié : +2 % de soins reçus par Fil. Sur un ennemi : renforcent Trancher les fils.

**Fils mortels (Moire)** : DoT Ombre de 30 toutes les 3 s pendant 15 s, cumulable 5 fois, chaque nouveau Fil relance la durée (50 dégâts / s à 5 Fils).

## Sorts (valeurs au niveau 60)

| Niv | Sort | Spé | Effet | Incant. / Rech. |
|---|---|---|---|---|
| 1 | Toucher vital | Trame | Soin 750-850, pose 1 Fil | 2 s |
| 1 | Trait de fil | Fil tranchant | 300-340 Nature, pose 1 Fil | 2 s |
| 1 | Coup de fuseau | Moire | Arme +40, pose 1 Fil mortel | Instant |
| 2 | Fil de vie | Trame | 900 en 15 s ; si la cible est à fond, saute sur l'allié le plus blessé (3 sauts) | Instant |
| 2 | Trancher les fils | Fil tranchant | Consomme les Fils : 400 + 150 par Fil, x2 sous 25 % de vie | Instant / 8 s |
| 2 | Serrer le nœud | Moire | 6 s : les Fils mortels de la cible font leurs dégâts 2 fois plus vite (même total) | Instant / 12 s |
| 4 | Fil de vigueur | Commun | Buff d'une cible 60 min (comme Robustesse) : critique +1 % (niv. 4) à +6 % (niv. 60) | Instant |
| 4 | Entrave de fils | Commun | Immobilise 4 s | Instant / 20 s |
| 6 | Fil d'épines | Fil tranchant | DoT 500 en 10 s | Instant |
| 6 | Linceul | Moire | Bouclier de 500 sur soi, 15 s | Instant / 30 s |
| 8 | Toile protectrice | Lien | Bouclier de 650 ; à sa fin, soin de 400 en 10 s | Instant / 6 s |
| 10 | Lien de force | Lien | Un allié lié 30 min : dégâts et hâte +5 % | Instant |
| 12 | Raccommodage | Trame | Soin instantané 400-450 | Instant / 6 s |
| 12 | Fil noir | Moire | Arme +80, pose 2 Fils mortels | Instant / 6 s |
| 14 | Lacération | Fil tranchant | 220-250 Nature + saignement 150 en 5 s | Instant / 6 s |
| 14 | Fil tendu | Moire | Tire le Tisserand jusqu'à un ennemi entre 8 et 25 m | Instant / 20 s |
| 16 | Résurrection | Commun | 35 % PV et mana, hors combat | 4 s |
| 18 | Fil d'entrelacs | Lien | 450-500 Nature ; l'allié sous Lien de force gagne hâte +10 % pendant 6 s | Instant / 8 s |
| 20 | Navette | Trame | Soin rebondissant sur 3 alliés : 600 / 450 / 300 | 2,5 s |
| 20 | Nœud coulant | Moire | Étourdit 3 s si la cible a 3 Fils mortels ou plus | Instant / 30 s |
| 22 | Fils tranchants | Fil tranchant | Canalisé : 4 x 160 | 3 s / 10 s |
| 24 | Cocon | Lien | Dégâts subis par la cible -40 % pendant 6 s | Instant / 1 min |
| 26 | Démêler | Commun | Retire 1 magie, 1 poison, 1 maladie | Instant |
| 28 | Toile | Fil tranchant | Zone au sol 8 m : 100 / s pendant 6 s + ralentissement 30 % | Instant / 10 s |
| 28 | Toile funèbre | Moire | Pose 1 Fil mortel à tous les ennemis à 8 m | Instant / 10 s |
| 30 | Métier à tisser | Trame | Au sol : 60 PV / s aux alliés à 20 m pendant 10 s | Instant / 30 s |
| 32 | Fil d'Ariane | Commun | Tire le Tisserand jusqu'à un allié à 30 m | Instant / 30 s |
| 34 | Don de trame | Lien | Rend 15 % de mana au Tisserand et à un allié en 5 s | Instant / 5 min |
| 36 | Pelote | Fil tranchant | 620-700, pose 1 Fil | 3 s |
| 36 | Récolte | Moire | Soigne de 5 % des PV par Fil mortel sur la cible, sans les retirer | Instant / 30 s |
| 40 | Grande trame | Trame | Soin 1 800-2 000, +10 % par Fil sur la cible | 3 s |
| 42 | Fil d'Atropos | Moire | Cible sous 25 % de vie : ses Fils mortels font +100 % pendant 8 s | Instant / 20 s |
| 44 | Liens partagés | Lien | 10 s : dégâts subis par le groupe répartis entre tous | Instant / 2 min |
| 46 | Ressoudure | Trame | 500 en 10 s sur tout le groupe | 2 s / 20 s |
| 48 | Fil du destin | Lien | Le prochain coup mortel laisse la cible à 1 PV et la soigne de 20 % | Instant / 10 min |
| 50 | Tempête de fils | Fil tranchant | 500-560 aux ennemis à 10 m de la cible | 2 s / 15 s |
| 50 | Contagion | Moire | Copie les Fils mortels de la cible sur 2 ennemis proches | Instant / 15 s |
| 52 | Rapiéçage | Commun | Canalisé : rend 30 % du mana en 8 s | 8 s / 3 min |

## Arbre Trame (soin) : mélange prêtre Sacré et druide Restauration, 51 points (validé)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Doigts agiles | 5 | Incantation de Toucher vital -0,1 s par rang |
| 1 | Fil subtil | 5 | Menace des soins -4 % par rang |
| 2 | Fil de vie amélioré | 3 | Fil de vie +5 % par rang |
| 2 | Concentration | 5 | Recul des soins -14 % par rang |
| 2 | Trame serrée | 2 | Bonus des Fils sur un allié +1 % par rang |
| 3 | Reflet | 3 | 5 % de régénération de mana en incantation par rang |
| 3 | Navette améliorée | 3 | Navette +5 % par rang |
| 3 | Raccommodage rapide | 2 | Recharge de Raccommodage -1,5 s par rang |
| 4 | Fil conducteur | 1 | Sort : la cible reçoit 20 % de tous les soins faits sur le groupe pendant 20 s, recharge 2 min |
| 4 | Maîtrise des fils | 5 | Critique des soins +1 % par rang |
| 4 | Métier renforcé | 1 | Métier à tisser +20 % et +4 s |
| 5 | Recousu | 1 | Sort : consomme le Fil de vie de la cible et la soigne de 12 s de ce soin, recharge 15 s |
| 5 | Fil d'urgence | 3 | Critique de Toucher vital +10 % par rang |
| 5 | Trame de groupe | 2 | Ressoudure +15 % par rang |
| 6 | Don de la trame | 5 | Soins +2 % par rang |
| 6 | Grande trame rapide | 2 | Incantation de Grande trame -0,25 s par rang |
| 7 | Tapisserie de vie | 1 | Ultime : 20 s, chaque soin pose 1 Fil, soins +30 %, coût -50 %, recharge 5 min |
| 7 | Tapisserie prolongée | 2 | Durée +2,5 s par rang |

## Arbre Lien (soutien) : mélange prêtre Discipline et paladin, 51 points (validé, revu le 25/11 : Fil d'entrelacs et Trame du destin)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Toile renforcée | 5 | Toile protectrice +5 % par rang |
| 1 | Esprit lucide | 5 | Mana max +2 % par rang |
| 2 | Lien de force amélioré | 3 | Lien de force +1 % par rang (5 → 8 %) |
| 2 | Entrelacs affûté | 2 | Fil d'entrelacs : dégâts +10 % et recharge -1 s par rang |
| 2 | Inébranlable | 5 | Résistance aux étourdissements et à la peur +3 % par rang |
| 3 | Cocon amélioré | 2 | Cocon -5 % de dégâts en plus par rang (40 → 50 %) |
| 3 | Don renforcé | 3 | Don de trame +3 % de mana par rang |
| 3 | Infusion de trame | 1 | Sort : cible +20 % dégâts et soins, coût -20 %, 15 s, recharge 3 min |
| 4 | Liens partagés améliorés | 2 | Durée +2,5 s par rang |
| 4 | Méditation | 3 | 5 % de régénération de mana en incantation par rang |
| 4 | Vigilance | 5 | Alliés sous Toile protectrice : dégâts subis -1 % par rang |
| 5 | Double lien | 1 | Lien de force sur 2 alliés |
| 5 | Fil réparateur | 3 | Soin de fin de Toile protectrice +10 % par rang |
| 5 | Destin tissé | 2 | Recharge de Fil du destin -2 min par rang |
| 6 | Aura de trame | 1 | Aura : groupe à 30 m, dégâts +3 %, dégâts subis -3 % |
| 6 | Fil d'acier | 5 | Toile protectrice et Cocon : armure de la cible +4 % par rang |
| 7 | Trame du destin | 1 | Ultime : 20 s, le groupe est relié à la cible : hâte +10 % ; Écho : 15 % des dégâts du groupe sur la cible rejoués en Nature (comptés pour le Tisserand) ; chaque sort du Tisserand frappe la cible pour 300 Nature et pose 1 Fil sur l'allié le plus blessé ; à la fin, Rupture : 30 % du total de l'Écho à la cible et aux ennemis à 8 m, et le groupe est soigné du même montant (réparti) ; recharge 5 min |
| 7 | Trame prolongée | 2 | Par rang : durée +2,5 s, Écho +2,5 % (15 → 20 %) |

## Arbre Fil tranchant (DPS distance) : mélange démoniste Affliction et mage, 51 points (validé)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Doigts vifs | 5 | Incantation de Trait de fil -0,1 s par rang |
| 1 | Fil acéré | 5 | Critique des sorts Fil tranchant +1 % par rang |
| 2 | Fil d'épines amélioré | 3 | Fil d'épines +5 % par rang |
| 2 | Bobine | 5 | Trait de fil et Pelote : 4 % de chances par rang de poser 2 Fils |
| 2 | Trancher amélioré | 2 | Recharge de Trancher les fils -1 s par rang |
| 3 | Lacération profonde | 3 | Saignement de Lacération +15 % par rang |
| 3 | Toile collante | 2 | Ralentissement de Toile +10 % par rang (30 → 50 %) |
| 3 | Bâillon de fil | 1 | Sort : interrompt et réduit au silence 3 s, recharge 45 s |
| 4 | Tension | 5 | Dégâts contre une cible à 3 Fils ou plus +2 % par rang |
| 4 | Mana filé | 3 | Critiques des sorts : rendent 10 % de leur coût par rang |
| 4 | Fils tranchants améliorés | 2 | Fils tranchants : +1 coup par rang (4 → 6) |
| 5 | Garrot | 1 | Sort : 900 en 12 s, pose 1 Fil toutes les 4 s |
| 5 | Pelote rapide | 2 | Incantation de Pelote -0,25 s par rang |
| 5 | Coupe nette | 2 | Critique de Trancher les fils +15 % par rang |
| 6 | Fil d'argent | 5 | Dégâts des sorts +2 % par rang |
| 6 | Tempête améliorée | 2 | Recharge de Tempête de fils -2,5 s par rang |
| 7 | Lame de trame | 1 | Ultime : 20 s, chaque sort pose 2 Fils, Trancher les fils sans recharge, dégâts +15 %, recharge 5 min |
| 7 | Lame de trame prolongée | 2 | Durée +2,5 s par rang |

## Arbre Moire (DPS cac, orientée mort) : mélange voleur Assassinat et démoniste Affliction, 51 points (validé)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Fuseau affûté | 5 | Critique des coups +1 % par rang |
| 1 | Fil empoisonné | 5 | Dégâts des Fils mortels +3 % par rang |
| 2 | Linceul épais | 3 | Linceul +10 % par rang |
| 2 | Double maille | 5 | Coup de fuseau : 4 % de chances par rang de poser 2 Fils |
| 2 | Nœud rapide | 2 | Recharge de Serrer le nœud -2 s par rang (12 → 8 s) |
| 3 | Pas spectral | 2 | Esquive +2 % par rang |
| 3 | Fil tendu amélioré | 2 | Recharge de Fil tendu -5 s par rang (20 → 10 s) |
| 3 | Bouche cousue | 1 | Sort : interrompt et réduit au silence 2 s, recharge 20 s |
| 4 | Agonie | 5 | Dégâts des coups contre une cible à 3 Fils ou plus +2 % par rang |
| 4 | Toile funèbre rapide | 3 | Recharge de Toile funèbre -2 s par rang (10 → 4 s) |
| 4 | Fil vampirique | 2 | Les Fils mortels soignent le Tisserand de 10 % de leurs dégâts par rang |
| 5 | Refus du trépas | 1 | Un coup mortel laisse à 1 PV, puis dégâts subis -80 % pendant 3 s ; une fois toutes les 5 min |
| 5 | Nœud coulant amélioré | 2 | Étourdissement de Nœud coulant +0,5 s par rang (3 → 4 s) |
| 5 | Récolte abondante | 3 | Récolte +1 % de PV par Fil par rang (5 → 8 %) |
| 6 | Ombre de la Moire | 5 | Dégâts Ombre +2 % par rang |
| 6 | Atropos implacable | 2 | Seuil de Fil d'Atropos +5 % par rang (25 → 35 %) |
| 7 | Dernière maille | 1 | Ultime : 20 s, chaque coup pose 2 Fils, Fils cumulables jusqu'à 10, dégâts des Fils +20 %, recharge 5 min |
| 7 | Dernière maille prolongée | 2 | Durée +2,5 s par rang |

# Fossoyeur (sorts et arbres validés, codés le 25/11)

Creuse les tombes, profane les corps, réveille les morts. Armure : cuir. Armes : bâton, arme d'hast (la pelle), dague, masse 1M et 2M. Profanateur et Charnier jouent agilité ; Requiem et Passeur jouent intelligence.

**Mécaniques**
- **Posture du profanateur** : passe la barre de mana en énergie et donne les points de combo (comme le druide en félin). Sorts à mana bloqués dans la posture.
- **Malédictions d'arme** (Profanateur) : l'arme est imprégnée 30 min, comme les poisons du voleur ; chaque coup a une chance de maudire la cible. Une seule à la fois.
- **Fantômes** (Passeur) : un fantôme se lie à un allié pendant 1 min. Un seul fantôme par allié, 3 actifs au maximum.
- **Sorts du Requiem à 70 %** de base pour tout le monde : le Charnier et le Passeur les utilisent à 70 % (pour le Charnier, le chien comble le DPS).
- **Verrou des spés** (premier talent de chaque arbre, 5 rangs, disponible au niveau 10) :
  - Voix du requiem : sorts du Requiem +8,6 % par rang (70 → 100 %), sombredogue et fantômes interdits.
  - Pacte du charnier : débloque le sombredogue (rang 1 : apprend Invocation du sombredogue), fantômes interdits ; dégâts et PV du sombredogue +4 % par rang.
  - Pacte du passeur : débloque les fantômes (rang 1 : apprend Âme ardente et Âme féroce), sombredogue interdit ; effets des fantômes +5 % par rang.
  - Sans le pacte, sombredogue et fantômes sont inutilisables même si les sorts sont appris. Prendre les deux pactes ne sert à rien.
- **Profanateur** : Maîtrise de la pelle donne l'avantage à l'arme d'hast.

## Commun

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 4 | Voile de tombe | Camouflage, vitesse -30 % | Instant / 10 s |
| 8 | Bouclier d'âme | Bouclier de 700 sur soi ou un allié, 30 s | Instant / 30 s |
| 16 | Exhumation | Résurrection : 35 % PV et mana, hors combat | 4 s |
| 20 | Poussière de tombe | Désoriente 4 s | Instant / 30 s |
| 40 | Enterré vivant | S'enterre 6 s : immunisé, rend 20 % des PV, aucune action possible | Instant / 5 min |

## Profanateur (DPS cac, énergie, arme à 2 mains, agilité)

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 1 | Posture du profanateur | Énergie et points de combo, puissance d'attaque +10 % | Instant |
| 1 | Coup de pelle | Arme +60, 1 point de combo (40 énergie) | Instant |
| 2 | Malédiction de pourriture | Arme maudite : 30 % par coup, DoT Ombre 300 en 12 s, cumulable 5 fois | Instant |
| 6 | Mise en bière | Coup de grâce : 200 + 220 par point de combo (35 énergie) | Instant |
| 10 | Malédiction d'entrave | Arme maudite : 20 % par coup, ralentit de 50 % pendant 10 s | Instant |
| 14 | Coup de manche | Interrompt et réduit au silence 2 s (25 énergie) | Instant / 10 s |
| 18 | Sortie de terre | Depuis le camouflage : arme +250 %, 2 points de combo, étourdit 2 s (60 énergie) | Instant |
| 22 | Malédiction d'épuisement | Arme maudite : 20 % par coup, vitesse d'attaque et d'incantation -20 % pendant 10 s | Instant |
| 28 | Tourbillon de pelle | Ennemis à 8 m : arme +40, 1 point de combo (50 énergie) | Instant / 10 s |
| 36 | Profanation | Arme +100, +30 % par malédiction sur la cible (40 énergie) | Instant / 10 s |

## Requiem (DPS distance, mana, étourdissements et hébétements, style mage Feu)

Valeurs à 100 % (talent Voix du requiem au maximum) ; de base 70 %.

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 1 | Pierre tombale | 700-800 Nature | 3,5 s |
| 2 | Éclat d'os | 250-290 Nature + hébétement 6 s (vitesse -50 %) | Instant / 8 s |
| 6 | Glas | 300-340 Nature + 400 Ombre en 12 s | 2 s |
| 12 | Chute de stèle | 200-230 Nature + étourdit 3 s | Instant / 30 s |
| 20 | Éboulement | Zone de 8 m : 480-540 Nature + hébétement 6 s | 3 s |
| 28 | Onde de terre | Cône de 10 m : 300-340 Nature + étourdit 2 s | Instant / 30 s |
| 36 | Pluie de pierres | Canalisé, zone de 8 m : 8 x 180 Nature + hébétement | 8 s |
| 44 | Chant du requiem | 1 500-1 700 Nature + étourdit 2 s | 6 s / 30 s |

## Charnier (DPS familier, mana, agilité)

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 10 | Invocation du sombredogue | Talent Pacte du charnier : sombredogue acolyte, familier permanent comme chez le chasseur | 10 s |
| 12 | Drain de chair | Canalisé : draine 400 PV en 5 s, le sombredogue est soigné du double | 5 s |
| 14 | Curée | Le sombredogue mord : 300-340 | Instant / 6 s |
| 16 | Relever l'acolyte | Ressuscite le sombredogue à 50 % | 6 s |
| 20 | Festin de cadavre | Le sombredogue dévore un cadavre à 10 m : soin 30 % de ses PV, vitesse d'attaque +20 % pendant 15 s | Instant / 30 s |
| 22 | Drain de force | Canalisé : force et agilité de la cible -10 %, dégâts du sombredogue +20 % pendant 20 s | 3 s / 20 s |
| 24 | Drain de célérité | Canalisé : cible ralentie de 30 %, vitesse d'attaque du sombredogue +20 % pendant 20 s | 3 s / 20 s |
| 30 | Nuée de rats zombies | 6 rats zombies pendant 15 s, morsures : ralentissement 10 % cumulable | Instant / 3 min |
| 34 | Drain de moelle | Canalisé : armure de la cible -15 %, armure du sombredogue +30 % pendant 20 s | 3 s / 20 s |
| 40 | Partage des chairs | 10 s : 30 % des dégâts subis vont au sombredogue | Instant / 1 min |

## Passeur (soutien, mana)

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 10 | Âme ardente | Talent Pacte du passeur. Fantôme : hâte +10 % | Instant |
| 10 | Âme féroce | Talent Pacte du passeur. Fantôme : critique +5 % | Instant |
| 12 | Âme bienveillante | Fantôme : PV max +10 %, rend 1 % des PV toutes les 2 s | Instant |
| 18 | Âme sereine | Fantôme : rend 2 % du mana toutes les 5 s | Instant |
| 26 | Âme gardienne | Fantôme : dégâts subis -10 % | Instant |
| 32 | Âme vengeresse | Fantôme : frappe la cible de l'allié, 80 Ombre toutes les 2 s | Instant |
| 38 | Cortège | 15 s : les fantômes actifs profitent à tout le groupe | Instant / 3 min |
| 44 | Passage | L'allié devient intangible 3 s : immunisé aux dégâts physiques | Instant / 2 min |
| 50 | Libération | Les fantômes explosent : chacun soigne son allié de 15 % de ses PV, puis disparaît | Instant / 30 s |

## Arbre Profanateur (DPS cac, énergie, arme à 2 mains), 51 points (validé le 24/11)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Maîtrise de la pelle | 5 | Critique +1 % par rang avec une arme d'hast (la pelle), +0,5 % avec une autre arme à 2 mains |
| 1 | Pelleteur | 5 | Esquive +1 % par rang |
| 2 | Coup de pelle amélioré | 3 | Coût de Coup de pelle -3 énergie par rang |
| 2 | Pourriture tenace | 3 | Chance des malédictions d'arme +3 % par rang |
| 2 | Poigne du fossoyeur | 2 | Silence de Coup de manche +0,5 s par rang |
| 3 | Mise en bière améliorée | 3 | Mise en bière +5 % par rang |
| 3 | Terre ancienne | 5 | Dégâts avec arme à 2 mains +1 % par rang |
| 3 | Remblai | 2 | Ralentissement de Voile de tombe réduit de 15 % par rang (-30 % → 0) |
| 4 | Fosse commune | 1 | Sort : 15 s, chaque malédiction posée se propage à un ennemi à 8 m, recharge 2 min |
| 4 | Pelletée funèbre | 5 | 4 % par rang de gagner un point de combo de plus |
| 4 | Sortie de terre améliorée | 2 | Étourdissement +0,5 s par rang |
| 5 | Profanation améliorée | 3 | Bonus par malédiction +5 % par rang (30 → 45 %) |
| 5 | Tourbillon amélioré | 2 | Recharge de Tourbillon de pelle -2 s par rang |
| 5 | Fièvre des tombes | 3 | Vitesse d'attaque +2 % par rang |
| 6 | Énergie macabre | 3 | Chaque critique rend 1 énergie par rang |
| 6 | Malédictions jumelles | 1 | Deux malédictions d'arme actives en même temps |
| 7 | Danse macabre | 1 | Ultime : 20 s, énergie +50 % plus vite, dégâts +20 %, recharge 5 min |
| 7 | Danse prolongée | 2 | Durée +2,5 s par rang |

## Arbre Requiem (DPS distance), 51 points (validé le 24/11)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Voix du requiem | 5 | Verrou : sorts du Requiem +8,6 % par rang, sans sombredogue ni fantômes |
| 1 | Pierre polie | 5 | Incantation de Pierre tombale -0,1 s par rang |
| 2 | Éclat d'os amélioré | 3 | Hébétement +1 s par rang |
| 2 | Poids de la terre | 2 | Les critiques hébètent 4 s (50 % par rang) |
| 2 | Concentration funèbre | 3 | Recul des sorts -23 % par rang |
| 3 | Glas amélioré | 3 | Partie Ombre de Glas +10 % par rang |
| 3 | Écho du glas | 2 | Incantation de Glas -0,25 s par rang |
| 3 | Terre fertile | 5 | Critique des sorts du Requiem +1 % par rang |
| 4 | Fissure | 1 | Sort : ligne de 20 m, 400 Nature et hébétement, recharge 15 s |
| 4 | Gravats | 5 | Les critiques laissent 8 % par rang de leurs dégâts en plus, en 4 s |
| 4 | Onde de terre améliorée | 2 | Portée de l'Onde +2 m par rang |
| 5 | Pluie de pierres améliorée | 2 | Pluie de pierres +10 % par rang |
| 5 | Acharnement | 3 | Dégâts +4 % par rang contre les cibles étourdies ou hébétées |
| 5 | Économie des tombes | 3 | Coût des sorts -3 % par rang |
| 6 | Requiem éternel | 3 | Incantation de Chant du requiem -1 s par rang |
| 6 | Écrasement | 1 | Pierre tombale : critique +15 % sur les cibles étourdies ou hébétées |
| 7 | Tombeau ouvert | 1 | Sort instantané : 2 000-2 300 Nature dans une zone de 10 m, étourdit 3 s ; une faille reste 8 s (200 Nature par seconde, hébète), recharge 3 min |
| 7 | Faille profonde | 2 | Par rang : faille +2 s, dégâts de la faille +15 %, recharge de Tombeau ouvert -30 s |

## Arbre Charnier (DPS familier), 51 points (validé le 24/11)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Pacte du charnier | 5 | Verrou : débloque le sombredogue, ses dégâts et PV +4 % par rang |
| 1 | Peau de goule | 5 | Armure du sombredogue +10 % par rang |
| 2 | Curée améliorée | 3 | Curée +10 % par rang |
| 2 | Drains rapides | 2 | Canalisation des drains de force, de célérité et de moelle -0,5 s par rang |
| 2 | Faim insatiable | 3 | Drain de chair +5 % par rang |
| 3 | Lien de la meute | 5 | Vitesse d'attaque du sombredogue +3 % par rang |
| 3 | Résurrection rapide | 2 | Incantation de Relever l'acolyte -2 s par rang |
| 3 | Festin prolongé | 3 | Festin de cadavre +5 s par rang |
| 4 | Frénésie du dogue | 1 | Sort : 15 s, sombredogue +30 % de dégâts et +20 % de vitesse d'attaque, recharge 2 min |
| 4 | Crocs d'os | 5 | Critique du sombredogue +2 % par rang |
| 4 | Rapport de force | 2 | Drain de force +5 % d'effet par rang |
| 5 | Meute nombreuse | 2 | Nuée de rats zombies : 2 rats de plus par rang (6 → 10) |
| 5 | Os renforcés | 3 | Sombredogue : PV +5 % et critique +1 % par rang |
| 5 | Charogne | 3 | Quand le sombredogue tue, le Fossoyeur regagne 2 % de mana par rang |
| 6 | Dressage macabre | 3 | Dégâts du sombredogue +5 % par rang |
| 6 | Hurlement | 1 | Sort : les ennemis à 10 m du sombredogue fuient 3 s, recharge 1 min |
| 7 | Alpha des morts | 1 | Ultime : 20 s, le sombredogue devient Molosse d'os : +50 % de dégâts, chaque coup touche tous les ennemis à 8 m, recharge 5 min |
| 7 | Alpha prolongé | 2 | Durée +2,5 s par rang |

## Arbre Passeur (soutien), 51 points (validé le 24/11)

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Pacte du passeur | 5 | Verrou : débloque les fantômes, leurs effets +5 % par rang |
| 1 | Veille funèbre | 5 | Menace générée -4 % par rang |
| 2 | Bouclier d'âme amélioré | 3 | Bouclier d'âme +10 % par rang |
| 2 | Liens durables | 2 | Durée des fantômes +30 s par rang (1 → 2 min) |
| 2 | Voix douce | 3 | Coût des âmes -10 % par rang |
| 3 | Âme bienveillante améliorée | 3 | Effet +10 % par rang |
| 3 | Âme sereine améliorée | 2 | Effet +25 % par rang |
| 3 | Passeur aguerri | 5 | Intelligence +2 % par rang |
| 4 | Garde du passeur | 1 | Sort : 8 s, l'allié subit 30 % de dégâts en moins, recharge 1 min |
| 4 | Âmes rapides | 2 | Les âmes ne déclenchent plus le temps de recharge global (rang 2) |
| 4 | Âme gardienne améliorée | 5 | -1 % de dégâts subis de plus par rang |
| 5 | Cortège prolongé | 2 | Cortège +5 s par rang |
| 5 | Âme vengeresse améliorée | 3 | Effet +15 % par rang |
| 5 | Procession | 1 | 4 fantômes actifs au lieu de 3 |
| 5 | Bouclier partagé | 2 | 20 % par rang de l'absorption de Bouclier d'âme protège aussi le Fossoyeur |
| 6 | Libération améliorée | 3 | Soin de Libération +5 % par rang |
| 6 | Passage amélioré | 1 | Passage dure 2 s de plus et rend 10 % des PV |
| 7 | Légion des trépassés | 1 | Ultime : 20 s, les fantômes actifs gardent leur effet et frappent la cible de leur allié (150 Ombre par seconde, chaque coup rend 1 % de mana au Passeur) ; à la fin chacun explose sur sa cible (500 Ombre aux ennemis à 8 m) et pose Âme maudite (comme Mot de l'ombre : Douleur, environ 850 Ombre en 18 s), une par fantôme, cumulables ; recharge 5 min |
| 7 | Légion prolongée | 2 | Par rang : durée +2,5 s, recharge -30 s |

# Martyr (sorts et arbres validés le 24/11, codés le 25/11)

Combat avec son énergie et paie ses plus grands sorts avec sa propre vie. Armure : maille, plaques au niveau 40. Armes : haches, masses et épées à 1 ou 2 mains, bouclier. Stats : copie du guerrier. Races : Nain, Humain, Orc, Troll.

**Mécaniques**
- **Énergie** : barre de 100, +10 par seconde (comme le voleur). Les sorts courants coûtent de l'énergie.
- **Sorts de sang** (en gras) : coûtent de l'énergie et un petit % des PV max ; leur effet grandit avec les PV max. Ils ne peuvent pas tuer le Martyr (impossible à lancer sans assez de vie).
- **Ferveur** : chaque sort à énergie (attaques et soins) donne 1 charge, 5 au maximum. Un sort de sang consomme toute la Ferveur : +20 % d'effet par charge.
- **Spés** : Bastion (tank), Saignée (DPS cac), Offrande (soin), Hémophage (DPS PvP, drain de vie).

## Commun

| Niv | Sort | Effet | Coût / Rech. |
|---|---|---|---|
| 1 | Frappe de sang | Arme +50 | 40 énergie |
| 4 | Serment de sang | Buff de groupe 5 min : endurance +5 % | 20 énergie |
| 10 | Transfusion | Draine 300 PV | 30 énergie / 12 s |
| 20 | Charge sanglante | Charge de 8 à 25 m, étourdit 1 s | 15 énergie / 15 s |
| 30 | **Pacte de sang** | 15 s : énergie +50 % plus vite | 5 % PV / 3 min |
| 40 | Dernier sacrifice | Passif : un coup mortel laisse à 1 PV et soigne le groupe de 15 %, une fois toutes les 10 min | Passif |

## Bastion (tank)

| Niv | Sort | Effet | Coût / Rech. |
|---|---|---|---|
| 1 | Coup de bouclier sanglant | Arme +40, menace élevée | 35 énergie |
| 2 | Défi du sang | Provocation 3 s | 10 énergie / 10 s |
| 8 | Peau de sang | Buff 30 min : armure +15 % | 0 |
| 12 | Plaie partagée | Ennemis à 8 m : 150 dégâts, menace élevée, +20 % de dégâts par Ferveur (sans la consommer) | 40 énergie / 6 s |
| 18 | **Caillot** | Bouclier de 10 % des PV max, +20 % par Ferveur | 20 énergie + 3 % PV / 20 s |
| 26 | Parade sanglante | Parade +30 % pendant 8 s | 25 énergie / 30 s |
| 34 | **Coagulation** | Dégâts subis -30 % pendant 10 s | 20 énergie + 5 % PV / 2 min |
| 42 | **Cri du martyr** | Provocation de zone 10 m, 6 s | 30 énergie + 3 % PV / 3 min |
| 50 | **Mur de chair** | PV max +30 % pendant 20 s, rend 30 % de PV | 5 % PV / 5 min |

## Saignée (DPS cac)

| Niv | Sort | Effet | Coût / Rech. |
|---|---|---|---|
| 1 | Entaille | Arme +60, saignement de 200 en 10 s | 40 énergie |
| 2 | Soif de sang | Passif : dégâts +1 % par tranche de 2 % de PV manquants (jusqu'à +25 %) | Passif |
| 6 | **Hachoir** | Arme +80, +20 % par Ferveur | 20 énergie + 2 % PV / 6 s |
| 12 | Tourbillon de sang | Ennemis à 8 m : arme +30 | 50 énergie / 10 s |
| 18 | **Frénésie écarlate** | Hâte +20 % pendant 15 s | 5 % PV / 2 min |
| 24 | Exécution | Cible sous 20 % : arme +200 % | 30 énergie / 6 s |
| 30 | Coup du désespoir | Dégâts doublés si le Martyr est sous 35 % de PV | 35 énergie / 10 s |
| 38 | **Hémorragie** | Saignement de 900 en 15 s, +20 % par Ferveur | 20 énergie + 3 % PV / 10 s |
| 46 | Festin de lames | 30 % des dégâts des 3 prochains coups rendus en PV | 25 énergie / 30 s |

## Offrande (soin)

Don de sang, Transfusion de vie et Sang partagé donnent chacun 1 Ferveur.

| Niv | Sort | Effet | Coût / Incant. / Rech. |
|---|---|---|---|
| 1 | Don de sang | Soin de 600-700 | 40 énergie, 1,5 s |
| 2 | Transfusion de vie | 900 en 12 s | 30 énergie, instant |
| 8 | Sang partagé | Soin rebondissant sur 3 alliés : 500 / 375 / 250 | 50 énergie, 2 s |
| 14 | Sacrifice | 10 s : 50 % des dégâts subis par un allié vont sur le Martyr | 20 énergie, instant / 1 min |
| 16 | Dernier souffle | Résurrection : 35 % PV et mana, hors combat | 0, 4 s |
| 20 | Communion | Draine 150 PV à chaque ennemi à 10 m et répartit le total sur le groupe | 40 énergie, instant / 15 s |
| 28 | **Fontaine de sang** | Au sol : 60 PV par seconde aux alliés à 20 m pendant 10 s, +20 % par Ferveur | 30 énergie + 4 % PV, instant / 30 s |
| 36 | **Grand sacrifice** | Soin de 2 000-2 300, +20 % par Ferveur | 30 énergie + 6 % PV, 2,5 s / 10 s |
| 44 | Sang béni | Sur un allié, 5 min : chaque soin qu'il reçoit soigne aussi le Martyr de 20 % | 20 énergie, instant |

## Hémophage (DPS PvP, drain de vie)

| Niv | Sort | Effet | Coût / Incant. / Rech. |
|---|---|---|---|
| 1 | Morsure | Draine 200 PV | 40 énergie, instant |
| 2 | Sangsue | Draine 600 PV en 15 s | 30 énergie, instant |
| 8 | Siphon | Canalisé : draine 5 x 120 PV | 50 énergie, 5 s |
| 12 | Horreur sanglante | Horreur 3 s | 25 énergie, instant / 45 s |
| 18 | **Marque du sang** | 15 s : 20 % des dégâts subis par la cible soignent le Martyr, +20 % par Ferveur | 20 énergie + 3 % PV, instant / 30 s |
| 24 | Sang figé | Ralentit de 50 % pendant 8 s | 20 énergie, instant |
| 30 | Purge de sang | Retire 2 effets magiques de la cible | 30 énergie, instant / 10 s |
| 38 | **Anémie** | Soins reçus par la cible -50 % pendant 10 s | 20 énergie + 3 % PV, instant / 15 s |
| 46 | **Festin sanglant** | Draine 300 PV à chaque ennemi à 10 m, +20 % par Ferveur | 30 énergie + 5 % PV, instant / 30 s |

## Arbre Bastion (tank), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Peau épaisse | 5 | Armure +2 % par rang |
| 1 | Sang tenace | 5 | PV max +2 % par rang |
| 2 | Caillot amélioré | 3 | Caillot +10 % par rang |
| 2 | Défi assuré | 2 | Recharge de Défi du sang -2 s par rang |
| 2 | Plaie amplifiée | 3 | Menace de Plaie partagée +10 % par rang |
| 3 | Sang provocant | 5 | Menace de toutes ses attaques +3 % par rang |
| 3 | Sang bouillonnant | 3 | Coût de Coup de bouclier sanglant -3 énergie par rang |
| 3 | Ferveur du gardien | 2 | Chaque coup reçu : 10 % de chances par rang de donner 1 Ferveur |
| 4 | Rempart vivant | 1 | Sort : 15 s, chaque coup reçu rend 5 énergie, recharge 1 min |
| 4 | Coagulation améliorée | 2 | Recharge de Coagulation -30 s par rang |
| 4 | Endurance du martyr | 5 | Endurance +1 % par rang |
| 5 | Riposte sanglante | 3 | Après une esquive, une parade ou un blocage : prochain Coup de bouclier sanglant +10 % par rang |
| 5 | Cri amélioré | 2 | Recharge de Cri du martyr -30 s par rang |
| 5 | Plaie sanglante | 3 | Plaie partagée laisse un saignement de 50 par rang en 6 s |
| 6 | Chair indestructible | 3 | Dégâts subis -1 % par rang |
| 6 | Caillot réflexe | 1 | Sous 25 % de PV, un Caillot gratuit se forme, une fois par minute |
| 7 | Forteresse de sang | 1 | Ultime : 20 s, PV max +20 %, dégâts subis -20 %, soins reçus +20 %, chaque coup reçu donne 1 Ferveur, sorts de sang sans coût en PV, recharge 5 min |
| 7 | Sang riche | 2 | Résistance à toutes les magies +25 par rang, Peau de sang +2 % d'armure par rang (15 → 19 %) |

## Arbre Saignée (DPS cac), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Lame affûtée | 5 | Critique +1 % par rang |
| 1 | Soif accrue | 5 | Plafond de Soif de sang +2 % par rang (25 → 35 %) |
| 2 | Entaille profonde | 3 | Saignement d'Entaille +15 % par rang |
| 2 | Hachoir amélioré | 2 | Recharge de Hachoir -1 s par rang |
| 2 | Cœur battant | 3 | Régénération d'énergie +5 % par rang |
| 3 | Maîtrise des armes à 2 mains | 5 | Dégâts avec arme à 2 mains +1 % par rang |
| 3 | Tourbillon amélioré | 2 | Recharge de Tourbillon de sang -2 s par rang |
| 3 | Exécution améliorée | 3 | Coût d'Exécution -5 énergie par rang |
| 4 | Fureur du sang | 1 | Sort : les 3 prochains coups sont critiques, coût 3 % PV, recharge 1 min |
| 4 | Hémorragie améliorée | 2 | Hémorragie +10 % par rang |
| 4 | Instinct de survie | 5 | Sous 35 % de PV : dégâts subis -2 % par rang |
| 5 | Frénésie prolongée | 2 | Frénésie écarlate +5 s par rang |
| 5 | Désespoir | 3 | Seuil de Coup du désespoir +5 % par rang (35 → 50 %) |
| 5 | Ferveur sanglante | 3 | Critiques : 15 % de chances par rang de donner 1 Ferveur de plus |
| 6 | Lames ébréchées | 3 | Attaques automatiques : 10 % de chances par rang de poser un saignement léger (40 en 10 s), cumulable 5 fois |
| 6 | Festin prolongé | 1 | Festin de lames dure 5 coups au lieu de 3 |
| 7 | Sang caillé | 1 | Ultime, sort : DoT de 20 s, 2 fois les dégâts de Mot de l'ombre : Douleur (environ 1 700 au niveau 60), consomme la Ferveur (+20 % par charge), armure de la cible -10 % ; 30 énergie + 4 % PV, recharge 1 min |
| 7 | Sang critique | 2 | Toucher et critique +2 % par rang |

## Arbre Offrande (soin), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Mains vives | 5 | Incantation de Don de sang -0,1 s par rang |
| 1 | Sang calme | 5 | Menace des soins -4 % par rang |
| 2 | Transfusion améliorée | 3 | Transfusion de vie +5 % par rang |
| 2 | Sang pur | 2 | Énergie max +10 par rang |
| 2 | Sacrifice renforcé | 3 | Dégâts transférés par Sacrifice -10 % par rang |
| 3 | Vigueur du martyr | 5 | Endurance +2 % par rang |
| 3 | Sang partagé amélioré | 3 | Sang partagé +5 % par rang |
| 3 | Communion élargie | 2 | Rayon de Communion +5 m par rang |
| 4 | Don ultime | 1 | Sort : soin instantané de 30 % des PV max de la cible, coût 8 % PV, recharge 2 min |
| 4 | Fontaine améliorée | 2 | Fontaine de sang +2 s par rang |
| 4 | Grâce sanglante | 5 | Critique des soins +1 % par rang |
| 5 | Grand sacrifice rapide | 2 | Incantation de Grand sacrifice -0,25 s par rang |
| 5 | Sang béni amélioré | 3 | Sang béni +5 % par rang (20 → 35 %) |
| 5 | Cœur généreux | 3 | Soins +2 % par rang |
| 6 | Ferveur bienveillante | 3 | Soins critiques : 33 % de chances par rang de donner 1 Ferveur de plus |
| 6 | Vie offerte | 1 | Dernier sacrifice : recharge 5 min au lieu de 10, soin de 25 % au lieu de 15 % |
| 7 | Saint martyr | 1 | Ultime : 20 s, chaque soin soigne aussi tout le groupe de 20 % de sa valeur, sorts de sang sans coût en PV, recharge 5 min |
| 7 | Saint martyr prolongé | 2 | Par rang : durée +2,5 s, soin partagé +5 % (20 → 30 %) |

## Arbre Hémophage (DPS PvP, drain de vie), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Crocs aiguisés | 5 | Drains +2 % par rang |
| 1 | Sang froid | 5 | Résistance aux étourdissements +2 % par rang |
| 2 | Morsure profonde | 3 | Morsure +5 % par rang |
| 2 | Sangsue tenace | 2 | Sangsue : 50 % de chances par rang de résister à la dissipation |
| 2 | Siphon stable | 3 | Recul de Siphon -23 % par rang |
| 3 | Horreur prolongée | 2 | Horreur sanglante +0,5 s par rang |
| 3 | Sang figé amélioré | 3 | Ralentissement de Sang figé +5 % par rang (50 → 65 %) |
| 3 | Soif inextinguible | 5 | Les drains soignent 3 % de plus par rang |
| 4 | Étreinte du sang | 1 | Sort : immobilise 3 s et draine 400 PV, 20 énergie, recharge 30 s |
| 4 | Purge améliorée | 2 | Recharge de Purge de sang -3 s par rang |
| 4 | Prédateur | 5 | Dégâts +2 % par rang contre les cibles sous 50 % de PV |
| 5 | Marque profonde | 3 | Marque du sang +5 % par rang |
| 5 | Anémie prolongée | 2 | Anémie +2 s par rang |
| 5 | Veines ouvertes | 3 | Critique des drains +2 % par rang |
| 6 | Résilience du sang | 3 | Durée des contrôles subis -5 % par rang |
| 6 | Festin étendu | 1 | Rayon de Festin sanglant 10 → 15 m |
| 7 | Seigneur du sang | 1 | Ultime : 30 s, camouflage pendant toute la durée (il ne saute pas en attaquant), vitesse 130 %, drains +50 % et chacun donne 1 Ferveur, soins reçus par la cible -25 %, critique +10 %, recharge 5 min |
| 7 | Seigneur prolongé | 2 | Critique de Seigneur du sang +10 % par rang (jusqu'à +30 %) |


# Règle des soutiens (25/11)

Tout buff, effet ou sort lancé sur un allié s'applique aussi au lanceur. Exceptions (sans sens sur soi) : charge vers un allié, encaisser ses coups, lui rendre sa menace, le relever, lier le familier au tank. Ratios avec cette règle, dépassement de 1,5 accepté : Seigneur de guerre 1,43, Pisteur 1,44, Lien 1,62, Passeur 1,55 (Lien et Passeur : la règle reste à coder).

# Guerrier Fureur → Seigneur de guerre (soutien, validé le 25/11)

Corps à corps, plaques, Force, arme à 2 mains ou deux armes. Ne tanke pas, ne soigne presque pas : porte le groupe avec ses étendards, ses cris et ses ordres.

**Mécaniques**
- **Étendards** : un seul au sol à la fois (aura de 20 m, 2 min), en changer : recharge de 10 s. Trois étendards : guerre, fer, vent.
- **Ordres** : sorts sur un allié précis, une partie de la rage du guerrier lui profite.
- **Cris** : buffs de groupe payés en rage.

| Niv | Sort | Effet | Coût / Rech. |
|---|---|---|---|
| 10 | Étendard de guerre | Au sol 2 min : groupe à 20 m, dégâts +5 % | 10 rage / 10 s |
| 12 | Frappe d'ordre | Arme +50 %, groupe à 20 m : hâte +4 % pendant 10 s | 15 rage / 6 s |
| 14 | Interception | Charge vers un allié (8 à 25 m), encaisse 50 % des dégâts qu'il subit pendant 6 s | 10 rage / 20 s |
| 16 | Étendard de fer | Au sol 2 min : groupe à 20 m, dégâts subis -5 % | 10 rage / 10 s |
| 20 | Cri de commandement | Groupe : PV max +10 % pendant 2 min | 10 rage |
| 24 | Ordre : à l'assaut ! | Un allié gagne 20 rage, 20 énergie ou 5 % de mana, et hâte +10 % pendant 8 s | 20 rage / 1 min |
| 28 | Cri de ralliement | Soigne le groupe de 10 % de ses PV, puis 5 % en 10 s | 20 rage / 2 min |
| 32 | Étendard du vent | Au sol 2 min : groupe à 20 m, hâte +3 %, vitesse +15 % | 10 rage / 10 s |
| 36 | Brise-rangs | Cône de 8 m : arme +80 %, armure des cibles -10 % pendant 15 s | 25 rage / 10 s |
| 40 | Ordre : tenez la ligne ! | Un allié subit 30 % de dégâts en moins pendant 6 s | 15 rage / 2 min |
| 44 | Grondement de guerre | Ennemis à 10 m : incantations interrompues, silence 2 s | 15 rage / 30 s |
| 50 | Debout, soldat ! | Relève un allié mort en combat à 20 % de PV | 30 rage / 10 min |

## Arbre Seigneur de guerre (soutien), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Commandant aguerri | 5 | Effets des étendards +10 % par rang (5 → 7,5 %) |
| 1 | Discipline de fer | 5 | Esquive et parade +1 % par rang |
| 2 | Frappe d'ordre améliorée | 3 | Hâte de Frappe d'ordre +1 % par rang (4 → 7 %) |
| 2 | Interception rapide | 2 | Recharge d'Interception -5 s par rang |
| 2 | Rage contagieuse | 2 | Frappe d'ordre rend aux alliés à 20 m 3 rage, 3 énergie ou 1 % de mana par rang |
| 3 | Maître d'armes | 5 | Dégâts du guerrier +2 % par rang |
| 3 | Cri de commandement amélioré | 3 | PV max +2 % de plus par rang (10 → 16 %) |
| 3 | Étendard planté | 3 | Rangs 1-2 : rayon +5 m par rang (20 → 30 m) ; rang 3 : l'étendard suit le guerrier |
| 4 | Ordre : Charge ! | 1 | Sort : groupe à 20 m, vitesse +40 % pendant 4 s, prochaine attaque ou prochain sort +30 %, recharge 1 min |
| 4 | Carrure de chef | 5 | PV max +2 % par rang |
| 4 | Ralliement amélioré | 2 | Soin de Cri de ralliement +5 % par rang (10 → 20 %) |
| 5 | Ligne inébranlable | 3 | Tenez la ligne : -3 % de dégâts subis en plus par rang (30 → 39 %) |
| 5 | Brise-rangs profond | 2 | Armure de Brise-rangs -2,5 % de plus par rang (10 → 15 %) |
| 5 | Sang du meneur | 3 | Critiques du guerrier : 10 % de chances par rang de remettre Frappe d'ordre à zéro |
| 6 | Présence du seigneur | 3 | Aura passive : groupe à 20 m, dégâts subis -1 % par rang |
| 6 | Vétéran des champs | 1 | Debout, soldat ! relève à 40 % de PV, recharge 5 min |
| 7 | L'Étendard du roi | 1 | Ultime : 20 s, étendard doré géant : les trois étendards à la fois, effets doublés (dégâts +15 %, dégâts subis -15 %, hâte +6 %, vitesse +30 %) ; chaque critique d'un allié dans la zone rend 5 rage et allonge l'étendard de 0,5 s (jusqu'à +5 s) ; un allié qui prendrait un coup mortel dans la zone reste à 1 PV (une fois par allié) ; à la fin, Cri de victoire : groupe soigné de 20 %, ennemis à 10 m étourdis 2 s ; recharge 5 min |
| 7 | Règne prolongé | 2 | Par rang : durée +2,5 s, recharge -30 s |

Ratio estimé : 1,42 (perso 0,75, groupe 0,67). Lien : 1,47 (0,57 / 0,90). Passeur : 1,45 (0,65 / 0,80).

# Chasseur Survie → Pisteur (soutien, validé le 25/11)

Distance, mailles, Agilité, familier. Traque une proie pour tout le groupe, contrôle avec ses pièges, protège avec son familier.

**Mécaniques**
- **Marque** : une seule cible marquée, tout le groupe lui fait plus de dégâts.
- **Pièges** au sol : contrôle et affaiblissement.
- **Familier gardien** : peut se lier au tank pour encaisser une part de ses coups.

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 10 | Marque du traqueur | Cible marquée 2 min : dégâts subis +4 % (tout le groupe), visible même furtive | Instant |
| 12 | Tir d'entrave | 300-340, ralentit de 40 % pendant 6 s | Instant / 8 s |
| 14 | Aspect de la horde | Aspect : groupe à 30 m, hâte +3 % | Instant |
| 16 | Trousse de survie | Soigne un allié de 15 % de ses PV, retire 1 poison ou 1 maladie | Instant / 1 min |
| 20 | Appel du faucon | Faucon lié à un allié 30 min : critique +2 % | Instant |
| 24 | Piège de goudron | Zone de 8 m, 20 s : ennemis ralentis de 50 %, dégâts subis +5 % | Instant / 20 s |
| 28 | Tir dissuasif | Interrompt et réduit au silence 3 s | Instant / 20 s |
| 32 | Fusée du pisteur | Zone de 10 m, 20 s : révèle les furtifs, ennemis esquive -10 %, groupe toucher +2 % | Instant / 30 s |
| 36 | Leurre | Attire 3 ennemis pendant 4 s | Instant / 45 s |
| 40 | Instinct de meute | Familier lié au tank 10 s : 20 % de ses dégâts subis passent sur le familier | Instant / 1 min |
| 44 | Tir de la curée | 600-700 sur la cible marquée ; si elle passe sous 25 %, groupe dégâts +10 % pendant 8 s | Instant / 10 s |
| 50 | Embuscade | Piège : premier ennemi étourdi 4 s, ennemis à 8 m immobilisés 3 s | Instant / 1 min |

## Arbre Pisteur (soutien), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Œil du pisteur | 5 | Bonus de la Marque +0,4 % par rang (4 → 6 %) |
| 1 | Pas du chasseur | 5 | Esquive +1 % par rang |
| 2 | Entrave améliorée | 3 | Ralentissement de Tir d'entrave +5 % par rang (40 → 55 %) |
| 2 | Trousse garnie | 2 | Trousse de survie +5 % par rang (15 → 25 %) |
| 2 | Faucon aguerri | 3 | Le faucon donne aussi hâte +1 % par rang |
| 3 | Adresse | 5 | Dégâts à distance +2 % par rang |
| 3 | Goudron épais | 3 | Piège de goudron : dégâts subis +1 % de plus par rang (5 → 8 %) |
| 3 | Pièges rapides | 2 | Recharge des pièges -4 s par rang |
| 4 | Hurlement de la meute | 1 | Sort : groupe à 30 m, dégâts +8 % pendant 12 s, recharge 2 min |
| 4 | Instinct de survie | 5 | PV max du chasseur et du familier +2 % par rang |
| 4 | Fusée persistante | 2 | Fusée du pisteur +5 s par rang |
| 5 | Familier gardien | 3 | Instinct de meute : +5 % transférés par rang (20 → 35 %) |
| 5 | Volée de faucons | 2 | Appel du faucon sur 1 allié de plus par rang (jusqu'à 3) |
| 5 | Mise à mort | 3 | Tir de la curée : dégâts +10 % par rang, bonus du groupe +1 s par rang |
| 6 | Traque implacable | 3 | Groupe : dégâts contre la cible marquée +1 % par rang |
| 6 | Embuscade parfaite | 1 | Embuscade a 2 charges |
| 7 | La Grande Traque | 1 | Ultime : 20 s, la cible marquée devient la Proie : dégâts subis du groupe +12 % (au lieu de 4 %), ne peut ni fuir ni disparaître, ralentie de 30 % ; chaque coup d'un allié sur elle : 20 % de chances que le familier frappe gratuitement (150 % de son arme), avec le faucon ; si la Proie meurt, la marque saute sur l'ennemi le plus proche avec le temps restant et le groupe est soigné de 10 % ; à la fin, Curée : 1 500 physiques à la dernière Proie, x2 sous 25 % ; recharge 5 min |
| 7 | Traque prolongée | 2 | Par rang : durée +2,5 s, recharge -30 s |

Ratio estimé : 1,40 (perso 0,70, groupe 0,70).

# Voleur Finesse → Maître des ruses (soutien, validé le 25/11)

Corps à corps, cuir, Agilité, énergie et points de combo. Ses coups de grâce servent les alliés ; il affaiblit l'ennemi, cache le groupe dans la fumée et vole les buffs adverses.

| Niv | Sort | Effet | Coût / Rech. |
|---|---|---|---|
| 10 | Coup vicieux | Arme +40, 1 point de combo, cible : dégâts subis +2 % par coup (3 fois, 10 s) | 40 énergie |
| 12 | Ficelles du métier | Sur le tank : la menace du voleur lui revient 10 s. Sur un autre allié : dégâts +8 % pendant 10 s | 15 énergie / 30 s |
| 14 | Poison affaiblissant | Poison d'arme : 30 % de chances, dégâts infligés par la cible -8 % pendant 12 s | Poison |
| 16 | Briser la garde | Coup de grâce : armure de la cible -3 % par point (jusqu'à -15 %), 30 s | 25 énergie |
| 20 | Partage des ombres | Coup de grâce sur un allié : critique +2 % par point (jusqu'à +10 %), 10 s | 25 énergie |
| 24 | Bombe fumigène | Zone de 8 m, 8 s : alliés dedans, dégâts subis -15 %, impossibles à cibler de loin | 2 min |
| 28 | Diversion | L'ennemi qui frappe un soigneur ou un lanceur se tourne vers le voleur 4 s | 10 énergie / 30 s |
| 32 | Poison paralysant | Poison d'arme : 20 % de chances, incantation -20 %, attaque -10 % pendant 10 s | Poison |
| 36 | Croc-en-jambe | Renverse la cible 2 s, la prochaine attaque de chaque allié sur elle est critique | 30 énergie / 45 s |
| 40 | Ombre complice | Le voleur et un allié se camouflent 3 s et perdent la menace | 2 min |
| 44 | Larcin | Vole un effet magique bénéfique de la cible et le pose sur un allié | 20 énergie / 20 s |
| 50 | Évasion collective | Groupe à 10 m : esquive +25 % pendant 6 s | 3 min |

## Arbre Maître des ruses (soutien), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Doigts de fée | 5 | Critique +1 % par rang |
| 1 | Ombre fuyante | 5 | Esquive +1 % par rang |
| 2 | Garde brisée | 3 | Briser la garde : effet +10 % par rang (15 → 19,5 %) |
| 2 | Ficelles rapides | 2 | Recharge de Ficelles du métier -5 s par rang |
| 2 | Poisons concentrés | 3 | Chances des poisons +5 % par rang |
| 3 | Lame vive | 5 | Dégâts du voleur +2 % par rang |
| 3 | Partage prolongé | 3 | Partage des ombres +2 s par rang |
| 3 | Fumée épaisse | 2 | Bombe fumigène +2 s par rang |
| 4 | Embrouille | 1 | Sort : ennemis à 10 m désorientés 3 s (les dégâts les réveillent), recharge 1 min |
| 4 | Souffle du filou | 5 | Régénération d'énergie +3 % par rang |
| 4 | Diversion améliorée | 2 | Diversion +1 s par rang |
| 5 | Ficelles doubles | 3 | Ficelles du métier : dégâts +2 % de plus par rang (8 → 14 %) |
| 5 | Larcin habile | 2 | Recharge de Larcin -5 s par rang |
| 5 | Relance | 3 | Chaque point de combo dépensé : 4 % de chances par rang d'être rendu |
| 6 | Présence trouble | 3 | Aura passive : ennemis à 10 m, toucher -1 % par rang |
| 6 | Évasion parfaite | 1 | Évasion collective dure 8 s et retire les ralentissements |
| 7 | Nuée d'ombres | 1 | Ultime : 20 s, deux doubles d'ombre copient chacune de ses attaques à 50 % ; coups de grâce sans coût en points de combo ; Briser la garde touche tous les ennemis à 8 m et Partage des ombres tout le groupe ; à la fin, Exécution : le voleur et ses doubles frappent la cible pour 400 % de l'arme + 100 % par point de combo ; recharge 5 min |
| 7 | Nuée prolongée | 2 | Par rang : durée +2,5 s, doubles à 60 % puis 70 % |

Ratio estimé : 1,60 (perso 0,90, groupe 0,70), règle des soutiens comprise.

# Prêtre Discipline → Oracle (soutien, validé le 25/11)

Distance, tissu, Intelligence, mana. Frappe avec la Lumière, ses dégâts soignent les blessés (Expiation), boucliers qui augmentent les dégâts, infusions.

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 10 | Expiation | Passif : 40 % des dégâts du Sacré soignent l'allié le plus blessé à 30 m | Passif |
| 12 | Pénitence | Canalisé : 3 x 280 Sacré à un ennemi, ou 3 x 400 soin sur un allié | 2 s / 10 s |
| 14 | Infusion de puissance | Un allié et le prêtre : dégâts et soins +15 %, hâte +10 % pendant 15 s | Instant / 2 min |
| 16 | Bouclier d'oracle | Bouclier de 800 ; tant qu'il tient, dégâts +5 % | Instant / 6 s |
| 20 | Esprit divin | Groupe 60 min : Esprit +40, mana max +5 % | Instant |
| 24 | Vulnérabilité sacrée | 500-560 Sacré, dégâts magiques subis par la cible +5 % pendant 15 s | Instant / 12 s |
| 28 | Mot de pouvoir : Barrière | Zone de 10 m, 10 s : dégâts subis -20 % | Instant / 3 min |
| 32 | Vision de l'oracle | Groupe 15 s : critique +5 %, chaque critique rend 1 % de mana | Instant / 2 min |
| 36 | Suppression de la douleur | Allié : dégâts subis -40 % pendant 8 s | Instant / 2 min |
| 40 | Châtiment ardent | 800-900 Sacré, Expiation doublée sur ce sort | 2 s / 8 s |
| 44 | Prophétie | Allié 30 s : sous 30 % de PV, bouclier de 30 % de ses PV max | Instant / 1 min |
| 50 | Voix du destin | Retire 2 effets négatifs à tout le groupe | Instant / 1 min |

## Arbre Oracle (soutien), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Ferveur divine | 5 | Dégâts du Sacré +2 % par rang |
| 1 | Esprit lucide | 5 | Mana max +2 % par rang |
| 2 | Expiation améliorée | 3 | Expiation +5 % par rang (40 → 55 %) |
| 2 | Pénitence rapide | 2 | Recharge de Pénitence -1 s par rang |
| 2 | Boucliers renforcés | 3 | Bouclier d'oracle +10 % par rang |
| 3 | Concentration de l'oracle | 5 | Critique des sorts +1 % par rang |
| 3 | Infusion améliorée | 3 | Recharge d'Infusion de puissance -10 s par rang |
| 3 | Barrière renforcée | 2 | Barrière : -2,5 % de plus par rang (20 → 25 %) |
| 4 | Lumière jumelle | 1 | Sort : 600 Sacré à la cible et autant de soin sur un allié, recharge 30 s |
| 4 | Méditation | 5 | 5 % de régénération de mana en incantation par rang |
| 4 | Vulnérabilité profonde | 2 | Vulnérabilité sacrée +1 % par rang (5 → 7 %) |
| 5 | Suppression améliorée | 3 | Recharge de Suppression de la douleur -20 s par rang |
| 5 | Prophétie certaine | 2 | Bouclier de Prophétie +5 % par rang (30 → 40 %) |
| 5 | Châtiment purificateur | 3 | Châtiment ardent : 10 % de chances par rang de remettre Pénitence à zéro |
| 6 | Grâce | 3 | Cibles de ses boucliers et soins : soins reçus +2 % par rang pendant 10 s |
| 6 | Vision partagée | 1 | Vision de l'oracle dure 20 s et rend 2 % de mana par critique |
| 7 | Archange de jugement | 1 | Ultime : 20 s, Pénitence sans recharge et rebondit sur 2 ennemis ; chaque sort pose une Marque divine (jusqu'à 5) : dégâts subis par la cible +2 % par Marque (tout le groupe) ; aura : groupe dégâts +10 % ; à la fin, Jugement des cieux : 2 500 Sacré + 30 % des dégâts du Sacré faits pendant l'ultime, cible étourdie 2 s, moitié des dégâts aux ennemis à 8 m ; aucun soin ; recharge 5 min |
| 7 | Ailes prolongées | 2 | Par rang : durée +2,5 s, Jugement des cieux +10 % du total (30 → 50 %) |

Ratio estimé : 1,52 (perso 0,78, groupe 0,74).

# Métamorphe 4e spé → Animiste (soutien, validé le 26/11)

Mana, cuir puis maille au niveau 40. Totems d'esprits pour le groupe, esprits animaux liés aux alliés, griffes spectrales au corps à corps.

**Mécaniques**
- **Buff de spé exclusif, Voix des esprits** : remplace les totems communs par les totems de soutien, bonus PS pour les sorts communs.
- **Cercle des totems** : un totem de soutien par emplacement (feu, eau, roche, givre), les 4 actifs en même temps, aura de 30 m.
- **Jugement** en Animiste : la cible subit +5 % de dégâts du groupe pendant 8 s.

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 10 | Voix des esprits | Buff de spé exclusif | Instant |
| 12 | Totem de rage (feu) | Groupe à 30 m : dégâts +4 % | Instant, 2 min |
| 16 | Totem de garde (roche) | Groupe à 30 m : dégâts subis -4 % | Instant, 2 min |
| 20 | Esprit protecteur | Un allié et le lanceur, 30 min : 10 % de chances par coup subi d'absorber 300 dégâts | Instant |
| 24 | Totem du vent vif (givre) | Groupe à 30 m : hâte +4 % | Instant, 2 min |
| 28 | Hurlement des esprits | Groupe : dégâts +12 % pendant 10 s | Instant / 1 min 30 |
| 32 | Totem de sérénité (eau) | Groupe à 30 m : 1 % de mana, 2 rage ou 2 énergie toutes les 3 s | Instant, 2 min |
| 36 | Griffes spectrales | Arme +60 % et 200 Nature, dégâts infligés par la cible -10 % pendant 8 s | Instant / 8 s |
| 40 | Totem de rappel | Ramène tous ses totems à sa position | Instant / 10 s |
| 44 | Éveil sauvage | Relève un allié en combat à 30 % de PV | 2 s / 10 min |
| 50 | Rugissement apaisant | Groupe : retire peur, charme et ralentissements, immunité 4 s | Instant / 1 min |

## Arbre Animiste (soutien), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Voix des anciens | 5 | Effets des totems de soutien +10 % par rang (4 → 6 %) |
| 1 | Peau d'esprit | 5 | Endurance +2 % par rang |
| 2 | Hurlement amélioré | 3 | Hurlement des esprits +1 % par rang (12 → 15 %) |
| 2 | Totems robustes | 2 | Totems de soutien : durée +1 min par rang, impossibles à cibler au rang 2 |
| 2 | Esprit protecteur amélioré | 3 | Absorption +10 % par rang |
| 3 | Griffes acérées | 5 | Dégâts +2 % par rang |
| 3 | Griffes affaiblissantes | 3 | Griffes spectrales : -1 % de dégâts infligés en plus par rang (10 → 13 %) |
| 3 | Grand cercle | 2 | Rayon des totems +5 m par rang (30 → 40 m) |
| 4 | Appel de la meute | 1 | Sort : 3 loups spectraux attaquent la cible 15 s, recharge 2 min |
| 4 | Sagesse des esprits | 5 | 5 % de régénération de mana en combat par rang |
| 4 | Jugement des esprits | 2 | Jugement en Animiste +1 % par rang (5 → 7 %) |
| 5 | Lien partagé | 3 | Esprit protecteur sur 1 allié de plus par rang |
| 5 | Rappel instantané | 2 | Totem de rappel : recharge -5 s par rang, hors temps de recharge global |
| 5 | Sérénité profonde | 3 | Totem de sérénité +0,5 % de mana par rang |
| 6 | Aura des anciens | 3 | Aura passive : groupe à 30 m, toucher +1 % par rang |
| 6 | Éveil rapide | 1 | Éveil sauvage relève à 50 %, recharge 5 min |
| 7 | Cerf des Anciens | 1 | Ultime, transformation 20 s : PV +20 %, vitesse +30 % ; les 4 totems le suivent, effets doublés ; toutes les 4 s, Ruée des esprits : 600 Nature à la cible et aux ennemis sur la ligne ; chaque attaque rebondit sur 2 ennemis (50 % de l'arme en Nature) ; à la fin, Galop des Anciens : 2 000 Nature aux ennemis à 10 m, étourdis 2 s ; recharge 5 min |
| 7 | Anciens prolongés | 2 | Par rang : durée +2,5 s, recharge -30 s |

Ratio estimé : 1,55 (perso 0,75, groupe 0,80).

# Sniper 4e spé → Éclaireur (soutien, validé le 26/11)

Mana, fusil, toutes armures, familier. Tire aussi sur ses alliés avec des balles de soutien, désigne les cibles, ravitaille le groupe, appelle l'artillerie.

**Mécaniques**
- **Aspect de l'éclaireur** : aspect exclusif (comme Fauve, Animal, Méca), permet les tirs de soutien.
- **Balles de soutien** : tirée sur un allié, la balle active donne sa version soutien (aussi sur le Sniper) : feu dégâts +5 %, eau 3 % de PV et régénération, givre dégâts subis -6 %, magique hâte +5 %.

| Niv | Sort | Effet | Incant. / Rech. |
|---|---|---|---|
| 10 | Aspect de l'éclaireur | Aspect : portée +5 m, menace -30 %, tirs de soutien | Instant |
| 12 | Tir de soutien | Tire la balle active sur un allié : effet de soutien 10 s | Instant / 6 s |
| 14 | Désignation laser | Cible 15 s : dégâts subis +5 % (tout le groupe) | Instant / 15 s |
| 16 | Fusée éclairante | Zone de 10 m, 15 s : révèle les furtifs, toucher des ennemis -5 % | Instant / 30 s |
| 20 | Caisse de munitions | Au sol 2 min : chaque allié qui la prend, 30 min : 10 % de chances par coup de +60 Feu | Instant / 2 min |
| 24 | Tir de couverture | Canalisé : 4 x 150, cible ralentie de 40 % et dégâts infligés -15 % | 4 s / 30 s |
| 28 | Drone de repérage | Drone 2 min : armure de sa cible -10 %, révèle les furtifs (recharge des invocations) | Instant / 60 s |
| 32 | Grenade flash | Zone de 8 m : désorientés 3 s | Instant / 45 s |
| 36 | Grappin de sauvetage | Tire un allié jusqu'au Sniper | Instant / 30 s |
| 40 | Caisse de ravitaillement | Au sol 10 s : alliés à 8 m, +2 % de PV et de mana par seconde | Instant / 1 min 30 |
| 44 | Tir perforant | 700-800, ignore l'armure, armure de la cible -5 % pendant 15 s (2 fois) | Instant / 10 s |
| 50 | Balise de repli | Pose une balise ; relancé dans les 15 s, ramène le groupe à 20 m sur la balise | Instant / 3 min |

## Arbre Éclaireur (soutien), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Œil de l'éclaireur | 5 | Désignation laser +0,4 % par rang (5 → 7 %) |
| 1 | Économie de munitions | 5 | Coût en mana des tirs -2 % par rang |
| 2 | Balles améliorées | 3 | Effets des balles de soutien +10 % par rang |
| 2 | Tir rapide | 2 | Recharge de Tir de soutien -1 s par rang |
| 2 | Couverture lourde | 3 | Tir de couverture : -1 % de dégâts infligés en plus par rang |
| 3 | Précision mortelle | 5 | Dégâts à distance +2 % par rang |
| 3 | Drone blindé | 3 | Drone : armure de la cible -1 % de plus par rang |
| 3 | Caisse pleine | 2 | Caisse de ravitaillement +2 s par rang |
| 4 | Tir de signal | 1 | Sort : groupe critique +5 % contre la cible pendant 10 s, recharge 1 min |
| 4 | Armure de campagne | 5 | Armure +3 % par rang |
| 4 | Grenade lourde | 2 | Grenade flash +0,5 s par rang |
| 5 | Tir de soutien double | 3 | Tir de soutien touche 1 allié de plus à 10 m par rang |
| 5 | Grappin rapide | 2 | Recharge du Grappin -5 s par rang |
| 5 | Perforation | 3 | Tir perforant +10 % par rang |
| 6 | Présence tactique | 3 | Aura passive : groupe à 30 m, hâte +1 % par rang |
| 6 | Repli organisé | 1 | Balise de repli : groupe ramené, vitesse +50 % et dégâts subis -20 % pendant 4 s |
| 7 | Opération Tempête | 1 | Ultime : 20 s, portée +15 m et dégâts du Sniper +30 % ; toutes les 2 s, obus de 500 Feu (zone de 6 m) sur la cible désignée ; chaque tir sur la cible : dégâts subis du groupe +2 % (jusqu'à +10 %), balle de soutien active sur tous les alliés à 20 m ; à la fin, Barrage final : 3 000 Feu en zone de 10 m, étourdis 2 s ; recharge 5 min |
| 7 | Tempête prolongée | 2 | Par rang : durée +2,5 s, recharge -30 s |

Ratio estimé : 1,55 (perso 0,80, groupe 0,75).

# Classement après les nouvelles classes et le rôle soutien (24/11)

*Même échelle que le classement du doc « classes custom » : niveau 60, à stuff égal, base 1,0 = Paladin Vindicte vanilla. ★ = Tisserand, Fossoyeur, Martyr (estimation sur le papier, à confirmer en jeu). Fureur, Survie, Finesse et Discipline sortent des DPS et des soins : elles deviennent soutiens.*

## DPS (32 spés)

| # | Classe | Spé | Type | Ratio |
|---|---|---|---|---|
| 1 | Métamorphe | Druidique | Corps à corps | 1,78 |
| 2 | Sniper | Tireur d'élite | Distance | 1,77 |
| 3 | Nécromancien | Invocateur | Distance | 1,77 |
| 4 | Sniper | Mécanisme | Distance | 1,77 |
| 5 | ★ Martyr | Saignée | Corps à corps | 1,76 |
| 6 | Nécromancien | Malédiction | Distance | 1,75 |
| 7 | Guerrier | Berserker | Corps à corps | 1,74 |
| 8 | Nécromancien | Magicien | Distance | 1,74 |
| 9 | ★ Fossoyeur | Requiem | Distance | 1,74 |
| 10 | Sniper | Bestial | Corps à corps | 1,72 |
| 11 | ★ Fossoyeur | Profanateur | Corps à corps | 1,72 |
| 12 | ★ Tisserand | Fil tranchant | Distance | 1,70 |
| 13 | ★ Fossoyeur | Charnier | Familier | 1,70 |
| 14 | ★ Tisserand | Moire | Corps à corps | 1,68 |
| 15 | Voleur | Combat | Corps à corps | 1,64 |
| 16 | Paladin | Soleil | Distance | 1,62 |
| 17 | Voleur | Fantôme | Corps à corps | 1,60 |
| 18 | Mage | Feu | Distance | 1,58 |
| 19 | Démoniste | Destruction | Distance | 1,58 |
| 20 | Guerrier | Armes | Corps à corps | 1,50 |
| 21 | Voleur | Assassinat | Corps à corps | 1,47 |
| 22 | Chasseur | Précision | Distance | 1,45 |
| 23 | Mage | Arcanes | Distance | 1,42 |
| 24 | ★ Martyr | Hémophage (PvP) | Corps à corps | 1,40 |
| 25 | Mage | Givre | Distance | 1,33 |
| 26 | Démoniste | Affliction | Distance | 1,33 |
| 27 | Chasseur | Maîtrise des bêtes | Distance | 1,28 |
| 28 | Prêtre | Ombre | Distance | 1,22 |
| 29 | Démoniste | Démonologie | Distance | 1,20 |
| 30 | Chaman | Élémentaire | Distance | 1,19 |
| 31 | Chaman | Amélioration | Corps à corps | 1,17 |
| 32 | Paladin | Vindicte | Corps à corps | 1,05 |

## Soigneurs (9 spés)

| # | Classe | Spé | Ratio |
|---|---|---|---|
| 1 | Métamorphe | Totémique (soin de groupe) | 1,45 |
| 2 | ★ Tisserand | Trame | 1,42 |
| 3 | Mage | Nature | 1,40 |
| 4 | ★ Martyr | Offrande | 1,38 |
| 5 | Prêtre | Sacré | 1,35 |
| 6 | Paladin | Sacré | 1,32 |
| 7 | Prêtre | Corrompu | 1,30 |
| 8 | Chaman | Restauration | 1,27 |
| 9 | Chasseur | Infirmier | 1,25 |

## Tanks (6 spés)

| # | Classe | Spé | Ratio |
|---|---|---|---|
| 1 | Métamorphe | Angélique | 1,41 |
| 2 | ★ Martyr | Bastion | 1,38 |
| 3 | Chaman | Ruines | 1,32 |
| 4 | Guerrier | Protection | 1,30 |
| 5 | Démoniste | Transfuge | 1,25 |
| 6 | Paladin | Protection | 1,05 |

## Soutiens (9 spés)

*Ratio = ce que la spé apporte au groupe de 6 (buffs, protection et ses propres dégâts), sur la même échelle.*

| # | Classe | Spé | Ratio |
|---|---|---|---|
| 1 | ★ Fossoyeur | Passeur | 1,55 (règle des soutiens) |
| 2 | ★ Tisserand | Lien | 1,62 (règle des soutiens) |
| 3 | Guerrier | Seigneur de guerre (ex-Fureur) | 1,43 |
| 4 | Chasseur | Pisteur (ex-Survie) | 1,44 |
| 5 | Voleur | Maître des ruses (ex-Finesse) | 1,60 |
| 6 | Prêtre | Oracle (ex-Discipline) | 1,52 |
| - | Nécromancien | 4e spé | à concevoir |
| 7 | Métamorphe | Animiste (4e spé) | 1,55 |
| 8 | Sniper | Éclaireur (4e spé) | 1,55 |

# Mise en œuvre technique (nuit du 23 au 24/11)

- Classes 12 (Tisserand de vie), 13 (Fossoyeur), 14 (Martyr). Le client 1.12 lit les classes dans ChrClasses.dbc : pas de limite à 11. Seul blocage trouvé dans WoW.exe : les points de combo réservés au voleur et au druide, corrigé dans C:\wow\WoW_classes.exe (copie de WoW_tweaked.exe). Ce même exe accepte aussi les fichiers d'interface modifiés (GlueXML, FrameXML) : sans lui, le jeu affiche « Your login interface files are corrupt ». Il faut toujours lancer le jeu avec WoW_classes.exe.
- Écran de création : 8 classes au maximum par race (Humain et Troll en ont 8). Les 6 classes custom ont leur icône et leur texte en français (CharacterCreate.lua modifié dans patch-3.MPQ) : Nécromancien main sortant de la tombe, Sniper fusil, Métamorphe loup spectral, Tisserand icône dessinée (source de fils lumineux, Interface\Icons\Classe_Tisserand.blp), Fossoyeur pelle, Martyr goutte de sang.
- Tenues et armes de départ (objets 990740 à 990748) : Nécromancien robe noire (Necropile) et bâton à crâne noir ; Sniper cuir vert forêt, fusil et dague ; Métamorphe veste de fourrure et massue en bois ; Tisserand robe bleu givre et bâton à spirale blanche ; Fossoyeur gilet de cuir à capuche et pelle à deux mains ; Martyr haubert écarlate, hache à une main et bouclier.
- Serveur : patch 06 (15 classes, formules de stats reprises du prêtre, du voleur et du guerrier, familles de sorts 14, 15, 16, crochet de mort évitée, Martyr sans rage) et module classes (NouvellesClasses.cpp).
- Sorts : un rang unique qui grandit avec le niveau, coût en % du mana de base. Tisserand 40000-40312, Fossoyeur 41000-41308, talents 44000+. Maîtres : 6 tisserands, 5 fossoyeurs, 4 martyrs (plaques au niveau 40).
- Sauvegarde des fichiers remplacés : C:\SPP_Classics V2\Custom\sauvegarde_avant_classes12\.
- Talents du Tisserand pas encore codés (sans effet pour l'instant) : Trame serrée, Vigilance, Fil d'acier, Mana filé, Agonie ; Tension ne joue que sur Trancher les fils. (Codés le 29/11.)
- Bots : les 3 nouvelles classes ne sont pas jouées par les bots (pas d'IA). (IA ajoutée ensuite : NouvIA dans le module classes.)
- Codage du 25/11 (Fossoyeur et Martyr) : Martyr 42000-42316 (énergie dans ChrClasses), onglets de talents 418 (Profanateur) et 422 à 425 (Martyr), lignes de sorts 914 à 917. Les talents du Fossoyeur et du Martyr ont été remis à zéro (numérotation changée).
- Approximations : Fissure frappe en cône de 20 m ; Résilience du sang donne des chances de résister (étourdissement, peur, immobilisation) au lieu de raccourcir la durée ; Maîtrise de la pelle donne 0, 1 ou 2 % avec une autre arme à 2 mains (pas de demi-pour-cent) ; le camouflage de Seigneur du sang est reposé chaque seconde tant qu'il dure.
- Corrigé au passage (Tisserand) : les talents de critique (Fil acéré, Maîtrise des fils, Fil d'urgence, Coupe nette) et ceux qui renforçaient Toile protectrice, Cocon, Linceul et Lien de force n'avaient presque aucun effet. Contagion (Moire) ne trouvait pas les ennemis autour de la cible.

# À faire (ordre proposé)

1. Tester en jeu le Fossoyeur (4 arbres) et le Martyr (sorts et arbres).
2. Spés soutien : conçues le 25-26/11 (Seigneur de guerre, Pisteur, Maître des ruses, Oracle, Animiste, Éclaireur), à coder ; règle des soutiens à ajouter au Lien et au Passeur. (Fait le 29/11 : voir Specs_soutien_codage.md.)
3. Raids de 6 dans les donjons et IA des bots (rôle soutien, groupes de 6).
4. Compagnons à acheter (décidé le 25/11, à concevoir puis coder) :
   - Achetés en Gen dans la boutique (site, launcher et en jeu). Un compagnon acheté va à un seul personnage du compte.
   - Livré sous forme de pierre de téléportation à son nom : elle le fait apparaître à côté du joueur et l'ajoute à son groupe. 4 compagnons au maximum avec soi ; XP gagnée réduite avec des compagnons. (Depuis le 29/11 : plus de pierres, onglet Compagnons ; 5 au maximum.)
   - Toujours au niveau de son propriétaire. Équipement de base automatique, vert seulement ; le joueur peut le changer depuis l'onglet des compagnons.
   - Onglet en jeu : compagnons acquis et disponibles, stats, équipement, progression.
   - Raretés : gris, vert, bleu, épique, légendaire. Chacun a quelques sorts seulement (pas tous ceux d'une vraie classe) et son propre arbre de talents, inspiré de la vraie classe.
   - Toutes factions : un Alliance peut avoir Thrall, un Horde peut avoir Jaina.
   - Personnages connus de WoW et personnages inventés.
5. Boutique accessible aussi en jeu (même solde de Gen que le site et le launcher).

## Compagnons : liste validée (25/11)

Prix : gris 500 Gen, vert 1 000, bleu 2 000, épique 4 000, légendaire 6 000. Au moins un tank, un soin et un DPS par rareté.

| Rareté | Compagnon | Classe et spé | Rôle |
|---|---|---|---|
| Gris | Garde Thomas | Guerrier Protection | Tank |
| Gris | Zureetha Fargaze | Démoniste Transfuge | Tank |
| Gris | Frère Paxton | Prêtre Sacré | Soin |
| Gris | Khelden Bremen | Mage Nature | Soin |
| Gris | Remy « Deux-Fois » | Voleur Fantôme | DPS cac |
| Gris | Gornek | Martyr Saignée | DPS cac |
| Gris | Grull Faucon-du-Vent | Sniper Bestial | DPS distance |
| Gris | Prêtre de l'ombre Sarvis | Fossoyeur Requiem | DPS distance |
| Vert | Maréchal Dughan | Paladin Protection | Tank |
| Vert | Gryan Fortepique | Martyr Bastion | Tank |
| Vert | Magatha Totem-Sinistre | Métamorphe Totémique | Soin |
| Vert | Mathias Shaw | Voleur Assassinat | DPS cac |
| Vert | Hogger | Métamorphe Druidique | DPS cac |
| Vert | Mankrik | Guerrier Berserker | DPS cac |
| Vert | Gazlowe | Sniper Mécanisme | DPS distance |
| Bleu | Muradin Barbe-de-Bronze | Guerrier Protection | Tank |
| Bleu | Hamuul Totem-Runique | Tisserand Trame | Soin |
| Bleu | Moira Barbe-de-Bronze | Prêtre Corrompu | Soin |
| Bleu | Valeera Sanguinar | Tisserand Moire | DPS cac |
| Bleu | Brann Barbe-de-Bronze | Sniper Tireur d'élite | DPS distance |
| Bleu | Dame Liadrin | Paladin Soleil | DPS distance |
| Épique | Cairne Sabot-de-Sang | Chaman Ruines | Tank |
| Épique | Uther le Porteur de Lumière | Paladin Sacré | Soin |
| Épique | Tyrande Murmevent | Chasseur Infirmier | Soin |
| Épique | Varok Saurcroc | Guerrier Armes | DPS cac |
| Épique | Rexxar | Chasseur Maîtrise des bêtes | DPS distance |
| Épique | Vol'jin | Fossoyeur Passeur | Soutien |
| Légendaire | Arthas | Nécromancien Nécropole | Tank |
| Légendaire | Thrall | Chaman Restauration | Soin |
| Légendaire | Illidan Hurlorage | Voleur Fantôme | DPS cac |
| Légendaire | Sylvanas Coursevent | Nécromancien Invocateur | DPS distance |
| Légendaire | Jaina Portvaillant | Mage Givre | DPS distance |

Nécromancien : la 4e spé sera un tank (et non un soutien), conçue par Alexis.

**Règles des compagnons (validées le 25/11)**
- Sorts de base : vrais sorts de la classe et de la spé, 4 (gris), 5 (vert), 6 (bleu), 7 (épique), 8 (légendaire).
- Puissance des sorts par rapport à la classe de base (100 %) : gris 80 %, vert 90 %, bleu 100 %, épique 110 %, légendaire 130 %.
- Les valeurs montent à chaque niveau (rangs réels lissés niveau par niveau), sans apprentissage chez un maître.
- Depuis le 29/11 : tous leurs sorts principaux sont disponibles dès le départ, même avant le niveau requis ; seuls les dégâts et effets sont à leur niveau (patch 11, gSortEchelle). Les compagnons qui en ont besoin ont un familier et 2000 munitions de leur niveau.
- Talents : 1 point par niveau à partir du 21 (40 points au niveau 60). 5 paliers, 5 points dépensés pour débloquer le palier suivant. 2 talents de 5 rangs par palier ; au 5e palier, 2 talents et l'ultime (1 rang).
- Valeurs des talents par rang (entières, 1 % au minimum ; revues à la hausse le 25/11 pour vert et au-delà) :

| Effet | Gris | Vert | Bleu | Épique | Légendaire |
|---|---|---|---|---|---|
| Dégâts ou soins | 1 % | 2 % | 3 % | 4 % | 5 % |
| PV, endurance, mana | 1 % | 2 % | 3 % | 4 % | 5 % |
| Armure | 1 % | 2 % | 4 % | 6 % | 8 % |
| Menace | 2 % | 4 % | 6 % | 8 % | 10 % |
| Critique, esquive, parade, blocage | 1 % | 1 % | 2 % | 2 % | 3 % |
| Bonus d'un sort précis | 2 % | 4 % | 6 % | 8 % | 10 % |
| Coût, dégâts subis, vitesse | 1 % | 2 % | 2 % | 3 % | 4 % |
| Temps d'incantation | -0,05 s | -0,1 s | -0,1 s | -0,15 s | -0,2 s |

- Ultimes : un sort d'attaque avec un bonus en plus (buff ou avantage), recharge 3 min.
- Grille des ultimes (niveau 60, avant la puissance de rareté) : dégâts d'un sort 1 000 / 1 200 / 1 400 / 1 700 / 2 000 ; dégâts d'arme 250 / 300 / 350 / 400 / 500 % ; bonus de dégâts ou de vitesse +20 / 25 / 30 / 35 / 40 % ; dégâts subis (tank) -20 / 25 / 30 / 35 / 40 % ; soin du groupe 15 / 20 / 25 / 30 / 35 % des PV ; durée 10 / 12 / 12 / 15 / 15 s ; étourdissement 2 / 2 / 3 / 3 / 3 s (gris / vert / bleu / épique / légendaire).

### Gris (validés le 25/11)

Talents : valeur par rang (5 rangs), ultime au palier 5 (1 rang). Valeurs des ultimes au niveau 60, avant la puissance (80 %).

**Garde Thomas** (Guerrier Protection, tank). Sorts : Provocation, Fracasser armure, Revanche, Cri démoralisant.
P1 Bouclier de garde (blocage +1 %) / Discipline (menace +2 %). P2 Endurance du soldat (PV +1 %) / Riposte (Revanche +2 %). P3 Armure lourde (armure +1 %) / Cri de ralliement (Cri démoralisant +2 %). P4 Vigilance (dégâts subis -1 %) / Coups puissants (dégâts +1 %). P5 Dernier rempart (PV +1 %) / Châtiment du garde (Fracasser armure +2 %) / Ultime Charge de la Garde : 250 % de l'arme aux ennemis à 8 m, tous provoqués 6 s, dégâts subis -20 % pendant 10 s.

**Zureetha Fargaze** (Démoniste Transfuge, tank). Sorts : Armure démoniaque, Cri démoniaque, Absorption démoniaque, Trait de l'ombre.
P1 Peau gangrenée (armure +1 %) / Malveillance (menace +2 %). P2 Lien gangrené (PV +1 %) / Ombre affûtée (Trait de l'ombre +2 %). P3 Tolérance gangrenée (dégâts magiques subis -1 %) / Absorption accrue (+2 %). P4 Pacte gangrené (endurance +1 %) / Siphon (1 % de mana par coup reçu). P5 Résistance démoniaque (résistances +5) / Cri hurlant (rayon +0,5 m) / Ultime Flammes du chaos : 1 000 Feu aux ennemis à 8 m, provoqués, bouclier de 15 % des PV pendant 10 s.

**Frère Paxton** (Prêtre Sacré, soin). Sorts : Soins, Soins rapides, Rénovation, Mot de pouvoir : Bouclier.
P1 Mains bénies (soins +1 %) / Esprit apaisé (menace -2 %). P2 Rénovation améliorée (+2 %) / Bouclier béni (+2 %). P3 Méditation (mana en combat +1 %) / Foi tranquille (critique des soins +1 %). P4 Prière rapide (incantation -0,05 s) / Ferveur (mana +1 %). P5 Lumière intérieure (soins +1 %) / Abnégation (coût -1 %) / Ultime Châtiment de l'abbaye : 1 000 Sacré à la cible, groupe soigné de 15 % de ses PV.

**Khelden Bremen** (Mage Nature, soin). Sorts : Boule de feu (soin), Choc de flammes (soin de zone), Bouclier de nature, Armure de nature.
P1 Sève (soins +1 %) / Calme sylvestre (menace -2 %). P2 Bouclier d'écorce (+2 %) / Floraison (soin de zone +2 %). P3 Racines profondes (mana +1 %) / Pollen (critique des soins +1 %). P4 Croissance rapide (incantation -0,05 s) / Concentration naturelle (coût -1 %). P5 Cœur de la nature (soins +1 %) / Ronces (5 dégâts renvoyés par coup) / Ultime Ronces de Northshire : 1 000 Nature aux ennemis à 10 m, ralentis 50 %, groupe soigné de 15 % de ses PV sur 10 s.

**Remy « Deux-Fois »** (Voleur Fantôme, DPS cac). Sorts : Attaque pernicieuse, Éviscération, Frappe d'ombre, Invocation de fantôme.
P1 Lames vives (dégâts +1 %) / Esquive du marchand (esquive +1 %). P2 Double paiement (Attaque pernicieuse +2 %) / Pickpocket (2 % de chances d'un point de combo en plus). P3 Ombre tenace (Frappe d'ombre +2 %) / Coup de grâce (Éviscération +2 %). P4 Précision (critique +1 %) / Pieds légers (vitesse +1 %). P5 Lame empoisonnée (2 % de chances d'empoisonner) / Fantôme affûté (dégâts du fantôme +2 %) / Ultime Deux fois plutôt qu'une : deux coups pour 250 % de l'arme au total, vitesse +20 % pendant 10 s.

**Gornek** (Martyr Saignée, DPS cac). Sorts : Frappe de sang, Entaille, Hachoir, Tourbillon de sang.
P1 Lame orque (critique +1 %) / Soif de bataille (dégâts +1 %). P2 Entaille profonde (+2 %) / Hachoir lourd (+2 %). P3 Cœur battant (énergie +1 %) / Sang chaud (PV +1 %). P4 Rage de Durotar (vitesse +1 %) / Tourbillon amélioré (+2 %). P5 Saignée (saignements +2 %) / Peau de guerre (dégâts subis -1 %) / Ultime Sang de la Vallée : 250 % de l'arme et un saignement, ses coups le soignent de 20 % des dégâts pendant 10 s.

**Grull Faucon-du-Vent** (Sniper Bestial, tout familier). Sorts : Appel du familier (loup), Tigre blanc (10 s, recharge 1 min), Cri bestial, Ordre. (Code au 29/11 : Sanglier du Sniper 62605 à la place de l'Appel du familier du chasseur, qui demande une bête apprivoisée.)
P1 Lien bestial (dégâts du familier +1 %) / Crocs acérés (critique du familier +1 %). P2 Familier robuste (PV du familier +1 %) / Fauve des plaines (Tigre blanc +0,5 s). P3 Cri de meute (Cri bestial +2 %) / Pelage épais (armure du familier +1 %). P4 Furie partagée (vitesse du familier +1 %) / Ordre prolongé (+0,5 s). P5 Instinct de Mulgore (dégâts des bêtes +1 %) / Esprit de meute (chaque critique d'une bête soigne Grull de 1 %) / Ultime Ruée des plaines : loup, tigre et ours chargent pour 1 000 dégâts au total, dégâts des bêtes +20 % pendant 10 s.

**Prêtre de l'ombre Sarvis** (Fossoyeur Requiem, DPS distance). Sorts : Pierre tombale, Éclat d'os, Glas, Chute de stèle.
P1 Voix du glas (dégâts +1 %) / Calme des morts (menace -2 %). P2 Glas amélioré (+2 %) / Pierre polie (incantation -0,05 s). P3 Terre fertile (critique +1 %) / Économie (coût -1 %). P4 Acharnement (dégâts sur cible étourdie +1 %) / Stèle lourde (étourdissement +0,1 s). P5 Concentration funèbre (recul -5 %) / Éclat tranchant (+2 %) / Ultime Glas de Deathknell : 1 000 Ombre en zone de 10 m, étourdit 2 s, sorts du Requiem +20 % pendant 10 s.

### Verts (validés le 25/11, talents revus à la hausse)

Valeurs des ultimes au niveau 60, avant la puissance (90 %).

**Maréchal Dughan** (Paladin Protection, tank). Sorts : Fureur vertueuse, Bouclier sacré, Consécration, Jugement, Bénédiction du sanctuaire.
P1 Garde d'Elwynn (blocage +1 %) / Ferveur (menace +4 %). P2 Endurance du maréchal (PV +2 %) / Consécration améliorée (+4 %). P3 Bouclier béni (+4 %) / Résolution (armure +2 %). P4 Vigilance (dégâts subis -2 %) / Jugement affûté (+4 %). P5 Dévotion (PV +2 %) / Main de la justice (critique +1 %) / Ultime Jugement du Maréchal : 1 200 Sacré aux ennemis à 8 m, tous provoqués, dégâts subis -25 % pendant 12 s.

**Gryan Fortepique** (Martyr Bastion, tank). Sorts : Coup de bouclier sanglant, Défi du sang, Plaie partagée, Caillot, Peau de sang.
P1 Peau de pierre (armure +2 %) / Sang provocant (menace +4 %). P2 Sang tenace (PV +2 %) / Caillot amélioré (+4 %). P3 Plaie amplifiée (+4 %) / Riposte de la milice (parade +1 %). P4 Chair indestructible (dégâts subis -2 %) / Ferveur du gardien (4 % de chances d'1 Ferveur par coup reçu). P5 Sang riche (résistances +10) / Coup sanglant (+4 %) / Ultime Charge de la Milice : 300 % de l'arme aux ennemis à 8 m, provoqués, dégâts subis -25 % pendant 12 s, chaque coup reçu rend 5 énergie et 1 Ferveur.

**Magatha Totem-Sinistre** (Métamorphe Totémique, soin). Sorts : Salve de guérison, Récupération, Remous, Pluie de guérison, Totem d'eau.
P1 Marées (soins +2 %) / Grâce curative (menace -4 %). P2 Remous amélioré (+4 %) / Totems restaurateurs (+4 %). P3 Concentration des marées (coût -2 %) / Maîtrise des marées (critique des soins +1 %). P4 Salve rapide (incantation -0,1 s) / Pluie torrentielle (+4 %). P5 Purification (soins +2 %) / Sagesse des anciens (mana +2 %) / Ultime Colère des Totem-Sinistre : éclair de 1 200 Nature qui rebondit sur 3 ennemis, totem qui soigne le groupe de 20 % de ses PV en 12 s.

**Mathias Shaw** (Voleur Assassinat, DPS cac). Sorts : Attaque pernicieuse, Éviscération, Garrot, Coup de pied, Poison instantané.
P1 Lames du SI:7 (critique +1 %) / Poisons affûtés (+4 %). P2 Garrot profond (+4 %) / Coup de pied rapide (recharge -1 s). P3 Meurtre (dégâts +2 %) / Esquive d'espion (esquive +1 %). P4 Coup de grâce (Éviscération +4 %) / Poison mortel (chance +4 %). P5 Froid calculateur (critique des coups de grâce +1 %) / Pas de l'ombre (vitesse +2 %) / Ultime Opération SI:7 : disparaît 2 s, 300 % de l'arme, étourdit 2 s, critiques +25 % pendant 12 s.

**Hogger** (Métamorphe Druidique, DPS cac). Sorts : Massacre, Coup de tonnerre, Horion de terre, Enragé, Totem de feu.
P1 Crocs de gnoll (critique +1 %) / Peau épaisse (armure +2 %). P2 Massacre amélioré (+4 %) / Hurlement de meute (+4 %). P3 Maîtrise des armes (dégâts +2 %) / Faim de gnoll (PV +2 %). P4 Rafale (vitesse +2 %) / Rage prolongée (Enragé +1 s). P5 Terreur d'Elwynn (dégâts sur cible sous 30 % +2 %) / Totems de guerre (+4 %) / Ultime HOGGER ! : 300 % de l'arme aux ennemis à 8 m, grandit, dégâts et vitesse +25 % pendant 12 s.

**Mankrik** (Guerrier Berserker, DPS cac). Sorts : Frappe héroïque, Sanguinaire, Tourbillon, Exécution, Rage berserker.
P1 Chagrin (critique +1 %) / Rage brûlante (rage +2 %). P2 Sanguinaire amélioré (+4 %) / Tourbillon amélioré (+4 %). P3 Berserker (vitesse +2 %) / Peau de guerre (dégâts subis -2 %). P4 Exécution brutale (+4 %) / Cri de vengeance (dégâts +2 %). P5 Soif de sang (2 % des dégâts rendus en PV) / Coup fatal (dégâts des critiques +2 %) / Ultime Pour Olgra ! : 300 % de l'arme, dégâts +25 % pendant 12 s, insensible aux étourdissements et à la peur.

**Gazlowe** (Sniper Mécanisme, DPS distance). Sorts : Bombe collante, Mécafusil, Tourelle, Bombe méca, Piège de glace.
P1 Calibrage (critique +1 %) / Poudre gobeline (bombes +4 %). P2 Tourelle renforcée (+4 %) / Canon rayé (Mécafusil +4 %). P3 Ingénierie (dégâts +2 %) / Piège amélioré (+1 s). P4 Mèche courte (recharge des bombes -1 s) / Blindage (armure +2 %). P5 Profit gobelin (vitesse +2 %) / Double tourelle (+1 s) / Ultime Méga-bombe de Cabestan : 1 200 Feu en zone de 10 m, étourdit 2 s, bombes +25 % pendant 12 s.

### Bleus (validés le 25/11)

Valeurs des ultimes au niveau 60, avant la puissance (100 %).

**Muradin Barbe-de-Bronze** (Guerrier Protection, tank). Sorts : Provocation, Fracasser armure, Revanche, Coup de bouclier, Coup de tonnerre, Cri démoralisant.
P1 Montagne vivante (blocage +2 %) / Fierté naine (menace +6 %). P2 Barbe de fer (PV +3 %) / Revanche améliorée (+6 %). P3 Peau de pierre (armure +4 %) / Tonnerre de Forgefer (Coup de tonnerre +6 %). P4 Inébranlable (dégâts subis -2 %) / Bouclier lourd (Coup de bouclier +6 %). P5 Endurance des montagnes (endurance +3 %) / Coups de nain (dégâts +3 %) / Ultime Marteau-tempête : 1 400 Nature aux ennemis à 8 m, étourdis 3 s et provoqués, dégâts subis -30 % pendant 12 s.

**Hamuul Totem-Runique** (Tisserand Trame, soin). Sorts : Toucher vital, Fil de vie, Raccommodage, Navette, Métier à tisser, Grande trame.
P1 Doigts du Rêve (soins +3 %) / Fil subtil (menace -6 %). P2 Fil de vie amélioré (+6 %) / Navette améliorée (+6 %). P3 Sagesse de Reflet-de-Lune (mana +3 %) / Maîtrise des fils (critique des soins +2 %). P4 Toucher rapide (incantation de Toucher vital -0,1 s) / Métier renforcé (+6 %). P5 Trame serrée (soins +3 %) / Économie du druide (coût -2 %) / Ultime Fils du Rêve d'émeraude : 1 400 Nature à la cible, groupe soigné de 25 % de ses PV en 12 s.

**Moira Barbe-de-Bronze** (Prêtre Corrompu, soin). Sorts : Soins corrompus, Rénovation, Corruption vivifiante, Rats corrompus, Mot de l'ombre : Douleur, Forme d'ombre.
P1 Sang Sombrefer (soins +3 %) / Voile de cendres (menace -6 %). P2 Corruption vivifiante améliorée (+6 %) / Rats affamés (+6 %). P3 Reine de Forgefer (mana +3 %) / Ombre bienfaisante (critique des soins +2 %). P4 Prière rapide (incantation -0,1 s) / Douleur prolongée (+6 %). P5 Esprit de corruption (soins +3 %) / Pacte des Sombrefer (coût -2 %) / Ultime Flammes de Sombrefer : 1 400 Ombre à la cible et à ses voisins à 8 m, groupe soigné de 25 % de ses PV en 12 s.

**Valeera Sanguinar** (Tisserand Moire, DPS cac). Sorts : Coup de fuseau, Fil noir, Serrer le nœud, Fil tendu, Toile funèbre, Nœud coulant.
P1 Lames de Sanguinar (critique +2 %) / Fil empoisonné (Fils mortels +6 %). P2 Fil noir amélioré (+6 %) / Double maille (6 % de chances de poser 2 Fils). P3 Agonie (dégâts +3 %) / Pas spectral (esquive +2 %). P4 Nœud rapide (recharge de Serrer le nœud -1 s) / Vitesse de l'ombre (vitesse +2 %). P5 Ombre de la Moire (dégâts d'Ombre +3 %) / Nœud implacable (+0,2 s) / Ultime Danse des lames : 350 % de l'arme et 3 Fils mortels, dégâts +30 % pendant 12 s.

**Brann Barbe-de-Bronze** (Sniper Tireur d'élite, DPS distance). Sorts : Tir des arcanes, Marque, Tir saignant, Tir long, Tir multiple, Tir de précision.
P1 Œil d'explorateur (critique +2 %) / Archéologue (dégâts contre les élites +3 %). P2 Tir de précision amélioré (+6 %) / Tir saignant profond (+6 %). P3 Fusil de famille (dégâts à distance +3 %) / Bottes de voyage (esquive +2 %). P4 Rechargement (vitesse de tir +2 %) / Tir multiple amélioré (+6 %). P5 Carte au trésor (dégâts sur cible marquée +3 %) / Sang-froid (coût -2 %) / Ultime Fusée d'explorateur : 1 400 Feu en zone de 8 m, étourdit 3 s, dégâts à distance +30 % pendant 12 s.

**Dame Liadrin** (Paladin Soleil, DPS distance). Sorts : Trait de lumière, Sceau du soleil, Jugement du soleil, Feu sacré, Appel du Soleil, Bénédiction de puissance.
P1 Ferveur des Chevaliers de sang (critique +2 %) / Discrétion (menace -6 %). P2 Trait ardent (+6 %) / Jugement brûlant (+6 %). P3 Lumière du soleil (dégâts du Sacré +3 %) / Armure de Lune-d'argent (armure +4 %). P4 Feu sacré amélioré (+6 %) / Méditation (coût -2 %). P5 Appel prolongé (+1 s) / Vitesse du Phénix (vitesse d'incantation +2 %) / Ultime Lumière du Puits de soleil : 1 400 Sacré aux ennemis à 10 m, sorts du Soleil +30 % pendant 12 s.

### Épiques (validés le 25/11)

Valeurs des ultimes au niveau 60, avant la puissance (110 %).

**Cairne Sabot-de-Sang** (Chaman Ruines, tank). Sorts : Bouclier de terre, Défi tellurique, Horion de terre, Fracas de pierre, Totem de peau de pierre, Bouclier de foudre, Appel runique.
P1 Armure de pierre (armure +6 %) / Rancune de la terre (menace +8 %). P2 Force du taureau (PV +4 %) / Horion amélioré (+8 %). P3 Granit (dégâts subis -3 %) / Bouclier de terre amélioré (+8 %). P4 Sabot fendeur (parade +2 %) / Appel runique amélioré (+8 %). P5 Endurance de Mulgore (endurance +4 %) / Totems des anciens (Totem de peau de pierre +8 %) / Ultime Choc de Sabot-de-Sang : 400 % de l'arme aux ennemis à 8 m, étourdis 3 s et provoqués, dégâts subis -35 % pendant 15 s.

**Uther le Porteur de Lumière** (Paladin Sacré, soin). Sorts : Lumière sacrée, Éclair lumineux, Horion sacré, Purification, Bouclier divin, Bénédiction de sagesse, Aura de dévotion.
P1 Illumination (soins +4 %) / Humilité (menace -8 %). P2 Lumière sacrée améliorée (+8 %) / Horion sacré amélioré (+8 %). P3 Sagesse divine (mana +4 %) / Faveur divine (critique des soins +2 %). P4 Lumière rapide (incantation de Lumière sacrée -0,15 s) / Dévotion (Aura de dévotion +8 %). P5 Main d'argent (soins +4 %) / Méditation (coût -3 %) / Ultime Lumière d'Uther : 1 700 Sacré à la cible, groupe soigné de 30 % de ses PV en 15 s.

**Tyrande Murmevent** (Chasseur Infirmier, soin). Sorts : Posture infirmier, Tir de soin, Tir revigorant, Tir de soin multiple, Salve de soins, Fusée de soin, Bandage de combat.
P1 Puissance de campagne (soins +4 %) / Ombre de la nuit (menace -8 %). P2 Tir revigorant amélioré (+8 %) / Tir de soin multiple amélioré (+8 %). P3 Main sûre (critique des soins +2 %) / Vocation (mana +4 %). P4 Cadence de campagne (vitesse de tir +3 %) / Bandage amélioré (+8 %). P5 Grâce d'Élune (soins +4 %) / Pas de Sentinelle (esquive +2 %) / Ultime Chute d'étoiles : 1 700 Arcanes en zone de 10 m autour de la cible, groupe soigné de 30 % de ses PV en 15 s.

**Varok Saurcroc** (Guerrier Armes, DPS cac). Sorts : Charge, Frappe mortelle, Pourfendre, Fulgurance, Tourbillon, Exécution, Cri de guerre.
P1 Lame de Saurcroc (critique +2 %) / Maîtrise des armes à 2 mains (dégâts +4 %). P2 Frappe mortelle améliorée (+8 %) / Pourfendre profond (+8 %). P3 Fulgurance améliorée (+8 %) / Peau de vétéran (armure +6 %). P4 Exécution brutale (+8 %) / Hâte du guerrier (vitesse +3 %). P5 Honneur de la Horde (dégâts +4 %) / Cri de guerre amélioré (+8 %) / Ultime Pour l'honneur ! : charge la cible, 400 % de l'arme, étourdit 3 s, dégâts +35 % pendant 15 s.

**Rexxar** (Chasseur Maîtrise des bêtes, DPS distance, orienté familiers). Sorts : Appel du familier (Misha, l'ourse), Courroux bestial, Intimidation, Guérison du familier, Marque du chasseur, Tir des arcanes, Tir multiple.
P1 Lien de Mok'Nathal (dégâts du familier +4 %) / Œil de faucon (critique +2 %). P2 Misha endurcie (PV du familier +4 %) / Intimidation améliorée (+8 %). P3 Frénésie (critique du familier +2 %) / Fourrure de Misha (armure du familier +6 %). P4 Fureur sauvage (vitesse d'attaque du familier +3 %) / Tir des arcanes amélioré (+8 %). P5 Esprit des bêtes (dégâts des bêtes +4 %) / Soins de la meute (Guérison du familier +8 %) / Ultime Rugissement de Misha : Misha et le sanglier Huffer chargent pour 1 700 dégâts au total, étourdissent 3 s, dégâts des bêtes +35 % pendant 15 s.

**Vol'jin** (Fossoyeur Passeur, soutien). Sorts : Âme ardente, Âme bienveillante, Âme gardienne, Âme vengeresse, Cortège, Libération, Légion des trépassés (l'ultime de l'arbre Passeur, valeurs à 110 %, recharge 5 min).
P1 Voix des loas (effets des fantômes +4 %) / Ombre de Sen'jin (menace -8 %). P2 Âme bienveillante améliorée (+8 %) / Âme gardienne améliorée (+8 %). P3 Sagesse du chasseur d'ombre (mana +4 %) / Âme vengeresse affûtée (+8 %). P4 Libération amplifiée (+8 %) / Légion prolongée (+1 s). P5 Cortège prolongé (+1 s) / Esquive vaudou (esquive +2 %) / Ultime Rite du chasseur d'ombre : 1 700 Ombre à la cible et à ses voisins à 8 m, pendant 15 s les fantômes actifs profitent à tout le groupe et leurs effets +35 %.

### Légendaires (validés le 25/11)

Valeurs des ultimes au niveau 60, avant la puissance (130 %).

**Arthas Menethil** (Nécromancien Nécropole, tank). Toujours avec son géant mort-vivant et son abomination (4 points d'invocation). Sorts : Invocation : Géant mort-vivant, Invocation : Abomination, Ordre : provocation, Drain nécrotique, Carapace d'os, Cri de la tombe, Aspect du gardien, Mur de cadavres.
P1 Fléau du Nord (armure des invocations +8 %) / Fureur du colosse (menace des invocations +10 %). P2 Chair de Naxxramas (PV des invocations +5 %) / Drain amélioré (+10 %). P3 Haine viscérale (menace de Piétinement et de Vomi +10 %) / Carapace de saronite (Carapace d'os +10 %). P4 Garde du Trône de glace (esquive et parade des invocations +3 %) / Ordre du prince (recharge d'Ordre : provocation -1 s). P5 Volonté du roi-liche (dégâts subis par les invocations -4 %) / Mur de Norfendre (Mur de cadavres +10 %) / Ultime Deuillegivre a faim : onde de givre depuis le géant, 2 000 Givre aux ennemis à 10 m, étourdis 3 s et provoqués, dégâts subis par les invocations -40 % pendant 15 s.

**Thrall** (Chaman Restauration, soin). Sorts : Vague de soins, Vague de soins inférieurs, Salve de guérison, Totem guérisseur, Totem fontaine de mana, Purification, Éclair, Horion de terre.
P1 Vague purificatrice (soins +5 %) / Calme de l'esprit (menace -10 %). P2 Salve de guérison améliorée (+10 %) / Totems guérisseurs (+10 %). P3 Concentration des marées (coût -4 %) / Maîtrise des marées (critique des soins +3 %). P4 Vague rapide (incantation de Vague de soins -0,2 s) / Fils de Durotan (mana +5 %). P5 Esprit des éléments (soins +5 %) / Furie de la tempête (Éclair +10 %) / Ultime Colère des éléments : Marteau-du-destin, 2 000 Nature aux ennemis à 10 m, étourdis 3 s, groupe soigné de 35 % de ses PV en 15 s.

**Illidan Hurlorage** (Voleur Fantôme, DPS cac). Sorts : Attaque pernicieuse, Éviscération, Lames spectrales, Entaille d'ombre, Supplice, Spectre, Horde spectrale, Forme spectrale.
P1 Lames d'Azzinoth (critique +3 %) / Évasion du traqueur (esquive +3 %). P2 Lames spectrales améliorées (+10 %) / Fantômes affûtés (dégâts des fantômes +10 %). P3 Soif de magie (dégâts +5 %) / Entaille profonde (Entaille d'ombre +10 %). P4 Agilité du chasseur de démons (vitesse +4 %) / Supplice amélioré (+10 %). P5 Dix mille ans de prison (dégâts d'Ombre +5 %) / Éviscération améliorée (+10 %) / Ultime Métamorphose : forme de démon, 500 % de l'arme aux ennemis à 8 m, dégâts +40 % pendant 15 s.

**Sylvanas Coursevent** (Nécromancien Invocateur, DPS distance). Toujours le maximum de points d'invocation de la classe pour son niveau (7 au niveau 60). Sorts : Trait d'ombre, Corruption, Invocation de squelette, de goule, de chien squelettique, de squelette de givre et d'abomination, Annihilation.
P1 Étreinte de la tombe (dégâts des invocations +5 %) / Voile de la Dame noire (menace -10 %). P2 Chair putride (PV des invocations +5 %) / Trait d'ombre amélioré (+10 %). P3 Squelettes aguerris (critique des invocations +3 %) / Corruption améliorée (+10 %). P4 Maître invocateur (vitesse des invocations +4 %) / Annihilation améliorée (+10 %). P5 Pouvoir impie (dégâts d'Ombre +5 %) / Abomination améliorée (armure de l'abomination +8 %) / Ultime Flèche noire : 2 000 Ombre à la cible, étourdie 3 s, invocations +40 % de dégâts pendant 15 s.

**Jaina Portvaillant** (Mage Givre, DPS distance). Sorts : Éclair de givre, Nova de givre, Cône de froid, Blizzard, Barrière de glace, Bloc de glace, Armure de glace, Transfert.
P1 Éclair de givre amélioré (incantation -0,2 s) / Gelure (critique +3 %). P2 Morsure du givre (Éclair de givre +10 %) / Blizzard amélioré (+10 %). P3 Érudition de Dalaran (mana +5 %) / Barrière renforcée (Barrière de glace +10 %). P4 Éclats de glace (dégâts +5 %) / Cône amélioré (+10 %). P5 Sang-froid de Theramore (coût -4 %) / Hiver éternel (dégâts de Givre +5 %) / Ultime Marée de Kul Tiras : 2 000 Givre aux ennemis à 10 m, étourdis 3 s, sorts de Givre +40 % pendant 15 s.

### Équipement des compagnons (validé le 25/11, remplace « stuff vert automatique »)

- Chaque compagnon garde son équipement et son apparence d'origine ; le bot ne change jamais son stuff.
- Le joueur peut seulement changer : cou, anneaux, bijoux, artefacts (ceux déjà créés, améliorables à la machine près de l'HV) et 2 Orbes du compagnon de couleurs différentes.
- Stuff de base : même modèle pour tous, stats selon le niveau et le rôle, ratio par rareté. Les valeurs tiennent compte du +50 % des stats d'objets du serveur.
- Stat principale : Force (tank, DPS force), Agilité (DPS agilité), Intelligence (DPS sorts, soin, soutien). Bonus selon le rôle : PA, PS, Soins ou Défense. Armure d'un bleu 60 du type d'armure de la classe.

Base bleue au niveau 60 (100 %) :

| Emplacement | Endurance | Stat principale | 3e stat |
|---|---|---|---|
| Tête | 27 | 27 | Bonus : PA 45 / PS 27 / Soins 50 / Déf 15 |
| Épaules | 20 | 20 | Critique 2 % (tank : esquive 2 %) |
| Dos | 12 | 12 | Toucher 2 % |
| Torse | 30 | 30 | Bonus : PA 51 / PS 30 / Soins 56 / Déf 18 |
| Poignets | 14 | 14 | Bonus : PA 21 / PS 14 / Soins 23 / Déf 8 |
| Mains | 20 | 20 | Toucher 2 % |
| Taille | 20 | 20 | Bonus : PA 33 / PS 20 / Soins 36 / Déf 12 |
| Jambes | 30 | 30 | Critique 2 % (tank : parade 2 %) |
| Pieds | 20 | 20 | Bonus : PA 33 / PS 20 / Soins 36 / Déf 12 |
| Arme | 23 | 23 | Bonus : PA 42 / PS 60 / Soins 113 / Déf 15 |

Armes : dégâts d'un bleu 60 (environ 45 DPS en 2 mains, 38 en 1 main). Tank : 1 main et bouclier ; lanceurs et soigneurs : bâton ; chasseur et Sniper : arme à distance 38 DPS, Agilité +15.

Ratios par rareté (totaux du set au niveau 60, % arrondis au total du set) :

| Rareté | Ratio | End. et stat principale | PA | PS | Soins | Déf | Critique et toucher |
|---|---|---|---|---|---|---|---|
| Gris | 60 % | 130 | 135 | 103 | 188 | 48 | 2 % chacun |
| Vert | 80 % | 173 | 180 | 137 | 251 | 64 | 3 % chacun |
| Bleu | 100 % | 216 | 225 | 171 | 314 | 80 | 4 % chacun |
| Épique | 120 % | 259 | 270 | 205 | 377 | 96 | 5 % chacun |
| Légendaire | 140 % | 302 | 315 | 239 | 440 | 112 | 6 % chacun |

**Orbes du compagnon** : butin des élites rares et du boss final des donjons, du niveau du boss. Le joueur peut faire « Besoin » pour son compagnon. 2 orbes au maximum, de couleurs différentes.

| Orbe | Niveau 25 | Niveau 60 |
|---|---|---|
| Bleue (tank) | Endurance +16, Défense +8, Toucher +1 %, Résistance à toutes les magies +8 | Endurance +40, Défense +20, Toucher +2 %, Résistance à toutes les magies +20 |
| Rouge (DPS sorts) | Intelligence +12, Endurance +6, Critique des sorts +1 %, PS +16 | Intelligence +30, Endurance +16, Critique des sorts +2 %, PS +40 |
| Verte (DPS agilité) | Agilité +12, Endurance +6, Toucher +1 %, PA +24 | Agilité +30, Endurance +16, Toucher +2 %, PA +60 |
| Noire (DPS force) | Force +12, Endurance +6, Toucher +1 %, PA +24 | Force +30, Endurance +16, Toucher +2 %, PA +60 |
| Blanche (soin) | Intelligence +12, Endurance +6, Critique des sorts +1 %, Soins +28 | Intelligence +30, Endurance +16, Critique des sorts +2 %, Soins +70 |

# Nécromancien : 4e spé Nécropole (tank, validée le 25/11)

Le Nécromancien reste derrière en tissu : l'abomination et le géant tankent. Il les soigne un peu, les protège et redirige sa menace sur eux.

**Géant mort-vivant** (appris par Pacte des colosses) : 2 points d'invocation, 90 % d'un démon du démoniste, PV x2, armure x2,5, barre de rage cosmétique. Poing écrasant (2 s) : 120 % de l'arme, menace élevée. Piétinement (6 s) : 200-240 physiques aux ennemis à 8 m, menace élevée. Rugissement (8 s) : provoque la cible 3 s. Peau de cadavre : dégâts subis -10 %.

| Niv | Sort | Effet | Rech. |
|---|---|---|---|
| 10 | Invocation : Géant mort-vivant | Donné par Pacte des colosses | - |
| 12 | Lien d'os | 30 % des dégâts subis par le Nécromancien vont sur l'invocation principale | Permanent |
| 14 | Ordre : provocation | L'invocation principale provoque la cible du Nécromancien 3 s | 8 s |
| 18 | Drain nécrotique | Canalisé sur un ennemi : 5 x 80 Ombre en 5 s, l'invocation principale est soignée du même montant | 10 s |
| 24 | Carapace d'os | Bouclier de 1 500 sur une invocation, 30 s | 20 s |
| 30 | Cri de la tombe | Toutes les invocations provoquent les ennemis à 10 m pendant 6 s | 2 min |
| 36 | Aspect du gardien | Aspect permanent : toute la menace du Nécromancien passe sur l'invocation principale | - |
| 44 | Mur de cadavres | Dégâts subis par toutes les invocations -40 % pendant 10 s | 3 min |
| 50 | Sacrifice d'os | Détruit une invocation mineure : l'invocation principale est soignée de 15 % de ses PV | 1 min |

## Arbre Nécropole (tank), 51 points

| Palier | Talent | Rangs | Effet |
|---|---|---|---|
| 1 | Pacte des colosses | 5 | Verrou : rang 1 apprend le géant et donne +1 point d'invocation, sorts du Nécromancien -40 % de dégâts ; PV et dégâts du géant et de l'abomination +4 % par rang |
| 1 | Os épais | 5 | Armure des invocations +6 % par rang |
| 2 | Fureur du colosse | 5 | Menace du géant et de l'abomination +20 % par rang |
| 2 | Carapace améliorée | 3 | Carapace d'os +10 % par rang |
| 2 | Ordre rapide | 2 | Recharge d'Ordre : provocation -2 s par rang |
| 3 | Haine viscérale | 3 | Vomi, Crochet, Piétinement, Poing écrasant : menace +30 % par rang |
| 3 | Chair cousue | 5 | PV des invocations +4 % par rang |
| 3 | Drain amélioré | 2 | Drain nécrotique +10 % par rang |
| 4 | Rugissement des tombes | 1 | Sort : le géant provoque les ennemis à 15 m, menace x3 pendant 10 s, recharge 1 min |
| 4 | Lien d'os amélioré | 2 | Lien d'os +10 % par rang (30 → 50 %) |
| 4 | Ancrage | 3 | Esquive et parade des invocations +2 % par rang |
| 5 | Colosse d'os | 1 | Géant : PV +20 %, plus grand, insensible aux étourdissements et à la peur |
| 5 | Horde des tombes | 1 | +1 point d'invocation |
| 5 | Mur amélioré | 2 | Recharge de Mur de cadavres -30 s par rang |
| 6 | Aimant à haine | 3 | Contre un ennemi qui attaque le Nécromancien ou un soigneur : menace des invocations +50 % par rang |
| 6 | Moelle vivace | 2 | Invocations : 1 % des PV toutes les 5 s par rang |
| 7 | Titan de la Nécropole | 1 | Ultime : 20 s, géant PV +50 %, dégâts subis -30 %, menace x3, chaque coup provoque, recharge 5 min |
| 7 | Titan prolongé | 2 | Durée +2,5 s par rang |

Points d'invocation au niveau 60 : 4 de base, +1 Pacte, +1 Horde des tombes = 6.

# Mise en jeu des compagnons et de la Nécropole (codée le 25/11)

**Serveur**
- Module compagnons : table custom_cpg (personnages), un bot par compagnon et par propriétaire sur le compte CPG<guid du joueur> (comptes CPG réservés sur le portail, jamais comptés). Nom affiché = nom de la fiche.
- Pierre à son nom (sort 46990, jamais lancé : le module intercepte l'utilisation) ou bouton Invoquer de l'addon : appelle ou renvoie, 4 au maximum, hors combat. Les compagnons actifs reviennent à la reconnexion. (Depuis le 29/11 : pierres retirées, seulement l'onglet Compagnons ; 5 au maximum ; quitter ou exclure du groupe = renvoi.)
- Entretien chaque seconde : niveau du joueur, sorts de la fiche seulement, talents clés, aucun point de talent libre, armes de la tranche de niveau et tenue, munitions, puissance de rareté, stuff de base, orbes et artefacts par auras, apparence du PNJ, faction du joueur, groupe. Téléporté s'il est sur une autre carte ou à plus de 80 m hors combat. Mort hors combat : relevé après 15 s.
- Ultime lancé par le module (recharge 3 min) : tank avec 3 ennemis ou plus, sous 60 % de PV ou contre un élite ; soin si un membre passe sous 45 % ; DPS avec 3 ennemis, un élite ou une cible au-dessus de 60 %.
- Talents : répartition automatique tant que le joueur n'a rien choisi (1er talent des paliers 1 à 4, l'ultime, puis le reste).
- XP : les compagnons ne prennent aucune part ; +10 % par autre vrai joueur du groupe. Butin : aucun droit (ni tour, ni jet, ni maître du butin).
- Orbes : élite rare 20 %, boss final 30 %, couleur au hasard, niveau de la créature (choix de Claude, à ajuster).
- Artefacts posés sur un compagnon : stats de l'objet seulement (les améliorations de la machine restent liées au personnage).
- Achats : type 2 dans custom_boutique_livraison (item = numéro du compagnon) ; le portail et le jeu refusent un compagnon déjà possédé ou en cours de livraison.
- Cœur : patch 07 (XP, butin, nom, connexion du bot). Playerbot : gTabCustom (onglet imposé). Module classes : Nécropole, BotTalents ignore les compagnons, la boutique laisse le type 2.

**Addon Compagnons** (boutons Compagnons et Boutique après Talents, /cpg, /boutique) : galerie des 32 (cadre de la couleur de rareté, grisés avec le prix sinon, clic = achat), fiche (stuff de base, cou, anneaux, bijoux, orbes, artefacts : glisser ou clic droit dans les sacs, clic droit pour retirer ; caractéristiques ; Invoquer / Renvoyer), page Talents à la molette, boutique en jeu (même catalogue, recopié par le portail dans portail_catalogue).

**Numéros** : sorts 46000-46990, objets 1001000-1009999 (orbes 1001000-1001254, pierres 1001279-1001546), Nécropole 62459-62499, talents 63870-63915, onglet 426, ligne 918.
