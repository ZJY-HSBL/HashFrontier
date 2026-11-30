#include "hashfrontier/partner_backyard_metadata.hpp"
#include <iostream>
#include <random>
#include <string>
using U=std::uint64_t;using S=std::size_t;
static void ck(bool x){if(!x)throw std::runtime_error("backyard metadata oracle");}
static void row(S m,S B,S T,S seed,S budget,bool test){
 std::vector<U> keys(T);for(S i=0;i<T;++i)keys[i]=i+1;
 hf::PartnerBackyardMetadata t(m,B,seed,keys);
 std::unordered_set<U> ref(keys.begin(),keys.end());ck(t.verify(ref));
 if(test){
  auto before=t;U k=keys[0];
  ck(!t.erase(k,100,0)&&t.same_encoding(before)&&t.verify(ref));
  ck(t.erase(k));ref.erase(k);ck(t.verify(ref));
  before=t;ck(!t.insert(1234567,100,0)&&t.same_encoding(before)&&t.verify(ref));
  ck(t.insert(1234567));ref.insert(1234567);ck(t.verify(ref));
  std::cout<<"PASS forced abort and full physical encoding rollback\n";return;
 }
 std::mt19937_64 rng(seed);U fresh=T,checks=1,cycles=0,donor_attempts=0,direct_attempts=0,insert_retries=0;
 for(S j=0;j<300;++j){
  U k=0;bool ok;
  if(j%2){++donor_attempts;ok=t.take_donor(rng()%m,k,budget);}
  else{++direct_attempts;S pos=rng()%T;k=t.key(pos);ok=t.erase(k,budget);}
  if(ok){ck(ref.erase(k)==1);ck(t.verify(ref));++checks;
   U x=++fresh;
   if(!t.insert(x,budget)){++insert_retries;ck(t.verify(ref));++checks;ck(t.insert(x,100));}
   ref.insert(x);++cycles;
  }
  ck(t.verify(ref));++checks;
 }
 auto s=t.stats();ck(s.inserts==cycles&&s.deletes==cycles&&s.promotions+s.missing<=donor_attempts);
 ck(s.staging==s.inserts+s.deletes+s.rejected&&checks==301+cycles+insert_retries);
 std::cout<<m<<','<<B<<','<<T<<','<<seed<<','<<budget<<','<<t.ram_words()<<','<<t.metadata_words()<<','<<donor_attempts<<','<<direct_attempts<<','<<cycles<<','<<s.promotions<<','<<s.missing<<','<<s.rejected<<','<<insert_retries<<','<<s.staging<<','<<s.word_writes<<','<<checks<<'\n';
}
int main(int argc,char**argv){
 if(argc>1&&std::string(argv[1])=="--test"){row(32,80,16,1,100,true);return 0;}
 std::cout<<"m,B,T,seed,budget,ram_words,metadata_words,donor_attempts,direct_attempts,cycles,promotions,missing,rejected,insert_retries,staging,word_writes,checks\n";
 for(S m:{32u,64u})for(S B:{80u,160u})for(S d:{1u,2u})for(S seed=1;seed<=3;++seed)for(S budget:{4u,100u})row(m,B,m*d/2,seed,budget,false);
}
