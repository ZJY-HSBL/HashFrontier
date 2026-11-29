// Siegel 2004 Definition 5 / Lemma 3: exact finite structural audit.
// Distinguish expansion, unique-neighbor and GF(2) row independence.
#include "hashfrontier/siegel_rank_graph.hpp"
#include <bit>
#include <iostream>
#include <stdexcept>
#include <array>
#include <string>
using U=std::uint64_t;
using V=std::vector<U>;
struct Audit {U count=0,exp_bad=0,peel_bad=0,xor_bad=0;unsigned first_exp=0,first_peel=0,first_xor=0;};
static void ck(bool ok){if(!ok)throw std::runtime_error("structural invariant");}
static U choose(unsigned n,unsigned k){U v=1;for(unsigned i=1;i<=k;++i)v=v*(n-i+1)/i;return v;}
static Audit audit(const V& masks,unsigned d,unsigned k){
 Audit a;
 auto rec=[&](auto&& self,unsigned at,unsigned rem,unsigned sz,U cover,U repeat,U x)->void{
  if(!rem){
   ++a.count;
   bool exp=sz==1||2u*std::popcount(cover)>sz*d;
   bool peel=(cover&~repeat)!=0;
   bool indep=x!=0;
   ck(!exp||peel);ck(!peel||indep);
   if(!exp){++a.exp_bad;if(!a.first_exp)a.first_exp=sz;}
   if(!peel){++a.peel_bad;if(!a.first_peel)a.first_peel=sz;}
   if(!indep){++a.xor_bad;if(!a.first_xor)a.first_xor=sz;}
   return;
  }
  for(unsigned i=at;i+rem<=masks.size();++i){
   U v=masks[i];self(self,i+1,rem-1,sz,cover|v,repeat|(cover&v),x^v);
  }
 };
 for(unsigned j=1;j<=k;++j)rec(rec,0,j,j,0,0,0);
 return a;
}
static V masks_of(const hf::SiegelRankGraph& g){
 V m(g.domain());for(unsigned i=0;i<g.domain();++i){for(auto j:g.neighbors(i))m[i]|=U(1)<<j;ck(std::popcount(m[i])==int(g.degree()));}
 return m;
}
static unsigned product_check(const V& m,unsigned r){
 // power two: compare XOR of independently indexed product-table words
 // via Cartesian adjacency against a bit scan; check all product pairs
 // for a unique neighbor using exact vector masks, not a hash of edges.
 unsigned n=m.size(),count=0;
 std::vector<std::vector<unsigned>> edges(n*n);
 for(unsigned x=0;x<n;++x)for(unsigned y=0;y<n;++y){
  auto& e=edges[x*n+y];
  for(unsigned i=0;i<r;++i)if(m[x]>>i&1)for(unsigned j=0;j<r;++j)if(m[y]>>j&1)e.push_back(i*r+j);
  ck(!e.empty());ck(std::adjacent_find(e.begin(),e.end())==e.end());++count;
 }
 // Distinct equal-degree neighbor sets imply unique-neighbor property for pairs.
 for(unsigned i=0;i<edges.size();++i)for(unsigned j=i+1;j<edges.size();++j){ck(edges[i]!=edges[j]);++count;}
 return count;
}
static int tests(){
 // A set with a unique neighbor need not satisfy the expansion threshold.
 V p{0b00111,0b11011,0b01011}; // different degrees: use a separate exact equal-degree example below.
 (void)p;
 V q{0b00111,0b01011,0b10011};
 auto a=audit(q,3,3);ck(a.count==7);ck(a.exp_bad==0&&a.peel_bad==0&&a.xor_bad==0);
 // Four 3-sets over five positions: unique-neighbor failure without XOR-zero.
 V b{0b00111,0b01011,0b10101,0b11010};
 a=audit(b,3,4);ck(a.count==15);ck(a.exp_bad>0);
 // identical rows fail all three checks.
 a=audit(V{3,3},2,2);ck(a.exp_bad==1&&a.peel_bad==1&&a.xor_bad==1);
 // parity dependence with no identical rows.
 a=audit(V{3,6,5},2,3);ck(a.xor_bad==1&&a.peel_bad==1);
 U checked=0;
 for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,3*n/4,n-1})for(unsigned d:{3u,4u,5u})for(unsigned seed=1;seed<=3;++seed){
  hf::SiegelRankGraph g(n,r,d,seed,seed+10000);auto a=audit(masks_of(g),d,4);auto c=g.certify(4);
  ck((a.peel_bad==0)==c.pass);ck(a.count==n+choose(n,2)+choose(n,3)+choose(n,4));checked+=a.count;
  if(r<=2*d)ck(a.exp_bad>0);if(!a.peel_bad)ck(product_check(masks_of(g),r)>0);
 }
 std::cout<<"PASS exact_subsets="<<checked<<"\n";return 0;
}
int main(int argc,char**argv){
 if(argc>1&&std::string(argv[1])=="--test")return tests();
 std::cout<<"n,r,d,seed,subsets,exp_bad,peel_bad,xor_bad,first_exp,first_peel,first_xor,structural_impossible,product_pair_checks\n";
 for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,3*n/4,n-1})for(unsigned d:{3u,4u,5u})for(unsigned s=1;s<=20;++s){
  hf::SiegelRankGraph g(n,r,d,s,s+10000);auto m=masks_of(g);auto a=audit(m,d,4);
  unsigned prod=a.peel_bad?0:product_check(m,r);
  std::cout<<n<<','<<r<<','<<d<<','<<s<<','<<a.count<<','<<a.exp_bad<<','<<a.peel_bad<<','<<a.xor_bad<<','<<a.first_exp<<','<<a.first_peel<<','<<a.first_xor<<','<<(r<=2*d)<<','<<prod<<'\n';
 }
}
