-- Armes à distance des compagnons (clonées d'objets « Monster - ») : portée 0 % et aucun type de munition
-- -> le tir automatique n'était jamais à portée. Portée normale (100 %), balles pour les fusils, flèches pour arcs et arbalètes.
UPDATE item_template SET RangedModRange = 100 WHERE entry BETWEEN 1001000 AND 1002999 AND class = 2 AND InventoryType IN (15, 25, 26);
UPDATE item_template SET ammo_type = 3 WHERE entry BETWEEN 1001000 AND 1002999 AND class = 2 AND subclass = 3;
UPDATE item_template SET ammo_type = 2 WHERE entry BETWEEN 1001000 AND 1002999 AND class = 2 AND subclass IN (2, 18);
