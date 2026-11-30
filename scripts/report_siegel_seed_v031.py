import csv,json,sys,math
from pathlib import Path
p=Path(sys.argv[1])
def need(x,msg):
    if not x:raise ValueError(msg)
rows=list(csv.DictReader((p/'raw.csv').open()))
expected={(n,r,d,s) for n in (4,8,16) for r in (n//2,n-1,n) for d in (2,3) if d<=r for s in range(1,9)}
expected|={(4,8,d,s) for d in (2,3) for s in range(1,9)}
seen=set();rank_checks=0;keys=0;passes=0
for row in rows:
    a={k:int(v) for k,v in row.items()}
    n,r,d,s=(a[k] for k in ('n','r','d','seed'));key=(n,r,d,s)
    need(key in expected and key not in seen,'matrix');seen.add(key)
    need(a['domain']==a['equivalent_keys']==n*n and a['degree']==d*d and a['table_bytes']==a['table_words']==r*r,'dimensions')
    need(a['coefficient_bytes']==a['coefficients']==min(r*r,4*d*d) and a['base_adjacency_index_bytes']==n*d,'payload')
    need(a['base_peel_pass'] in (0,1),'certificate')
    count=(sum(math.comb(n*n,i) for i in range(1,5)) if n==4 else 256) if a['base_peel_pass'] else 0
    need(a['rank_checks']==count,'rank count')
    rank_checks+=count;keys+=a['equivalent_keys'];passes+=a['base_peel_pass']
need(seen==expected,'missing')
ps=list(csv.DictReader((p/'parameters.csv').open()))
need(len(ps)==1008,'parameter matrix')
ok=[a for a in ps if a['sufficient_conditions']=='1']
feasible=[a for a in ok if a['within_256gib_payload']=='1' and a['within_1m_reads']=='1']
summary=dict(valid=True,finite_only=True,rows=len(rows),certified_bases=passes,exact_or_sampled_rank_checks=rank_checks,equivalent_keys=keys,parameter_rows=len(ps),sufficient_parameter_rows=len(ok),sufficient_within_both_diagnostic_budgets=len(feasible),minimum_admissible_log2_n=min(int(a['log2_n']) for a in ok) if ok else None)
(p/'audit.json').write_text(json.dumps(summary,indent=2)+'\n')
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary));w.writeheader();w.writerow(summary)
svg=['<svg xmlns="http://www.w3.org/2000/svg" width="700" height="290">','<rect width="700" height="290" fill="white"/>','<text x="20" y="25" font-size="17">Theorem 4 finite parameter screen (k=1)</text>']
for j,(label,v) in enumerate([('screened',len(ps)),('sufficient',len(ok)),('within both budgets',len(feasible))]):
    y=65+65*j;svg.extend([f'<text x="20" y="{y}" font-size="12">{label}: {v}</text>',f'<rect x="180" y="{y-15}" width="{480*v/len(ps)}" height="22" fill="#396994"/>'])
svg.append('<text x="20" y="275" font-size="12">Calculated parameter model; not measured memory or latency.</text></svg>')
(p/'certificate.svg').write_text('\n'.join(svg))
