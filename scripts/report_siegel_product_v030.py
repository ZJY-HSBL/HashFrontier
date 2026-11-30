"""Strictly distinguish exhaustive product evidence from theorem-based transfer."""
import csv, json, math, sys
from pathlib import Path
from collections import defaultdict
raw,out=map(Path,sys.argv[1:])
expected={('exact',n,r,d,s) for n in (4,6,8) for r in (n-1,n) for d in (2,3) for s in range(1,5)}
expected|={('transfer',n,r,d,s) for n in (16,24,32) for r in (n//2,3*n//4,n-1) for d in (3,4,5) for s in range(1,21)}
expected|={('control',n,2*n,d,s) for n in (4,6,8) for d in (2,3) for s in range(1,5)}
seen=set()
groups=defaultdict(list)
def require(ok,msg):
    if not ok: raise ValueError(msg)
def total(n):
    return sum(math.comb(n,k) for k in range(1,5))
with raw.open() as f:
    for row in csv.DictReader(f):
        mode=row.pop('mode')
        a={k:int(v) for k,v in row.items()}
        n,r,d,s=(a[k] for k in ('n','r','d','seed'))
        key=(mode,n,r,d,s)
        require(key in expected and key not in seen,'unexpected/duplicate')
        seen.add(key)
        require(a['base_subsets']==total(n),'base count')
        require(0<=a['base_xor_bad']<=a['base_peel_bad']<=a['base_subsets'],'base hierarchy')
        require(a['sampled_peels']==(0 if a['base_peel_bad'] else 512),'witness count')
        if mode in ('exact','control'):
            require(a['product_subsets']==total(n*n),'product count')
            require(0<=a['product_xor_bad']<=a['product_peel_bad']<=a['product_exp_bad']<=a['product_subsets'],'product hierarchy')
            for k in ('peel','xor'):
                require(bool(a['product_'+k+'_bad'])==bool(a['base_'+k+'_bad']),'transfer')
        else:
            require(all(a['product_'+k]==0 for k in ('subsets','exp_bad','peel_bad','xor_bad')),'not exhaustive')
        groups[mode].append(a)
require(seen==expected,'missing rows')
summary=[]
for mode,rs in sorted(groups.items()):
    summary.append(dict(mode=mode,candidates=len(rs),base_subsets=sum(a['base_subsets'] for a in rs),
        peel_certified=sum(not a['base_peel_bad'] for a in rs),gf2_certified=sum(not a['base_xor_bad'] for a in rs),
        product_subsets=sum(a['product_subsets'] for a in rs),sampled_peels=sum(a['sampled_peels'] for a in rs),
        product_expansion_pass=sum(not a['product_exp_bad'] for a in rs) if mode in ('exact','control') else 'not_checked'))
out.mkdir(parents=True,exist_ok=True)
with (out/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(out/'audit.json').write_text(json.dumps(dict(valid=True,rows=len(seen),finite_only=True,summary=summary),indent=2)+'\n')
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="1000" height="300">','<rect width="700" height="300" fill="white"/>','<text x="20" y="25" font-family="sans-serif" font-size="16">Product certificates: exact versus theorem-based</text>']
for i,a in enumerate(summary):
    x=80+i*330
    for j,k in enumerate(('peel_certified','gf2_certified')):
        h=160*a[k]/a['candidates'];xx=x+j*90
        svg.extend([f'<rect x="{xx}" y="{215-h}" width="55" height="{h}" fill="{("#396994","#408d79")[j]}"/>',f'<text x="{xx+27}" y="{209-h}" text-anchor="middle" font-size="12">{a[k]}/{a["candidates"]}</text>'])
    svg.append(f'<text x="{x+70}" y="240" text-anchor="middle">{a["mode"]}</text>')
svg.append('<text x="20" y="275" font-size="12">Blue: peelability. Green: GF(2). Transfer group is not exhaustively enumerated.</text></svg>')
(out/'certificate.svg').write_text('\n'.join(svg))
