#!/usr/bin/env python3
"""Audit all candidates, including failed certificates; do not infer asymptotic guarantees."""
import csv,json,math,statistics,sys
from pathlib import Path
from collections import defaultdict
FIELDS='domain,right,degree,k,seed,certified,subsets_checked,witness_size,witness,build_ns,certify_ns,eval_ns,edge_payload_bytes,table_bytes,checksum'.split(',')
EXPECTED={(n,r,d,s) for n in (16,24,32) for r in (n//2,n-1,2*n) for d in (3,4,5) for s in range(1,21)}
def audit(path):
    with open(path,newline='') as f:
        reader=csv.DictReader(f)
        if reader.fieldnames!=FIELDS:raise ValueError('schema')
        rows=list(reader)
    seen=set();groups=defaultdict(list)
    for row in rows:
        n,r,d,s=(int(row[k]) for k in ('domain','right','degree','seed'));key=(n,r,d,s)
        if key not in EXPECTED or key in seen:raise ValueError('unexpected/duplicate case')
        seen.add(key);ok=int(row['certified']);k=int(row['k']);count=int(row['subsets_checked']);w=int(row['witness_size']);limit=sum(math.comb(n,i) for i in range(1,5))
        if ok not in (0,1) or k!=4 or not 1<=count<=limit:raise ValueError('certificate shape')
        witness=[int(i) for i in row['witness'].split('|')] if row['witness'] else []
        if ok and (w!=0 or witness or count!=limit):raise ValueError('incomplete positive certificate')
        if not ok and (not 2<=w<=4 or len(witness)!=w or witness!=sorted(set(witness)) or not all(0<=i<n for i in witness)):raise ValueError('invalid negative witness shape')
        if int(row['edge_payload_bytes'])!=n*d*4 or int(row['table_bytes'])!=r*8:raise ValueError('payload')
        if any(not math.isfinite(float(row[x])) or float(row[x])<=0 for x in ('build_ns','certify_ns','eval_ns')):raise ValueError('timing')
        if not 0<=int(row['checksum'])<2**64:raise ValueError('checksum')
        groups[(n,r,d)].append(row)
    if seen!=EXPECTED:raise ValueError('missing candidate')
    return rows,groups

def main(raw,out):
    rows,g=audit(raw);out=Path(out);out.mkdir(parents=True,exist_ok=True)
    summary=[]
    for (n,r,d),v in sorted(g.items()):
        p=sum(int(x['certified']) for x in v)
        summary.append(dict(domain=n,right=r,degree=d,candidates=len(v),certified=p,rejected=len(v)-p,median_build_ns=statistics.median(float(x['build_ns']) for x in v),median_certify_ns=statistics.median(float(x['certify_ns']) for x in v),median_eval_ns=statistics.median(float(x['eval_ns']) for x in v)))
    with open(out/'summary.csv','w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=list(summary[0]));writer.writeheader();writer.writerows(summary)
    ratios={name:[x for x in rows if predicate(int(x['domain']),int(x['right']))] for name,predicate in [('half',lambda n,r:r==n//2),('near',lambda n,r:r==n-1),('expanded',lambda n,r:r==2*n)]}
    totals={name:{'candidates':len(v),'certified':sum(int(x['certified']) for x in v)} for name,v in ratios.items()}
    result=dict(raw_rows=len(rows),groups=len(g),subsets_visited=sum(int(x['subsets_checked']) for x in rows),certified=sum(int(x['certified']) for x in rows),rejected=sum(1-int(x['certified']) for x in rows),by_ratio=totals,all_candidates_preserved=True,full_theorem4=False,seeded_prng_not_independent_source=True)
    (out/'audit.json').write_text(json.dumps(result,indent=2)+'\n')
    a=['<svg xmlns="http://www.w3.org/2000/svg" width="720" height="350" viewBox="0 0 720 350">','<rect width="720" height="350" fill="white"/>','<text x="35" y="30" font-size="18" font-family="sans-serif">Finite k=4 graph certification (all candidates)</text>','<path d="M 70 55 V 280 H 680" stroke="#64748b" fill="none"/>']
    for j,(name,v) in enumerate(totals.items()):
        p=v['certified']/v['candidates'];x=120+j*190;h=210*p
        a += [f'<rect x="{x}" y="{280-h}" width="100" height="{h}" fill="#3569b3"/>',f'<text x="{x+50}" y="{270-h}" font-family="sans-serif" text-anchor="middle">{v["certified"]}/{v["candidates"]}</text>',f'<text x="{x+50}" y="305" font-family="sans-serif" text-anchor="middle">{name}</text>']
    a+=['<text x="360" y="336" font-size="12" font-family="sans-serif" text-anchor="middle">20 seeds per configuration; not an asymptotic probability estimate</text></svg>'];(out/'certification.svg').write_text('\n'.join(a))
if __name__=='__main__':main(*sys.argv[1:])
