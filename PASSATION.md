# Passation : serveur WoW Classic « Genesis » (projet d'Alexis)

Document pour le Claude qui reprend le projet. À lire en entier avant de toucher quoi que ce soit.
État au 29/11/2026 (dernière session de travail), rédigé le 25/12/2026.

---

## 1. Le projet en bref

Serveur WoW Classic 1.12 local, très modifié, basé sur **SPP Classics V2 vanilla** (CMaNGOS classic + playerbots).
Nom provisoire : **Genesis**. Alexis y joue avec des bots IA (et bientôt son neveu et des amis), avec :

- des **classes custom** : Nécromancien (6), Métamorphe, Sniper (10), et 3 nouvelles classes 12 à 14 : Tisserand de vie (12), Fossoyeur (13), Martyr (14) ;
- une **4e spé** pour chaque classe vanilla (Paladin Soleil, Guerrier Berserker, Démoniste Transfuge, Chaman Ruines, Mage Nature, Voleur Fantôme, Chasseur Infirmier, Prêtre Corrompu) ;
- des **spés soutien** (Seigneur de guerre, Pisteur, Ruses, Oracle, Animiste, Éclaireur) ;
- des **vagues de bots** (275 bots niveau 1 par vague, spé imposée) qui montent avec lui, plus pull et IA améliorée ;
- des **compagnons** : personnages connus de WoW (Thomas, Gornek, Grull, Rémy, Paxton, Liadrin...), achetés en « Gen », invoqués depuis l'onglet Compagnons de l'addon, groupe de 6 en donjon ;
- logement (maisons), reliques/artefacts, modes de jeu, donjons niveau 40/50, raids 10/20, mythique, métiers qui donnent de l'XP, routes plus rapides, 3 spés par perso ;
- un portail web + launcher (dossier `portail/`) : **ne jamais afficher ni mentionner les bots sur le site ou le launcher** (ils comptent comme joueurs en ligne).

Les docs de conception sont dans le dossier `docs/` de ce dépôt (copie du Projet claude.ai « WOW », voir §10).

---

## 2. Règles de travail avec Alexis (indispensables)

1. **Français uniquement**, tutoiement, ton direct et familier, réponses courtes : il demande des détails s'il en veut.
2. **Jamais de tiret cadratin (—)** dans ce que tu écris.
3. **Ne lance aucune installation sans son feu vert.** Il cumule ses demandes en jouant puis dit « **maj** » (= « mets à jour »). Tant qu'il n'a pas dit « maj » pour CETTE version, tu ne touches pas à son PC. Une phrase comme « je t'ai dis de rien faire » ou « juste prend mes info » veut dire : tu notes, tu ne codes pas.
4. **On énumère avant une maj** : liste courte des fichiers et de ce que chacun change, puis tu attends « maj ».
5. `mangosd.exe` ne s'installe **que serveur fermé** (sinon l'écriture est refusée).
6. **Chaque fichier livré est vérifié par md5** (tu relis le fichier sur le PC et compares).
7. **Ne livre que les fichiers nouveaux ou modifiés** (addons compris, pas tout le dossier).
8. Commits git : terminer le message par les lignes d'attribution que le système te donne. Il a un hook qui propose de commit/push en fin de tour : si Alexis a dit de ne rien faire, tu refuses.
9. Quand il signale un bug, cherche la cause réelle (journal, plantage, base) avant de corriger. Il a très mal pris une compilation de 20 min « pour rien » : explique ce que tu sais et ce que tu ne sais pas, sans enrober.
10. Il joue en même temps que tu travailles : chaque compilation prend ~18 min, regroupe les corrections.

---

## 3. Dépôt GitHub

