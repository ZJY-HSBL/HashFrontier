#include "hashfrontier/siegel_rank_graph.hpp"
#include <iostream>
#include <set>
#define ck(x) do {if(!(x))throw std::runtime_error("rank graph test failure line " + std::to_string(__LINE__));} while(false)
static std::uint64_t choose(unsigned n,unsigned k){std::uint64_t v=1;for(unsigned i=1;i<=k;++i)v=v*(n-i+1)/i;return v;}
int main(){std::uint64_t ranks=0,checks=0,subsets=0,pass=0,fail=0;
  for(unsigned r=1;r<=9;++r)for(unsigned mask=0;mask<(1u<<r)-1;++mask){
    std::vector<unsigned> used,unused;for(unsigned p=0;p<r;++p)((mask>>p)&1?used:unused).push_back(p);
    std::reverse(used.begin(),used.end());for(unsigned j=0;j<unused.size();++j){ck(hf::unused_rank(r,j,used)==unused[j]);++ranks;}
  }
  // Exact ordered tuple bijection: every rank vector yields exactly one distinct ordered tuple.
  for(unsigned r=2;r<=8;++r)for(unsigned d=1;d<=std::min(r,4u);++d){std::set<std::vector<unsigned>> seen;std::vector<unsigned> u;
    auto go=[&](auto&& self)->void{if(u.size()==d){ck(seen.insert(u).second);++checks;return;}for(unsigned j=0;j<r-u.size();++j){u.push_back(hf::unused_rank(r,j,u));self(self);u.pop_back();}};go(go);
    std::uint64_t expected=1;for(unsigned j=0;j<d;++j)expected*=r-j;ck(seen.size()==expected);++checks;}
  for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,n-1,2*n})for(unsigned d:{3u,4u,5u})for(unsigned seed=1;seed<=20;++seed){hf::SiegelRankGraph g(n,r,d,seed,seed+10000);
    for(unsigned i=0;i<n;++i){auto e=g.neighbors(i);std::set<unsigned> s(e.begin(),e.end());ck(s.size()==d&&*s.rbegin()<g.right());std::uint64_t x=0;for(auto p:s)x^=g.word(p);ck(x==g.evaluate(i));checks+=2;}
    auto c=g.certify(4);subsets+=c.checked;
    if(c.pass){++pass;std::uint64_t expected=0;for(unsigned k=1;k<=4;++k)expected+=choose(n,k);ck(c.checked==expected&&c.witness.empty());}
    else{++fail;ck(!c.witness.empty()&&c.witness.size()<=4);std::vector<unsigned> cnt(g.right());for(auto i:c.witness)for(auto p:g.neighbors(i))++cnt[p];ck(std::find(cnt.begin(),cnt.end(),1)==cnt.end());}++checks;
  }
  ck(pass>0&&fail>0);++checks;
  std::cout<<"PASS rank_checks="<<ranks<<" other_checks="<<checks<<" subsets_visited="<<subsets<<" certified="<<pass<<" rejected="<<fail<<'\n';
}
