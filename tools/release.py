"""Makes the files of a release in dist/.

    python tools/release.py [path of the .mix]

Without a path it takes src/recorder/build/TWRPGBossDamage.mix. Writes SHA256SUMS.txt, docs/index.html, and dist/ with the zip, the interactive page and the checksums."""
import hashlib, json, os, shutil, sys, zipfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build_site

ROOT = build_site.ROOT
at = lambda *p: os.path.join(ROOT, *p)
sha = lambda path: hashlib.sha256(open(path, 'rb').read()).hexdigest()


def main():
    version = json.load(open(at('docs', 'numbers.json'), encoding='utf-8'))['version']; name = 'TWRPGBossDamage_%s.zip' % version
    mix = sys.argv[1] if len(sys.argv) > 1 else at('src', 'recorder', 'build', 'TWRPGBossDamage.mix')
    page, texts = at('src', 'page', 'TWRPG_Damage_Meter.html'), [at('release', n) for n in ('README.txt', 'NOTES.txt')]
    if b'engine mark' in open(mix, 'rb').read(): sys.exit('this is a debug build')
    if ('#define VERSION "%s"' % version) not in open(at('src', 'recorder', 'recorder.cpp'), encoding='utf-8').read(): sys.exit('recorder.cpp has another version than docs/numbers.json')
    for text in texts:
        if version not in open(text, encoding='utf-8-sig').read()[:200]: sys.exit('%s is not about %s' % (os.path.basename(text), version))
    os.makedirs(at('dist'), exist_ok=True)
    want = [('TWRPGBossDamage.mix', mix), ('TWRPG_Damage_Meter.html', page)] + [(os.path.basename(t), t) for t in texts]
    with zipfile.ZipFile(at('dist', name), 'w', zipfile.ZIP_DEFLATED) as z:
        for n, path in want:
            info = zipfile.ZipInfo(n, (2026, 1, 1, 0, 0, 0)); info.compress_type = zipfile.ZIP_DEFLATED; info.external_attr = 0o644 << 16          # no date: the same files give the same zip
            z.writestr(info, open(path, 'rb').read())
    with zipfile.ZipFile(at('dist', name)) as z:
        assert z.testzip() is None
        for n, path in want: assert z.read(n) == open(path, 'rb').read(), n
    sums = ''.join('%s  %s\n' % (sha(p), n) for n, p in [('TWRPGBossDamage.mix', mix), ('TWRPG_Damage_Meter.html', page), (name, at('dist', name))])
    for path in (at('SHA256SUMS.txt'), at('dist', 'SHA256SUMS.txt')): open(path, 'w', encoding='utf-8', newline='\n').write(sums)
    build_site.main(); shutil.copyfile(at('docs', 'index.html'), at('dist', 'How_it_works.html')); print(sums, end='')


if __name__ == '__main__': main()
