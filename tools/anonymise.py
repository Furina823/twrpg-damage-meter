"""Makes a recording that can be shared: every player name is replaced, dates are moved to 1 January 2026.

    python anonymise.py TWRPG_BossDamage_history.jsonl sample.json            the last kill in the file
    python anonymise.py TWRPG_BossDamage_history.jsonl sample.json 12         line 12 of the file
    python anonymise.py TWRPG_BossDamage_live.json     sample.json            the newest finished fight of the live file

The result has the form of the recorder's live file, so the meter page can show it. The damage itself is not changed.
Nothing is sent anywhere; the original file is only read."""
import datetime, json, sys

FORM = '%Y-%m-%dT%H:%M:%S'


def fights(path):
    text = open(path, encoding='utf-8').read()
    if path.lower().endswith('.jsonl'):
        return [json.loads(line) for line in text.split('\n') if line.strip().startswith('{')]
    return list(reversed(json.loads(text)['recent']))          # the live file has the newest first


def anonymise(fight):
    fight = json.loads(json.dumps(fight)); names = {}
    for p in fight['players'] + (fight.get('others') or []):
        names[p['name']] = p['name'] = 'Player %d' % (p['id'] + 1)
    start = datetime.datetime.strptime(fight['game_started'], FORM); shift = datetime.datetime(2026, 1, 1, 20, 0) - start
    for key in ('game_started', 'started'):
        if fight.get(key): fight[key] = (datetime.datetime.strptime(fight[key], FORM) + shift).strftime(FORM)
    left = [n for n in names if n and not n.startswith('Player ') and n in json.dumps(fight, ensure_ascii=False)]
    if left: sys.exit('a name is still in the recording, nothing written')
    return fight


if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(__doc__)
    all_ = fights(sys.argv[1]); kills = [f for f in all_ if f.get('state') == 'KILLED']
    if len(sys.argv) > 3: fight = all_[int(sys.argv[3]) - 1]
    elif kills: fight = kills[-1]
    else: sys.exit('no finished kill in this file')
    fight = anonymise(fight)
    live = {'version': 2, 'recorder': 'sample', 'seq': 1, 'updated': '2026-01-01T21:00:00', 'in_game': False, 'closed': True, 'game_no': fight.get('game_no', 1), 'game_started': fight['game_started'],
            'paused': False, 'clock': 'game', 'current': None, 'active': [], 'recent': [fight], 'training': []}
    with open(sys.argv[2], 'w', encoding='utf-8', newline='\n') as out: json.dump(live, out, ensure_ascii=False, separators=(',', ':'))
    print('%s, %s, %d players, %.0f KB -> %s' % (fight['boss'], fight['state'], len(fight['players']), len(json.dumps(live)) / 1024, sys.argv[2]))
