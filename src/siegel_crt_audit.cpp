// Finite prime-power/CRT graph rank source, Siegel manuscript pp.30-31.
// Independent uniform coefficients are the model; PRNG is a test fixture.
#include "hashfrontier/siegel_rank_graph.hpp"
#include <bit>
#include <cmath>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
using U=std::uint64_t;using V=std::vector<unsigned>;
static void ck(bool ok){if(!ok)throw std::runtime_error("CRT graph invariant");}
static unsigned power(unsigned p,unsigned e){unsigned q=1;while(e--)q*=p;return q;}
static V digits(unsigned x,unsigned p,unsigned e){V a(e);for(auto& z:a){z=x%p;x/=p;}return a;}
static unsigned encode(const V& a,unsigned p){unsigned z=0;for(auto i=a.rbegin();i!=a.rend();++i)z=z*p+*i;return z;}
static V remainder(V a,const V& b,unsigned p){
 for(int j=int(a.size())-1;j>=int(b.size())-1;--j){unsigned c=a[j];for(unsigned i=0;i<b.size();++i){unsigned k=j-(b.size()-1)+i;a[k]=(a[k]+p-(c*b[i])%p)%p;}}
 a.resize(b.size()-1);return a;
}
struct Field{
 unsigned p,e,q;V mod,add,mul;
 Field(unsigned p_,unsigned e_):p(p_),e(e_),q(power(p,e)),add(q*q),mul(q*q){
  for(unsigned z=0;z<q;++z){V f=digits(z,p,e);f.push_back(1);bool good=true;
   for(unsigned j=1;j<=e/2&&good;++j)for(unsigned a=0;a<power(p,j);++a){V g=digits(a,p,j);g.push_back(1);auto v=remainder(f,g,p);if(std::all_of(v.begin(),v.end(),[](unsigned x){return x==0;})){good=false;break;}}
   if(good){mod=f;break;}
  }
  ck(!mod.empty());
  for(unsigned a=0;a<q;++a)for(unsigned b=0;b<q;++b){auto x=digits(a,p,e),y=digits(b,p,e);V s(e),z(2*e-1);
   for(unsigned i=0;i<e;++i){s[i]=(x[i]+y[i])%p;for(unsigned j=0;j<e;++j)z[i+j]=(z[i+j]+x[i]*y[j])%p;}
   add[a*q+b]=encode(s,p);mul[a*q+b]=encode(remainder(z,mod,p),p);
  }
  for(unsigned a=1;a<q;++a){bool inv=false;for(unsigned b=1;b<q;++b)inv|=mul[a*q+b]==1;ck(inv);}
 }
 unsigned eval(const V& c,unsigned x)const{unsigned z=0;for(auto i=c.rbegin();i!=c.rend();++i)z=add[mul[z*q+x]*q+*i];return z;}
};
static const Field& field(unsigned p,unsigned e){static std::map<std::pair<unsigned,unsigned>,Field> cache;auto k=std::make_pair(p,e);auto it=cache.find(k);if(it==cache.end())it=cache.try_emplace(k,p,e).first;return it->second;}
struct Factor{unsigned modulus;const Field* f;V coefficients;};
static std::vector<Factor> factors(unsigned m,unsigned n,unsigned t,std::mt19937_64& rng){
 std::vector<Factor> a;for(unsigned p=2;p<=m;++p)if(m%p==0){unsigned v=1,e=0;while(m%p==0){m/=p;v*=p;++e;}
  while(power(p,e)<n){++e;}
  const auto& f=field(p,e);V c(t);std::uniform_int_distribution<unsigned> draw(0,f.q-1);for(auto& x:c)x=draw(rng);a.push_back({v,&f,c});
 }return a;
}
static unsigned crt(const std::vector<Factor>& a,unsigned x,unsigned m){
 // Enumerate finite residues as a transparent CRT oracle, not a fast implementation.
 for(unsigned z=0;z<m;++z){bool good=true;for(auto& b:a)if(z%b.modulus!=b.f->eval(b.coefficients,x)%b.modulus){good=false;break;}if(good)return z;}
 throw std::runtime_error("CRT reconstruction");
}
static U tests(){
 std::mt19937_64 rng(123);U bins=0;
 // GF(4) projected to two residues and GF(3) combined modulo six.
 auto a=factors(6,3,2,rng);ck(a.size()==2&&a[0].f->q==4&&a[1].f->q==3);
 for(unsigned x=0;x<3;++x)for(unsigned y=x+1;y<3;++y){V hist(36);
  for(unsigned i=0;i<16;++i)for(unsigned j=0;j<9;++j){a[0].coefficients={i%4,i/4};a[1].coefficients={j%3,j/3};++hist[6*crt(a,x,6)+crt(a,y,6)];}
  for(auto h:hist){ck(h==4);++bins;}
 }
 // All ordered two-neighbor rows, two distinct keys, every seed combination.
 auto b=factors(3,2,2,rng),c=factors(2,2,2,rng);V hist(36);
 for(unsigned i=0;i<9;++i)for(unsigned j=0;j<4;++j){b[0].coefficients={i%3,i/3};c[0].coefficients={j%2,j/2};unsigned z[2];
  for(unsigned x=0;x<2;++x){unsigned u=crt(b,x,3),v=crt(c,x,2);unsigned w=hf::unused_rank(3,v,V{u});ck(w!=u);z[x]=2*u+v;}
  ++hist[6*z[0]+z[1]];
 }for(auto h:hist){ck(h==1);++bins;}
 // Every prime-power projection is balanced, every rank mapping is bijective.
 for(unsigned m=1;m<=32;++m){auto fs=factors(m,32,4,rng);unsigned prod=1;for(auto& v:fs){prod*=v.modulus;V h(v.modulus);for(unsigned x=0;x<v.f->q;++x)++h[x%v.modulus];for(auto x:h){ck(x==v.f->q/v.modulus);++bins;}}ck(prod==m);
  for(unsigned x=0;x<32;++x)ck(crt(fs,x,m)<m);
 }
 return bins;
}
static U choose(unsigned n,unsigned k){U v=1;for(unsigned i=1;i<=k;++i)v=v*(n-i+1)/i;return v;}
static void row(unsigned n,unsigned r,unsigned d,unsigned seed,unsigned t,unsigned mode){
 std::mt19937_64 rng(seed);std::vector<std::vector<Factor>> cols;U count=0,bits=0;
 for(unsigned j=0;j<d;++j){cols.push_back(factors(r-j,n,t,rng));for(auto& a:cols.back()){count+=a.coefficients.size();bits+=U(a.coefficients.size())*std::bit_width(a.f->q-1);}}
 V masks(n);
 for(unsigned i=0;i<n;++i){V used;for(unsigned j=0;j<d;++j){unsigned h=crt(cols[j],i,r-j),v=hf::unused_rank(r,h,used);ck(v<r&&std::find(used.begin(),used.end(),v)==used.end());used.push_back(v);masks[i]|=1u<<v;}ck(std::popcount(masks[i])==int(d));}
 U checked=0,exp_bad=0,peel_bad=0,xor_bad=0;
 auto rec=[&](auto&& self,unsigned at,unsigned left,unsigned size,unsigned cover,unsigned repeat,unsigned parity)->void{
  if(!left){++checked;bool e=size==1||2u*std::popcount(cover)>size*d,p=(cover&~repeat)!=0,g=parity!=0;ck(!e||p);ck(!p||g);exp_bad+=!e;peel_bad+=!p;xor_bad+=!g;return;}
  for(unsigned i=at;i+left<=n;++i){unsigned v=masks[i];self(self,i+1,left-1,size,cover|v,repeat|(cover&v),parity^v);}
 };for(unsigned k=1;k<=4;++k)rec(rec,0,k,k,0,0,0);
 ck(checked==n+choose(n,2)+choose(n,3)+choose(n,4));
 std::cout<<mode<<','<<n<<','<<r<<','<<d<<','<<seed<<','<<t<<','<<count<<','<<bits<<','<<n*d<<','<<checked<<','<<exp_bad<<','<<peel_bad<<','<<xor_bad<<'\n';
}
int main(int argc,char** argv){
 if(argc>1&&std::string(argv[1])=="--test"){std::cout<<"PASS exact joint-law and projection bins="<<tests()<<'\n';return 0;}
 std::cout<<"mode,n,r,d,seed,order,field_coefficients,packed_coefficient_bits,rank_evaluations,subsets,exp_bad,peel_bad,xor_bad\n";
 for(unsigned n:{16u,24u,32u})for(unsigned r:{n/2,3*n/4,n-1})for(unsigned d:{3u,4u,5u})for(unsigned s=1;s<=20;++s){row(n,r,d,s,4,0);row(n,r,d,s,std::min(n,4*d),1);}
}
