import collections, glob, json, re, statistics, subprocess
NAMES = {3: "agi", 4: "str", 5: "int", 6: "spi", 7: "sta", 12: "def", 13: "dodge", 14: "parry", 15: "block", 31: "hit", 32: "crit", 36: "haste", 37: "exp", 38: "ap", 43: "mp5", 44: "arp", 45: "sp"}
members = {}
for f in glob.glob("G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/dc/dc_roster_*.json"):
    pool = re.search(r"dc_roster_(.+)\.json", f).group(1)
    for m in json.load(open(f, encoding="utf-8"))["members"]:
        members[m["name"]] = (pool, m["class"], m["spec"], m["role"])
sql = ("select c.name, it.class, it.subclass, " + ", ".join(f"it.stat_type{i}, it.stat_value{i}" for i in range(1, 11)) + ", it.ItemLevel from acore_characters.characters c "
       "join acore_characters.character_inventory ci on ci.guid=c.guid and ci.bag=0 and ci.slot<19 join acore_characters.item_instance ii on ii.guid=ci.item "
       "join acore_world.item_template it on it.entry=ii.itemEntry join acore_auth.account a on a.id=c.account where a.username like 'DCROSTER%';")
p = subprocess.run(["docker", "exec", "-i", "ac-database", "sh", "-c", 'mysql -uroot -p"$MYSQL_ROOT_PASSWORD" -N'], input=sql, capture_output=True, text=True)
vec = collections.defaultdict(collections.Counter)
for line in p.stdout.splitlines():
    f = line.split("\t")
    ilvl = int(f[-1])
    for t, v in zip(map(int, f[3:-1:2]), map(int, f[4:-1:2])):
        if t in NAMES and v:
            vec[f[0]][NAMES[t]] += v
    vec[f[0]]["n"] += 1
groups = collections.defaultdict(list)
for name, (pool, cls, spec, role) in members.items():
    raid = re.match(r"[a-z]+", pool).group(0)
    if vec.get(name): groups[(raid, cls, spec, role)].append((name, pool, vec[name]))
out = []
for key, rows in groups.items():
    if len(rows) < 6: continue
    med = {s: statistics.median(v[s] for _, _, v in rows) for s in NAMES.values()}
    for name, pool, v in rows:
        why = []
        for s in ("str", "agi", "int", "spi", "def", "dodge", "hit", "crit", "haste", "sta"):
            m, x = med[s], v[s]
            if m >= 150 and x < 0.45 * m and s not in ("hit","crit","haste"): why.append(f"{s} {x} (others {m:.0f})")
            elif x >= 200 and x > 2.5 * max(m, 100) and s not in ("hit","crit","haste","sta","spi"): why.append(f"{s} {x} (others {m:.0f})")
        if why: out.append((pool, name, key, why, v["n"]))
out.sort()
print(len(out), "of", sum(len(r) for r in groups.values()), "members flagged against their own class, spec and raid")
by = collections.Counter((o[2][1], o[2][3]) for o in out)
print(by)
for o in out: print("  ", o[0], o[1], o[2][1:], "; ".join(o[3]))
