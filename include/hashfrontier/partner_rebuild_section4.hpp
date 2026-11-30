#pragma once
// Finite conditional Section 4 rebuild. External metadata, seeded hash family,
// bounded attempts, staging copy: NOT the paper's implicit/constant-time guarantee.
#include "hashfrontier/partner_backyard_section4.hpp"
#include <memory>
namespace hf {
class PartnerRebuildSection4 {
 using U=std::uint64_t;using S=std::size_t;
 S bins_,B_,limit_; U seed_,stream_;
 std::unique_ptr<PartnerBackyardSection4> table_;
public:
 struct Stats {U direct=0,trigger=0,recovered=0,exhausted=0,candidates=0,underfull=0,ram_failed=0,retry_failed=0,committed=0,staged_keys=0,staged_words=0;};
private:
 Stats stats_;
 U next_seed(){stream_=PartnerDictionarySection3::hash_mix(stream_);return stream_;}
 S bin(U k,U seed)const{return PartnerDictionarySection3::hash_mix(k^PartnerDictionarySection3::hash_mix(seed^0x9ae16a3b2f90404fULL))%bins_;}
public:
 PartnerRebuildSection4(S bins,S B,U seed,const std::vector<U>& f,const std::vector<U>& b,S limit)
 :bins_(bins),B_(B),limit_(limit),seed_(seed),stream_(seed^0x1f123bb5ULL),table_(std::make_unique<PartnerBackyardSection4>(bins,B,seed,f,b)){}
 S hash_bin(U k)const{return table_->hash_bin(k);}
 U seed()const{return seed_;}
 bool in_front(U k)const{return table_->in_front(k);}
 bool contains(U k)const{return table_->contains(k);}
 bool has_hole()const{return table_->has_hole();}
 S capacity()const{return table_->capacity();}
 S ram_words()const{return table_->ram_words();}
 S ram_alphabet()const{return table_->ram_alphabet();}
 bool write_ram(S w,std::optional<S> v){return table_->write_ram(w,v);}
 bool verify(const std::vector<std::optional<S>>& ram,const std::unordered_set<U>& keys)const{return table_->verify(ram,keys);}
 bool insert(U k){return table_->insert(k);}
 Stats stats()const{return stats_;}
 bool erase(U k){
  if(has_hole()||!contains(k))return false;
  if(table_->erase(k)){++stats_.direct;return true;}
  ++stats_.trigger;
  // Snapshot live keys and logical RAM, not raw partner positions.
  auto keys=table_->snapshot_keys();std::sort(keys.begin(),keys.end());
  std::vector<std::optional<S>> ram(ram_words());for(S i=0;i<ram.size();++i)ram[i]=table_->read_ram(i);
  std::unordered_set<U> after(keys.begin(),keys.end());after.erase(k);
  for(S j=0;j<limit_;++j){
   U fresh=next_seed();if(fresh==seed_)fresh=next_seed();
   ++stats_.candidates;stats_.staged_keys+=keys.size();
   std::vector<std::vector<U>> bucket(bins_);
   for(auto key:keys)bucket[bin(key,fresh)].push_back(key);
   if(std::any_of(bucket.begin(),bucket.end(),[&](const auto& v){return v.size()<B_;})){++stats_.underfull;continue;}
   std::vector<U> f,b;for(auto& v:bucket){f.insert(f.end(),v.begin(),v.begin()+B_);b.insert(b.end(),v.begin()+B_,v.end());}
   auto candidate=std::make_unique<PartnerBackyardSection4>(bins_,B_,fresh,f,b);
   bool ok=true;
   for(S w=0;w<ram.size();++w)if(ram[w]){++stats_.staged_words;if(!candidate->write_ram(w,ram[w])){ok=false;break;}}
   if(!ok){++stats_.ram_failed;continue;}
   if(!candidate->erase(k)){++stats_.retry_failed;continue;}
   if(!candidate->verify(ram,after))throw std::logic_error("staged rebuild state mismatch");
   // Only publish a candidate that already completed the original deletion.
   table_.swap(candidate);seed_=fresh;++stats_.recovered;++stats_.committed;return true;
  }
  ++stats_.exhausted;return false;
 }
};
}
