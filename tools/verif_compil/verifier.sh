#!/bin/bash
# Vérifie la syntaxe d'un ou plusieurs fichiers C++ (chemins relatifs à core/, ex. src/modules/compagnons/src/CompagnonsModule.cpp).
# Recopie d'abord les modules du projet dans la copie préparée par preparer.sh.
# Usage : tools/verif_compil/verifier.sh /chemin/vers/wow-serveur /chemin/de/travail fichier.cpp [...]
P=$(cd "$1" && pwd); W=$2; shift 2
S=$(cd "$(dirname "$0")" && pwd)/stub
for m in "$P"/modules/*/; do n=$(basename "$m"); cp -r "$m". "$W/core/src/modules/$n/"; done
cd "$W/core"
for f in "$@"; do
  g++ -std=c++20 -fsyntax-only -w -Isrc -Isrc/game -Isrc/shared -Isrc/framework -Idep/include -Idep/include/utf8cpp -Idep/g3dlite \
    -Idep/recastnavigation -Idep/recastnavigation/Detour/Include -Idep/recastnavigation/Recast/Include \
    -Isrc/modules/PlayerBots -Isrc/modules/PlayerBots/playerbot -Isrc/modules/modules/src -Isrc/modules -I"$S" -I/usr/include/mysql \
    -DENABLE_MODULES -DENABLE_PLAYERBOTS -DMANGOSBOT_ZERO -DCMANGOS -DENABLE_COMPAGNONS -DEXPANSION=0 -DVERSION='"x"' -DSYSCONFDIR='"x"' \
    "$f" 2>&1 | grep -E "error" | head -20
  echo "$f rc=${PIPESTATUS[0]}"
done
