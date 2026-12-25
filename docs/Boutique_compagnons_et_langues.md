# Boutique des compagnons, Teams et langues (décisions du 27/11/2026)

Complète « Nouvelles classes et soutiens » (liste des 32 compagnons, prix, règles).

## Limite de compagnons et groupe de 6 (codé le 27/11)
- 5 compagnons au maximum avec soi, dès le niveau 10 (avant : « Les compagnons sont disponibles à partir du niveau 10 »). L'achat reste possible avant le niveau 10.
- Rémy Deux-Fois offert à chaque personnage qui passe niveau 10 (courrier avec sa pierre et message en jeu ; aussi aux personnages déjà au-dessus du niveau 10, à leur connexion). Depuis le 29/11 : plus de pierre, il s'appelle depuis l'onglet Compagnons.
- Groupe de 6 : vrais joueurs et compagnons mélangés ; les compagnons servent à compléter. Le jeu n'affiche que 4 coéquipiers : le 6e membre (un compagnon de préférence, sinon le dernier arrivé) est montré par l'addon (cadre sous les coéquipiers : nom, PV, mana, clic pour cibler, Maj + glisser pour déplacer). Il compte normalement pour l'XP, les quêtes, le butin et l'instance.
- Un vrai joueur invité dans un groupe plein : un compagnon lui cède sa place.
- Passage en raid : le 6e passe dans le sous-groupe 2.
- Donjons : tous les monstres (boss compris) ont +20 % de PV et de dégâts, quel que soit le mode et la taille du groupe, pour pousser à jouer à 6.
- Buff « Groupe complet » (sort 46991, icône Prière de robustesse) : 6 vrais joueurs, aucun bot, tous dans le même donjon ; +50 % d'XP sur les monstres du donjon. Il part dès que la condition n'est plus remplie.
- Attention : compagnons.sql supprime les sorts 46000-46999. Si on le relance, relancer aussi lancer_groupe6.bat (sort 46991), et le générateur des compagnons doit garder 46991 dans le patch du jeu.

## Équilibrage des compagnons (27/11)
- Dégâts et soins : gris 44 %, vert 63 %, bleu 80 %, épique 99 %, légendaire 130 % (puissance de rareté x baisse de 45 / 30 / 20 / 10 / 0 %).
- Tanks : dégâts 28 / 45 / 60 / 77 / 104 %, menace relevée d'autant (même menace qu'avant).
- Version plus douce si besoin après les tests : gris 55 % (tank 40 %), vert 70 % (tank 55 %).

## Sortie par vagues (saison 1, environ 5 mois)

| Vague | Quand | Compagnons |
|---|---|---|
| Lancement (12) | Jour 1 | Gris : Garde Thomas, Frère Paxton, Remy « Deux-Fois », Gornek, Grull Faucon-du-Vent. Verts : Maréchal Dughan, Magatha Totem-Sinistre, Hogger. Bleus : Muradin, Brann Barbe-de-Bronze. Épique : Uther. Légendaire : Arthas (ou Illidan) |
| Vague 2 | +1 mois | Zureetha, Sarvis, Gryan Fortepique, Mathias Shaw, Moira |
| Vague 3 | +2 mois | Khelden, Mankrik, Hamuul, Cairne, Illidan |
| Vague 4 | +3 mois | Gazlowe, Valeera, Tyrande, Varok Saurcroc, Thrall |
| Vague 5 | +4 mois | Dame Liadrin, Rexxar, Vol'jin, Sylvanas, Jaina |

