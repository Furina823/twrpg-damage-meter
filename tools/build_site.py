"""Makes docs/index.html: the meter page and the sample fight packed into site.template.html. One file, works offline.

    python tools/build_site.py

The heroes of the sample fight are called DPS 1, Support 1 ... there, not by their class.
{{English||中文}} in the template becomes both texts, one of them hidden. Numbers come from docs/numbers.json, checksums from SHA256SUMS.txt."""
import html, json, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
read = lambda *p: open(os.path.join(ROOT, *p), encoding='utf-8').read()


def labels(fight, dps=3):
    """class -> its label in English and Chinese. In the sample fight three heroes deal nearly all the damage, the others mostly help."""
    team = [p['class'] for p in sorted(fight['players'], key=lambda p: -p['damage']) if p.get('class')]
    assert len(set(team)) == len(team), 'two heroes of one class would get the same label'
    return {c: ['DPS %d' % (i + 1), '輸出 %d' % (i + 1)] if i < dps else ['Support %d' % (i + 1 - dps), '輔助 %d' % (i + 1 - dps)] for i, c in enumerate(team)}


def anonymous(page, sample):
    """the meter page and the sample (with one fight) with these labels in place of the classes. The page still needs the classes in the data, for the keys of the skills; it only shows the labels."""
    fight = sample['recent'][0]; label = labels(fight); old = "const className = c => lang === 'zh' && ZH_CLASS[c] ? ZH_CLASS[c] : c;"
    assert len(sample['recent']) == 1 and page.count(old) == 1
    for effect in fight['ctb']:          # the passive of a class carries its name
        for c in sorted(label, key=len, reverse=True): effect['n'] = effect['n'].replace(c, label[c][0])
    return page.replace(old, "const className = c => (%s[c] || [c, c])[lang === 'zh' ? 1 : 0];" % json.dumps(label, ensure_ascii=False)), sample


def main():
    page, numbers = read('tools', 'site.template.html'), json.loads(read('docs', 'numbers.json'))
    safe = lambda text: json.dumps(text, ensure_ascii=False).replace('</', '<\\/').replace('<!--', '<\\!--')
    both = lambda en, zh: '<span class="en">%s</span><span class="zh" lang="zh-Hant">%s</span>' % (en, zh)
    meter, sample = anonymous(read('src', 'page', 'TWRPG_Damage_Meter.html'), json.loads(read('sample', 'kamael.json')))
    rows = ''.join('<tr><td>%s</td><td class="n">%s</td><td>%s</td></tr>\n    ' % tuple(both(*(html.escape(x) for x in cell)) for cell in row) for row in numbers['cost'])
    sums = dict(reversed(line.split()) for line in read('SHA256SUMS.txt').splitlines() if line.strip())
    page = re.sub(r'\{\{(.*?)\|\|(.*?)\}\}', lambda m: both(m[1], m[2]), page, flags=re.S)
    for name, text in {'@VERSION@': numbers['version'], '@REPO@': numbers['repo'], '@COSTROWS@': rows.strip(), '@SUMS@': json.dumps(sums), '@NUMBERS@': json.dumps({'fight': numbers['fight'], 'space': numbers['space']}, ensure_ascii=False),
                       '@SAMPLE@': json.dumps(sample, ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/').replace('<!--', '<\\u0021--'), '@METER@': safe(meter)}.items():
        assert name in page, name; page = page.replace(name, text)
    assert '{{' not in page.split('id="d-meter"')[0], 'a text has no translation'
    with open(os.path.join(ROOT, 'docs', 'index.html'), 'w', encoding='utf-8', newline='\n') as out: out.write(page)
    print('docs/index.html: %.0f KB' % (os.path.getsize(os.path.join(ROOT, 'docs', 'index.html')) / 1024))


if __name__ == '__main__': main()
