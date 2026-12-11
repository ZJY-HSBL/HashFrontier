import csv,hashlib,json,subprocess,sys
from pathlib import Path
out=Path(sys.argv[1]);out.mkdir(exist_ok=True)
traces=out/'traces';traces.mkdir(exist_ok=True)
manifest={}
for line in Path('results/v0.40.0-long-trace/sha256.txt').read_text().splitlines():
    h,p=line.split()
    if p.startswith('traces/'):manifest[Path(p).name]=h
cases=[('bubble_up_basic',load,seed,True) for load in (85,95) for seed in (101,102,103)]+[('zombie_TRHM',95,seed,True) for seed in (101,102,103)]+[('bubble_up_basic',70,101,False),('zombie_TRHM',85,101,False)]
rows=[]
for alg,load,seed,expected_fail in cases:
    f=traces/f'L{load}-S{seed}.bin'
    if not f.exists():subprocess.run(['build-GZHM/hf_cross_compare','generate','65536',str(load),str(seed),'320','128',str(f)],check=True)
    digest=hashlib.sha256(f.read_bytes()).hexdigest()
    assert digest==manifest[f.name]
    exe='build-TRHM/hf_cross_compare' if alg=='zombie_TRHM' else 'build-GZHM/hf_cross_compare'
    name='zombie' if alg=='zombie_TRHM' else alg
    try:
        p=subprocess.run([exe,'diagnostic',name,str(f)],capture_output=True,text=True,timeout=180)
        (out/f'{alg}-{load}-{seed}.log').write_text(p.stdout+'\n--- STDERR ---\n'+p.stderr)
        fields=list(csv.reader(p.stdout.strip().splitlines()))
        if p.returncode!=0 or len(fields)!=1 or len(fields[0])!=10:raise ValueError(f'process exit {p.returncode}, malformed result')
        a,ls,ss,sha,status,cycle,phase,index,key,reason=fields[0]
        assert a==name and int(ls)==load and int(ss)==seed and sha==digest and status in ('complete','failure')
    except subprocess.TimeoutExpired:
        status,cycle,phase,index,key,reason='timeout',0,'unknown',0,0,'180s timeout'
    except Exception as e:
        status,cycle,phase,index,key,reason='harness_error',0,'unknown',0,0,str(e)
    row=dict(algorithm=alg,load=load,seed=seed,trace_sha256=digest,expected_failure=expected_fail,status=status,cycle=cycle,phase=phase,index=index,key=key,reason=reason)
    rows.append(row)
    print(json.dumps(row),flush=True)
with (out/'diagnostic.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
audit=dict(cases=len(rows),expected_failures=9,reproduced=sum(a['expected_failure'] and a['status']=='failure' for a in rows),controls_complete=sum(not a['expected_failure'] and a['status']=='complete' for a in rows),trace_hashes_verified=True,diagnostic_only=True)
(out/'audit.json').write_text(json.dumps(audit,indent=2)+'\n')
print(audit)
