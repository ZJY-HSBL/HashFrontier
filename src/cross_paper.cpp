// HashFrontier cross-paper CPU set benchmark, instrumenting unmodified author cores.
// Native ZombieHT must provide tests/hm_wrapper.h, include/, hm/pc/gqf/hashutil.
// Native TPHT must provide tpht.h and tpht.c, compiled without algorithm edits.
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <numeric>
#include <random>
#include <sstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>
#include <openssl/sha.h>
#include <sys/resource.h>
#include "hm_wrapper.h"
#include "hashfrontier/basic_bubble_up.hpp"
#include "hashfrontier/advanced_bubble_appendix_c.hpp"
#include "hashfrontier/table.hpp"
extern "C" {
#include "tpht.h"
}

using Clock=std::chrono::steady_clock;
using Key=std::uint64_t;
static Key mix(Key x) { x+=0x9e3779b97f4a7c15ULL; x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL; x=(x^(x>>27))*0x94d049bb133111ebULL; return x^(x>>31); }
static Key read64(std::istream &in){unsigned char b[8];in.read((char*)b,8);if(!in)throw std::runtime_error("truncated trace");Key x=0;for(int i=0;i<8;i++)x|=Key(b[i])<<(8*i);return x;}
static void write64(std::ostream &out,Key x){for(int i=0;i<8;i++){auto b=char(x&255);out.write(&b,1);x>>=8;}if(!out)throw std::runtime_error("write trace failed");}
static std::string digest(const std::string &data){unsigned char hash[SHA256_DIGEST_LENGTH];SHA256((const unsigned char*)data.data(),data.size(),hash);static const char*digits="0123456789abcdef";std::string v;for(auto b:hash){v+=digits[b>>4];v+=digits[b&15];}return v;}
struct Cycle{std::vector<Key> gone,added,hits,misses;};
struct Trace{Key capacity,load,seed;std::vector<Key> initial;std::vector<Cycle> cycles;std::string sha;};
static void generate(int argc,char**argv){
 if(argc!=8)throw std::runtime_error("generate capacity load_pct seed cycles queries output");
 const size_t cap=std::stoull(argv[2]),pct=std::stoull(argv[3]),seed=std::stoull(argv[4]),cycles=std::stoull(argv[5]),queries=std::stoull(argv[6]);
 if(cap<128||pct<1||pct>97||cycles<1||cycles>5000||queries<1||queries>100000)throw std::runtime_error("invalid trace arguments");
 size_t n=cap*pct/100;std::mt19937_64 rng(mix(seed));std::vector<Key> live;live.reserve(n);
 std::unordered_set<Key> used;used.reserve(n+cycles*(n/20+1));
 Key counter=seed*1000000000ULL+1;
 auto next_key=[&](){for(;;){Key k=mix(counter++);if(used.insert(k).second)return k;}};
 for(size_t i=0;i<n;i++)live.push_back(next_key());
 std::shuffle(live.begin(),live.end(),rng);
 std::ofstream out(argv[7],std::ios::binary);if(!out)throw std::runtime_error("trace file open failed");
 write64(out,0x48465f5443524143ULL);write64(out,1);write64(out,cap);write64(out,pct);write64(out,seed);write64(out,n);write64(out,cycles);write64(out,queries);
 for(Key k:live)write64(out,k);
 std::vector<size_t> idx(n);std::iota(idx.begin(),idx.end(),0);
 size_t edits=std::max<size_t>(1,n/20);
 for(size_t c=0;c<cycles;c++){
  std::shuffle(idx.begin(),idx.end(),rng);
  for(size_t j=0;j<edits;j++){auto slot=idx[j];Key old=live[slot],fresh=next_key();write64(out,old);write64(out,fresh);live[slot]=fresh;}
  std::uniform_int_distribution<size_t> pick(0,n-1);
  for(size_t j=0;j<queries;j++)write64(out,live[pick(rng)]);
  for(size_t j=0;j<queries;j++)write64(out,next_key());
 }
 std::cerr<<"generated cap="<<cap<<" load="<<pct<<" seed="<<seed<<" cycles="<<cycles<<" updates="<<edits<<" queries="<<queries<<"\n";
}
static Trace load_trace(const std::string&path){
 std::ifstream in(path,std::ios::binary);if(!in)throw std::runtime_error("missing trace");
 std::string bytes((std::istreambuf_iterator<char>(in)),{});Trace t{};t.sha=digest(bytes);
 std::stringbuf buf(bytes,std::ios::in|std::ios::binary);std::istream src(&buf);
 if(read64(src)!=0x48465f5443524143ULL||read64(src)!=1)throw std::runtime_error("invalid trace magic/version");
 t.capacity=read64(src);t.load=read64(src);t.seed=read64(src);Key n=read64(src),c=read64(src),q=read64(src);
 if(t.capacity>100000000||n==0||n>t.capacity||c>5000||q>100000)throw std::runtime_error("untrusted trace dimensions");
 t.initial.reserve(n);for(Key i=0;i<n;i++)t.initial.push_back(read64(src));
 const auto edits=std::max<Key>(1,n/20);
 for(Key i=0;i<c;i++){
  Cycle p; p.gone.reserve(edits);p.added.reserve(edits);p.hits.reserve(q);p.misses.reserve(q);
  for(Key j=0;j<edits;j++){p.gone.push_back(read64(src));p.added.push_back(read64(src));}
  for(Key j=0;j<q;j++)p.hits.push_back(read64(src));
  for(Key j=0;j<q;j++)p.misses.push_back(read64(src));
  t.cycles.push_back(std::move(p));
 }
 if(src.peek()!=EOF)throw std::runtime_error("unexpected trailing trace bytes");return t;
}
struct Table {virtual ~Table()=default;virtual bool insert(Key)=0;virtual bool erase(Key)=0;virtual bool has(Key)=0;virtual size_t memory()const=0;virtual size_t physical_capacity()const=0;};
struct Zombie:Table{
 size_t count=0;
 Zombie(const Trace&t){if(!g_init(t.capacity,64,0,float(t.load)/100.0f))throw std::runtime_error("zombie init failed");}
 ~Zombie(){g_destroy();}
 bool insert(Key k)override{int r=g_insert(k,0);if(r==QF_NO_SPACE)throw std::runtime_error("QF_NO_SPACE"); if(r>=0){++count;return true;}throw std::runtime_error("unexpected zombie insert status="+std::to_string(r));}
 bool erase(Key k)override{int r=g_remove(k);if(r==0){--count;return true;}throw std::runtime_error("unexpected zombie erase status="+std::to_string(r));}
 bool has(Key k)override{std::uint64_t out=0;int r=g_lookup(k,&out);if(r==0)return true;if(r==QF_DOESNT_EXIST)return false;throw std::runtime_error("unexpected zombie get status="+std::to_string(r));}
 size_t memory()const override{return g_memory_usage();}
 size_t physical_capacity()const override{return g_collect_metadata_stats();}
};
struct Flatten:Table{
 flatten_tpht64_t* t=nullptr;
 Flatten(const Trace&tr){tpht_options_t opt=tpht_default_options();opt.resize_mode=TPHT_FIXED;opt.value_size=1;opt.hash_seed=mix(tr.seed)|1;t=flatten_tpht64_create(tr.capacity,&opt);if(!t)throw std::runtime_error("flatten init failed");}
 ~Flatten(){flatten_tpht64_destroy(t);}
 bool insert(Key k)override{auto r=flatten_tpht64_put(t,k,1);if(r==TPHT_OK)return true;throw std::runtime_error("flatten put status="+std::to_string(r));}
 bool erase(Key k)override{return flatten_tpht64_remove(t,k)==TPHT_OK;}
 bool has(Key k)override{std::uint64_t v=0;auto r=flatten_tpht64_get(t,k,&v);if(r==TPHT_OK){if(v!=1)throw std::runtime_error("flatten corrupt value");return true;}if(r==TPHT_NOT_FOUND)return false;throw std::runtime_error("flatten get status="+std::to_string(r));}
 size_t memory()const override{return flatten_tpht64_memory_bytes(t);}
 size_t physical_capacity()const override{return flatten_tpht64_capacity(t);}
};
struct Chained:Table{
 chained_tpht64_t* t=nullptr;
 Chained(const Trace&tr){tpht_options_t opt=tpht_default_options();opt.resize_mode=TPHT_FIXED;opt.value_size=1;opt.hash_seed=mix(tr.seed)|1;t=chained_tpht64_create(tr.capacity,0,&opt);if(!t)throw std::runtime_error("chained init failed");}
 ~Chained(){chained_tpht64_destroy(t);}
 bool insert(Key k)override{auto r=chained_tpht64_put(t,k,1);if(r==TPHT_OK)return true;throw std::runtime_error("chained put status="+std::to_string(r));}
 bool erase(Key k)override{return chained_tpht64_remove(t,k)==TPHT_OK;}
 bool has(Key k)override{std::uint64_t v=0;auto r=chained_tpht64_get(t,k,&v);if(r==TPHT_OK){if(v!=1)throw std::runtime_error("chained corrupt value");return true;}if(r==TPHT_NOT_FOUND)return false;throw std::runtime_error("chained get status="+std::to_string(r));}
 size_t memory()const override{return chained_tpht64_memory_bytes(t);}
 size_t physical_capacity()const override{return chained_tpht64_capacity(t);}
};
struct BubbleBasic:Table{
 hf::BasicBubbleUp t;
 BubbleBasic(const Trace&tr):t(tr.capacity,int(tr.load),tr.seed){}
 bool insert(Key k)override{return t.insert(k);}
 bool erase(Key k)override{return t.erase(k);}
 bool has(Key k)override{return t.contains(k);}
 size_t memory()const override{return t.memory_bytes();}
 size_t physical_capacity()const override{return t.capacity();}
};
template<class T>struct Control:Table{
 T t;
 Control(const Trace&tr):t(tr.capacity,tr.seed){}
 bool insert(Key k)override{return t.insert(k);}
 bool erase(Key k)override{return t.erase(k);}
 bool has(Key k)override{return t.contains(k);}
 size_t memory()const override{return t.bytes();}
 size_t physical_capacity()const override{return t.capacity();}
};
struct BubbleC:Table{
 hf::AdvancedBubbleAppendixC t;
 BubbleC(const Trace&tr):t(tr.capacity,10,5,.5,tr.seed,tr.load/100.,(tr.load+(100-tr.load)*.6)/100.,4096){}
 bool insert(Key k)override{return t.insert(k);}
 bool erase(Key k)override{return t.erase(k);}
 bool has(Key k)override{return t.contains(k);}
 size_t memory()const override{return t.memory_bytes();}
 size_t physical_capacity()const override{return t.capacity();}
};
struct BubbleStatic:Table{
 hf::AdvancedBubbleUp t;
 BubbleStatic(const Trace&tr,bool b):t(tr.capacity,9,3,.95,tr.seed,4096,b){}
 bool insert(Key k)override{return t.insert(k);}
 bool erase(Key)override{throw std::logic_error("insertion-only implementation");}
 bool has(Key k)override{return t.contains(k);}
 size_t memory()const override{return t.memory_bytes();}
 size_t physical_capacity()const override{return t.capacity();}
};
struct Standard:Table{
 std::unordered_set<Key> t;
 Standard(const Trace&tr){t.reserve(tr.capacity);}
 bool insert(Key k)override{return t.insert(k).second;}
 bool erase(Key k)override{return t.erase(k)==1;}
 bool has(Key k)override{return t.contains(k);}
 size_t memory()const override{return 0;/* not measured with allocator hooks */}
 size_t physical_capacity()const override{return t.bucket_count();}
};
static double ns(Clock::time_point a,Clock::time_point b){return std::chrono::duration<double,std::nano>(b-a).count();}
static double p99(std::vector<double>& v){if(v.empty())throw std::runtime_error("empty latency data");size_t i=(v.size()*99+99)/100-1;std::nth_element(v.begin(),v.begin()+i,v.end());return v[i];}
static std::unique_ptr<Table> make_table(const std::string&alg,const Trace&t){
 std::unique_ptr<Table> table;
 if(alg=="zombie")table=std::make_unique<Zombie>(t);
 else if(alg=="tpht_flatten")table=std::make_unique<Flatten>(t);
 else if(alg=="tpht_chained")table=std::make_unique<Chained>(t);
 else if(alg=="bubble_up_basic")table=std::make_unique<BubbleBasic>(t);
 else if(alg=="linear_tombstone")table=std::make_unique<Control<hf::LinearTombstone>>(t);
 else if(alg=="linear_backshift")table=std::make_unique<Control<hf::LinearBackshift>>(t);
 else if(alg=="robin_hood")table=std::make_unique<Control<hf::RobinHood>>(t);
 else if(alg=="bubble_appendix_c")table=std::make_unique<BubbleC>(t);
 else if(alg=="bubble_advanced")table=std::make_unique<BubbleStatic>(t,false);
 else if(alg=="bubble_appendix_b")table=std::make_unique<BubbleStatic>(t,true);
 else if(alg=="std_unordered_set")table=std::make_unique<Standard>(t);
 else throw std::runtime_error("unknown algorithm");
 return table;
}
static void benchmark(const std::string&alg,const Trace&t){
 auto table=make_table(alg,t);
 std::unordered_set<Key> oracle;oracle.reserve(t.capacity);
 std::vector<double> latency;latency.reserve(t.initial.size()/20*t.cycles.size()*2);
 double build=0,insert=0,erase=0,hit=0,miss=0;size_t ni=0,nd=0,nh=0,nm=0;
 for(Key k:t.initial){auto a=Clock::now();bool b=table->insert(k);auto z=Clock::now();build+=ns(a,z);if(!b||!oracle.insert(k).second)throw std::runtime_error("build correctness failure");}
 for(const auto&cycle:t.cycles){
  for(Key k:cycle.gone){auto a=Clock::now();bool b=table->erase(k);auto z=Clock::now();double v=ns(a,z);erase+=v;latency.push_back(v);nd++;if(!b||oracle.erase(k)!=1)throw std::runtime_error("delete correctness failure");}
  for(Key k:cycle.added){auto a=Clock::now();bool b=table->insert(k);auto z=Clock::now();double v=ns(a,z);insert+=v;latency.push_back(v);ni++;if(!b||!oracle.insert(k).second)throw std::runtime_error("insert correctness failure");}
  for(Key k:cycle.hits){auto a=Clock::now();bool b=table->has(k);auto z=Clock::now();hit+=ns(a,z);nh++;if(!b||!oracle.contains(k))throw std::runtime_error("hit correctness failure");}
  for(Key k:cycle.misses){auto a=Clock::now();bool b=table->has(k);auto z=Clock::now();miss+=ns(a,z);nm++;if(b||oracle.contains(k))throw std::runtime_error("miss correctness failure");}
  if(oracle.size()!=t.initial.size())throw std::runtime_error("occupancy drift");
  for(Key k:oracle)if(!table->has(k))throw std::runtime_error("silent loss of live key");
 }
 auto usage=rusage{};getrusage(RUSAGE_SELF,&usage);
 std::cout<<alg<<",load_"<<t.load<<","<<t.seed<<","<<t.load<<","<<t.capacity<<","<<table->physical_capacity()<<","<<t.initial.size()<<","<<t.cycles.size()<<","<<ni<<","<<nh<<","<<nm<<","<<t.sha<<",complete,true,"<<std::fixed<<std::setprecision(5)
 <<build/t.initial.size()<<","<<hit/nh<<","<<miss/nm<<","<<insert/ni<<","<<erase/nd<<","<<p99(latency)<<","<<table->memory()<<","<<usage.ru_maxrss<<",\n";
}
static void benchmark_static(const std::string&alg,const Trace&t){
 auto table=make_table(alg,t);
 std::unordered_set<Key> oracle;oracle.reserve(t.capacity);
 double build=0,hit=0,miss=0;
 for(Key k:t.initial){auto a=Clock::now();bool ok=table->insert(k);auto b=Clock::now();
   build+=ns(a,b);if(!ok||!oracle.insert(k).second)throw std::runtime_error("STATIC build correctness failure");}
 // All methods use exactly the same fixed query vector and its SHA-256.
 // No updates/deletes: this isolates the insertion-only algorithm proven in §4.
 std::mt19937_64 rng(mix(t.seed)^0x1a264c319af235d1ULL);
 std::uniform_int_distribution<std::size_t> pick(0,t.initial.size()-1);
 std::vector<Key> hits,misses;hits.reserve(4096);misses.reserve(4096);
 std::ostringstream qs(std::ios::binary|std::ios::out);
 for(std::size_t i=0;i<4096;i++){
   Key k=t.initial[pick(rng)]; hits.push_back(k);write64(qs,k);
 }
 for(std::size_t i=0;i<4096;i++){
   Key k=mix(t.seed*1000003ULL+i+0x78c24ad1ULL);
   while(oracle.count(k))k=mix(k+1);
   misses.push_back(k);write64(qs,k);
 }
 for(Key k:hits){auto a=Clock::now();bool ok=table->has(k);auto b=Clock::now();hit+=ns(a,b);if(!ok)throw std::runtime_error("STATIC hit failure");}
 for(Key k:misses){auto a=Clock::now();bool ok=table->has(k);auto b=Clock::now();miss+=ns(a,b);if(ok)throw std::runtime_error("STATIC false positive");}
 if(table->memory()==0 && alg!="std_unordered_set")throw std::runtime_error("unexpected zero memory");
 std::cout<<alg<<",static_load_"<<t.load<<","<<t.seed<<","<<t.load<<","<<t.capacity<<","<<t.initial.size()<<","<<t.sha<<","<<digest(qs.str())<<",complete,true,"<<std::fixed<<std::setprecision(5)
 <<build/t.initial.size()<<","<<hit/hits.size()<<","<<miss/misses.size()<<","<<table->memory()<<"\n";
}
// Failure-only replay: same order of table operations and oracle checks as
// benchmark(), no timing samples. Record the first observable divergence.
static void diagnostic(const std::string& alg,const Trace& t){
 std::size_t cycle=0,index=0;Key key=0;std::string phase="init";
 auto report=[&](const std::string& status,std::string reason){
  for(char& c:reason)if(c==','||c=='\n'||c=='\r')c=' ';
  std::cout<<alg<<','<<t.load<<','<<t.seed<<','<<t.sha<<','<<status<<','<<cycle<<','<<phase<<','<<index<<','<<key<<','<<reason<<'\n';
 };
 try{
  auto table=make_table(alg,t);
  std::unordered_set<Key> oracle;oracle.reserve(t.capacity);
  phase="build";index=0;
  for(Key k:t.initial){key=k;++index;if(!table->insert(k)||!oracle.insert(k).second)throw std::runtime_error("build correctness failure");}
  for(const auto& c:t.cycles){
   ++cycle;
   phase="erase";index=0;
   for(Key k:c.gone){key=k;++index;if(!table->erase(k)||oracle.erase(k)!=1)throw std::runtime_error("delete correctness failure");}
   phase="insert";index=0;
   for(Key k:c.added){key=k;++index;if(!table->insert(k)||!oracle.insert(k).second)throw std::runtime_error("insert correctness failure");}
   phase="hit";index=0;
   for(Key k:c.hits){key=k;++index;if(!table->has(k)||!oracle.contains(k))throw std::runtime_error("hit correctness failure");}
   phase="miss";index=0;
   for(Key k:c.misses){key=k;++index;if(table->has(k)||oracle.contains(k))throw std::runtime_error("miss correctness failure");}
   phase="occupancy";index=0;key=0;
   if(oracle.size()!=t.initial.size())throw std::runtime_error("occupancy drift");
   phase="full_scan";index=0;
   for(Key k:oracle){key=k;++index;if(!table->has(k))throw std::runtime_error("silent loss of live key");}
  }
  phase="complete";index=0;key=0;report("complete","");
 }catch(const std::exception& e){report("failure",e.what());}
}

