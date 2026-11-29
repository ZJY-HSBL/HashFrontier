#include "hashfrontier/siegel_rank_graph.hpp"
#include <chrono>
#include <iostream>
using C=std::chrono::steady_clock;
static double ns(C::time_point a,C::time_point b){return std::chrono::duration<double,std::nano>(b-a).count();}
int main(){std::cout<<"domain,right,degree,k,seed,certified,subsets_checked,witness_size,witness,build_ns,certify_ns,eval_ns,edge_payload_bytes,table_bytes,checksum\n";
 for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,n-1,2*n})for(unsigned d:{3u,4u,5u})for(unsigned s=1;s<=20;++s){auto a=C::now();hf::SiegelRankGraph g(n,r,d,s,s+10000);auto b=C::now();auto c=g.certify(4);auto e=C::now();std::mt19937_64 rng(9191+s);std::vector<unsigned> q(100000);for(auto& i:q)i=rng()%n;std::uint64_t sum=0;auto f=C::now();for(auto i:q)sum+=g.evaluate(i);auto z=C::now();
 std::cout<<n<<','<<r<<','<<d<<",4,"<<s<<','<<c.pass<<','<<c.checked<<','<<c.witness.size()<<',';for(unsigned j=0;j<c.witness.size();++j){if(j)std::cout<<'|';std::cout<<c.witness[j];}std::cout<<','<<ns(a,b)<<','<<ns(b,e)<<','<<ns(f,z)/q.size()<<','<<n*d*sizeof(unsigned)<<','<<r*sizeof(std::uint64_t)<<','<<sum<<'\n';}}
