# Armes des compagnons avec les stats de la pièce « Arme » du stuff de base (28/11)
# Les armes générées étaient partagées entre compagnons (Thomas, Cairne, Muradin...) : chaque compagnon reçoit ses propres
# copies (objets 1002000 et plus, une par emplacement et par tranche de 5 niveaux), avec endurance et stat principale
# (23 au niveau 60 en bleu, x niveau / 60 x ratio de rareté, partagées entre les armes portées ; le bouclier ne porte rien).
# Usage : python3 gen_armes_stats.py CompagnonsData.h armes_compagnons.sql   (réécrit les tableaux A_ du .h)
import re, sys
chemin_h, chemin_sql = sys.argv[1], sys.argv[2]
h = open(chemin_h, encoding='utf-8').read()
STUFF = [60, 80, 100, 120, 140]
STAT = {0: 4, 1: 3, 3: 5}          # Force, Agilité, Intelligence
arr = {m.group(1): [int(x) for x in m.group(2).split(',') if x.strip()] for m in re.finditer(r'static const (?:uint32_t|uint8_t) (\w+)\[\] = \{([^}]*)\};', h)}
sql = ["-- Armes propres à chaque compagnon, avec endurance et stat principale (généré par gen_armes_stats.py)",
       "DELETE FROM item_template WHERE entry BETWEEN 1002000 AND 1002999;",
       "DROP TEMPORARY TABLE IF EXISTS tmp_arme;",
       "CREATE TEMPORARY TABLE tmp_arme LIKE item_template;"]
suivant = 1002000
zero = ", ".join("stat_type%d=0, stat_value%d=0" % (k, k) for k in range(3, 11))
for m in re.finditer(r'^\s+\{ (\d+), "(\w+)", "[^"]*", (\d+), (\d+), (\d+), (\d+), (\d+), (\d+), (\d+), (\d+), (\d+).*?(A_\w+), (\d+), (G_\w+),', h, re.M):
    rar, stat, A, n, G = int(m.group(3)), int(m.group(10)), m.group(12), int(m.group(13)), m.group(14)
    genres = arr[G]
    portees = [i for i in range(n) if genres[i] != 11]
    nouveau = list(arr[A])
    for i in portees:
        for t in range(12):
            src = arr[A][i * 12 + t]
            lv = min(60, 5 * t + 3)
            v = round(23 * (lv / 60) * (STUFF[rar] / 100) / len(portees))
            e = suivant
            suivant += 1
            nouveau[i * 12 + t] = e
            stats = ("stat_type1=7, stat_value1=%d, stat_type2=%d, stat_value2=%d" % (v, STAT.get(stat, 4), v)) if v > 0 \
                else "stat_type1=0, stat_value1=0, stat_type2=0, stat_value2=0"
            sql.append("INSERT INTO tmp_arme SELECT * FROM item_template WHERE entry=%d;" % src)
            sql.append("UPDATE tmp_arme SET entry=%d, Flags=0, maxcount=0, %s, %s, spellid_1=0, spelltrigger_1=0, dmg_min2=0, dmg_max2=0, dmg_type2=0 WHERE entry=%d;"
                       % (e, stats, zero, src))
            sql.append("INSERT INTO item_template SELECT * FROM tmp_arme; DELETE FROM tmp_arme;")
    h = re.sub(r'static const uint32_t %s\[\] = \{[^}]*\};' % A, 'static const uint32_t %s[] = { %s };' % (A, ", ".join(str(x) for x in nouveau)), h)
assert suivant < 1003000
sql.append("DROP TEMPORARY TABLE tmp_arme;")
sql.append("SELECT 'Armes des compagnons' AS etape, COUNT(*) AS nb FROM item_template WHERE entry BETWEEN 1002000 AND 1002999;")
# armes à distance : portée normale et type de munition (les modèles « Monster - » ont 0 et 0)
sql.append("UPDATE item_template SET RangedModRange = 100 WHERE entry BETWEEN 1001000 AND 1002999 AND class = 2 AND InventoryType IN (15, 25, 26);")
sql.append("UPDATE item_template SET ammo_type = 3 WHERE entry BETWEEN 1001000 AND 1002999 AND class = 2 AND subclass = 3;")
sql.append("UPDATE item_template SET ammo_type = 2 WHERE entry BETWEEN 1001000 AND 1002999 AND class = 2 AND subclass IN (2, 18);")
open(chemin_sql, 'w', encoding='utf-8').write("\n".join(sql) + "\n")
open(chemin_h, 'w', encoding='utf-8').write(h)
print(suivant - 1002000, "armes")
