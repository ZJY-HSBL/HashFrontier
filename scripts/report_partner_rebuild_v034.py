import csv,json,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1])
expected={(b,B,d,s,l) for b in (4,8,16) for B in (8,16) for d in (1,4,8) for s in range(1,6) for l in (0,64)}
seen=set();groups=defaultdict(list)
def need(x,msg):
    if not x:raise ValueError(msg)
for raw in csv.DictReader((p/'raw.csv').open()):
    a={k:int(v) for k,v in raw.items()};b,B,d,s,l=(a[k] for k in ('bins','B','donors','seed','limit'));key=(b,B,d,s,l)
    need(key in expected and key not in seen,'matrix');seen.add(key)
    need(min(a.values())>=0 and a['attempts']==300,'shape')
    need(a['direct']+a['trigger']==300 and a['trigger']==a['recovered']+a['exhausted'],'routing')
    need(a['candidates']==a['underfull']+a['ram_failed']+a['retry_failed']+a['committed'] and a['committed']==a['recovered'] and a['candidates']<=l*a['trigger'],'candidate accounting')
    need(a['staged_keys']==a['candidates']*b*(B+d) and a['staged_words']<=a['candidates']*b*B//16,'staging')
    need(a['replacements']==a['direct']+a['recovered'] and a['oracle_checks']==302+a['replacements'],'oracle')
    need(a['ram_writes']+a['ram_fail']==b*B//16,'RAM')
    groups[l,d].append(a)
need(seen==expected,'missing')
summary=[]
for (l,d),rs in sorted(groups.items()):
    summary.append(dict(limit=l,donors=d,rows=len(rs),**{k:sum(a[k] for a in rs) for k in ('attempts','direct','trigger','recovered','exhausted','candidates','underfull','ram_failed','retry_failed','committed','staged_keys','staged_words','replacements','oracle_checks')}))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(seen),summary=summary),indent=2)+'\n')
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="800" height="420">','<rect width="800" height="420" fill="white"/>','<text x="20" y="25" font-size="16">Finite rebuild: completed cycles (state-dependent traces)</text>']
for j,a in enumerate(summary):
    y=65+53*j;v=a['replacements'];svg.extend([f'<text x="20" y="{y}" font-size="12">limit={a["limit"]}, donors={a["donors"]}: {v}/{a["attempts"]}</text>',f'<rect x="240" y="{y-16}" width="{520*v/a["attempts"]}" height="22" fill="#396994"/>'])
svg.append('<text x="20" y="400" font-size="12">Not paired identical operations after diverging states. No time/space guarantee.</text></svg>')
(p/'certificate.svg').write_text('\n'.join(svg))
