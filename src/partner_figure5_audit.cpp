#include "hashfrontier/partner_figure5_fixture.hpp"
#include <iostream>
#include <random>
#include <string>
using U=std::uint64_t;using S=std::size_t;
static void ck(bool x){if(!x)throw std::runtime_error("Figure 5 oracle");}
static void row(S m,S B,S seed,S budget,bool test){
 hf::PartnerFigure5Fixture t(m,B,seed);
 std::vector<S> ref(t.words());for(S i=0;i<ref.size();++i)ref[i]=t.read(i);
 ck(t.verify(ref));std::mt19937_64 rng(seed);U accepted=0,rejected=0,read_checks=0,verify_checks=1;
 U write_hits=0,write_fallback=0,write_queries=0;
 for(S j=0;j<300;++j){
  S i=t.reserved()+rng()%(t.words()-t.reserved()),v=rng()%t.alphabet();
  U h=t.hits(),f=t.fallback(),q=t.queries();
  if(t.write(i,v,budget)){++accepted;ref[i]=v;}else ++rejected;
  // Rollback may restore physical state; these counters count actual calls.
  write_hits+=t.hits()-h;write_fallback+=t.fallback()-f;write_queries+=t.queries()-q;
  auto before=t.calls();
  for(S k=0;k<t.words();++k){ck(t.read(k)==ref[k]);++read_checks;}
  ck(t.calls()==before);
  ck(t.verify(ref));++verify_checks;
 }
 ck(write_hits==write_queries&&write_hits>0&&write_fallback>0&&accepted+rejected==300);
 if(test){std::cout<<"PASS independent reads, internal offset queries during writes, exact offsets, no recursion\n";return;}
 std::cout<<m<<','<<B<<','<<seed<<','<<budget<<','<<t.words()<<','<<t.reserved()<<','<<t.encoded_keys()<<','<<t.total_keys()<<','<<accepted<<','<<rejected<<','<<write_hits<<','<<write_fallback<<','<<write_queries<<','<<read_checks<<','<<verify_checks<<','<<t.pending()<<'\n';
}
int main(int argc,char**argv){
 if(argc>1&&std::string(argv[1])=="--test"){row(16,40,1,1,true);row(16,40,1,100,true);return 0;}
 std::cout<<"m,B,seed,budget,words,reserved,encoded_keys,total_keys,accepted,rejected,write_encoded_hits,write_fallback,write_queries,independent_read_checks,verify_checks,pending\n";
 for(S m:{16u,32u,64u})for(S B:{40u,80u})for(S s=1;s<=3;++s)for(S b:{1u,4u,100u})row(m,B,s,b,false);
}
