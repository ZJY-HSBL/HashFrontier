#pragma once
// STOC25 §4, pp.17-18: finite frontyard/backyard routing, external metadata.
// The Section 3 partner dictionary is the actual frontyard. This is NOT
// the paper's advanced RAM, Theorem 4.1, or complete partner hashing.
#include "hashfrontier/partner_dictionary_section3.hpp"
#include <limits>
namespace hf {
class PartnerBackyardSection4 {
 using U=std::uint64_t; using S=std::size_t;
 static constexpr S nil=std::numeric_limits<S>::max();
 PartnerDictionarySection3 front_;
 std::vector<U> back_;
 std::vector<S> next_,prev_,head_;
 std::unordered_map<U,S> where_;
 S hole_=nil;
public:
 struct Stats {U inserts=0,back_deletes=0,front_deletes=0,promotions=0,missing_donor=0,front_rejected=0;};
private:
 Stats stats_;
 void attach(S i,U k){
  auto b=front_.hash_bin(k);back_[i]=k;prev_[i]=nil;next_[i]=head_[b];
  if(head_[b]!=nil)prev_[head_[b]]=i;
  head_[b]=i;where_.emplace(k,i);
 }
 void detach(S i){
  auto k=back_[i];auto b=front_.hash_bin(k);
  if(prev_[i]!=nil)next_[prev_[i]]=next_[i];else head_[b]=next_[i];
  if(next_[i]!=nil)prev_[next_[i]]=prev_[i];
  where_.erase(k);back_[i]=0;next_[i]=prev_[i]=nil;
 }
public:
 PartnerBackyardSection4(S bins,S B,U seed,const std::vector<U>& f,const std::vector<U>& b)
 :front_(bins,B,seed,f),back_(b.size()),next_(b.size(),nil),prev_(b.size(),nil),head_(bins,nil){
  if(f.size()!=bins*B||b.empty())throw std::invalid_argument("full front and nonempty backyard required");
  for(S i=0;i<b.size();++i){if(!b[i]||contains(b[i]))throw std::invalid_argument("invalid backyard key");attach(i,b[i]);}
 }
 S hash_bin(U k)const{return front_.hash_bin(k);}
 bool in_front(U k)const{return front_.contains(k);}
 bool contains(U k)const{return k&&(front_.contains(k)||where_.contains(k));}
 S size()const{return front_.size()+where_.size();}
 S capacity()const{return front_.capacity()+back_.size();}
 bool has_hole()const{return hole_!=nil;}
 Stats stats()const{return stats_;}
 S donor_count(S b)const{S n=0;for(S i=head_.at(b);i!=nil;i=next_[i])++n;return n;}
 std::vector<U> snapshot_keys()const{auto out=front_.snapshot_keys();for(auto k:back_)if(k)out.push_back(k);return out;}
 std::optional<S> read_ram(S w)const{return front_.read_ram(w);}
 S ram_words()const{return front_.words();}
 S ram_alphabet()const{return front_.alphabet();}
 bool write_ram(S w,std::optional<S> v){return front_.write_ram(w,v);}
 bool insert(U k){
  if(!k||hole_==nil||contains(k))return false;
  attach(hole_,k);hole_=nil;++stats_.inserts;return true;
 }
 bool erase(U k){
  if(hole_!=nil||!k)return false;
  auto it=where_.find(k);
  if(it!=where_.end()){hole_=it->second;detach(hole_);++stats_.back_deletes;return true;}
  if(!front_.contains(k))return false;
  S b=front_.hash_bin(k),i=head_[b];
  // Original paper rebuilds on failure. This isolated finite module reports
  // the event without changing logical state; no rebuild guarantee claimed.
  if(i==nil){++stats_.missing_donor;return false;}
  U y=back_[i];
  if(!front_.erase_key(k)){++stats_.front_rejected;return false;}
  // y is distinct, hashes to b, and exactly one front slot has opened.
  if(!front_.insert_key(y))throw std::logic_error("donor insert invariant");
  detach(i);hole_=i;++stats_.front_deletes;++stats_.promotions;return true;
 }
 bool verify(const std::vector<std::optional<S>>& ram,const std::unordered_set<U>& oracle)const{
  if(!front_.verify(ram)||size()!=oracle.size()||size()!=capacity()-(hole_!=nil))return false;
  std::vector<bool> seen(back_.size());S total=0;
  for(S b=0;b<head_.size();++b){S last=nil;
   for(S i=head_[b];i!=nil;i=next_[i]){
    if(i>=back_.size()||seen[i]||!back_[i]||prev_[i]!=last||hash_bin(back_[i])!=b||front_.contains(back_[i]))return false;
    auto it=where_.find(back_[i]);if(it==where_.end()||it->second!=i)return false;
    seen[i]=true;last=i;++total;
   }
  }
  if(total!=where_.size())return false;
  for(S i=0;i<back_.size();++i)if(i==hole_){if(back_[i]||seen[i]||next_[i]!=nil||prev_[i]!=nil)return false;}else if(!seen[i])return false;
  for(U k:oracle)if(!contains(k))return false;
  return true;
 }
 S external_payload_lower_bound()const{return front_.external_metadata_min_bytes()+
  (next_.size()+prev_.size()+head_.size()+1)*sizeof(S)+where_.size()*(sizeof(U)+sizeof(S));}
};
}
