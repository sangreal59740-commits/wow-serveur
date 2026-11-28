-- Lecture seule : titres des quêtes custom et noms des créatures custom, tels que le serveur les affiche (client français)
SELECT 'Q', q.entry, IFNULL(NULLIF(l.Title_loc2, ''), q.Title), IFNULL(NULLIF(l.Objectives_loc2, ''), q.Objectives)
  FROM quest_template q LEFT JOIN locales_quest l ON l.entry = q.entry WHERE q.entry >= 990000
UNION ALL
SELECT 'U', c.Entry, IFNULL(NULLIF(l.name_loc2, ''), c.Name), ''
  FROM creature_template c LEFT JOIN locales_creature l ON l.entry = c.Entry WHERE c.Entry >= 990000;
