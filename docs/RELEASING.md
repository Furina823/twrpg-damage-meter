# Making a release

For whoever looks after this repository. The commands are for PowerShell, in the folder of the repository. They need [Git](https://git-scm.com), [Python 3](https://www.python.org) and the [GitHub CLI](https://cli.github.com) (`gh auth login` once).

## A new version, step by step

1. **Build.** `src\recorder\build.cmd`, if the recorder changed.
2. **Test it in the game.** At least: Training Dummy, a boss, leave the game and start another one, *Save fights* off and on.
3. **Write down what changed** in `CHANGELOG.md`, and set the version in `docs/numbers.json`.
4. **Make the files.** This checks the texts, makes the zip, the checksums and the interactive page:

   ```powershell
   python tools/release.py
   ```

   The result is in `dist\`: `TWRPGBossDamage_v23.zip`, `How_it_works.html`, `SHA256SUMS.txt`.
5. **Look for names.** Nothing with the names of real players may be published. Recordings only go through `tools/anonymise.py`; pictures only show the sample fight.
6. **Save the state and publish** (put your version in place of `v24`):

   ```powershell
   git add -A
   git commit -m "v24"
   git tag v24
   git push origin main v24
   gh release create v24 dist/TWRPGBossDamage_v24.zip dist/How_it_works.html dist/SHA256SUMS.txt --title "TWRPG Damage Meter v24" --notes-file CHANGELOG.md
   ```

   Not sure yet? Add `--draft`: then only you see the release until you click **Publish** on GitHub.

## A new sample fight

```powershell
python tools/anonymise.py "C:\Games\Warcraft III\TWRPGBossDamage\TWRPG_BossDamage_history.jsonl" sample/kamael.json
python tools/build_site.py
```

The first command takes the last kill in the file, replaces every player name with *Player 1*, *Player 2* … and moves the date. Open the result and look at it before you publish it.

## While the repository is private

Only you, and people you invite, can see it, its releases and its files.

**Show it to a moderator:** on GitHub, **Settings → Collaborators → Add people**. Or send them the zip and `How_it_works.html` directly: neither needs GitHub.

## Going public

Everybody can then see every file and *every earlier version of every file*. Before you do it:

- [ ] Read through README and the guides once, as if you had never seen the project.
- [ ] Choose a licence. Without one, others may look at the source but not reuse it. [choosealicense.com](https://choosealicense.com) explains the choices. Put the text in a file called `LICENSE`.
- [ ] Ask the makers of TWRPG whether they are fine with it. The tables hold names and formulas from their map.
- [ ] Ask the platforms where people will use it.

Then: **Settings → General → Danger Zone → Change repository visibility**.

## The interactive page as a website

GitHub Pages can show `docs/index.html` at an address of its own, `https://NAME.github.io/twrpg-damage-meter/`:

**Settings → Pages → Build and deployment → Deploy from a branch → `main`, `/docs` → Save.**

> [!WARNING]
> A Pages site is public, even when the repository is private (and with a private repository it needs a paid plan). Switch it on only when you want everybody to see it.
