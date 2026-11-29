import csv,json,math,sys
from pathlib import Path
from collections import defaultdict
raw,out=Path(sys.argv[1]),Path(sys.argv[2])
rows=list(csv.DictReader(raw.open()))
expected={(n,r,d,s) for n in (16,24,32) for r in (n//2,3*n//4,n-1) for d in (3,4,5) for s in range(1,21)}
seen=set();groups=defaultdict(list)
for row in rows:
 a={k:int(v) for k,v in row.items()};n,r,d,s=(a[k] for k in ('n','r','d','seed'))
 key=(n,r,d,s)
 if key not in expected or key in seen:raise ValueError('duplicate/unexpected')
 seen.add(key);total=sum(math.comb(n,i) for i in range(1,5))
 if a['subsets']!=total or not 0<=a['xor_bad']<=a['peel_bad']<=a['exp_bad']<=total:raise ValueError('certificate hierarchy')
 for k in ('exp','peel','xor'):
  if (a[k+'_bad']==0)!=(a['first_'+k]==0) or not 0<=a['first_'+k]<=4:raise ValueError('witness size')
 if a['structural_impossible']!=int(r<=2*d) or (a['structural_impossible'] and not a['exp_bad']):raise ValueError('impossible expansion')
 if a['product_pair_checks']!=(0 if a['peel_bad'] else n*n+math.comb(n*n,2)):raise ValueError('product checks')
 groups['half' if r==n//2 else 'three_quarters' if r==3*n//4 else 'near'].append(a)
if seen!=expected:raise ValueError('missing rows')
summary=[]
for label,rs in groups.items():
 summary.append(dict(ratio=label,candidates=len(rs),exp_pass=sum(not a['exp_bad'] for a in rs),peel_pass=sum(not a['peel_bad'] for a in rs),xor_pass=sum(not a['xor_bad'] for a in rs),structural_impossible=sum(a['structural_impossible'] for a in rs),subsets=sum(a['subsets'] for a in rs),product_pair_checks=sum(a['product_pair_checks'] for a in rs)))
out.mkdir(parents=True,exist_ok=True)
with (out/'summary.csv').open('w',newline='') as f:
 w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(out/'audit.json').write_text(json.dumps(dict(valid=True,rows=len(rows),subsets=sum(a['subsets'] for a in summary),summary=summary,finite_only=True),indent=2))
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="700" height="310">','<rect width="700" height="310" fill="white"/>','<text x="20" y="26" font-family="sans-serif" font-size="17">Finite certificates (180 candidates per ratio)</text>','<path d="M50 45 V240 H680" stroke="#555" fill="none"/>']
for i,a in enumerate(summary):
 for j,key in enumerate(('exp_pass','peel_pass','xor_pass')):
  x=75+210*i+50*j;h=180*a[key]/a['candidates'];color=('#34588c','#408d79','#9276af')[j]
  svg.extend([f'<rect x="{x}" y="{240-h}" width="36" height="{h}" fill="{color}"/>',f'<text x="{x+18}" y="{232-h}" text-anchor="middle" font-size="12">{a[key]}</text>'])
 svg.append(f'<text x="{125+210*i}" y="260" text-anchor="middle" font-size="12">{a["ratio"]}</text>')
svg.append('<text x="50" y="290" font-size="12">Left to right: local expansion, unique-neighbor, GF(2) independence</text></svg>')
(out/'certificate.svg').write_text('\n'.join(svg))
