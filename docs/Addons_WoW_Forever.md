# Addons D&D pour WoW Forever (màj 8 nov. 2026)

*Projet séparé du serveur local : ces addons visent le client WoW Forever (1.60.1), pas le client 1.12 du serveur. Les sources ne sont que sur le PC d'Alexis (C:\wow\Interface\AddOns pour ceux du client 1.12 ; dossier du client Forever pour ceux-ci). Gardé ici comme référence.*

Client Forever 1.60.1, `## Interface: 16001`. Restrictions Midnight actives (secret values) : toutes les lectures passent par des appels protégés ; les valeurs secrètes ne sont jamais calculées, on garde la dernière valeur lisible ou on les affiche telles quelles (SetText, StatusBar).

Style commun (Style.lua copié dans chaque addon) : parchemin, double bordure encre + filet rouge, coins runiques, police Morpheus, textures TGA maison (parchment, corner, divider, medallion, d20, glow, check, cross, seal). S.SCALE = 1.25 (taille globale), S.BOLD = 0.9 (faux gras). Maj + glisser déplace toute frame passée par S.MakeMovable. Le tilde « ~ » s'affiche mal en police FRIZQT.

Livraison : uniquement l'addon nouveau ou modifié, zip « à plat » (sans dossier intérieur) : « Extraire tout » crée directement le bon dossier. Alexis a eu le problème du double dossier (AddOns\X\X\...).

Données de jeu (Pisteur, Codex) : QuestieDB (github.com/Questie/QuestieDB, GPLv3, version Forever avec noms frFR). Les fichiers sont LUS comme texte par un analyseur Python (lualit.py), jamais exécutés. Scripts : gen_pisteur.py, gen_codex.py.

## Parchemin (v1.2)
Variations de stats à droite du personnage (largeur 300, fondu 4 s, reste si souris dessus), stats dérivées incluses. Régén. de mana et vitesse « instables » : affichées seulement avec une vraie stat ou un changement d'équipement. Maj + glisser. /parchemin test | move | reset.

## Bouclier (v1.3)
Bulles joueur : DPS arme, Toi (% réduction physique), Niv. objet. Bulle ennemie (BouclierEnnemi), armure ennemie estimée. Maj + glisser. /bouclier reset | dps | ilvl | on | off.

## Grimoire
Bouton d20. 6 médaillons, verdict du maître du jeu, équipement, enchantements, consommables, réparations, améliorations, donjons. /grimoire | reset | cacher.

## Fiche
Deux bandeaux de la largeur de CharacterFrame, s'ouvrent avec C. /fiche | on | off.

## Chronique (v1.1)
Damage meter sur C_DamageMeter. Instant / Global / Historique. Familiers fusionnés hors combat. Clic sur une ligne : détail des sorts, en direct en combat. /chro. (Une version 1.12 existe aussi sur le PC pour le serveur local, patchée pour afficher le nom des compagnons via CPG_S6Nom.)

## Destin (v1.1)
Dé d20 au-dessus du cadre de la cible ; sur un joueur : inspection, pouf de fumée, ilvl coloré ±15 %. /destin test | reset.

## Comptoir (v1.0.2)
Achat de marchandises à l'hôtel des ventes sous un prix max et dans un budget (2 clics). Bloquait sur « Patiente » (pas de COMMODITY_PRICE_UPDATED reçu) : secours au bout de 2,5 s + capture des refus du jeu (ADDON_ACTION_BLOCKED, UI_ERROR_MESSAGE...). /comptoir debug. Achat réel PAS ENCORE confirmé en jeu. Plan B si l'achat par addon est interdit : pré-remplir la quantité dans la fenêtre d'achat du jeu.
Contexte : sacs vendus 2 pa au marchand (6 étoffes de lin + 3 fils grossiers à 10 pc) ; rentable sous 28 pc l'étoffe.

## Pisteur (v1.1)
/pnj nom : point sur la carte et la minicarte (C_Map.SetUserWaypoint + C_SuperTrack). Fenêtre de recherche (nom FR/EN, fonction, sans accents, PNJ de ta zone d'abord), clic droit = ouvre la carte, « Retirer le point ». Environ 6 500 PNJ (sans ceux des donjons). Global Pisteur_Search(nom) appelé par le Codex.

## Codex (v1.0)
Journal des donjons : 25 donjons et raids classiques (liste à gauche, triés par niveau). Onglet Quêtes : quêtes dans le donjon / à l'extérieur, statut (terminée, prête, en cours avec objectifs en direct, disponible, bloquée, niveau), filtres faction/classe et répétables. Détail : donneur et receveur (clic = copie du nom + bouton Pisteur, Maj+clic = Pisteur direct), objectifs, récompenses, chaîne complète des prérequis, quêtes facultatives, suite. Onglet Boss et butin. Onglet Carte : tuiles C_Map.GetMapArtLayerTextures, étages. /codex ou /donjon. Limites : pas de taux de drop, pas de position des boss sur la carte, pas d'argent en récompense.

## À faire / limites
- Fiche, Chronique, Destin, Parchemin v1.2, Comptoir, Pisteur et Codex pas encore testés en jeu (simulés hors jeu).
- Armure ennemie : estimation.
- Données vanilla à ajuster aux nouveautés de Forever.
- Portage possible vers le client 1.12 du serveur local (Lua 5.0, API différente).
