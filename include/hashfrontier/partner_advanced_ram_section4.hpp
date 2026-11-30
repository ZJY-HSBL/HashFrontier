#pragma once
// Partner Hashing arXiv:2503.13628v1, Algorithms 10/11 (printed pp.14-16).
// Conditional finite fixed-key RAM: queue and retrieval are EXTERNAL.
#include "hashfrontier/partner_ram_section3.hpp"
#include <cmath>
#include <deque>
namespace hf {
class PartnerAdvancedRAMSection4 {
 using S=std::size_t;using U=std::uint64_t;
 PartnerRAMSection3 dense_,sparse_;
 S words_,cap_;
 std::deque<S> queue_;
public:
 struct Stats{U writes=0,accepted=0,queue_rejected=0,sparse_rejected=0,overwrites=0,drained=0,dense_stops=0,dense_samples=0,sparse_samples=0,max_dense_samples=0,max_pending=0;};
private:
 Stats stats_;
public:
 PartnerAdvancedRAMSection4(S m,S B,U seed,const std::vector<S>& initial)
 :dense_(m/2,B,seed),sparse_(m/2,B,seed^0x9e3779b97f4a7c15ULL),
 words_(m*B/10),cap_(std::min(m*B/40,S(std::sqrt(double(B))))){
  if(m<8||m%8||B%10||initial.size()!=words_||cap_==0)throw std::invalid_argument("finite shape");
  for(S i=0;i<words_;++i)if(!dense_.write(i,initial[i]))throw std::runtime_error("dense initialization failed");
 }
 S words()const{return words_;}
 S alphabet()const{return dense_.word_alphabet();}
 S pending()const{return queue_.size();}
 S pending_cap()const{return cap_;}
 Stats stats()const{return stats_;}
 S read(S i)const{
  if(i>=words_)throw std::out_of_range("advanced read");
  auto x=sparse_.read(i);if(x)return *x;
  return dense_.read(i).value();
 }
 bool write(S i,S value,S dense_budget=100){
  if(i>=words_||value>=alphabet())throw std::out_of_range("advanced write");
  ++stats_.writes;bool present=sparse_.read(i).has_value();
  if(!present&&queue_.size()==cap_){++stats_.queue_rejected;return false;}
  S budget=100;
  bool ok=sparse_.write_budgeted(i,value,budget);
  stats_.sparse_samples+=100-budget;
  if(!ok){++stats_.sparse_rejected;return false;}
  if(present)++stats_.overwrites;else queue_.push_back(i);
  ++stats_.accepted;
  stats_.max_pending=std::max<U>(stats_.max_pending,queue_.size());
  S left=dense_budget;
  while(!queue_.empty()&&left){
   S j=queue_.front();auto v=sparse_.read(j);
   if(!v)throw std::logic_error("missing buffered value");
   if(!dense_.write_budgeted(j,v,left)){++stats_.dense_stops;break;}
   S zero=0;if(!sparse_.write_budgeted(j,std::nullopt,zero))throw std::logic_error("uncouple failure");
   queue_.pop_front();++stats_.drained;
  }
  U used=dense_budget-left;stats_.dense_samples+=used;
  stats_.max_dense_samples=std::max(stats_.max_dense_samples,used);
  return true;
 }
 bool verify(const std::vector<S>& oracle)const{
  if(oracle.size()!=words_||queue_.size()>cap_)return false;
  std::unordered_set<S> seen;
  for(S i:queue_)if(i>=words_||!seen.insert(i).second||!sparse_.read(i))return false;
  std::vector<std::optional<S>> d(dense_.num_words()),s(sparse_.num_words());
  for(S i=0;i<words_;++i){
   d[i]=dense_.read(i);s[i]=sparse_.read(i);
   if(!d[i]||bool(s[i])!=seen.contains(i)||read(i)!=oracle[i])return false;
  }
  return sparse_.encoded_words()==queue_.size()&&dense_.encoded_words()==words_&&dense_.verify(d)&&sparse_.verify(s);
 }
};
}
