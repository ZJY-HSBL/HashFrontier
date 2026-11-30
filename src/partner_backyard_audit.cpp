#include "hashfrontier/partner_backyard_section4.hpp"
#include <iostream>
#include <random>
#include <string>
using U=std::uint64_t;using S=std::size_t;
static void ck(bool x){if(!x)throw std::runtime_error("backyard oracle");}
static S bin(U k,U seed,S bins){using D=hf::PartnerDictionarySection3;return D::hash_mix(k^D::hash_mix(seed^0x9ae16a3b2f90404fULL))%bins;}
static U key_for(U& cursor,U seed,S bins,S b){while(bin(++cursor,seed,bins)!=b){}return cursor;}
static void row(S bins,S B,S donors,U seed,S steps,bool test){
 U cursor=0;std::vector<U> f,b;std::unordered_set<U> oracle;std::vector<U> active;
 for(S i=0;i<bins;++i){
  for(S j=0;j<B;++j)f.push_back(key_for(cursor,seed,bins,i));
  for(S j=0;j<donors;++j)b.push_back(key_for(cursor,seed,bins,i));
 }
 active=f;active.insert(active.end(),b.begin(),b.end());oracle.insert(active.begin(),active.end());
 hf::PartnerBackyardSection4 t(bins,B,seed,f,b);std::vector<std::optional<S>> ram(t.ram_words());
 std::mt19937_64 rng(seed+100);U checks=0,ram_writes=0,ram_fail=0;
 auto verify=[&](){ck(t.verify(ram,oracle));++checks;};
 verify();
 // Populate encoded words while maintaining a reference RAM. Finite failures retained.
 for(S w=0;w<ram.size()/4;++w){S v=rng()%t.ram_alphabet();if(t.write_ram(w,v)){ram[w]=v;++ram_writes;}else ++ram_fail;}
 verify();
 ck(!t.insert(cursor+1));ck(!t.erase(0));ck(!t.erase(cursor+1));verify();
 U front_attempts=0,back_attempts=0,replacements=0,rejected=0;
 for(S j=0;j<steps;++j){
  // Draw a real member, deliberately bias half the attempts toward front.
  S p=rng()%active.size();if(j%2==0){for(S z=0;z<active.size()&&!t.in_front(active[p]);++z)p=(p+1)%active.size();}
  U k=active[p];S target=t.hash_bin(k);bool front=t.in_front(k);front_attempts+=front;back_attempts+=!front;
  if(t.erase(k)){
   oracle.erase(k);ck(t.has_hole()&&!t.contains(k));verify();
   // Half the replacements preserve the bucket, half intentionally shift load.
   U y=key_for(cursor,seed,bins,j%2?target:rng()%bins);
   ck(!t.erase(active[(p+1)%active.size()]));ck(t.insert(y));ck(!t.has_hole());oracle.insert(y);active[p]=y;++replacements;verify();
   ck(!t.contains(cursor+1000000000ULL));
  }else{++rejected;ck(t.contains(k)&&!t.has_hole());verify();}
 }
 auto s=t.stats();ck(s.inserts==replacements&&s.promotions==s.front_deletes&&s.front_deletes+s.back_deletes==replacements&&s.missing_donor+s.front_rejected==rejected);
 if(test){ck(s.promotions>0&&s.back_deletes>0);std::cout<<"PASS randomized checks="<<checks<<" promotions="<<s.promotions<<" rejections="<<rejected<<'\n';return;}
 std::cout<<bins<<','<<B<<','<<donors<<','<<seed<<','<<steps<<','<<t.capacity()<<','<<front_attempts<<','<<back_attempts<<','<<s.front_deletes<<','<<s.back_deletes<<','<<s.missing_donor<<','<<s.front_rejected<<','<<replacements<<','<<checks<<','<<ram_writes<<','<<ram_fail<<','<<t.external_payload_lower_bound()<<'\n';
}
static void no_donor(){
 U c=0;std::vector<U> f,b;for(S i=0;i<4;++i)for(S j=0;j<8;++j)f.push_back(key_for(c,1,4,i));b.push_back(key_for(c,1,4,1));
 hf::PartnerBackyardSection4 t(4,8,1,f,b);std::unordered_set<U> o(f.begin(),f.end());o.insert(b[0]);std::vector<std::optional<S>> ram(t.ram_words());
 ck(!t.erase(f[0])&&t.stats().missing_donor==1&&t.verify(ram,o));ck(t.erase(b[0]));o.erase(b[0]);ck(t.verify(ram,o));ck(t.insert(b[0]));o.insert(b[0]);ck(t.verify(ram,o));
}
int main(int argc,char** argv){
 if(argc>1&&std::string(argv[1])=="--test"){no_donor();row(4,8,3,1,500,true);return 0;}
 std::cout<<"bins,B,donors,seed,attempts,capacity,front_attempts,back_attempts,front_deletes,back_deletes,missing_donor,front_rejected,replacements,oracle_checks,ram_writes,ram_fail,external_payload_lower_bound\n";
 for(S bins:{4u,8u,16u})for(S B:{8u,16u})for(S d:{1u,4u,8u})for(U s=1;s<=5;++s)row(bins,B,d,s,1000,false);
}
