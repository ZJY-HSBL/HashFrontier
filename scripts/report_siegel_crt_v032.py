import csv,json,math,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1]); rows=list(csv.DictReader((p/'raw.csv').open()))
expected={(m,n,r,d,s) for m in (0,1) for n in (16,24,32) for r in (n//2,3*n//4,n-1) for d in (3,4,5) for s in range(1,21)}
seen=set();groups=defaultdict(list)
def need(x,msg):
    if not x:raise ValueError(msg)
for row in rows:
    a={k:int(v) for k,v in row.items()};m,n,r,d,s=(a[k] for k in ('mode','n','r','d','seed'));key=(m,n,r,d,s)
    need(key in expected and key not in seen,'matrix');seen.add(key)
    t=4 if m==0 else min(n,4*d)
    need(a['order']==t and a['rank_evaluations']==n*d and a['field_coefficients']>=t*d and a['packed_coefficient_bits']>=a['field_coefficients'],'source')
    need(a['subsets']==sum(math.comb(n,k) for k in range(1,5)),'count')
    need(0<=a['xor_bad']<=a['peel_bad']<=a['exp_bad']<=a['subsets'],'hierarchy')
    groups[m,r==n//2 and 'half' or r==3*n//4 and 'three_quarters' or 'near'].append(a)
need(seen==expected,'missing')
summary=[]
for (m,ratio),rs in sorted(groups.items()):
    summary.append(dict(mode=m,ratio=ratio,candidates=len(rs),exp_pass=sum(not a['exp_bad'] for a in rs),peel_pass=sum(not a['peel_bad'] for a in rs),gf2_pass=sum(not a['xor_bad'] for a in rs),subsets=sum(a['subsets'] for a in rs),min_seed_bits=min(a['packed_coefficient_bits'] for a in rs),max_seed_bits=max(a['packed_coefficient_bits'] for a in rs)))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(rows),subsets=sum(a['subsets'] for a in summary),summary=summary),indent=2)+'\n')
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="1000" height="320">','<rect width="1000" height="320" fill="white"/>','<text x="20" y="25" font-size="16">Exact finite graph certificates, 180 candidates per group</text>']
for i,a in enumerate(summary):
    x=25+160*i
    for j,k in enumerate(('exp_pass','peel_pass','gf2_pass')):
        h=180*a[k]/a['candidates'];xx=x+j*42
        svg.extend([f'<rect x="{xx}" y="{230-h}" width="32" height="{h}" fill="{("#34588c","#408d79","#9276af")[j]}"/>',f'<text x="{xx+16}" y="{224-h}" font-size="11" text-anchor="middle">{a[k]}</text>'])
    svg.append(f'<text x="{x+56}" y="250" font-size="10" text-anchor="middle">mode {a["mode"]} {a["ratio"]}</text>')
svg.append('<text x="20" y="295" font-size="12">Left to right: local expansion, unique neighbor, GF(2). Seeded test fixtures only.</text></svg>')
(p/'certificate.svg').write_text('\n'.join(svg))
