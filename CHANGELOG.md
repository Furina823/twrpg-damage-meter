# Changes

## 1.1.2 (2026-12-28)

- **Works with map 0.79c too, and still with 0.78g, 0.79a and 0.79b.** Version 1.1.1 shows only the total damage in 0.79c, without skills, items and buffs. Checked is that each map is recognised and that everything the recorder reads there is found. Real boss fights have been recorded in 0.79b, none in 0.79a and 0.79c yet.
- **Stricter about the map.** Every name the recorder needs must be there with the right type. Otherwise the map counts as unknown and skills, items and buffs are left out.
- The page and the damage numbers did not change. Coming from 1.1.0 or 1.1.1 you only need the new `.mix`; from an older version you need the page too. Your saved fights stay.

## 1.1.1 (2026-12-27)

- **Works with map 0.79b too, and still with 0.78g and 0.79a.** Version 1.1.0 shows no skills, items and buffs in 0.79b, because every new map gives its script other names. Not tested yet: a real boss fight in 0.79a or 0.79b. Checked is that each map is recognised and that everything the recorder reads there is found.
- **No wrong numbers in maps it doesn't know.** 1.1.0 could have taken a new map version for a similar one. Now skills, items and buffs are left out until the recorder knows the map.
- The page and the damage numbers did not change. Coming from 1.1.0 you only need the new `.mix`; from an older version you need the page too. Your saved fights stay.

## 1.1.0 (2026-12-27)

- **Works with map 0.79a, and still with 0.78g.** The recorder finds out by itself which map is running. Not tested yet: a real boss fight in 0.79a. Checked is that the map is recognised and that everything the recorder reads there is found.
- **The page names attack power and max HP that a buff or item gives.** Paladin's Aura of Retribution only showed its key; now it says *attack power +8%*. The same for Eye of the Blood God, Eye of the Reaper, Harvester's Mask, Primordial Heart, Plates of Dawn, Fruit of Fire, Golden Fruit, Light Breeze and others. Fights you saved before get most of it too.
- **Right names in new fights:** the Paladin's auras of Awakening, Protection and Restoration (all three were called Aura of Retribution), Guardian Scout's aura, and Seal of Corruption (its damage was listed under Calamity).
- The damage numbers did not change.
- You need both files, the new `.mix` and the new page. Your saved fights stay.

## 1.0.1 (2026-12-26)

- **Fixed: the switch "Save fights: On / Off" was missing on the page.** Chrome and Edge hide `.ini` files from pages, and the setting was in one. It now has its own file, `TWRPG_BossDamage_settings.txt`. If you had set `SaveHistory=0` in the `.ini`, it is taken over.
- You need both files, the new `.mix` and the new page. Your saved fights stay.

## 1.0.0 (2026-12-26)

The first public version.

- Records the fights against Duke Lazarus, Gaia, Arcane Construct, Styrix and Kamael with their adds, and the Training Dummy.
- Damage by player, by phase and over time. Click a phase, or two points on the graph, and every section shows only that part.
- Damage breakdown: every skill, item and summon, with its type and crits.
- Damage composition: how much came from equipment, from yourself, from buffs of teammates and from debuffs on the boss.
- Equipment of one hero or the whole team, and what each item added.
- Buffs and debuffs: who gave them, on whom, when they were on and what they were worth.
- Two heroes of the same class are kept apart and numbered.
- **Save fights: On / Off.** Off keeps nothing on your computer.
- English and Traditional Chinese, light and dark.
