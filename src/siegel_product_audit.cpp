// Finite product certification: Siegel preprint Definition 6 / Lemma 5.
#include "hashfrontier/siegel_rank_graph.hpp"
#include <array>
#include <bit>
#include <bitset>
#include <iostream>
#include <numeric>
#include <string>
using U=std::uint64_t;
using V=std::vector<unsigned>;
using Masks=std::vector<U>;
static void ck(bool ok){if(!ok)throw std::runtime_error("product audit invariant");}
template<class F> static void subsets(unsigned n,F f){
 V s;
 auto rec=[&](auto&& self,unsigned at,unsigned left)->void{
  if(!left){f(s);return;}
  for(unsigned i=at;i+left<=n;++i){s.push_back(i);self(self,i+1,left-1);s.pop_back();}
 };
 for(unsigned k=1;k<=4&&k<=n;++k)rec(rec,0,k);
}
struct Base {U count=0,peel_bad=0,xor_bad=0;V peel_witness,xor_witness;};
static Base base_audit(const Masks& m){
 Base a;subsets(m.size(),[&](const V& s){
  U cover=0,repeat=0,x=0;
  for(auto i:s){repeat|=cover&m[i];cover|=m[i];x^=m[i];}
  ++a.count;bool peel=(cover&~repeat)!=0;ck(!peel||x);
  if(!peel){++a.peel_bad;if(a.peel_witness.empty())a.peel_witness=s;}
  if(!x){++a.xor_bad;if(a.xor_witness.empty())a.xor_witness=s;}
 });return a;
}
static Masks masks(const hf::SiegelRankGraph& g){
 Masks m(g.domain());for(unsigned i=0;i<g.domain();++i)
  for(auto j:g.neighbors(i))m[i]|=U(1)<<j;
 return m;
}
static U unique(const Masks& m,const V& s){
 U cover=0,repeat=0;for(auto i:s){repeat|=cover&m[i];cover|=m[i];}
 return cover&~repeat;
}
// Product neighbor (p,q) that occurs exactly once, constructed by projections.
static unsigned witness(const Masks& m,unsigned r,const V& s){
 unsigned n=m.size();V xs;
 for(auto z:s)if(std::find(xs.begin(),xs.end(),z/n)==xs.end())xs.push_back(z/n);
 U u=unique(m,xs);ck(u!=0);unsigned p=std::countr_zero(u),x=n;
 for(auto i:xs)if(m[i]>>p&1){ck(x==n);x=i;}
 ck(x<n);V ys;for(auto z:s)if(z/n==x)ys.push_back(z%n);
 u=unique(m,ys);ck(u!=0);unsigned q=std::countr_zero(u);
 unsigned c=0;for(auto z:s)c+=((m[z/n]>>p)&1)&&((m[z%n]>>q)&1);
 ck(c==1);return p*r+q;
}
static void peel(const Masks& m,unsigned r,V s){
 unsigned n=m.size();
 while(!s.empty()){
  unsigned w=witness(m,r,s),p=w/r,q=w%r;
  auto it=std::find_if(s.begin(),s.end(),[&](unsigned z){return ((m[z/n]>>p)&1)&&((m[z%n]>>q)&1);});
  ck(it!=s.end());s.erase(it);
 }
}
using Bits=std::bitset<1024>;
static std::vector<Bits> product(const Masks& m,unsigned r){
 unsigned n=m.size();std::vector<Bits> p(n*n);
 for(unsigned x=0;x<n;++x)for(unsigned y=0;y<n;++y)
  for(unsigned i=0;i<r;++i)if(m[x]>>i&1)
   for(unsigned j=0;j<r;++j)if(m[y]>>j&1)p[x*n+y].set(i*r+j);
 return p;
}
struct Exact {U count=0,exp_bad=0,peel_bad=0,xor_bad=0;};
static Exact exact(const std::vector<Bits>& m,unsigned d){
 Exact a;
 subsets(m.size(),[&](const V& s){
  Bits cover,repeat,x;for(auto i:s){repeat|=cover&m[i];cover|=m[i];x^=m[i];}
  ++a.count;bool exp=s.size()==1||2*cover.count()>s.size()*d;
  bool p=(cover&~repeat).any(),g=x.any();ck(!exp||p);ck(!p||g);
  a.exp_bad+=!exp;a.peel_bad+=!p;a.xor_bad+=!g;
 });return a;
}
static void embedded(const std::vector<Bits>& p,unsigned n,const V& s,bool xor_case){
 Bits cover,repeat,x;
 for(auto i:s){const auto& b=p[i*n];repeat|=cover&b;cover|=b;x^=b;}
 ck(xor_case?x.none():(cover&~repeat).none());
}
static void row(const char* mode,unsigned n,unsigned r,unsigned d,unsigned seed,bool small){
 hf::SiegelRankGraph g(n,r,d,seed,seed+10000);auto m=masks(g);auto a=base_audit(m);auto p=product(m,r);
 for(const auto& b:p)ck(b.count()==d*d);
 if(a.peel_bad)embedded(p,n,a.peel_witness,false);
 if(a.xor_bad)embedded(p,n,a.xor_witness,true);
 Exact e;U sampled=0;
 if(small){
  e=exact(p,d*d);
  ck((e.peel_bad==0)==(a.peel_bad==0));ck((e.xor_bad==0)==(a.xor_bad==0));
 }
 if(!a.peel_bad){
  std::mt19937_64 rng(seed+1000000ULL*n+1000ULL*r+d);
  for(unsigned k=1;k<=4;++k)for(unsigned j=0;j<128;++j){
   V s;while(s.size()<k){unsigned z=rng()%(n*n);if(std::find(s.begin(),s.end(),z)==s.end())s.push_back(z);}
   peel(m,r,s);++sampled;
  }
 }
 std::cout<<mode<<','<<n<<','<<r<<','<<d<<','<<seed<<','<<a.count<<','<<a.peel_bad<<','<<a.xor_bad<<','<<e.count<<','<<e.exp_bad<<','<<e.peel_bad<<','<<e.xor_bad<<','<<sampled<<'\n';
}
static void tests(){
 // Expansion does not transfer at the same threshold: a 2x2 rectangle.
 Masks m{7,11};auto b=base_audit(m);ck(!b.peel_bad&&!b.xor_bad);
 auto e=exact(product(m,4),9);ck(e.count==15&&e.exp_bad>0&&!e.peel_bad&&!e.xor_bad);
 peel(m,4,{0,1,2,3});
 // Positive order-four control with four overlapping rows and private outputs.
 m={3,5,9,17};b=base_audit(m);ck(!b.peel_bad&&!b.xor_bad);
 e=exact(product(m,5),4);ck(e.count==2516&&!e.peel_bad&&!e.xor_bad);
 peel(m,5,{0,5,10,15});
 // Repeated rows cause both failures and transfer by a fixed coordinate.
 m={3,3};b=base_audit(m);auto p=product(m,2);ck(b.peel_bad&&b.xor_bad);
 embedded(p,2,b.peel_witness,false);embedded(p,2,b.xor_witness,true);
 // Three distinct rows with a zero XOR.
 m={3,6,5};b=base_audit(m);ck(b.xor_bad==1);embedded(product(m,3),3,b.xor_witness,true);
 std::cout<<"PASS structural counterexamples and projection witness\n";
}
int main(int argc,char** argv){
 tests();if(argc>1&&std::string(argv[1])=="--test")return 0;
 // tests log is separate from CSV (the first line is removed by the workflow).
 std::cout<<"mode,n,r,d,seed,base_subsets,base_peel_bad,base_xor_bad,product_subsets,product_exp_bad,product_peel_bad,product_xor_bad,sampled_peels\n";
 for(unsigned n:{4u,6u,8u})for(unsigned r:{n-1,n})for(unsigned d:{2u,3u})for(unsigned s=1;s<=4;++s)row("exact",n,r,d,s,true);
 for(unsigned n:{4u,6u,8u})for(unsigned d:{2u,3u})for(unsigned s=1;s<=4;++s)row("control",n,2*n,d,s,true);
 for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,3*n/4,n-1})for(unsigned d:{3u,4u,5u})for(unsigned s=1;s<=20;++s)row("transfer",n,r,d,s,false);
}
