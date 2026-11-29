#include "hashfrontier/siegel_field_rank.hpp"
#include <chrono>
#include <iostream>
using C=std::chrono::steady_clock;
template<class T> void emit(T& g,unsigned n,unsigned r,unsigned d,unsigned s,const char* method,double build,unsigned draws){
    auto a=C::now();auto c=g.certify(4);auto b=C::now();
    std::uint64_t sum=0;std::mt19937_64 rng(191+s);
    for(unsigned i=0;i<10000;++i)sum+=g.evaluate(rng()%n);
    std::cout<<method<<','<<n<<','<<r<<','<<d<<','<<s<<','<<c.pass<<','<<c.checked<<','<<draws<<','<<build<<','<<std::chrono::duration<double,std::nano>(b-a).count()<<','<<sum<<',';
    for(unsigned i=0;i<c.witness.size();++i){if(i)std::cout<<'|';std::cout<<c.witness[i];}
    std::cout<<'\n';
}
int main(){
    std::cout<<"method,n,r,d,seed,certified,subsets,rejected_draws,build_ns,certify_ns,checksum,witness\n";
    for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,n-1,2*n})for(unsigned d:{3u,4u,5u})
      for(unsigned s=1;s<=10;++s){
        auto a=C::now();hf::SiegelRankGraph old(n,r,d,s,s+10000);auto b=C::now();
        emit(old,n,r,d,s,"mt",std::chrono::duration<double,std::nano>(b-a).count(),0);
        a=C::now();hf::SiegelFieldRank g(n,r,d,4,s);b=C::now();
        emit(g,n,r,d,s,"field4",std::chrono::duration<double,std::nano>(b-a).count(),g.rejected_draws());
    }
}
