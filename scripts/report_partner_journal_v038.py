import csv,json,sys
from pathlib import Path
from collections import defaultdict
p=Path(sys.argv[1]);seen=set();groups=defaultdict(list)
expected={(m,B,s,b) for m in (16,32,64) for B in (40,80) for s in range(1,4) for b in (0,1,4,100)}
def need(x,msg):
    if not x:raise ValueError(msg)
for raw in csv.DictReader((p/'raw.csv').open()):
    a={k:int(v) for k,v in raw.items()};key=tuple(a[k] for k in ('m','B','seed','budget'))
    need(key in expected and key not in seen,'matrix');seen.add(key)
    need(min(a.values())>=0 and a['attempts']==300 and a['paired_checks']==301,'shape')
    need(a['accepted']+a['queue_full']+a['stage_failed']==300,'admission')
    need(a['copy_full_copies']==a['journal_transactions'] and a['journal_full_copies']==0,'copy elimination')
    need(a['journal_rollbacks']==a['stage_failed']+a['pop_failed']+a['dense_stops'],'rollback')
    need(a['dense_samples']<=300*a['budget'],'budget')
    groups[a['budget']].append(a)
need(seen==expected,'missing')
summary=[]
for b,rs in sorted(groups.items()):
    summary.append(dict(budget=b,rows=len(rs),**{k:sum(a[k] for a in rs) for k in ('attempts','accepted','queue_full','stage_failed','pop_failed','drained','dense_stops','dense_samples','queue_samples','pending','copy_full_copies','journal_full_copies','journal_transactions','journal_entries','journal_rollbacks','paired_checks')},max_journal_entries=max(a['max_journal_entries'] for a in rs)))
with (p/'summary.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(summary[0]));w.writeheader();w.writerows(summary)
(p/'audit.json').write_text(json.dumps(dict(valid=True,finite_only=True,rows=len(seen),paired_physical_and_rng=True,summary=summary),indent=2)+'\n')
