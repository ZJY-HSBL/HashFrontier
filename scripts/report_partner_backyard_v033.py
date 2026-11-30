import csv,json,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1])
expected={(b,B,d,s) for b in (4,8,16) for B in (8,16) for d in (1,4,8) for s in range(1,6)}
seen=set();groups=defaultdict(list)
def need(x,msg):
    if not x:raise ValueError(msg)
for raw in csv.DictReader((p/'raw.csv').open()):
    a={k:int(v) for k,v in raw.items()};b,B,d,s=(a[k] for k in ('bins','B','donors','seed'))
    need((b,B,d,s) in expected and (b,B,d,s) not in seen,'matrix');seen.add((b,B,d,s))
    need(min(a.values())>=0 and a['attempts']==1000 and a['capacity']==b*(B+d),'shape')
    need(a['front_attempts']+a['back_attempts']==1000 and a['front_deletes']+a['missing_donor']+a['front_rejected']==a['front_attempts'] and a['back_deletes']==a['back_attempts'],'routing')
    need(a['replacements']==a['front_deletes']+a['back_deletes'] and a['oracle_checks']==1003+a['replacements'],'checks')
    need(a['ram_writes']+a['ram_fail']==b*B//16,'RAM population')
    groups[d].append(a)
need(seen==expected,'missing')
summary=[]
for d,rs in sorted(groups.items()):
    summary.append(dict(donors=d,rows=len(rs),**{k:sum(a[k] for a in rs) for k in ('attempts','front_attempts','back_attempts','front_deletes','back_deletes','missing_donor','front_rejected','replacements','oracle_checks','ram_writes','ram_fail')}))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(seen),summary=summary),indent=2)+'\n')
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="680" height="300">','<rect width="680" height="300" fill="white"/>','<text x="20" y="25" font-size="16">Finite backyard routing: failed deletion attempts</text>']
for j,a in enumerate(summary):
    y=70+65*j;v=a['missing_donor']+a['front_rejected'];svg.extend([f'<text x="20" y="{y}">donors/bin={a["donors"]}: {v}/{a["attempts"]}</text>',f'<rect x="235" y="{y-16}" width="{410*v/a["attempts"]}" height="22" fill="#396994"/>'])
svg.append('<text x="20" y="280" font-size="12">External retrieval oracle; no paper time/space guarantee or timing claims.</text></svg>')
(p/'certificate.svg').write_text('\n'.join(svg))
