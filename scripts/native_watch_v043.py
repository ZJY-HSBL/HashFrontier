import csv,hashlib,json,subprocess,sys
from pathlib import Path
out=Path(sys.argv[1]);out.mkdir(exist_ok=True)
traces=out/'traces';traces.mkdir(exist_ok=True)
source=list(csv.DictReader(Path('results/v0.42.0-failure-replay/diagnostic.csv').open()))
cases=[r for r in source if r['algorithm']=='zombie_TRHM' and r['status']=='failure']
assert len(cases)==3
cols='seed,load,trace_sha256,target,victim,status,cycle,phase,index,operation_key,raw_status,probe_status,expected_present,before_cd,after_cd,before_nelts,after_nelts,watch_checks,raw_calls,reason'.split(',')
rows=[]
for case in cases:
    seed,load,target,victim=(case[k] for k in ('seed','load','cycle','key'))
    f=traces/f'L{load}-S{seed}.bin'
    subprocess.run(['build-GZHM/hf_cross_compare','generate','65536',load,seed,'320','128',str(f)],check=True)
    digest=hashlib.sha256(f.read_bytes()).hexdigest()
    assert digest==case['trace_sha256']
    for variant in ('TRHM','GZHM'):
        log=out/f'{variant}-{seed}.log'
        row=dict(variant=variant,seed=seed,load=load,trace_sha256=digest,target=target,victim=victim)
        try:
            p=subprocess.run([f'build-{variant}/hf_cross_compare','watch_native',str(f),target,victim],capture_output=True,text=True,timeout=180)
            log.write_text(p.stdout+'\n--- STDERR ---\n'+p.stderr)
            rr=list(csv.reader(p.stdout.strip().splitlines()))
            assert p.returncode==0 and len(rr)==1 and len(rr[0])==len(cols)
            a=dict(zip(cols,rr[0]))
            assert all(a[k]==row[k] for k in ('seed','load','trace_sha256','target','victim'))
            assert a['status'] in ('failure','complete_target')
            row.update(a)
        except subprocess.TimeoutExpired as e:
            log.write_bytes((e.stdout or b'')+(e.stderr or b''))
            row.update(status='timeout',reason='180s cutoff')
        except Exception as e:
            row.update(status='harness_error',reason=repr(e))
        rows.append(row)
        print(json.dumps(row),flush=True)
with (out/'watch.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=['variant']+cols);w.writeheader();w.writerows(rows)
audit=dict(cases=len(rows),trhm_failures=sum(r['variant']=='TRHM' and r['status']=='failure' for r in rows),gz_complete=sum(r['variant']=='GZHM' and r['status']=='complete_target' for r in rows),trace_hashes_verified=True,watch_is_extra_probe=True)
(out/'audit.json').write_text(json.dumps(audit,indent=2)+'\n')
print(audit)
