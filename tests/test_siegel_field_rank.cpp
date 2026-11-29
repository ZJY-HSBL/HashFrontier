#include "hashfrontier/siegel_field_rank.hpp"
#include <iostream>
#include <set>
static void ck(bool v){if(!v)throw std::runtime_error("field rank invariant");}
int main(){
    unsigned long long checks=0,subsets=0,pass=0,fail=0;
    // Exact distribution over all 257^2 affine coefficient pairs at two distinct inputs.
    std::vector<unsigned> counts(257*257);
    for(unsigned a=0;a<257;++a)for(unsigned b=0;b<257;++b){
        std::vector<unsigned> c{a,b};
        auto x=hf::field_eval(c,3,257),y=hf::field_eval(c,51,257);
        ++counts[x*257+y];
    }
    for(auto c:counts){ck(c==1);++checks;}
    // Exact four-wise distribution over GF(5), all 5^4 polynomials.
    std::vector<unsigned> joint(625);
    for(unsigned z=0;z<625;++z){
        auto t=z;std::vector<unsigned> c(4);
        for(auto& a:c){a=t%5;t/=5;}
        unsigned code=0;
        for(unsigned x=0;x<4;++x)code=code*5+hf::field_eval(c,x,5);
        ++joint[code];
    }
    for(auto c:joint){ck(c==1);++checks;}
    // For every rank modulus used by the benchmark, accepted preimages are equal.
    for(unsigned m=1;m<=64;++m){
        std::vector<unsigned> freq(m);unsigned rejects=0;
        for(unsigned x=0;x<257;++x){auto q=hf::unbiased_rank(x,m);if(q)++freq[*q];else ++rejects;}
        for(auto f:freq){ck(f==257/m);++checks;}
        ck(rejects==257%m);++checks;
    }
    for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,n-1,2*n})for(unsigned d:{3u,4u,5u})
      for(unsigned s=1;s<=10;++s){
        hf::SiegelFieldRank g(n,r,d,4,s);
        for(unsigned i=0;i<n;++i){auto e=g.neighbors(i);std::set<unsigned> set(e.begin(),e.end());ck(set.size()==d&&*set.rbegin()<r);++checks;}
        auto c=g.certify(4);subsets+=c.checked;
        if(c.pass){++pass;ck(c.witness.empty());}
        else{++fail;std::vector<unsigned> f(r);for(auto i:c.witness)for(auto j:g.neighbors(i))++f[j];ck(!c.witness.empty()&&std::find(f.begin(),f.end(),1)==f.end());}
        ++checks;
    }
    ck(pass+fail==270);
    std::cout<<"PASS exact_and_structural_checks="<<checks<<" subsets="<<subsets<<" certified="<<pass<<" rejected="<<fail<<"\n";
}
