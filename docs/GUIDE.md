# Guide for beginners

You need no knowledge of computers beyond copying a file. It takes about five minutes. [繁體中文](GUIDE.zh-TW.md)

- [1. Check that it fits](#1-check-that-it-fits)
- [2. Install](#2-install)
- [3. Connect the page](#3-connect-the-page)
- [4. Try it on the Training Dummy](#4-try-it-on-the-training-dummy)
- [5. Read the page](#5-read-the-page)
- [6. Keep no history](#6-keep-no-history)
- [7. Update or remove](#7-update-or-remove)
- [When something doesn't work](#when-something-doesnt-work)

## 1. Check that it fits

**Find your Warcraft III folder.** Right-click the shortcut you start Warcraft III with and choose **Open file location**. The right folder has a file called `Game.dll` in it.

**Check the version.** Right-click `Game.dll`, choose **Properties**, then **Details**. *File version* must be `1.28.5.7680`. With any other version the recorder switches itself off.

**Check where the folder is.** Look at the address at the top of the window.

> [!IMPORTANT]
> If it begins with `C:\Program Files`, move out first. Browsers refuse to open folders in there, so the page could never connect.
> Copy the whole Warcraft III folder to, for example, `C:\Games\Warcraft III`, and start the game from there from now on.

**Browser.** Chrome or Edge. Every Windows has Edge. Firefox and Safari can't do it.

## 2. Install

1. Download `TWRPGBossDamage_v1.1.2.zip` from the [release page](../../../releases/latest).
2. Right-click the zip, choose **Extract All**, then **Extract**. Don't work inside the zip itself.
3. **Close Warcraft III.**
4. Copy `TWRPGBossDamage.mix` into the Warcraft III folder, next to `Game.dll`. If an older one with a similar name is there, delete the old one. There may only be one.
5. Put `TWRPG_Damage_Meter.html` where you find it again, for example on the Desktop.

The folder now looks like this:

```
Warcraft III
├─ Game.dll
├─ TWRPGBossDamage.mix      ← new
├─ Maps
└─ …
```

6. Start Warcraft III. A new folder, `TWRPGBossDamage`, appears beside the `.mix`. That means the recorder is running.

## 3. Connect the page

1. Open `TWRPG_Damage_Meter.html`. If it opens in another browser, right-click it, choose **Open with**, then Chrome or Edge.
2. Click **Open folder…**
3. Choose the Warcraft III folder and click **Select Folder**.
4. The browser asks whether the page may view the files. Allow it. If it offers **Allow on every visit**, take that: then you never have to do this again.
5. The first time the page wants to change something (switch saving off, or clear the history) it asks once more whether it may save changes.

Beside the button you now see **Connected · waiting for a game**.

## 4. Try it on the Training Dummy

You don't need a boss to find out whether everything works.

1. Start TWRPG and load your hero.
2. Walk to the **Training Dummy** in town, or use a training room.
3. Hit it for a few seconds, with attacks and skills.
4. Look at the page. The dummy is there, with your damage counting up.
5. Stop. Ten seconds after your last hit the session is finished.

Dummy sessions are never saved. The page shows the last 20 of the running game.

It also helps to compare: hit the dummy for a minute, change one item, hit it for another minute, and look at the damage per second of the two sessions.

**Did you see your damage? Then you are done.** Boss fights are recorded by themselves. You can close the page while you play and open it later.

## 5. Read the page

| Section | What it tells you |
|---|---|
| Damage by player | who did how much, and the damage per second |
| Damage by phase | the parts of the fight. **Click one and the whole page shows only that part.** You can also click two points on the graph |
| Damage breakdown | click a player: every skill and item with its damage |
| Damage composition | where the damage comes from: equipment, yourself, buffs of teammates, debuffs on the boss |
| Equipment | what each item added |
| Buffs | choose a hero: when each buff was on, who gave it, what it was worth. **Whole team** shows who helped whom |
| Debuffs on the boss | the same for debuffs |

- The **?** beside a title explains the section. Move the mouse over a row for details.
- The small letter beside a skill is its key.
- Two heroes of the same class get a number: Lightseeker 1 and Lightseeker 2. They are never mixed up.
- Top right: English or Chinese, light or dark, and **Notes** with everything in detail.

All sections in pictures (players and classes are made anonymous; [everything in one picture](images/full.png)):

**Overview.** The boss, its life, the phases and the four main numbers.

![Overview](images/overview.png)

**Damage by player.** The buttons above switch to the adds.

![Damage by player](images/players.png)

**Damage by phase.** Every player in every phase.

![Damage by phase](images/phases.png)

**Damage over time.** Click two points to see only the part between them.

![Damage over time](images/time.png)

**Damage breakdown.** Here the first player is opened: every skill and item.

![Damage breakdown](images/breakdown.png)

**Damage composition.** Where the damage of one hero comes from.

![Damage composition](images/composition.png)

**Equipment.** What each item of a hero added.

![Equipment](images/equipment.png)

**Buffs of one hero.** When each buff was on, how large it was, who gave it and what it was worth.

![Buffs of one hero](images/buffs.png)

**Buffs of the whole team.** Who gave what to whom.

![Buffs of the whole team](images/buffs-team.png)

**Debuffs on the boss.** When each debuff was on and what the chosen hero gained.

![Debuffs on the boss](images/debuffs.png)

## 6. Keep no history

Under the list of recent games there is a switch, **Save fights: On / Off**.

- **On** (as delivered): every finished boss fight is kept, about 200 KB each.
- **Off:** nothing is kept. No history, no report. You still see fights live, and the ones before them until you close Warcraft III. Then they are gone.

You can switch at any time, also in the middle of a game. Fights that were saved before stay where they are; **Clear all history…** beside the switch deletes them.

No switch? It shows when the page is connected to your Warcraft III folder and Warcraft III was started once with version 1.0.1 or later. In 1.0.0 it was missing.

Without the page: open `Warcraft III\TWRPGBossDamage\TWRPG_BossDamage_settings.txt` with Notepad, change `SaveHistory=1` to `SaveHistory=0` and save.

## 7. Update or remove

**Update:** close Warcraft III, then replace the `.mix` and the page with the new ones. Your history stays.

**Remove:** close Warcraft III, then delete `TWRPGBossDamage.mix`, the page, and the folder `Warcraft III\TWRPGBossDamage`. Nothing else is left behind.

## When something doesn't work

| What you see | What to do |
|---|---|
| "…contains system files" when choosing the folder | Warcraft III is in `C:\Program Files`. See [step 1](#1-check-that-it-fits) |
| No folder `TWRPGBossDamage` after starting the game | The recorder wasn't loaded. Is the `.mix` right beside `Game.dll`, not in a folder of its own? Is it still there, or did your antivirus remove it? |
| The folder is there, but the page never shows a fight | Check the version of `Game.dll` ([step 1](#1-check-that-it-fits)) and that the map is TWRPG 0.78g, 0.79a, 0.79b or 0.79c. Did you choose the Warcraft III folder that you really play from? |
| **waiting for a game** | All is well. It goes on when a map has loaded |
| **waiting for the recorder's file** | You chose the wrong folder, or Warcraft III wasn't started since you copied the `.mix` |
| **an old Warcraft is still running** | A Warcraft III you closed is still in the background. The new game is recorded all the same. To end it: Task Manager, the older Warcraft III, **End task** |
| **the browser took back the access** | Click anywhere on the page |
| **This page needs Chrome or Edge…** | Open the page in Chrome or Edge. In Brave the function it needs is switched off |
| Your antivirus warns or deletes the file | See below |

### Antivirus

The file has no paid signature, and it hooks into another program. Some scanners warn about every file like that.

**Don't switch your antivirus off for it.** Check that you have the real file instead: open PowerShell in the folder and type

```powershell
Get-FileHash TWRPGBossDamage.mix
```

Compare the result with `SHA256SUMS.txt` on the release page. If it differs, delete the file. If you are still unsure, don't use it, or ask somebody to [build it from the source](HOW-IT-WORKS.md#build-it-yourself).

### Is it allowed?

That's not up to this project. If you play on an online platform, ask its moderators or read its rules first. The interactive page (`How_it_works.html` on the release page) was made for them.