- Dépôt : `https://github.com/sangreal59740-commits/wow-serveur` (public, branche `main`). Le GitHub relié à Claude est un autre compte : pousse avec les identifiants que la session fournit (add_repo / proxy git).
- `sources.txt` : fige chaque dépôt d'origine sur un commit (cœur `celguar/mangos-classic` a4e22a9, playerbots, modules vendor). Les sources d'origine ne sont pas copiées ici.
- `overlay/` : fichiers du cœur remplacés tels quels (rare).
- `patches/*.patch` : modifications du cœur, appliquées dans l'ordre par `git apply` :
  - 01 classes custom (Object, Player, StatSystem, Spell, SpellEffects, DBCStores)
  - 02 tableaux de primes, 03 visibilité des maisons, 04 bonus or/prestige, 05 bonus reliques
  - 06 classes 12 à 14
  - 07 compagnons : nom affiché dans la réponse au CMSG_NAME_QUERY (`gCpgNom`), groupe, butin
  - 08 pierres (obsolète depuis le 29/11 : les pierres de compagnon sont retirées, le hook OnUseItem reste)
  - 09 groupe de 6
  - 10 chuchotement d'un compagnon par son nom affiché (`gCpgParNom`), silence des requêtes « BOT\t » de l'addon Mangosbot
  - 11 multiplicateur des valeurs de sort `gSortEchelle` dans `WorldObject::CalculateSpellEffectValue` (sorts de compagnon au-dessus de leur niveau)
  - Pour créer ou modifier un patch : partir de l'état « patches précédents appliqués », éditer, puis `diff -u` avec en-têtes `a/src/...` et `b/src/...`, et vérifier par `git apply -R --check`.
- `modules/<nom>/src` : modules CMaNGOS (classe `Module`, hooks OnCast, OnHit, OnDealDamage, OnUpdate, OnRemoveMember...). Chacun est ajouté à la compilation par le workflow. Modules : classes, compagnons, donjons, fiche, maisons, metiers, modes, raids, reliques, routes, specs, vagues.
- `custom/` : générateurs Python + SQL + bats livrés dans `C:\SPP_Classics V2\Custom` sur le PC (voir §5).
- `custom/addons/` : addons maison (Compagnons, BotsPull, CadresPlus, Confort, FicheStats, NiveauObjet, Reliques, ShaguDPS-Invocations, VenteHV, pfQuest...). D'autres addons d'Alexis (Chronique, Parchemin, Bouclier, Grimoire, Fiche, Destin, Comptoir) sont **seulement sur son PC**, dans `C:\wow\Interface\AddOns` (Chronique.lua a été modifié le 29/11 pour compter le 6e membre).
- `portail/` : site + launcher.
- `tools/` : `verif_compil/` (vérification syntaxique sous Linux), `plantages/` (lecture des rapports de plantage), `routes/`.

### Workflows (onglet Actions)
- `build.yml` : à chaque push sur `main` touchant `overlay/`, `patches/`, `modules/`, `sources.txt` ou le workflow. Windows, RelWithDebInfo, ~18 min. Résultat : artefact `mangosd` (exe + pdb, 14 jours) et **branche `binaires`** (un seul commit « mangosd <sha source> » avec `mangosd.exe`). Récupérer : `git fetch origin binaires && git show origin/binaires:mangosd.exe > mangosd.exe`. Vérifier que le message du commit binaires porte bien le sha que tu veux installer (deux builds en parallèle peuvent finir dans le désordre).
- `symboles.yml` : workflow_dispatch avec `run_id` + adresses RVA : traduit un plantage en fonctions/lignes avec le pdb. Pratique si le déclenchement de workflows est possible dans ta session.
- `outils.yml`, `portail.yml` : outils et site.
- Suivre un build : `gh run list --limit 3`, `gh run watch <id> --exit-status` (en arrière-plan).

---

## 4. Le PC d'Alexis (Windows, nommé « pchat »)

La session doit être liée à son PC (outils `mcp__remote-devices__*`). Dossiers connectés : `C:\SPP_Classics V2`, `C:\wow`, `C:\Program Files (x86)\World of Warcraft\_forever_\Interface\AddOns`.

