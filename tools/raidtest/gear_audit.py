import collections
import glob
import json
import re
import subprocess

DEF = {12, 13, 14, 15}
members = {}
for f in glob.glob("G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/dc/dc_roster_*.json"):
    pool = re.search(r"dc_roster_(.+)\.json", f).group(1)
    d = json.load(open(f, encoding="utf-8"))
    for m in d.get("members", []):
        members[m["name"]] = (pool, m.get("class"), m.get("spec"), m.get("role"), m.get("guid"))
print(len(members), "members in", len({v[0] for v in members.values()}), "pools", list(members.items())[:2])
sql = ("select c.name, it.InventoryType, it.class, it.subclass, "
       + ", ".join(f"it.stat_type{i}, it.stat_value{i}" for i in range(1, 9))
       + " from acore_characters.characters c join acore_characters.character_inventory ci on ci.guid=c.guid and ci.bag=0 and ci.slot<19 "
         "join acore_characters.item_instance ii on ii.guid=ci.item join acore_world.item_template it on it.entry=ii.itemEntry "
         "join acore_auth.account a on a.id=c.account where a.username like 'DCROSTER%';")
p = subprocess.run(["docker", "exec", "-i", "ac-database", "sh", "-c", 'mysql -uroot -p"$MYSQL_ROOT_PASSWORD" -N'], input=sql, capture_output=True, text=True)
items = collections.defaultdict(collections.Counter)
for line in p.stdout.splitlines():
    f = line.split("\t")
    name = f[0]
    vals = list(map(int, f[4:]))
    for t, v in zip(vals[::2], vals[1::2]):
        if t in DEF and v:
            items[name]["def"] += 1
        if t == 31 and v:
            items[name]["hit"] += 1
    items[name]["n"] += 1
bad = []
for name, (pool, cls, spec, role, guid) in members.items():
    c = items.get(name)
    if not c:
        continue
    d = c["def"]
    if role == "tank" and cls != "druid" and d < 4:
        bad.append((pool, name, cls, spec, role, d, c["n"]))
    elif role != "tank" and d >= 4:
        bad.append((pool, name, cls, spec, role, d, c["n"]))
bad.sort()
print(len(bad), "flagged (members whose role and defensive item count disagree)")
for b in bad:
    print("  ", b)
