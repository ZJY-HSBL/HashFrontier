import csv,json,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1]);seen=set();groups=defaultdict(list)
expected={(m,B,m*d//2,s,b) for m in (32,64) for B in (80,160) for d in (1,2) for s in range(1,4) for b in (4,100)}
def need(ok,msg):
    if not ok:raise ValueError(msg)
for raw in csv.DictReader((p/'raw.csv').open()):
    a={k:int(v) for k,v in raw.items()};key=tuple(a[k] for k in ('m','B','T','seed','budget'))
    need(key in expected and key not in seen,'matrix');seen.add(key)
    need(0<a['metadata_words']<=a['ram_words'] and a['ram_words']==a['m']*a['B']//10,'layout')
    need(a['donor_attempts']==a['direct_attempts']==150 and a['cycles']<=300,'workload')
    need(a['checks']==301+a['cycles']+a['insert_retries'] and a['staging']==2*a['cycles']+a['rejected'],'accounting')
    need(a['promotions']+a['missing']<=150,'donor')
    groups[a['budget']].append(a)
need(seen==expected,'missing')
summary=[]
for b,rs in sorted(groups.items()):
    summary.append(dict(budget=b,rows=len(rs),**{k:sum(a[k] for a in rs) for k in ('donor_attempts','direct_attempts','cycles','promotions','missing','rejected','insert_retries','staging','word_writes','checks')}))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(seen),summary=summary),indent=2)+'\n')
