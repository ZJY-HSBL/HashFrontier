import csv,hashlib,json,math,os,random,statistics,subprocess,sys
from pathlib import Path
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True)
traces=out/'traces';traces.mkdir(exist_ok=True)
logs=out/'logs';logs.mkdir(exist_ok=True)
def exe(v):return str(Path('build-'+v)/'hf_cross_compare')
z=['RHM','TRHM','GZHM','GZHM_ADAPTIVE']
dyn=['std_unordered_set','linear_tombstone','linear_backshift','robin_hood','tpht_flatten','tpht_chained','bubble_up_basic','bubble_appendix_c']+['zombie_'+v for v in z]
sta=dyn+['bubble_advanced','bubble_appendix_b']
fields='algorithm,scenario,seed,load_pct,requested_capacity,final_capacity,initial_keys,cycles,inserts,hit_queries,miss_queries,trace_sha256,status,correct,build_ns_per_key,hit_ns_per_op,miss_ns_per_op,insert_ns_per_op,delete_ns_per_op,update_p99_ns,author_reported_memory_bytes,peak_rss_kb,error'.split(',')
sf='algorithm,scenario,seed,load_pct,requested_capacity,initial_keys,trace_sha256,query_sha256,status,correct,build_ns_per_key,hit_ns_per_op,miss_ns_per_op,author_reported_memory_bytes'.split(',')
attempts=[];observations={'dynamic':[],'static':[]}
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
for load in (70,85,95):
 for seed in (101,102,103):
  f=traces/f'L{load}-S{seed}.bin'
  subprocess.run([exe('GZHM'),'generate','65536',str(load),str(seed),'320','128',str(f)],check=True)
  fp=sha(f)
  for mode,algs,cols in [('dynamic',dyn,fields)]:
   order=list(algs);random.Random(seed*100+load+(mode=='static')).shuffle(order)
   for alg in order:
    v=alg[7:] if alg.startswith('zombie_') else 'GZHM';inner='zombie' if alg.startswith('zombie_') else alg
    cmd=[exe(v),'run' if mode=='dynamic' else 'run_static',inner,str(f)]
    log=logs/f'{mode}-{alg}-L{load}-S{seed}.log';status='failed';err='';rc=-1
    try:
     p=subprocess.run(cmd,capture_output=True,text=True,timeout=180);rc=p.returncode
     log.write_text(p.stdout+'\n--- STDERR ---\n'+p.stderr)
     if rc==0:
      lines=list(csv.reader(p.stdout.strip().splitlines()))
      if len(lines)!=1 or len(lines[0])!=len(cols):raise ValueError('malformed output')
      a=dict(zip(cols,lines[0]));a['algorithm']=alg
      assert a['trace_sha256']==fp and a['status']=='complete' and a['correct']=='true'
      assert int(a['seed'])==seed and int(a['load_pct'])==load and int(a['requested_capacity'])==65536 and int(a['initial_keys'])==65536*load//100
      if mode=='dynamic':
       n=65536*load//100
       assert int(a['cycles'])==320 and int(a['inserts'])==320*max(1,n//20) and int(a['hit_queries'])==40960 and int(a['miss_queries'])==40960
      for k in cols:
       if '_ns_per_' in k or k=='update_p99_ns':assert math.isfinite(float(a[k])) and float(a[k])>0
      observations[mode].append(a);status='complete'
     else:err=(p.stderr or p.stdout)[-300:].replace('\n',' ')
    except subprocess.TimeoutExpired as e:
     rc=124;err='timeout';log.write_bytes((e.stdout or b'')+(e.stderr or b''))
    except Exception as e:err=str(e) or type(e).__name__
    attempts.append(dict(mode=mode,algorithm=alg,load_pct=load,seed=seed,trace_sha256=fp,exit_code=rc,status=status,error=err))
    print(mode,alg,load,seed,status,flush=True)
    with (out/'attempts.jsonl').open('a') as journal:journal.write(json.dumps(attempts[-1])+'\n')
def dump(name,rows,cols=None):
 with (out/name).open('w',newline='') as f:
  w=csv.DictWriter(f,fieldnames=cols or list(rows[0]));w.writeheader();w.writerows(rows)
dump('completeness.csv',attempts)
for mode,cols in [('dynamic',fields),('static',sf)]:dump(mode+'.csv',observations[mode],cols)
assert len(attempts)==9*len(dyn)
assert len({(a['mode'],a['algorithm'],a['load_pct'],a['seed']) for a in attempts})==len(attempts)
for load in (70,85,95):
 for seed in (101,102,103):
  assert len({a['trace_sha256'] for a in attempts if a['load_pct']==load and a['seed']==seed})==1
  assert len({a['query_sha256'] for a in observations['static'] if int(a['load_pct'])==load and int(a['seed'])==seed})<=1
summary=[]
for mode,algs in [('dynamic',dyn)]:
 for load in (70,85,95):
  for alg in algs:
   rs=[a for a in observations[mode] if a['algorithm']==alg and int(a['load_pct'])==load]
   a=dict(mode=mode,load_pct=load,algorithm=alg,complete=len(rs),expected=3)
   for key in ('build_ns_per_key','hit_ns_per_op','miss_ns_per_op','insert_ns_per_op','delete_ns_per_op','update_p99_ns','author_reported_memory_bytes','peak_rss_kb'):
    a[key]=round(statistics.median(float(x[key]) for x in rs),3) if rs and key in rs[0] and not (key=='author_reported_memory_bytes' and alg=='std_unordered_set') else ''
   summary.append(a)
dump('summary.csv',summary)
audit=dict(expected=len(attempts),complete=sum(a['status']=='complete' for a in attempts),failed=sum(a['status']!='complete' for a in attempts),trace_count=9,formal_l3=False,paired_trace=True,static_queries_verified=False)
(out/'audit.json').write_text(json.dumps(audit,indent=2)+'\n')
print(json.dumps(audit))
print((out/'summary.csv').read_text())
