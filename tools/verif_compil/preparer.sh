#!/bin/bash
# Prépare sous Linux une copie des sources du serveur comme la compilation GitHub (sources.txt + overlay + patches + modules),
# pour vérifier la syntaxe du C++ avant de pousser (la vraie compilation Windows prend ~18 min).
# Usage : tools/verif_compil/preparer.sh /chemin/vers/wow-serveur /chemin/de/travail
set -e
P=$(cd "$1" && pwd); W=${2:-/tmp/wow-src}
mkdir -p "$W" && cd "$W"
grep -v '^#' "$P/sources.txt" | while read dir url sha; do
  [ -z "$dir" ] && continue
  [ -d "$dir/.git" ] && continue
  mkdir -p "$dir"; git -C "$dir" init -q; git -C "$dir" fetch -q --depth 1 "$url" "$sha"; git -C "$dir" checkout -q FETCH_HEAD
done
[ -d "$P/overlay" ] && cp -r "$P/overlay/." core/
for p in "$P"/patches/*.patch; do git -C core apply --whitespace=nowarn "$p"; done
for m in "$P"/modules/*/; do n=$(basename "$m"); mkdir -p core/src/modules/$n && cp -r "$m". core/src/modules/$n/; done
echo "Sources prêtes dans $W/core"
