#include "hashfrontier/partner_advanced_ram_section4.hpp"
#include <iostream>
#include <random>
#include <string>
using U=std::uint64_t;using S=std::size_t;
static void ck(bool x){if(!x)throw std::runtime_error("advanced RAM oracle");}
static void test(){
 hf::PartnerRAMSection3 b(4,20,1);S budget=0;
 ck(!b.write_budgeted(0,1,budget)&&!b.read(0));budget=100;
 ck(b.write_budgeted(0,1,budget));budget=0;
 ck(!b.write_budgeted(0,0,budget)&&b.read(0)==1);
 ck(b.write_budgeted(0,std::nullopt,budget)&&!b.read(0));
 std::vector<S> ref(16);hf::PartnerAdvancedRAMSection4 t(8,20,4,ref);
 for(S i=0;i<t.pending_cap();++i){ck(t.write(i,1,0));ref[i]=1;}
 ck(t.pending()==t.pending_cap()&&t.verify(ref));
 ck(!t.write(t.pending_cap(),1,0)&&t.verify(ref));
 ck(t.write(0,0,0));ref[0]=0;ck(t.pending()==t.pending_cap()&&t.verify(ref));
 ck(t.write(0,1,100));ref[0]=1;ck(t.pending()==0&&t.verify(ref));
 std::cout<<"PASS budget rollback, sparse priority, duplicate suppression, full queue and drain\n";
}
static void row(S m,S B,S seed,S budget){
 std::mt19937_64 rng(seed);std::vector<S> ref(m*B/10);
 for(auto& v:ref)v=rng()%(m/4);
 hf::PartnerAdvancedRAMSection4 t(m,B,seed,ref);ck(t.verify(ref));
 U checks=1;
 for(S j=0;j<500;++j){S i=(j%3==0)?0:rng()%ref.size(),v=rng()%t.alphabet();
  if(t.write(i,v,budget))ref[i]=v;
  ck(t.verify(ref));++checks;
 }
 auto s=t.stats();ck(s.writes==500&&s.accepted+s.queue_rejected+s.sparse_rejected==500);
 ck(s.accepted==s.overwrites+s.drained+t.pending()&&s.max_dense_samples<=budget&&s.dense_samples<=500*budget);
 std::cout<<m<<','<<B<<','<<seed<<','<<budget<<','<<t.words()<<','<<t.pending_cap()<<','<<s.writes<<','<<s.accepted<<','<<s.queue_rejected<<','<<s.sparse_rejected<<','<<s.overwrites<<','<<s.drained<<','<<t.pending()<<','<<s.max_pending<<','<<s.dense_stops<<','<<s.dense_samples<<','<<s.sparse_samples<<','<<s.max_dense_samples<<','<<checks<<'\n';
}
int main(int argc,char**argv){
 if(argc>1&&std::string(argv[1])=="--test"){test();return 0;}
 std::cout<<"m,B,seed,budget,words,queue_cap,writes,accepted,queue_rejected,sparse_rejected,overwrites,drained,pending,max_pending,dense_stops,dense_samples,sparse_samples,max_dense_samples,oracle_checks\n";
 for(S m:{8u,16u,32u})for(S B:{20u,40u})for(S s=1;s<=3;++s)for(S budget:{0u,1u,4u,100u})row(m,B,s,budget);
}