// Diagnostic only: direct author API, one additional read of the known
// victim after each mutation in the target cycle; no edits to author core.
static void watch_native(const Trace& t,size_t target,Key victim){
 if(target==0||target>t.cycles.size())throw std::invalid_argument("watch cycle");
 if(!g_init(t.capacity,64,0,float(t.load)/100.0f))throw std::runtime_error("native init");
 struct Cleanup{~Cleanup(){g_destroy();}} cleanup;
 std::unordered_set<Key> oracle;oracle.reserve(t.capacity);
 constexpr auto flags=QF_NO_LOCK|QF_KEY_IS_HASH;
 size_t cycle=0,index=0,watch_checks=0,raw_calls=0;
 Key op=0;std::string phase="build";
 int raw=0,probe=0;bool expected=false;
 uint64_t before_cd=0,after_cd=0,before_nelts=0,after_nelts=0;
 auto lookup=[&](Key k){uint64_t value=0;++raw_calls;return hm_lookup(&g_hashmap,k,&value,flags);};
 auto snap_before=[&](){before_cd=g_hashmap.metadata->rebuild_cd;before_nelts=g_hashmap.metadata->nelts;};
 auto snap_after=[&](){after_cd=g_hashmap.metadata->rebuild_cd;after_nelts=g_hashmap.metadata->nelts;};
 auto observe=[&](){
  expected=oracle.contains(victim);probe=lookup(victim);++watch_checks;
  if(probe!=(expected?0:QF_DOESNT_EXIST))throw std::runtime_error("victim membership divergence");
 };
 auto report=[&](const std::string& status,std::string reason){
  for(char& c:reason)if(c==','||c=='\n'||c=='\r')c=' ';
  std::cout<<t.seed<<','<<t.load<<','<<t.sha<<','<<target<<','<<victim<<','<<status<<','<<cycle<<','<<phase<<','<<index<<','<<op<<','<<raw<<','<<probe<<','<<expected<<','<<before_cd<<','<<after_cd<<','<<before_nelts<<','<<after_nelts<<','<<watch_checks<<','<<raw_calls<<','<<reason<<'\n';
 };
 try{
  for(Key k:t.initial){
   op=k;++index;++raw_calls;raw=hm_insert(&g_hashmap,k,0,flags);
   if(raw<0||!oracle.insert(k).second)throw std::runtime_error("native build failure");
  }
  for(auto& c:t.cycles){
   ++cycle;
   if(cycle==target){phase="before_cycle";index=0;op=0;raw=0;snap_before();snap_after();observe();}
   phase="erase";index=0;
   for(Key k:c.gone){
    op=k;++index;snap_before();++raw_calls;raw=hm_remove(&g_hashmap,k,flags);snap_after();
    if(raw<0||oracle.erase(k)!=1)throw std::runtime_error("native erase failure");
    if(cycle==target)observe();
   }
   phase="insert";index=0;
   for(Key k:c.added){
    op=k;++index;snap_before();++raw_calls;raw=hm_insert(&g_hashmap,k,0,flags);snap_after();
    if(raw<0||!oracle.insert(k).second)throw std::runtime_error("native insert failure");
    if(cycle==target)observe();
   }
   phase="hit";index=0;
   for(Key k:c.hits){op=k;++index;raw=lookup(k);if(raw!=0||!oracle.contains(k))throw std::runtime_error("native hit failure");}
   phase="miss";index=0;
   for(Key k:c.misses){op=k;++index;raw=lookup(k);if(raw!=QF_DOESNT_EXIST||oracle.contains(k))throw std::runtime_error("native miss failure");}
   phase="full_scan";index=0;
   for(Key k:oracle){op=k;++index;raw=lookup(k);if(raw!=0)throw std::runtime_error("native live-key scan failure");}
   if(cycle==target){phase="complete_target";index=0;op=0;report("complete_target","");return;}
  }
 }catch(const std::exception& e){report("failure",e.what());}
}

int main(int argc,char**argv){try{
 if(argc==5&&std::strcmp(argv[1],"watch_native")==0){watch_native(load_trace(argv[2]),std::stoull(argv[3]),std::stoull(argv[4]));return 0;}
 if(argc==4&&std::strcmp(argv[1],"diagnostic")==0){diagnostic(argv[2],load_trace(argv[3]));return 0;}
 if(argc>=2 && std::strcmp(argv[1],"generate")==0){generate(argc,argv);return 0;}
 if(argc!=4||(std::strcmp(argv[1],"run")!=0&&std::strcmp(argv[1],"run_static")!=0))throw std::runtime_error("usage: generate capacity pct seed cycles queries file | run[_static] algorithm trace.bin");
 Trace t=load_trace(argv[3]);if(std::strcmp(argv[1],"run_static")==0)benchmark_static(argv[2],t);else benchmark(argv[2],t);return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL: "<<e.what()<<"\n";return 2;}}
