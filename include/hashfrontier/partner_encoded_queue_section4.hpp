#pragma once
// Figure 4 / Algorithm 11: finite encoded FIFO inside sparse basic RAM.
// Retrieval oracle, masks and transactional staging remain external.
#include "hashfrontier/partner_ram_section3.hpp"
#include <cmath>
namespace hf {
class PartnerEncodedQueue {
 using S=std::size_t;
 S start_,alphabet_,addr_digits_,head_digits_,count_digits_,cap_;
 static S digits(S max,S a){S n=1;while(max>=a){max/=a;++n;}return n;}
 S get(const PartnerRAMSection3& ram,S at,S n)const{
  S v=0;while(n){--n;v=v*alphabet_+ram.read(at+n).value_or(0);}return v;
 }
 bool put(PartnerRAMSection3& ram,S at,S n,S v,S& samples)const{
  for(S k=0;k<n;++k){S x=v%alphabet_;v/=alphabet_;S budget=100;
   bool ok=ram.write_budgeted(at+k,x?std::optional<S>(x):std::nullopt,budget);
   samples+=100-budget;if(!ok)return false;
  }
  if(v)throw std::logic_error("queue digit overflow");
  return true;
 }
 S slot(S i)const{return start_+head_digits_+count_digits_+i*addr_digits_;}
public:
 PartnerEncodedQueue(S start,S reserved,S alphabet,S desired):start_(start),alphabet_(alphabet),addr_digits_(digits(start-1,alphabet)),head_digits_(0),count_digits_(0),cap_(desired){
  if(alphabet<2||!start)throw std::invalid_argument("queue shape");
  while(cap_){head_digits_=digits(cap_-1,alphabet);count_digits_=digits(cap_,alphabet);
   if(head_digits_+count_digits_+cap_*addr_digits_<=reserved)break;
   --cap_;
  }
  if(!cap_)throw std::invalid_argument("no encoded queue capacity");
 }
 S capacity()const{return cap_;}
 S cells()const{return head_digits_+count_digits_+cap_*addr_digits_;}
 S head(const PartnerRAMSection3& r)const{return get(r,start_,head_digits_);}
 S size(const PartnerRAMSection3& r)const{return get(r,start_+head_digits_,count_digits_);}
 S at(const PartnerRAMSection3& r,S i)const{if(i>=size(r))throw std::out_of_range("queue");return get(r,slot((head(r)+i)%cap_),addr_digits_);}
 // Caller stages mutations on a candidate copy; failure may mutate candidate.
 bool push(PartnerRAMSection3& r,S x,S& samples)const{
  auto n=size(r),h=head(r);if(n>=cap_||x>=start_)return false;
  return put(r,slot((h+n)%cap_),addr_digits_,x,samples)&&put(r,start_+head_digits_,count_digits_,n+1,samples);
 }
 bool pop(PartnerRAMSection3& r,S& samples)const{
  auto n=size(r),h=head(r);if(!n)return false;
  return put(r,slot(h),addr_digits_,0,samples)&&put(r,start_,head_digits_,n==1?0:(h+1)%cap_,samples)&&put(r,start_+head_digits_,count_digits_,n-1,samples);
 }
 bool verify(const PartnerRAMSection3& r)const{
  S n=size(r),h=head(r);if(n>cap_||h>=cap_||(!n&&h))return false;
  for(S i=0;i<cap_;++i){S x=get(r,slot(i),addr_digits_);bool active=(i+cap_-h)%cap_<n;if(active?x>=start_:x!=0)return false;}
  return true;
 }
};
class PartnerImplicitQueueRAM {
 using S=std::size_t;using U=std::uint64_t;
 PartnerRAMSection3 dense_,sparse_;
 S words_;PartnerEncodedQueue queue_;
public:
 struct Stats{U attempts=0,accepted=0,queue_full=0,stage_failed=0,pop_failed=0,overwrites=0,drained=0,dense_stops=0,dense_samples=0,queue_samples=0,max_dense_samples=0,max_pending=0,staging_copies=0;};
private:
 Stats s_;
public:
 PartnerImplicitQueueRAM(S m,S B,U seed,const std::vector<S>& initial)
 :dense_(m/2,B,seed),sparse_(m/2,B,seed^0x9e3779b97f4a7c15ULL),words_(m*B/10),
 queue_(words_,m*B/40,m/4,S(std::sqrt(double(B)))){
  if(m<8||m%8||B%10||initial.size()!=words_)throw std::invalid_argument("shape");
  for(S i=0;i<words_;++i)if(!dense_.write(i,initial[i]))throw std::runtime_error("dense init");
 }
 S words()const{return words_;} S alphabet()const{return dense_.word_alphabet();}
 S pending()const{return queue_.size(sparse_);} S capacity()const{return queue_.capacity();}
 S queue_cells()const{return queue_.cells();} Stats stats()const{return s_;}
 S read(S i)const{if(i>=words_)throw std::out_of_range("read");auto v=sparse_.read(i);return v?*v:dense_.read(i).value();}
 bool write(S i,S v,S budget=100){
  if(i>=words_||v>=alphabet())throw std::out_of_range("write");
  ++s_.attempts;bool present=sparse_.read(i).has_value();
  if(!present&&pending()==capacity()){++s_.queue_full;return false;}
  auto staged=sparse_;++s_.staging_copies;S samples=0;
  bool ok=present||queue_.push(staged,i,samples);
  S left=100;if(ok)ok=staged.write_budgeted(i,v,left);
  s_.queue_samples+=samples+100-left;
  if(!ok){++s_.stage_failed;return false;}
  sparse_=std::move(staged);++s_.accepted;s_.overwrites+=present;s_.max_pending=std::max<U>(s_.max_pending,pending());
  S remaining=budget;
  while(pending()&&remaining){
   S j=queue_.at(sparse_,0);auto value=sparse_.read(j);
   if(!value)throw std::logic_error("missing pending word");
   auto candidate=sparse_;++s_.staging_copies;S zero=0,qs=0;
   ok=candidate.write_budgeted(j,std::nullopt,zero)&&queue_.pop(candidate,qs);
   s_.queue_samples+=qs;
   if(!ok){++s_.pop_failed;break;}
   if(!dense_.write_budgeted(j,value,remaining)){++s_.dense_stops;break;}
   sparse_=std::move(candidate);++s_.drained;
  }
  s_.dense_samples+=budget-remaining;s_.max_dense_samples=std::max<U>(s_.max_dense_samples,budget-remaining);return true;
 }
 bool verify(const std::vector<S>& oracle)const{
  if(oracle.size()!=words_||!queue_.verify(sparse_))return false;
  std::unordered_set<S> seen;for(S i=0;i<pending();++i)if(!seen.insert(queue_.at(sparse_,i)).second)return false;
  std::vector<std::optional<S>> d(dense_.num_words()),s(sparse_.num_words());
  for(S i=0;i<d.size();++i){d[i]=dense_.read(i);s[i]=sparse_.read(i);}
  for(S i=0;i<words_;++i)if(!d[i]||bool(s[i])!=seen.contains(i)||read(i)!=oracle[i])return false;
  for(S i=words_+queue_.cells();i<s.size();++i)if(s[i])return false;
  return dense_.encoded_words()==words_&&dense_.verify(d)&&sparse_.verify(s);
 }
};
}
