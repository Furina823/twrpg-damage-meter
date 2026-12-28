# TWRPG Damage Meter

Shows who did how much damage on the end-game bosses of **TWRPG** (Warcraft III 1.28.5), and *why* it was that high: which item, whose buff, which debuff, and when.

[繁體中文](README.zh-TW.md) · [Guide for beginners](docs/GUIDE.md) · [How it works](docs/HOW-IT-WORKS.md) · [Making a release](docs/RELEASING.md)

**[Try it in your browser](https://furina823.github.io/twrpg-damage-meter/)** with a recorded Kamael fight. Nothing to install.

![The meter with a recorded Kamael fight](docs/images/meter.png)

## Two parts

| | |
|---|---|
| `TWRPGBossDamage.mix` | the **recorder**. Goes into the Warcraft III folder and records boss fights |
| `TWRPG_Damage_Meter.html` | the **page**. Open it in Chrome or Edge; it shows the running fight live and the saved ones |

Both work without internet. Nothing is uploaded anywhere.

## Quick start

1. Download `TWRPGBossDamage_v1.1.2.zip` from [Releases](../../releases/latest) and unzip it.
2. Close Warcraft III. Copy `TWRPGBossDamage.mix` into your Warcraft III folder, the one with `Game.dll` in it.
3. Start Warcraft III, then open `TWRPG_Damage_Meter.html` in Chrome or Edge, click **Open folder…** and choose the Warcraft III folder.
4. Hit the Training Dummy. Your damage appears on the page.

Never done something like this? The [guide for beginners](docs/GUIDE.md) goes through every click and says what to do when something doesn't work.

**Don't want any history?** Click **Save fights: Off** under the recent games. Fights are then only shown live and nothing is kept.

## The whole page

Everything the page shows for one fight, from top to bottom. Click the picture to see it in full size; the [guide](docs/GUIDE.md#5-read-the-page) explains it section by section.

[![The whole page: overview, damage by player and by phase, damage over time, breakdown, composition, equipment, buffs and debuffs](docs/images/full.png)](docs/images/full.png)

Players and classes are made anonymous in all pictures (*Player 4*, *DPS 1*, *Support 1*). The page itself shows the real names.

## For moderators and developers

The [interactive page](https://furina823.github.io/twrpg-damage-meter/) explains everything: the meter with a real fight to try, one hit followed step by step, every place in the game it touches, the files it writes, a checker for the `.mix` you were given, limits and memory use. It also works offline: it's attached to the release as `How_it_works.html`.

In short:

- The recorder **does hook game functions**: eight places, only in the memory of the running game. Each time it calls the original function with the same values.
- Everything else is **reading**: units, items, variables of the map's script.
- It never changes the game, the map or anything the players share, never connects to the internet, presses no keys, shows no hidden units and doesn't hide itself.
- The source is in [`src/recorder`](src/recorder). It builds to exactly the published file; see [Build it yourself](docs/HOW-IT-WORKS.md#build-it-yourself).

## Limits

- Only Warcraft III **1.28.5** (Game.dll 1.28.5.7680). Not Reforged, not other versions: there it switches itself off.
- Made for **TWRPG 0.78g, 0.79a, 0.79b and 0.79c**; it recognises the map by itself. Boss fights in 0.79b have been recorded, none in 0.79a and 0.79c yet. A newer map version needs a new version of the recorder; until then skills, items and buffs are missing there.
- Records Duke Lazarus, Gaia, Arcane Construct, Styrix, Kamael and the Training Dummy.
- The live connection needs Chrome, Edge or another Chromium browser on a computer.
- Warcraft III must not be in `C:\Program Files`: browsers refuse to open folders in there.

More in [How it works](docs/HOW-IT-WORKS.md#limits).

## Privacy

It records the damage of everybody in the match, and the files hold their names. Ask before you share a picture or a file, or replace the names with [`tools/anonymise.py`](tools/anonymise.py). The sample fight in this repository was made that way.

## What is in here

| Folder | |
|---|---|
| `src/recorder` | the recorder (C++) and its build script |
| `src/page` | the page, one HTML file |
| `docs` | guides, and the interactive page `index.html` |
| `release` | the two texts that go into the zip |
| `sample` | one recorded fight without real names |
| `tools` | `anonymise.py` (names out of a recording), `build_site.py` (makes `docs/index.html`), `release.py` (makes the zip) |

The tables in `src/recorder/*.h` (names, formulas, which effect belongs to which item) were read from the script of map 0.78g; `map079a.h`, `map079b.h` and `map079c.h` hold the names the later maps have for the same things, and `maps.h` lists them. The scripts that made them, and the map itself, are not included.

## Licence

[MIT](LICENSE): use, change and share it freely, as long as the licence text stays with it. It covers the code, the page and the texts of this project. TWRPG with its names, texts and formulas belongs to its makers, and Warcraft III to Blizzard Entertainment.

---

Unofficial, made by a player. Not connected with Blizzard Entertainment or the makers of TWRPG. Whether you may use it on a platform is up to the rules of that platform.
