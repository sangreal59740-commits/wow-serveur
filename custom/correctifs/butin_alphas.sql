-- Alphas (rares élites des tableaux) : un épique du monde de leur niveau à +-5 (niveau d'objet) ;
-- aucun épique à ce niveau : 2 bleus de leur niveau.
DROP TEMPORARY TABLE IF EXISTS tmp_niv;
CREATE TEMPORARY TABLE tmp_niv AS SELECT DISTINCT -mincountOrRef - 993100 AS lv FROM creature_loot_template
  WHERE entry BETWEEN 992100 AND 992199 AND mincountOrRef BETWEEN -993199 AND -993101;
DROP TEMPORARY TABLE IF EXISTS tmp_loot;
CREATE TEMPORARY TABLE tmp_loot AS SELECT DISTINCT item FROM creature_loot_template WHERE mincountOrRef > 0
  UNION SELECT DISTINCT item FROM reference_loot_template WHERE mincountOrRef > 0;
DROP TEMPORARY TABLE IF EXISTS tmp_epiq;
CREATE TEMPORARY TABLE tmp_epiq AS SELECT i.entry, i.ItemLevel FROM item_template i JOIN tmp_loot l ON l.item = i.entry
  WHERE i.Quality = 4 AND i.class IN (2, 4) AND i.InventoryType > 0 AND i.requiredhonorrank = 0 AND i.RequiredReputationFaction = 0
  AND i.bonding IN (0, 1, 2) AND i.name NOT LIKE '%Deprecated%' AND i.name NOT LIKE 'Monster%' AND i.name NOT LIKE '%Test%' AND i.entry < 990000;
DELETE FROM reference_loot_template WHERE entry BETWEEN 993101 AND 993199;
INSERT INTO reference_loot_template (entry, item, ChanceOrQuestChance, groupid, mincountOrRef, maxcount, condition_id, comments)
  SELECT 993100 + n.lv, e.entry, 0, 1, 1, 1, 0, 'Custom monde : epique du niveau (+-5)'
  FROM tmp_niv n JOIN tmp_epiq e ON e.ItemLevel BETWEEN n.lv - 5 AND n.lv + 5;
DROP TEMPORARY TABLE IF EXISTS tmp_ok;
CREATE TEMPORARY TABLE tmp_ok AS SELECT DISTINCT entry FROM reference_loot_template WHERE entry BETWEEN 993101 AND 993199;
DROP TEMPORARY TABLE IF EXISTS tmp_bleus;
CREATE TEMPORARY TABLE tmp_bleus AS SELECT * FROM reference_loot_template WHERE entry BETWEEN 993001 AND 993099;
DROP TEMPORARY TABLE IF EXISTS tmp_niv2;
CREATE TEMPORARY TABLE tmp_niv2 AS SELECT lv FROM tmp_niv;
INSERT INTO reference_loot_template (entry, item, ChanceOrQuestChance, groupid, mincountOrRef, maxcount, condition_id, comments)
  SELECT b.entry + 100, b.item, b.ChanceOrQuestChance, b.groupid, b.mincountOrRef, b.maxcount, b.condition_id, 'Custom monde : bleu (pas d''epique a ce niveau)'
  FROM tmp_bleus b WHERE b.entry - 993000 IN (SELECT lv FROM tmp_niv2) AND b.entry + 100 NOT IN (SELECT entry FROM tmp_ok);
UPDATE creature_loot_template SET maxcount = IF(-mincountOrRef IN (SELECT entry FROM tmp_ok), 1, 2)
  WHERE entry BETWEEN 992100 AND 992199 AND mincountOrRef BETWEEN -993199 AND -993101;
DROP TEMPORARY TABLE tmp_niv; DROP TEMPORARY TABLE tmp_niv2; DROP TEMPORARY TABLE tmp_loot; DROP TEMPORARY TABLE tmp_epiq;
DROP TEMPORARY TABLE tmp_ok; DROP TEMPORARY TABLE tmp_bleus;
SELECT 'Alphas : epiques' AS etape, COUNT(*) AS nb FROM creature_loot_template WHERE entry BETWEEN 992100 AND 992199 AND mincountOrRef BETWEEN -993199 AND -993101 AND maxcount = 1
UNION ALL SELECT 'Alphas : 2 bleus', COUNT(*) FROM creature_loot_template WHERE entry BETWEEN 992100 AND 992199 AND mincountOrRef BETWEEN -993199 AND -993101 AND maxcount = 2;
