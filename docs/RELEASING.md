# Making a release

For whoever looks after this repository. The commands are for PowerShell, in the folder of the repository. They need [Git](https://git-scm.com), [Python 3](https://www.python.org) and the [GitHub CLI](https://cli.github.com) (`gh auth login` once).

## A new version, step by step

1. **Build.** `src\recorder\build.cmd`, if the recorder changed.
2. **Test it in the game.** At least: Training Dummy, a boss, leave the game and start another one, *Save fights* off and on **with the page in a real Chrome window**: Chrome hides `.ini`, `.cfg` and some other files of a folder from pages, a test with a stand-in folder does not show that.
3. **Write down what changed** in `CHANGELOG.md`, and set the version in `docs/numbers.json`, `src/recorder/recorder.cpp` (`VERSION`), `release/README.txt` and `release/NOTES.txt`, and the name of the zip in the README and the guides.
4. **Make the files.** This checks the texts, makes the zip, the checksums and the interactive page:

   ```powershell
   python tools/release.py
   ```

   The result is in `dist\`: `TWRPGBossDamage_v1.1.2.zip`, `How_it_works.html`, `SHA256SUMS.txt`.
5. **Look for names.** Nothing with the names of real players may be published. Recordings only go through `tools/anonymise.py`; pictures only show the sample fight, with labels like *DPS 1* and *Support 1* in place of the classes.
6. **Save the state and publish** (put your version in place of `v1.1.2`):

   ```powershell
   git add -A
   git commit -m "v1.1.2"
   git tag v1.1.2
   git push origin main v1.1.2
   gh release create v1.1.2 dist/TWRPGBossDamage_v1.1.2.zip dist/How_it_works.html dist/SHA256SUMS.txt --title "TWRPG Damage Meter v1.1.2" --notes-file CHANGELOG.md
   ```

   Not sure yet? Add `--draft`: then only you see the release until you click **Publish** on GitHub.

## A new sample fight

```powershell
python tools/anonymise.py "C:\Games\Warcraft III\TWRPGBossDamage\TWRPG_BossDamage_history.jsonl" sample/kamael.json
python tools/build_site.py
```

The first command takes the last kill in the file, replaces every player name with *Player 1*, *Player 2* … and moves the date. Open the result and look at it before you publish it.

## The interactive page as a website

GitHub Pages shows `docs/index.html` at <https://furina823.github.io/twrpg-damage-meter/>. It follows the `main` branch by itself: a minute or two after a push the new page is there.

It is set under **Settings → Pages → Build and deployment → Deploy from a branch → `main`, `/docs`**.

## Taking it offline

**Settings → General → Danger Zone → Change repository visibility → Private.** The website and the downloads are then gone for everybody else. Copies that people already made stay with them.
