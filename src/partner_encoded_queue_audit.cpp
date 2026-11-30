#include "hashfrontier/partner_encoded_queue_section4.hpp"
#include <iostream>
#include <random>
#include <string>
using S=std::size_t;using U=std::uint64_t;
static void ck(bool x){if(!x)throw std::runtime_error("encoded queue invariant");}
static void test(){
 hf::PartnerRAMSection3 ram(8,40,1);hf::PartnerEncodedQueue q(64,16,4,6);S samples=0;
 for(S i=0;i<q.capacity();++i)ck(q.push(ram,i?63-i:0,samples));
 ck(q.verify(ram)&&q.at(ram,0)==0&&q.size(ram)==q.capacity());ck(!q.push(ram,5,samples));
 ck(q.pop(ram,samples));ck(q.push(ram,63,samples));ck(q.at(ram,q.size(ram)-1)==63&&q.verify(ram));
 while(q.size(ram))ck(q.pop(ram,samples));
 ck(q.verify(ram)&&ram.encoded_words()==0);
 std::cout<<"PASS multiword addresses, zero address, full queue, wraparound, empty reset\n";
}
static void row(S m,S B,S seed,S budget){
 std::mt19937_64 rng(seed);std::vector<S> ref(m*B/10);for(auto& v:ref)v=rng()%(m/4);
 hf::PartnerImplicitQueueRAM t(m,B,seed,ref);ck(t.verify(ref));U checks=1;
 for(S j=0;j<300;++j){S i=j%3==0?0:rng()%ref.size(),v=rng()%t.alphabet();
  if(t.write(i,v,budget))ref[i]=v;
  ck(t.verify(ref));++checks;
 }
 auto s=t.stats();ck(s.attempts==300&&s.accepted+s.queue_full+s.stage_failed==300);
 ck(s.accepted==s.overwrites+s.drained+t.pending()&&s.max_dense_samples<=budget&&s.dense_samples<=300*budget);
 std::cout<<m<<','<<B<<','<<seed<<','<<budget<<','<<t.words()<<','<<t.capacity()<<','<<t.queue_cells()<<','<<s.attempts<<','<<s.accepted<<','<<s.queue_full<<','<<s.stage_failed<<','<<s.pop_failed<<','<<s.overwrites<<','<<s.drained<<','<<t.pending()<<','<<s.max_pending<<','<<s.dense_stops<<','<<s.dense_samples<<','<<s.queue_samples<<','<<s.max_dense_samples<<','<<s.staging_copies<<','<<checks<<'\n';
}
int main(int argc,char**argv){
 if(argc>1&&std::string(argv[1])=="--test"){test();row(16,40,1,0);row(16,40,1,100);return 0;}
 std::cout<<"m,B,seed,budget,words,queue_cap,queue_cells,attempts,accepted,queue_full,stage_failed,pop_failed,overwrites,drained,pending,max_pending,dense_stops,dense_samples,queue_samples,max_dense_samples,staging_copies,oracle_checks\n";
 for(S m:{16u,32u,64u})for(S B:{40u,80u})for(S s=1;s<=3;++s)for(S b:{0u,1u,4u,100u})row(m,B,s,b);
}
