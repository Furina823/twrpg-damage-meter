# How it works

For moderators and developers. The same with pictures and a fight to try: the [interactive page](https://furina823.github.io/twrpg-damage-meter/), also on the release page as `How_it_works.html`.

- [Reading or hooking?](#reading-or-hooking)
- [What it changes in the running game](#what-it-changes-in-the-running-game)
- [What it reads](#what-it-reads)
- [What it writes to the disk](#what-it-writes-to-the-disk)
- [What it doesn't do](#what-it-doesnt-do)
- [From a hit to a number](#from-a-hit-to-a-number)
- [The page](#the-page)
- [Memory, speed, size](#memory-speed-size)
- [Limits](#limits)
- [Build it yourself](#build-it-yourself)

## Reading or hooking?

Both. The recorder hooks eight places in the game to be told *when* something happens. *What* happened it reads from memory.

It is a 32-bit DLL with the ending `.mix`. Warcraft III 1.28.5 plays sound with the Miles Sound System (`Mss32.dll`), and that library loads every `.mix` file in the game folder when the game starts. So there is no launcher, no injector and no second program.

## What it changes in the running game

Only in the memory of the running process. No file of the game is touched, and it's all gone when the game closes.

| Place | What | Why |
|---|---|---|
| `Game.dll+B68A34` | one pointer in a function table: a unit takes damage (original `Game.dll+6CF530`) | measures every hit |
| `Game.dll+247D90` | `SetUnitState` | the map sets the health of a boss itself at phase caps |
| `Game.dll+2368C0` | `GetUnitUserData` | called by the map while it works out a hit: which skill or item it is |
| `Game.dll+236120` | `GetUnitAbilityLevel` | the map asks "invulnerable?" at every hit, also at those that do nothing |
| `Game.dll+2493F0` | `TriggerEvaluate` | on-hit effects: the amount before and after |
| `Game.dll+249360` | `TriggerAddCondition` | which item an on-hit effect belongs to |
| `Game.dll+24A820`, `+24B3C0` | `UnitAddAbility`, `UnitRemoveAbility` | the map gives and takes stats through abilities |

At the seven functions the first bytes are replaced by a jump. Every hook calls the original function with the values it was given and returns the original result.

Before it changes anything the recorder checks the build of `Game.dll` (time stamp of 1.28.5.7680) and the bytes at each place. If they aren't what it expects, it doesn't hook. If another mod has already hooked a place, the recorder goes on to that mod.

## What it reads

- Attacker and target: type, owner, health, mana
- The heroes in the fight: stats, items they wear. All heroes, not only yours
- Variables of the map's script: type of the damage, crit, buffs and debuffs with their size
- Player names, names of skills and items, the game clock

It uses a few of the game's own read-only functions for that, for example for the name of an object.

## What it writes to the disk

Everything is in `Warcraft III\TWRPGBossDamage`.

| File | Content | Size | With *Save fights: Off* |
|---|---|---|---|
| `TWRPG_BossDamage_history.jsonl` | every finished fight, one line of JSON each | about 200 KB a fight | not written |
| `TWRPG_BossDamage_report.txt` | the same as short text | about 8 KB a fight | not written |
| `TWRPG_BossDamage_live.json` | the running fight and the newest ones, for the page | up to 1.6 MB, rewritten in place | written, emptied when Warcraft III closes |
| `TWRPG_BossDamage_settings.txt` | *Save fights* on or off | under 1 KB | written |
| `TWRPGBossPhases.ini` | bosses and phases | 2 KB | written |

If a new version needs other settings, the old settings file is kept as `TWRPGBossPhases.ini.old`. Files of very old versions that lie directly in the game folder are moved into this folder.

Two open Warcraft III share a small piece of memory with a few numbers, so that only the newest one writes the live file.

## What it doesn't do

- **No network.** It imports only `KERNEL32.dll` and `USER32.dll`. Check it with the tool on the interactive page, or with `dumpbin /imports TWRPGBossDamage.mix`. From `USER32` it uses two functions, to find out whether the Warcraft it runs in still has its window. An import list alone is no proof: `LoadLibraryExW`, `GetProcAddress` and `TerminateProcess` are in it too, because Microsoft's C++ runtime brings them along. The recorder's own source uses none of them, and it builds to the published file.
- **No input.** It presses no keys, clicks nothing, gives no orders, and doesn't read the keyboard.
- **No changes to the match.** No health, damage, gold or items. In Warcraft III all players calculate the same game; if one had other values, the match would split ("desync"). The recorder never writes to a shared value and creates no script objects. The same recorded match was played with and without it: the course of the game was the same.
- **Nothing hidden is shown.** It draws nothing in the game and doesn't touch the fog of war.
- **It doesn't hide.** No service, no registry entry, no start with Windows, no trick against anti-cheat software. If a platform blocks `.mix` files, it doesn't run there, and it shouldn't.

## From a hit to a number

1. The game calls "take damage" of a unit. The recorder is called first.
2. Is the unit one of five bosses, their adds or the Training Dummy? If not, the call goes straight on.
3. The recorder notes the health, lets the game do the damage, and notes the health again. **The difference is the damage.** Overkill and damage into a cap don't count, so a kill adds up to the real health of the boss.
4. The owner of the attacker is the player. The map's script says whether it was physical, magic or pure, a crit, and which skill.
5. The map doesn't name items. The recorder looks at which function of the script is running, and looks that up in a list made from the script of map 0.78g. The maps 0.79a, 0.79b and 0.79c have nearly the same script, each with other names for its functions and variables; `map079a.h`, `map079b.h` and `map079c.h` translate them. The recorder finds out by itself which map is running: only a map in which every variable of its list is found, with the right type, counts as known (`maps.h`).
6. Each skill has a formula, for example 0.7 × attack power + 5 × main stat. With the hero's stats, the items and buffs behind them, and the bonuses on hero and boss, the recorder works out the hit again and shares it among everything that raised it.
7. The result is added up per player, phase, skill and moment. A thread of its own writes the files; the game doesn't wait for the disk.

Totals per player are measured. How a hit is shared among items, buffs and stats is calculated. `NOTES.txt` in the zip has the rules in detail.

## The page

One HTML file without anything from the internet. It reads the folder you choose through the browser's [File System Access API](https://developer.mozilla.org/en-US/docs/Web/API/Window/showDirectoryPicker). It only asks for permission to write when you clear the history or change *Save fights*.

| Browser | Live connection |
|---|---|
| Chrome, Edge on a computer | yes |
| Brave | only after switching it on at `brave://flags` (File System Access API) |
| Firefox, Safari | no: they don't let a page read a folder that keeps changing |
| Phones | no: the page must run on the computer Warcraft III runs on |

Chromium refuses every folder inside `Program Files`, `Windows` and `AppData`, and the Desktop, Documents and Downloads folders themselves (folders inside those three are fine). Chrome 122 and later offer **Allow on every visit**.

## Memory, speed, size

Warcraft III is a 32-bit program: it can use 4 GB at most, and much of the engine only works below 2 GB. After loading TWRPG about 1,930 of those lower 2,048 MB are taken, before any other mod. So little is free there that every mod counts, and the recorder puts its large tables above that line.

| What | How much | Measured how |
|---|---|---|
| Memory below 2 GB | 10.5 MB, or 12.5 MB with a long history | Warcraft with and without the recorder, 3 runs each, every page of its memory counted. 8.3 MB of it are the recorder file and its tables; the rest are its other tables and the recent fights |
| Memory above 2 GB | 8 MB for a fight | Same runs. Another 8 MB for every further boss, add or dummy that is recorded at the same moment, at most eight |
| Time for one hit | 0.04 ms, longest 0.5 ms | 28,078 hits in a recorded match with seven players, timed by a test build of the recorder |
| All its work together | about 0.4 % of the time | Same match: 5.6 seconds of work in 25 minutes |
| First look at a new name | 5 ms, longest 28 ms | Same match. The game loads the name of an item or skill then. It happens once for each name, mostly soon after the start, and can cost a picture or two |
| Disk | about 200 KB for each saved fight | The files of 244 real fights. Nothing with Save fights off |
| The page in the browser | 4 MB, or 10 MB with 244 saved fights | Chrome, memory of the page itself without what the browser needs anyway |

All measured on one computer. Yours will differ a little.

## Limits

- **Warcraft III 1.28.5 only** (Game.dll 1.28.5.7680). Reforged loads no `.mix` files.
- **TWRPG 0.78g, 0.79a, 0.79b and 0.79c.** With another version of the map the damage per player still counts if the bosses kept their ids, but skills, items, buffs and debuffs are missing.
- **Bosses:** Duke Lazarus, Gaia, Arcane Construct, Styrix, Kamael, their adds, and the Training Dummy.
- A few item hits go through a timer that many effects of the map share (for example Heaven's Fist, Ring of Divine Winds) and count as basic attacks.
- If several hits land in the same moment on a unit whose health is capped, the total is exact, but the split between the players is an approximation.
- The damage of a skill is often fixed when it is cast, but the stats are read when it hits. If a buff came or went in between, its share is slightly off.
- A buff or debuff of an item without a caster is credited only when one hero alone wears that item.
- Two heroes of the same class are kept apart by their player slot. The same buff from both doesn't add up in the map: the second only restarts its time, and it counts for whoever cast it last.
- Up to 255 different sources of damage per fight; more are put together as "Over the source limit".
- Tested on Windows 11. Wine wasn't tested.

## Build it yourself

You need Visual Studio, or the free *Build Tools for Visual Studio*, with **Desktop development with C++**.

```
cd src\recorder
build.cmd
```

The result is `src\recorder\build\TWRPGBossDamage.mix`, and its SHA-256 is shown at the end. With the compiler of this release (Microsoft C++ 19.51.36260, x86) it's the same file as the published one, bit for bit, whatever folder you build in. Another compiler version gives a file that works the same but has a different checksum.

`build.cmd debug` makes a build that also writes a debug log with everything it recognised.

The page has no build step here: `src/page/TWRPG_Damage_Meter.html` is the file itself.