| Quoi | Chemin |
|---|---|
| Serveur (exe) | `C:\SPP_Classics V2\SPP_Classics_V2\SPP_Server\Server\Binaries\Vanilla\Bin64\mangosd.exe` |
| Rapports de plantage | `...\Bin64\Crashes\a4e22a91_mangosd.exe_[J-M_H-M-S].txt` (+ .dmp) |
| Journal serveur | `C:\SPP_Classics V2\SPP_Classics_V2\SPP_Server\Settings\vanilla\logs\Server.log` (réécrit à chaque démarrage : à lire AVANT qu'il relance) |
| Config | `...\SPP_Server\Settings\vanilla\mangosd.conf`, `aiplayerbot.conf` |
| Base MySQL (fichiers) | `...\SPP_Server\Server\Database\data\classicmangos` (monde, MyISAM pour item_template) et `classiccharacters` (InnoDB) |
| SQL et bats du projet | `C:\SPP_Classics V2\Custom` (lancer_*.bat, *.sql) |
| Client et addons joués | `C:\wow` (addons dans `C:\wow\Interface\AddOns`, cache `C:\wow\WDB`) |

Le menu SPP a une **option 2 = base de données seule**. Les bats se lancent base seule, serveur arrêté.

---

## 5. Procédure de mise à jour (à suivre à la lettre)

1. Coder, vérifier la syntaxe (§7), commit, push, attendre le build.
2. Énumérer à Alexis ce qui va être installé. Attendre « maj ». Il ferme le serveur.
3. Livrer : `SendUserFile` sur chaque fichier (donne un `file_uuid`), puis `mcp__remote-devices__device_commit_files` avec `fileUuid`, `devicePath` et **`expectedMtimeMs`** (mtime actuel du fichier sur le PC, lu par `device_list_dir`/`device_stage_files`). Écriture refusée si mangosd tourne.
4. Vérifier : `device_stage_files` sur les fichiers installés, puis `md5sum` du fichier stagé sous `/mnt/user-data/uploads/...` = md5 local.
5. S'il y a du SQL : le livrer avec son `lancer_xxx.bat` dans `Custom`. Lui dire : **base seule (option 2), lancer le bat, attendre « Termine », vider `C:\wow\WDB`, puis seulement démarrer le serveur.**

**Piège qui a coûté cher deux fois** : le serveur charge `item_template` et `spell_template` **une seule fois au démarrage**. Un SQL passé pendant que le serveur démarre ou tourne n'est pas pris (le 29/11, le bat a modifié les armes 3 s après le chargement des objets). Pour vérifier : comparer la date de modification de `item_template.MYD` à la ligne « Loaded N item prototypes » de Server.log, ou staguer `item_template.MYD/.MYI` dans une MariaDB locale et lire les valeurs.

---

## 6. Déboguer

### Journal et diagnostic des compagnons
Le module compagnons écrit dans Server.log :
- `Compagnons diag : <nom> (classe, onglet, rôle, IA module|playerbot) niveau, puissance x/y, armes MH/OH/distance, sorts connus/prévus (lancés N), munitions id xN, familier, cible, lancement` toutes les 15 s en combat ;
- `Compagnons diag : <nom> ... sort <id> sur <cible> : échec <code>` à chaque nouvel échec de lancement (codes = `SpellCastResult` du cœur : 60 pas prêt/GCD, 76 pas de familier, 77 pas assez de puissance, 89 hors de portée...) ;
- `... ne peut pas équiper <entrée> à l'emplacement <n> : erreur <InventoryResult>`.
Ces traces sont faites pour le débogage : on pourra les retirer quand tout marche.

### Plantages
Le rapport `.txt` donne la pile en « `boost_stacktrace_impl_return_nullptr+XXXX` ». Deux méthodes :
- `symboles.yml` (pdb, lignes exactes) ;
- hors ligne : `tools/plantages/res.py mangosd.exe XXXX ...` (pip install pefile capstone) avec **le mangosd.exe exact qui a planté** (celui de la branche binaires au moment du plantage). Le script retrouve l'export, la fonction (via .pdata) et les textes qu'elle référence (noms de fichiers des asserts, messages). `thunk.py` suit les sauts d'édition incrémentale, `callees.py` liste les fonctions appelées.
Un `abort()` en haut de pile = un `MANGOS_ASSERT` qui a échoué (souvent `WorldObject::GetMap` : objet hors carte).

### Base locale pour vérifier les données
Une MariaDB locale suffit : copier les `.frm/.MYD/.MYI` MyISAM stagés (ex. `item_template`) dans son datadir, `FLUSH TABLES`, interroger.

---

## 7. Vérifier la syntaxe avant de pousser

```
tools/verif_compil/preparer.sh <chemin wow-serveur> /tmp/wow-src      # une fois : sources figées + overlay + patches + modules
tools/verif_compil/verifier.sh <chemin wow-serveur> /tmp/wow-src src/modules/compagnons/src/CompagnonsModule.cpp
```
`rc=0` = la syntaxe passe (ne remplace pas le build Windows, mais évite de perdre 18 min sur une faute de frappe).
Pour un nouveau patch du cœur : éditer le fichier dans `/tmp/wow-src/core`, puis vérifier ce fichier de la même façon.

---

## 8. Ce qu'il faut savoir (leçons apprises)

**Cœur / sorts**
- Les modificateurs de sorts (talents) ne s'appliquent que si la famille du sort = famille de la classe du joueur. Le chasseur (famille 9) n'avait que 5 bits libres (pris par le Pisteur), le druide (7) aucun : les talents Animiste et Éclaireur sont donc gérés par le module.
- Les points de combo sont effacés dans `Spell::finish` après les coups : les remboursements sont différés (map `aRendre`, traitée à l'entretien).
- Les sorts custom sont des clones côté serveur (`INSERT INTO tmp SELECT * FROM spell_template WHERE Id=base; UPDATE ...`), côté client des lignes Spell.dbc tirées du Spell.dbc enUS d'origine. Colonnes 1.12 seulement (CasterAuraStateNot n'existe pas).
- **Jamais `GetMap()` sur un objet hors carte** (déconnexion, entrée de donjon, familier entre deux cartes) : `IsInWorld()` d'abord. Deux plantages du 29/11 venaient de là (SoutLogOut/AnimisteLogOut, puis auras de compagnon sur un familier hors carte). `ClassesModule::OnLogOut` est appelé depuis le destructeur de Player : le joueur n'est déjà plus sur une carte (helper `SAllie` dans SoutiensUtil.h).

**Compagnons (modules/compagnons, CompagnonsData.h généré par custom/compagnons/gen_compagnons.py)**
- Données par compagnon : `S_` sorts (id, niveau), `P_` 4 sorts principaux, `K_` talents clés, `T_` talents, `U_` ultime, `A_` armes (12 tranches de 5 niveaux par emplacement), `G_` genre d'arme.
- IA : les classes sans IA playerbot (6, 10, 12, 13, 14) et les 4e spés (onglet 3) utilisent `IASecours` (module) ; les autres, playerbot. Les deux peuvent tourner sur un même bot (ClassesModule::BotThink/NouvIA aussi).
- Depuis le 29/11 (build 20dc44c, **pas encore installé**) : les 4 sorts principaux sont appris quel que soit le niveau, et `gSortEchelle` réduit dégâts/soins/absorptions au prorata niveau / niveau du sort (min 20 %).
- Le 6e membre du groupe n'existe pas pour le client (groupe de 5) : cadre dédié S6 dans Compagnons.lua, globals `CPG_S6Nom`, `CPG_S6Classe` lus par ShaguDPS-Invocations et Chronique.
- Nom affiché : si le client demande le nom pendant que le bot est hors ligne, il reçoit le vrai nom du personnage (« Thomasjcia ») depuis la base. Le module renvoie maintenant le nom affiché toutes les 5 s.
- Les armes de compagnon (1001xxx et 1002000-1002479) sont des clones d'objets « Monster - » : les armes à distance avaient **RangedModRange = 0 et ammo_type = 0** (tir jamais à portée). Corrigé par `custom/correctifs/armes_distance.sql` (passé sur le PC le 29/11).
- Munitions : 2000 de leur niveau, réassort sous 1800. Chasseurs : familier appelé ou créé par `PlayerbotFactory::InitPet`.
- Pierres de compagnon retirées (inventaire nettoyé à la connexion), invoquer/renvoyer seulement dans l'onglet. Quitter le groupe ou exclure un compagnon = renvoi (`OnRemoveMember`), sauf déconnexion.
- Chuchotements de l'addon Mangosbot vers un compagnon : traités par patch 10 (plus de spam « Aucun joueur nommé »).

**Pull (modules/vagues)** : tank reconnu par `gRoleCustom` (compagnons, classes custom) puis rôle playerbot ; pull à 40 m même sans ligne de vue ; le reste du groupe attaque quand le monstre est en combat (`Assister`, action playerbot « attack my target »).

---

## 9. État au 29/11 et suite

### Installé sur le PC
`mangosd.exe` du commit **0a23e90** (munitions 2000) + addons Compagnons.lua, ShaguDPS-Invocations.lua, Chronique.lua + `armes_distance.sql` (passé, mais le serveur doit avoir redémarré APRÈS).

### Compilé mais pas installé (Alexis n'a pas encore dit « maj »)
Branche `binaires` = **20dc44c**, qui contient aussi 4381ac7 et ff6f37c :
- Liadrin (rôle distance sans moyen de frapper de loin) va au corps à corps ; Jugement traité comme offensif ;
- compagnon resté planté après un combat qui reprend le suivi ;
- 4 sorts principaux dès le départ + valeurs au niveau (patch 11) ;
- nom affiché renvoyé au client ;
- compteur de sorts lancés dans le diagnostic.
Avant d'installer : vérifier que le PC n'a pas reçu une autre version entre-temps (md5 du mangosd du PC).

### À faire / questions ouvertes
1. **Donjon** : Alexis dit qu'en donjon les compagnons ne font que l'auto-attaque. Le journal du 29/11 montre pourtant des lancements dans le Gouffre de Ragefeu (beaucoup d'échecs : énergie de Gornek, GCD, portée). À trancher avec le compteur « lancés » : un combat dehors, un en donjon, comparer.
2. **Grull** : sa fiche d'origine dit « tout familier » avec l'Appel du familier. On lui a mis le Sanglier temporaire du Sniper (62605). Lui proposer un familier permanent comme les chasseurs.
3. Les bêtes et invocations de compagnon gardent les stats de leur créature (non réduites par gSortEchelle).
4. Khelden (mage 4e spé) : `sorts 1/5` connus, les sorts sont échangés par le système de 4e spé (SwapSpells) ; à vérifier si ça le gêne.
5. Retirer les traces de diagnostic quand tout marche.
6. Grandes envies notées (voir mémoire et docs) : boutique Gen (site, launcher, en jeu), sortie des compagnons par vagues, Teams à -20 %, langue du jeu (fr/en/ru/zh), jeu à distance (VPS), neveu et amis, 4e spé tank du Nécromancien conçue par lui.

---

## 10. Docs et mémoire

Tous les docs de conception sont copiés dans le dossier **`docs/`** de ce dépôt (copie du 25/12, même contenu que le projet claude.ai « WOW ») :
- `docs/Classes_custom_conception.md` : Nécromancien, Métamorphe, Sniper (sorts, 9 arbres), règles de calcul, donjons (modes 40/50, mythique), raids, arme légendaire, 4e spés des classes vanilla, suivi du 01/11. À lire en premier pour les classes.
- `docs/Nouvelles_classes_et_soutiens.md` : classes 12 à 14 (Tisserand, Fossoyeur, Martyr), rôle soutien et groupes de 6, les 6 spés soutien, classement du 24/11, les 32 compagnons (sorts, talents, ultimes, équipement, orbes), Nécropole, mise en jeu des compagnons.
- `docs/Specs_soutien_codage.md` : codage des 6 spés soutien (plages d'ID, arbres, règles).
- `docs/Boutique_compagnons_et_langues.md` : boutique Gen, compagnons, langues.
- `docs/Addons_WoW_Forever.md` : addons maison pour le client WoW Forever (projet à part).

Le projet claude.ai **« WOW »** (outil Projects) contient les mêmes docs sous `claude/...`, plus `claude/Passation_serveur_WoW.md` (ce document) et l'autre jeu d'Alexis (`claude/Jeu_original.md`, `jeu-original/*`, `maison.py` : Olheim sous Unreal Engine 5, sans lien avec le serveur). Si tu modifies un doc, garde les deux à jour.

Pas dans le dépôt : les addons qui n'existent que sur le PC (C:\wow\Interface\AddOns : Chronique 1.12, Parchemin, Bouclier, Grimoire, Fiche, Destin, Comptoir, Codex, Sablier, PetitesBarres, ToutesBarres, Pisteur, !InterfaceFR, !LangueFR...). À récupérer par le pont quand le PC est connecté. Compagnons.lua et ShaguDPS-Invocations.lua sont dans le dépôt.

Plages d'ID utilisées (pour ne rien écraser) :
| Quoi | Plage |
|---|---|
| Sorts Tisserand/Fossoyeur/Martyr | 40000-42999 (Martyr 42000+) |
| Sorts soutien | 47000-47599, talents 48000-48799, sorts d'apprentissage 48800-48999 |
| Talent.dbc soutien | 3600+ |
| Sorts compagnons | 46000+ (talents/ultimes 46047...), 4e spés 55000+, Sniper 626xx |
| Objets compagnons | 1001255+ et armes 1002000-1002479 |
| Créatures | 990600-990620 (étendards, totems, loup spectral), alphas 9921xx, compagnon géant 990545, Héraut 990800-990805 |
| spell_group | 910-913 |
