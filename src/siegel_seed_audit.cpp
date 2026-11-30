// Finite auxiliary-table source for Siegel manuscript pp.24,29-30.
// Uniform independent coefficients imply t-wise independence. PRNG seeds below
// are reproducible experimental fixtures, not independent entropy.
#include "hashfrontier/siegel_rank_graph.hpp"
#include <array>
#include <bit>
#include <chrono>
#include <iostream>
#include <string>
using B=std::uint8_t;using U=std::uint64_t;using V=std::vector<B>;
static void ck(bool x){if(!x)throw std::runtime_error("field seed invariant");}
static B mul(B a,B b,unsigned bits=8){
 unsigned x=a,y=b,z=0,top=1u<<bits,mod=bits==8?0x11bu:7u;
 while(y){if(y&1)z^=x;y>>=1;x<<=1;if(x&top)x^=mod;}
 return B(z);
}
static B powf(B a,unsigned p,unsigned bits=8){B z=1;while(p){if(p&1)z=mul(z,a,bits);a=mul(a,a,bits);p>>=1;}return z;}
static B eval(const V& c,B x,unsigned bits=8){B v=0;for(auto i=c.rbegin();i!=c.rend();++i)v=mul(v,x,bits)^*i;return v;}
static unsigned rank(std::vector<V> a,unsigned bits=8){
 unsigned k=0;for(unsigned j=0;j<a[0].size()&&k<a.size();++j){
 unsigned i=k;while(i<a.size()&&!a[i][j])++i;if(i==a.size())continue;
 std::swap(a[i],a[k]);B inv=powf(a[k][j],(1u<<bits)-2,bits);
 for(unsigned l=j;l<a[k].size();++l)a[k][l]=mul(a[k][l],inv,bits);
 for(i=k+1;i<a.size();++i){B v=a[i][j];for(unsigned l=j;l<a[i].size();++l)a[i][l]^=mul(v,a[k][l],bits);}
 ++k;
 }return k;
}
static unsigned tiny(){
 unsigned checks=0;
 for(unsigned t=1;t<=4;++t){
 for(unsigned mask=1;mask<16;++mask){
 unsigned k=std::popcount(mask);if(k>t)continue;
 std::vector<unsigned> hist(1u<<(2*k));
 for(unsigned z=0;z<(1u<<(2*t));++z){
 V c(t);for(unsigned i=0;i<t;++i)c[i]=(z>>(2*i))&3;
 unsigned out=0;for(unsigned i=0;i<4;++i)if(mask>>i&1)out=(out<<2)|eval(c,B(i),2);
 ++hist[out];
 }
 for(unsigned h:hist){ck(h==(1u<<(2*(t-k))));++checks;}
 }}
 return checks;
}
static std::vector<V> features(const hf::SiegelRankGraph& g,unsigned t){
 unsigned n=g.domain(),r=g.right();std::vector<V> v(n*n,V(t));
 for(unsigned x=0;x<n;++x)for(unsigned y=0;y<n;++y)for(auto i:g.neighbors(x))for(auto j:g.neighbors(y)){
 B p=B(i*r+j),z=1;for(unsigned l=0;l<t;++l){v[x*n+y][l]^=z;z=mul(z,p);}
 }return v;
}
static U check_tuples(const std::vector<V>& f,unsigned seed,bool exhaustive){
 U count=0;std::vector<unsigned> s;
 auto test=[&](){std::vector<V> a;for(auto i:s)a.push_back(f[i]);ck(rank(a)==s.size());++count;};
 if(exhaustive){
 auto go=[&](auto&& self,unsigned at,unsigned left)->void{
 if(!left){test();return;}for(unsigned i=at;i+left<=f.size();++i){s.push_back(i);self(self,i+1,left-1);s.pop_back();}
 };for(unsigned k=1;k<=4;++k)go(go,0,k);
 }else{
 std::mt19937_64 rng(seed);for(unsigned k=1;k<=4;++k)for(unsigned j=0;j<64;++j){
 s.clear();while(s.size()<k){unsigned i=rng()%f.size();if(std::find(s.begin(),s.end(),i)==s.end())s.push_back(i);}test();}
 }return count;
}
static void tests(){
 for(unsigned a=1;a<256;++a)ck(mul(B(a),powf(B(a),254))==1);
 ck(tiny()>0);
 // Explicitly supplied coefficients, including leading zeros.
 ck(eval(V{19,0,0},37)==19);
 std::cout<<"PASS GF256 inverses, GF4 exhaustive joint law bins="<<tiny()<<"\n";
}
static void row(unsigned n,unsigned r,unsigned d,unsigned seed){
 hf::SiegelRankGraph g(n,r,d,seed,seed+10000);unsigned N=n*n,R=r*r,D=d*d,t=std::min(R,4*D);
 ck(R<=256);
 auto cert=g.certify(4);V c(t);std::mt19937_64 rng(seed+20000);for(auto& a:c)a=B(rng());
 V table(R);for(unsigned i=0;i<R;++i)table[i]=eval(c,B(i));
 U equivalent=0;auto f=features(g,t);
 for(unsigned x=0;x<n;++x)for(unsigned y=0;y<n;++y){
 B a=0,b=0,v=0;for(auto i:g.neighbors(x))for(auto j:g.neighbors(y)){unsigned p=i*r+j;a^=table[p];b^=eval(c,B(p));}
 for(unsigned l=0;l<t;++l)v^=mul(c[l],f[x*n+y][l]);
 ck(a==b&&a==v);++equivalent;
 }
 U tuples=cert.pass?check_tuples(f,seed+30000,n==4):0;
 std::cout<<n<<','<<r<<','<<d<<','<<seed<<','<<N<<','<<R<<','<<D<<','<<t<<','<<cert.pass<<','<<equivalent<<','<<tuples<<','<<t<<','<<R<<','<<n*d<<'\n';
}
int main(int argc,char** argv){
 if(argc>1&&std::string(argv[1])=="--test"){tests();return 0;}
 std::cout<<"n,r,d,seed,domain,table_words,degree,coefficients,base_peel_pass,equivalent_keys,rank_checks,coefficient_bytes,table_bytes,base_adjacency_index_bytes\n";
 for(unsigned n:{4u,8u,16u})for(unsigned r:{n/2,n-1,n})for(unsigned d:{2u,3u})if(d<=r)for(unsigned s=1;s<=8;++s)row(n,r,d,s);
 // Positive noncompressed small control.
 for(unsigned d:{2u,3u})for(unsigned s=1;s<=8;++s)row(4,8,d,s);
}
