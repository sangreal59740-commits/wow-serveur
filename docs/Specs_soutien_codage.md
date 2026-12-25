**Spés soutien : codage (29/11/2026)**

Les 6 spés soutien conçues les 25 et 26/11 sont codées. Leur conception est dans « Nouvelles classes et soutiens ».

# Ce qui est en place

| Spé | Classe | Onglet de talents | Ligne de grimoire | Sorts |
|---|---|---|---|---|
| Seigneur de guerre | Guerrier | 164 (à la place de Fureur) | 256, renommée | 47000-47099 |
| Pisteur | Chasseur | 362 (à la place de Survie) | 51, renommée | 47100-47199 |
| Maître des ruses | Voleur | 183 (à la place de Finesse) | 39, renommée | 47200-47299 |
| Oracle | Prêtre | 201 (à la place de Discipline) | 613, renommée | 47300-47399 |
| Animiste | Métamorphe (4e spé) | 427 (nouveau) | 919 (nouvelle) | 47400-47499 |
| Éclaireur | Sniper (4e spé) | 428 (nouveau) | 920 (nouvelle) | 47500-47599 |

Autres plages :
- talents : sorts 48000-48799, lignes Talent.dbc à partir de 3600 ;
- sorts d'apprentissage : 48800-48999 ;
- créatures : étendards 990600-990603, totems de l'Animiste 990610-990613, Loup spectral 990620 ;
- groupes exclusifs : 910-913.

Les sorts normaux s'achètent chez les maîtres de classe. Les sorts des paliers 4 et 7 s'apprennent par talent.

**Règle des soutiens** : un buff posé sur un allié profite aussi au lanceur. Elle est codée pour les 6 nouvelles spés, ainsi que pour le Lien (Toile protectrice, Lien de force, Tissage rapide, Cocon, Fil du destin, Infusion de trame) et le Passeur (âmes, Bouclier d'âme, Garde du passeur, Passage).

**Bots** :
- les bots dont l'arbre imposé est une spé soutien lancent ses sorts ;
- pour Animiste et Éclaireur, l'IA de secours fait tout ;
- pour les 4 classes vanilla, elle ne fait que lancer les sorts, l'IA de playerbot garde le reste.

**Talents remis à zéro** : les talents des arbres Fureur, Survie, Finesse et Discipline sont effacés, ainsi que les sorts qu'ils donnaient (Sanguinaire, Infusion de puissance, etc.). Les points sont rendus à la connexion.

**Au passage** : la ligne de grimoire de la Nécropole (918) n'avait pas d'entrée SkillRaceClassInfo. Elle est ajoutée.

# Approximations

**Coups critiques** : seuls les critiques des sorts comptent, pas ceux des attaques blanches. Cela concerne l'Étendard du roi, Sang du meneur et Vision de l'oracle.

**Seigneur de guerre**
- Les étendards sont des totems (emplacement feu) dont les auras sont posées par le serveur chaque seconde.

**Pisteur**
- La Grande Traque : « ne peut ni fuir ni disparaître » n'est pas fait, et le faucon ne frappe pas.
- Leurre : le familier provoque les 3 ennemis les plus proches.

**Maître des ruses**
- Ficelles du métier : le tank est l'allié que frappe la cible du voleur, ou un allié en posture défensive, en forme d'ours ou sous Fureur vertueuse.
- Larcin : le buff volé va au voleur.
- Croc-en-jambe : le prochain coup de chaque allié fait le double de dégâts, au lieu d'un critique garanti.
- Nuée d'ombres : les doubles sont des dégâts en plus, sans modèle visible. Les coups de grâce rendent leurs points de combo environ 1 s après le coup.

**Oracle**
- Expiation compte tous les dégâts du prêtre, pas seulement le Sacré.

**Animiste**
- Éveil rapide apprend une seconde version du sort (50 %, recharge de 5 min).

**Éclaireur**
- Caisse de munitions : distribuée directement au groupe à 30 m, sans caisse à ramasser.
- Drone de repérage : un effet sur la cible, sans drone visible.
- Tir de signal : +5 % de critique pour le groupe en général, pas seulement contre la cible.
- Le bonus de portée de l'Aspect de l'éclaireur et celui d'Opération Tempête ne sont pas faits.

# Fichiers

**Générateur incrémental** : `custom/soutiens/`.
- `sortie.py` part des fichiers installés (le patch-3.MPQ du client et les DBC du serveur) et n'ajoute que ses propres lignes.
- Il produit `patch-3.MPQ`, `srv/*.dbc`, `soutiens.sql`, `reset_soutiens.sql` et `modules/classes/src/SoutiensData.h`.

**Module** : `Soutiens.cpp` (Seigneur de guerre et répartition), `Pisteur.cpp`, `Ruses.cpp`, `Oracle.cpp`, `Animiste.cpp`, `Eclaireur.cpp`.

**Installation** :
1. Remplacer le patch client et les 5 DBC du serveur : Talent, TalentTab, SkillLineAbility, SkillLine, SkillRaceClassInfo.
2. Lancer `lancer_soutiens.bat`, base lancée.
3. Vider le WDB.
