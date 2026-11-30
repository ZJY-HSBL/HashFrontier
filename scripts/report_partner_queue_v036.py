import csv,json,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1]);seen=set();groups=defaultdict(list)
expected={(m,B,s,b) for m in (16,32,64) for B in (40,80) for s in range(1,4) for b in (0,1,4,100)}
def need(x,msg):
    if not x:raise ValueError(msg)
for raw in csv.DictReader((p/'raw.csv').open()):
    a={k:int(v) for k,v in raw.items()};m,B,s,b=(a[k] for k in ('m','B','seed','budget'));key=(m,B,s,b)
    need(key in expected and key not in seen,'matrix');seen.add(key)
    need(min(a.values())>=0 and a['words']==m*B//10 and 0<a['queue_cells']<=m*B//40,'layout')
    need(a['attempts']==300 and a['oracle_checks']==301,'checks')
    need(a['accepted']+a['queue_full']+a['stage_failed']==300,'admission')
    need(a['accepted']==a['overwrites']+a['drained']+a['pending'],'queue')
    need(a['pending']<=a['max_pending']<=a['queue_cap'],'occupancy')
    need(a['max_dense_samples']<=b and a['dense_samples']<=300*b,'budget')
    groups[b].append(a)
need(seen==expected,'missing')
summary=[]
for b,rs in sorted(groups.items()):
    summary.append(dict(budget=b,rows=len(rs),**{k:sum(a[k] for a in rs) for k in ('attempts','accepted','queue_full','stage_failed','pop_failed','overwrites','drained','pending','dense_stops','dense_samples','queue_samples','staging_copies','oracle_checks')},max_pending=max(a['max_pending'] for a in rs),max_dense_samples=max(a['max_dense_samples'] for a in rs)))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(seen),summary=summary),indent=2)+'\n')
