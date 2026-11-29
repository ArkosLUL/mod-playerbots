import datetime
import json
import os
import sys

root, since, until = sys.argv[1], sys.argv[2], sys.argv[3]
lo = datetime.datetime.fromisoformat(since).timestamp()
hi = datetime.datetime.fromisoformat(until).timestamp()
GAP = 1500
events = []
files = 0
for name in sorted(os.listdir(root)):
    if not name.endswith('.ndjson'):
        continue
    path = os.path.join(root, name)
    m = os.path.getmtime(path)
    if m < lo or m > hi:
        continue
    files += 1
    ts0 = None
    prev = None
    with open(path, 'rb') as fh:
        for line in fh:
            head = line[:48]
            if ts0 is None:
                if b'"e":"hdr"' in head:
                    ts0 = json.loads(line)['ts']
                continue
            if b'"e":"snap"' not in head:
                continue
            t = int(float(line[5:line.index(b',')]))
            if prev is not None and t - prev > GAP:
                events.append(((ts0 + prev) / 1000, (t - prev) / 1000, name))
            prev = t
events.sort()
clusters = []
for at, dur, name in events:
    if clusters and at - clusters[-1]['last'] < 5:
        c = clusters[-1]
        c['last'] = at
        c['max'] = max(c['max'], dur)
        c['n'] += 1
        c['maps'].add(name.split('_')[0])
    else:
        clusters.append({'first': at, 'last': at, 'max': dur, 'n': 1, 'maps': {name.split('_')[0]}})
print(f'{files} traces read, {len(events)} gaps over {GAP} ms, {len(clusters)} freeze events')
for c in clusters:
    t = datetime.datetime.fromtimestamp(c['first'], datetime.timezone.utc).strftime('%m-%d %H:%M:%S')
    print(f"{t} UTC  longest {c['max']:5.1f} s  traces {c['n']:3d}  maps {','.join(sorted(c['maps']))}")