Composition du lancement décidée par Alexis (5 gris, 3 verts, 2 bleus, 1 épique, 1 légendaire) ; noms et vagues proposés par Claude, à valider.
Les compagnons pas encore sortis restent visibles dans la galerie, grisés avec « Bientôt » (« bientot » dans boutique.json ; l'addon est à adapter).

## Teams (lots de 5 à -20 %)

Chaque Team : 1 tank, 1 soin, 3 DPS ou soutien.

| Team | Compagnons | Prix normal | Prix Team |
|---|---|---|---|
| Grise | Garde Thomas, Frère Paxton, Remy, Gornek, Grull | 2 500 | 2 000 Gen |
| Verte | Maréchal Dughan, Magatha, Mathias Shaw, Hogger, Gazlowe | 5 000 | 4 000 Gen |
| Bleue | Muradin, Hamuul, Valeera, Brann, Dame Liadrin | 10 000 | 8 000 Gen |
| Épique | Cairne, Uther, Varok Saurcroc, Rexxar, Vol'jin | 20 000 | 16 000 Gen |
| Légendaire | Arthas, Thrall, Illidan, Sylvanas, Jaina | 30 000 | 24 000 Gen |
| Alliance | Muradin, Uther, Mathias Shaw, Brann, Jaina | 15 000 | 12 000 Gen |
| Horde | Cairne, Thrall, Varok Saurcroc, Rexxar, Vol'jin | 22 000 | 17 600 Gen |
| Fléau et Ombres (option) | Arthas, Moira, Illidan, Valeera, Sylvanas | 22 000 | 17 600 Gen |

Règles proposées (à valider) : une Team n'est en vente qu'une fois ses 5 compagnons sortis ; si le joueur possède déjà un membre, il ne paie que les manquants, à -20 % (Rémy étant offert, la Team Grise revient à 1 600 Gen).

## Autres articles prévus
- 15 skins : 1 500 à 6 000 Gen.
- 10 objets utiles : 500 à 1 000 Gen.
- Jouets et mascottes : 100 à 1 000 Gen (nombre à fixer, estimation 20).

## Estimation des revenus (une saison)
Conversion : environ 0,90 € les 100 Gen (packs 5 € = 500, 10 € = 1 050, 20 € = 2 200, 50 € = 6 000). Catalogue complet d'une saison (compagnons en Teams) : 136 350 Gen, environ 1 230 €.

| Joueurs inscrits | Prudente (7 % payeurs, 22 €) | Moyenne (12 %, 54 €) | Haute (18 %, 126 €) |
|---|---|---|---|
| 200 | 316 € | 1 296 € | 4 536 € |
| 500 | 790 € | 3 240 € | 11 340 € |
| 1 000 | 1 580 € | 6 480 € | 22 680 € |
| 5 000 | 7 900 € | 32 400 € | 113 400 € |

Variante demandée par Alexis : panier prudent (22 €) avec 40 % de payeurs, soit 8,80 € par inscrit et par saison : 300 → 2 640 €, 1 200 → 10 560 €, 2 500 → 22 000 €, 6 000 → 52 800 €, 15 000 → 132 000 €, 20 000 → 176 000 €, 25 000 → 220 000 €, 30 000 → 264 000 €, 50 000 → 440 000 € (avant PayPal). 40 % est très optimiste (2 à 10 % dans un jeu gratuit, 20 à 30 % réaliste ici). 15 000 inscrits = serveur moyen (1 500 à 3 000 actifs).

Frais PayPal environ 5 % à déduire. Revenu sur la durée de vie du joueur, relancé par chaque nouvelle saison. Objectif réaliste : 200 à 500 inscrits la première année (10 à 20 % d'actifs). Risque juridique : contenu Blizzard, boutique payante sur serveur privé.

## Langues (à faire après les tests et les soutiens)
Choix de langue : français, anglais, russe, chinois. Ordre conseillé : anglais, puis russe, puis chinois.
- Client : un patch-3 par langue, installé par le launcher selon le choix du joueur.
- Base du monde : traductions vanilla existantes ; contenu custom à traduire.
- Messages des modules serveur : table de textes par langue, choisie selon la langue du client.
- Addons : détection de la langue du jeu et fichiers de textes.
- Site et launcher : sélecteur de langue.
- Traductions par Claude ; relecture par un locuteur natif pour le russe et le chinois.
