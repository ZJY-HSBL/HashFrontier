import csv,json,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1]);seen=set();groups=defaultdict(list)
expected={(m,B,s,b) for m in (16,32,64) for B in (40,80) for s in range(1,4) for b in (1,4,100)}
def need(x,msg):
    if not x:raise ValueError(msg)
for raw in csv.DictReader((p/'raw.csv').open()):
    a={k:int(v) for k,v in raw.items()};key=tuple(a[k] for k in ('m','B','seed','budget'));m,B,_,b=key
    need(key in expected and key not in seen,'matrix');seen.add(key)
    need(min(a.values())>=0 and a['words']==m*B//10 and a['total_keys']==m*B and 0<a['reserved']<=a['words']//2,'shape')
    need(a['accepted']+a['rejected']==300 and a['verify_checks']==301 and a['independent_read_checks']==300*a['words'],'checks')
    need(a['write_encoded_hits']==a['write_queries'] and a['write_encoded_hits']>0 and a['write_fallback']>0,'conditional retrieval')
    groups[b].append(a)
need(seen==expected,'missing')
summary=[]
for b,rs in sorted(groups.items()):
    summary.append(dict(budget=b,rows=len(rs),**{k:sum(a[k] for a in rs) for k in ('encoded_keys','total_keys','accepted','rejected','write_encoded_hits','write_fallback','independent_read_checks','verify_checks','pending')}))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(seen),read_retrieval_calls=0,summary=summary),indent=2)+'\n')
