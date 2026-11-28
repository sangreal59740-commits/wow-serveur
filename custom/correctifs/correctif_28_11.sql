-- Correctifs du 28/11
-- 1. Armes, boucliers et tenues des compagnons : effets de l'objet d'origine effacés
--    (proc de Lame-tonnerre, dégâts de Nature en plus...). Les pierres (sort 46990) ne sont pas touchées.
UPDATE item_template SET spellid_1=0, spelltrigger_1=0, spellcharges_1=0, spellcooldown_1=-1, spellcategory_1=0, spellcategorycooldown_1=-1,
  dmg_min2=0, dmg_max2=0, dmg_type2=0
  WHERE entry BETWEEN 1001255 AND 1009999 AND class IN (2, 4) AND spellid_1 <> 46990;

-- 2. Alphas (rares élites des tableaux) : épiques seulement de leur niveau (-3 à +6) ;
--    aucun épique à ce niveau : 2 bleus de leur niveau à la place.
DELETE r FROM reference_loot_template r JOIN item_template i ON i.entry = r.item
  WHERE r.entry BETWEEN 993101 AND 993199 AND (i.ItemLevel > r.entry - 993100 + 6 OR i.ItemLevel < r.entry - 993100 - 3);
DROP TEMPORARY TABLE IF EXISTS tmp_ok;
CREATE TEMPORARY TABLE tmp_ok AS SELECT DISTINCT entry FROM reference_loot_template WHERE entry BETWEEN 993101 AND 993199;
DROP TEMPORARY TABLE IF EXISTS tmp_bleus;
CREATE TEMPORARY TABLE tmp_bleus AS SELECT * FROM reference_loot_template WHERE entry BETWEEN 993001 AND 993099;
INSERT INTO reference_loot_template (entry, item, ChanceOrQuestChance, groupid, mincountOrRef, maxcount, condition_id, comments)
  SELECT b.entry + 100, b.item, b.ChanceOrQuestChance, b.groupid, b.mincountOrRef, b.maxcount, b.condition_id, 'Custom monde : bleu (pas d''epique a ce niveau)'
  FROM tmp_bleus b WHERE b.entry + 100 NOT IN (SELECT entry FROM tmp_ok);
UPDATE creature_loot_template SET maxcount = 2
  WHERE entry BETWEEN 992100 AND 992199 AND mincountOrRef BETWEEN -993199 AND -993101 AND -mincountOrRef NOT IN (SELECT entry FROM tmp_ok);
DROP TEMPORARY TABLE tmp_ok;
DROP TEMPORARY TABLE tmp_bleus;

SELECT 'Armes corrigees' AS etape, COUNT(*) AS nb FROM item_template WHERE entry BETWEEN 1001255 AND 1009999 AND class IN (2, 4) AND spellid_1 = 0
UNION ALL SELECT 'Alphas a 2 bleus', COUNT(*) FROM creature_loot_template WHERE entry BETWEEN 992100 AND 992199 AND maxcount = 2 AND mincountOrRef < 0;
