#pragma once
// Siegel 2004, post-Theorem 4: choose h_j(i)-th unused destination.
// Finite seeded sampling, NOT the theorem's high-independence source.
#include <algorithm>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>
namespace hf {
inline unsigned unused_rank(unsigned right, unsigned rank, const std::vector<unsigned>& used){
  if(used.size()>=right || rank>=right-used.size()) throw std::out_of_range("unused rank");
  auto sorted=used; std::sort(sorted.begin(),sorted.end());
  if(!sorted.empty() && (sorted.back()>=right || std::adjacent_find(sorted.begin(),sorted.end())!=sorted.end())) throw std::invalid_argument("used destinations");
  for(unsigned p:sorted) if(p<=rank) ++rank;
  return rank;
}
class SiegelRankGraph {
 public:
  struct Certificate{bool pass;std::uint64_t checked;std::vector<unsigned> witness;};
 private:
  unsigned n_,r_,d_; std::vector<std::vector<unsigned>> edges_;std::vector<std::uint64_t> words_;
 public:
  SiegelRankGraph(unsigned n,unsigned r,unsigned d,std::uint64_t graph_seed,std::uint64_t word_seed):n_(n),r_(r),d_(d){
    if(n<1||n>64||r<1||r>64||d<1||d>r)throw std::invalid_argument("finite graph shape");
    edges_.resize(n);words_.resize(r);std::mt19937_64 g(graph_seed),w(word_seed);
    for(auto& e:edges_)for(unsigned j=0;j<d;++j){std::uniform_int_distribution<unsigned> h(0,r-j-1);e.push_back(unused_rank(r,h(g),e));}
    for(auto& x:words_)x=w();
  }
  const std::vector<unsigned>& neighbors(unsigned i)const{return edges_.at(i);}
  std::uint64_t word(unsigned i)const{return words_.at(i);}
  unsigned domain()const{return n_;} unsigned right()const{return r_;}unsigned degree()const{return d_;}
  std::uint64_t evaluate(unsigned i)const{std::uint64_t x=0;for(auto p:neighbors(i))x^=words_[p];return x;}
  Certificate certify(unsigned k)const{
    if(k<1||k>n_||k>6)throw std::invalid_argument("finite k");
    std::vector<unsigned> count(r_),chosen;Certificate c{true,0,{}};
    auto go=[&](auto&& self,unsigned at,unsigned need)->bool{
      if(!need){++c.checked;for(unsigned v:count)if(v==1)return true;c.pass=false;c.witness=chosen;return false;}
      for(unsigned i=at;i+need<=n_;++i){chosen.push_back(i);for(auto p:edges_[i])++count[p];
        if(!self(self,i+1,need-1))return false;
        for(auto p:edges_[i])--count[p];
        chosen.pop_back();}return true;
    };
    for(unsigned s=1;s<=k;++s)if(!go(go,0,s))break;
    return c;
  }
};
}
