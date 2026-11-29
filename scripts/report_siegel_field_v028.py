import csv, sys, json, math, statistics
from pathlib import Path
from collections import defaultdict
raw,out=Path(sys.argv[1]),Path(sys.argv[2])
rows=list(csv.DictReader(raw.open()))
expected={(m,n,r,d,s) for m in ('mt','field4') for n in (16,24,32) for r in (n//2,n-1,2*n) for d in (3,4,5) for s in range(1,11)}
seen=set();groups=defaultdict(list)
for a in rows:
    m=a['method'];n,r,d,s=map(int,(a['n'],a['r'],a['d'],a['seed']))
    key=(m,n,r,d,s)
    if key not in expected or key in seen:raise ValueError('unexpected/duplicate row')
    seen.add(key)
    k=int(a['certified']);v=int(a['subsets']);total=sum(math.comb(n,i) for i in range(1,5))
    witness=[int(i) for i in a['witness'].split('|') if i]
    if k not in (0,1) or not 1<=v<=total or (k and (v!=total or witness)) or (not k and (not 1<=len(witness)<=4 or len(set(witness))!=len(witness) or min(witness)<0 or max(witness)>=n)):raise ValueError('invalid certificate')
    if any(not math.isfinite(float(a[x])) or float(a[x])<=0 for x in ('build_ns','certify_ns')):raise ValueError('timing')
    if int(a['rejected_draws'])<0 or (m=='mt' and int(a['rejected_draws'])!=0):raise ValueError('draws')
    ratio='half' if r==n//2 else 'near' if r==n-1 else 'double'
    groups[m,ratio].append(a)
if seen!=expected:raise ValueError('incomplete matrix')
summary=[]
for (m,ratio),rs in sorted(groups.items()):
    summary.append(dict(method=m,ratio=ratio,candidates=len(rs),passed=sum(int(a['certified']) for a in rs),median_build_ns=statistics.median(float(a['build_ns']) for a in rs),rejected_draws=sum(int(a['rejected_draws']) for a in rs)))
out.mkdir(parents=True,exist_ok=True)
with (out/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(out/'audit.json').write_text(json.dumps(dict(valid=True,rows=len(rows),configurations=54,finite_only=True,siegel_theorem_verified=False,summary=summary),indent=2)+'\n')
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="760" height="320" viewBox="0 0 760 320">','<rect width="760" height="320" fill="white"/>','<text x="25" y="30" font-size="18" font-family="Arial">Finite unique-neighbor certificates (90 candidates/group)</text>','<path d="M55 55 V255 H735" stroke="#555" fill="none"/>']
for i,a in enumerate(summary):
    x=72+i*110;h=190*a['passed']/a['candidates']
    svg+= [f'<rect x="{x}" y="{255-h}" width="55" height="{h}" fill="#4279af"/>',f'<text x="{x+27}" y="{247-h}" text-anchor="middle" font-size="12">{a["passed"]}</text>',f'<text x="{x+27}" y="275" text-anchor="middle" font-size="12">{a["method"]}</text>',f'<text x="{x+27}" y="291" text-anchor="middle" font-size="12">{a["ratio"]}</text>']
(out/'certification.svg').write_text('\n'.join(svg+['</svg>']))
