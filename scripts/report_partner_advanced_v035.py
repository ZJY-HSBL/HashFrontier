import csv,json,math,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1]);seen=set();groups=defaultdict(list)
expected={(m,B,s,b) for m in (8,16,32) for B in (20,40) for s in range(1,4) for b in (0,1,4,100)}
def need(x,msg):
    if not x:raise ValueError(msg)
for raw in csv.DictReader((p/'raw.csv').open()):
    a={k:int(v) for k,v in raw.items()};m,B,s,b=(a[k] for k in ('m','B','seed','budget'));key=(m,B,s,b)
    need(key in expected and key not in seen,'matrix');seen.add(key)
    need(min(a.values())>=0 and a['words']==m*B//10 and a['queue_cap']==min(m*B//40,math.isqrt(B)),'shape')
    need(a['writes']==500 and a['oracle_checks']==501,'checks')
    need(a['accepted']+a['queue_rejected']+a['sparse_rejected']==500,'writes')
    need(a['accepted']==a['overwrites']+a['drained']+a['pending'],'queue')
    need(a['pending']<=a['max_pending']<=a['queue_cap'],'occupancy')
    need(a['max_dense_samples']<=b and a['dense_samples']<=500*b,'dense sample budget')
    groups[b].append(a)
need(seen==expected,'missing')
summary=[]
for b,rs in sorted(groups.items()):
    summary.append(dict(budget=b,rows=len(rs),**{k:sum(a[k] for a in rs) for k in ('writes','accepted','queue_rejected','sparse_rejected','overwrites','drained','pending','dense_stops','dense_samples','sparse_samples','oracle_checks')},max_pending=max(a['max_pending'] for a in rs),max_dense_samples=max(a['max_dense_samples'] for a in rs)))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(seen),summary=summary),indent=2)+'\n')
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="700" height="310">','<rect width="700" height="310" fill="white"/>','<text x="20" y="25" font-size="16">Advanced RAM writes by dense sampling budget</text>']
for j,a in enumerate(summary):
    y=65+j*55;v=a['accepted'];svg.extend([f'<text x="20" y="{y}" font-size="12">budget {a["budget"]}: {v}/{a["writes"]}</text>',f'<rect x="230" y="{y-15}" width="{430*v/a["writes"]}" height="20" fill="#396994"/>'])
svg.append('<text x="20" y="295" font-size="12">External FIFO and retrieval; finite fixed-key audit, not implicit RAM.</text></svg>')
(p/'certificate.svg').write_text('\n'.join(svg))
