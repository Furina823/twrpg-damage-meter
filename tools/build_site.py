"""Makes docs/index.html: the meter page and the sample fight packed into site.template.html. One file, works offline.

    python tools/build_site.py

{{English||中文}} in the template becomes both texts, one of them hidden. Numbers come from docs/numbers.json, checksums from SHA256SUMS.txt."""
import html, json, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
read = lambda *p: open(os.path.join(ROOT, *p), encoding='utf-8').read()


def main():
    page, numbers = read('tools', 'site.template.html'), json.loads(read('docs', 'numbers.json'))
    safe = lambda text: json.dumps(text, ensure_ascii=False).replace('</', '<\\/').replace('<!--', '<\\!--')
    both = lambda en, zh: '<span class="en">%s</span><span class="zh" lang="zh-Hant">%s</span>' % (en, zh)
    rows = ''.join('<tr><td>%s</td><td class="n">%s</td><td>%s</td></tr>\n    ' % tuple(both(*(html.escape(x) for x in cell)) for cell in row) for row in numbers['cost'])
    sums = dict(reversed(line.split()) for line in read('SHA256SUMS.txt').splitlines() if line.strip())
    page = re.sub(r'\{\{(.*?)\|\|(.*?)\}\}', lambda m: both(m[1], m[2]), page, flags=re.S)
    for name, text in {'@VERSION@': numbers['version'], '@REPO@': numbers['repo'], '@COSTROWS@': rows.strip(), '@SUMS@': json.dumps(sums), '@NUMBERS@': json.dumps({'fight': numbers['fight'], 'space': numbers['space']}, ensure_ascii=False),
                       '@SAMPLE@': read('sample', 'kamael.json').replace('</', '<\\/').replace('<!--', '<\\u0021--'), '@METER@': safe(read('src', 'page', 'TWRPG_Damage_Meter.html'))}.items():
        assert name in page, name; page = page.replace(name, text)
    assert '{{' not in page.split('id="d-meter"')[0], 'a text has no translation'
    with open(os.path.join(ROOT, 'docs', 'index.html'), 'w', encoding='utf-8', newline='\n') as out: out.write(page)
    print('docs/index.html: %.0f KB' % (os.path.getsize(os.path.join(ROOT, 'docs', 'index.html')) / 1024))


if __name__ == '__main__': main()
