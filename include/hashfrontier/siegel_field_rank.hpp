#pragma once
// Finite diagnostic: polynomial k-wise field values and unbiased rank rejection.
// Not the complete Siegel expander construction or asymptotic guarantee.
#include "hashfrontier/siegel_rank_graph.hpp"
#include <array>
#include <optional>
namespace hf {
inline unsigned field_eval(const std::vector<unsigned>& c,unsigned x,unsigned p){
    unsigned v=0;
    for(auto i=c.rbegin();i!=c.rend();++i)v=(v*x+*i)%p;
    return v;
}
inline std::optional<unsigned> unbiased_rank(unsigned x,unsigned m,unsigned p=257){
    if(!m||m>p||x>=p)throw std::invalid_argument("rank field");
    if(x>=p/m*m)return {};
    return x%m;
}
class SiegelFieldRank {
    unsigned n_,r_,d_,k_;
    std::vector<std::vector<unsigned>> edges_;
    std::vector<std::uint64_t> words_;
    std::uint64_t rejected_=0;
    static constexpr unsigned P=257, attempts=8;
public:
    SiegelFieldRank(unsigned n,unsigned r,unsigned d,unsigned k,std::uint64_t seed)
      :n_(n),r_(r),d_(d),k_(k){
        if(!n||n>64||!r||r>64||!d||d>r||!k||k>8)throw std::invalid_argument("shape");
        std::mt19937_64 g(seed),w(seed+10000);
        std::uniform_int_distribution<unsigned> u(0,P-1);
        edges_.resize(n);words_.resize(r);
        // One independent coefficient vector per neighbor and retry, shared across keys.
        // With ideal independent uniform coefficients, any <=k distinct keys have
        // independent uniform field samples. Seeded generator is for repeatability only.
        std::vector<std::vector<std::vector<unsigned>>> coeff(d,
            std::vector<std::vector<unsigned>>(attempts,std::vector<unsigned>(k)));
        for(auto& a:coeff)for(auto& b:a)for(auto& c:b)c=u(g);
        for(unsigned x=0;x<n;++x)for(unsigned j=0;j<d;++j){
            std::optional<unsigned> rank;
            for(unsigned t=0;t<attempts;++t){
                rank=unbiased_rank(field_eval(coeff[j][t],x,P),r-j,P);
                if(rank)break;
                ++rejected_;
            }
            if(!rank)throw std::runtime_error("finite rank retry exhaustion");
            edges_[x].push_back(unused_rank(r,*rank,edges_[x]));
        }
        for(auto& v:words_)v=w();
    }
    const std::vector<unsigned>& neighbors(unsigned i)const{return edges_.at(i);}
    std::uint64_t rejected_draws()const{return rejected_;}
    std::uint64_t evaluate(unsigned i)const{std::uint64_t v=0;for(auto a:neighbors(i))v^=words_[a];return v;}
    SiegelRankGraph::Certificate certify(unsigned k)const{
        if(!k||k>n_||k>4)throw std::invalid_argument("certificate order");
        SiegelRankGraph::Certificate c{true,0,{}};
        std::vector<unsigned> cnt(r_),chosen;
        auto go=[&](auto&& self,unsigned at,unsigned need)->bool{
            if(!need){++c.checked;for(auto a:cnt)if(a==1)return true;c.pass=false;c.witness=chosen;return false;}
            for(unsigned i=at;i+need<=n_;++i){
                chosen.push_back(i);for(auto a:edges_[i])++cnt[a];
                if(!self(self,i+1,need-1))return false;
                for(auto a:edges_[i])--cnt[a];
                chosen.pop_back();
            }return true;
        };
        for(unsigned s=1;s<=k;++s)if(!go(go,0,s))break;
        return c;
    }
};
}
