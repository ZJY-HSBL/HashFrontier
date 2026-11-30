#include "hashfrontier/partner_rebuild_section4.hpp"
#include <iostream>
#include <random>
#include <string>
using U=std::uint64_t;using S=std::size_t;
static void ck(bool ok){if(!ok)throw std::runtime_error("rebuild oracle");}
static S bin(U k,U seed,S bins){using D=hf::PartnerDictionarySection3;return D::hash_mix(k^D::hash_mix(seed^0x9ae16a3b2f90404fULL))%bins;}
static U key_for(U& c,U seed,S bins,S b){while(bin(++c,seed,bins)!=b){}return c;}
static void row(S bins,S B,S donors,U seed,S limit,S steps,bool test){
 U c=0;std::vector<U> f,b,active;for(S i=0;i<bins;++i){
  for(S j=0;j<B;++j)f.push_back(key_for(c,seed,bins,i));
  for(S j=0;j<donors;++j)b.push_back(key_for(c,seed,bins,i));
 }
 active=f;active.insert(active.end(),b.begin(),b.end());std::unordered_set<U> o(active.begin(),active.end());
 hf::PartnerRebuildSection4 t(bins,B,seed,f,b,limit);std::vector<std::optional<S>> ram(t.ram_words());
 std::mt19937_64 rng(seed+900);U checks=0,writes=0,write_fail=0;
 auto verify=[&](){ck(t.verify(ram,o));++checks;};verify();
 for(S i=0;i<ram.size()/4;++i){S v=rng()%t.ram_alphabet();if(t.write_ram(i,v)){ram[i]=v;++writes;}else ++write_fail;}
 verify();U done=0;
 for(S j=0;j<steps;++j){
  S p=rng()%active.size();if(j%2==0)for(S z=0;z<active.size()&&!t.in_front(active[p]);++z)p=(p+1)%active.size();
  U k=active[p],before=t.seed();S target=t.hash_bin(k);
  if(t.erase(k)){
   o.erase(k);ck(t.has_hole()&&!t.contains(k));verify();
   U y=key_for(c,t.seed(),bins,j%2?target:rng()%bins);
   ck(t.insert(y));o.insert(y);active[p]=y;verify();++done;
  }else{ck(t.seed()==before&&!t.has_hole()&&t.contains(k));verify();}
 }
 auto s=t.stats();
 ck(s.direct+s.trigger==steps&&s.trigger==s.recovered+s.exhausted&&s.committed==s.recovered);
 ck(s.candidates==s.underfull+s.ram_failed+s.retry_failed+s.committed&&s.candidates<=limit*s.trigger);
 ck(done==s.direct+s.recovered&&checks==2+steps+done);
 if(test){ck(s.trigger>0);if(limit)ck(s.recovered>0);else ck(s.exhausted>0&&s.candidates==0);std::cout<<"PASS limit="<<limit<<" recovered="<<s.recovered<<" exhausted="<<s.exhausted<<" oracle_checks="<<checks<<'\n';return;}
 std::cout<<bins<<','<<B<<','<<donors<<','<<seed<<','<<limit<<','<<steps<<','<<s.direct<<','<<s.trigger<<','<<s.recovered<<','<<s.exhausted<<','<<s.candidates<<','<<s.underfull<<','<<s.ram_failed<<','<<s.retry_failed<<','<<s.committed<<','<<s.staged_keys<<','<<s.staged_words<<','<<done<<','<<checks<<','<<writes<<','<<write_fail<<'\n';
}
int main(int argc,char**argv){
 if(argc>1&&std::string(argv[1])=="--test"){row(4,8,2,1,0,500,true);row(4,8,2,1,64,500,true);return 0;}
 std::cout<<"bins,B,donors,seed,limit,attempts,direct,trigger,recovered,exhausted,candidates,underfull,ram_failed,retry_failed,committed,staged_keys,staged_words,replacements,oracle_checks,ram_writes,ram_fail\n";
 for(S bins:{4u,8u,16u})for(S B:{8u,16u})for(S d:{1u,4u,8u})for(U seed=1;seed<=5;++seed)for(S l:{0u,64u})row(bins,B,d,seed,l,300,false);
}
