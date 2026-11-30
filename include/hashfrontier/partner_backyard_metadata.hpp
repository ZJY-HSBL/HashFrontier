#pragma once
// Section 4 overflow-list and free-slot metadata, finite separate fixture.
// All persistent list links/heads/hole are in advanced RAM. Keys and
// backyard key-to-position retrieval still external; no full frontyard.
#include "hashfrontier/partner_encoded_queue_section4.hpp"
#include <limits>
namespace hf {
class PartnerBackyardMetadata {
 using S=std::size_t;using U=std::uint64_t;
 S bins_,T_,digits_,cells_;
 PartnerJournalQueueRAM ram_;
 std::vector<U> back_;
 std::unordered_map<U,S> where_;
 U salt_;
 static U mix(U x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
 static S digits(S n,S a){S d=1;while(n>=a){n/=a;++d;}return d;}
 S get(const PartnerJournalQueueRAM& r,S cell)const{
  S v=0;for(S j=digits_;j>0;--j)v=v*r.alphabet()+r.read(cell*digits_+j-1);
  if(v>T_)throw std::logic_error("bad pointer");
  return v?v-1:T_;
 }
 // Null is zero, valid positions 1..T.
 bool put(PartnerJournalQueueRAM& r,S cell,S ptr,S& allowance,S budget,U& words)const{
  S v=ptr==T_?0:ptr+1;
  for(S j=0;j<digits_;++j){
   S word=cell*digits_+j,x=v%r.alphabet();v/=r.alphabet();
   if(r.read(word)==x)continue;
   if(!allowance)return false;
   --allowance;++words;if(!r.write(word,x,budget))return false;
  }
  return true;
 }
 S next(S i)const{return i;}
 S prev(S i)const{return T_+i;}
 S head(S b)const{return 2*T_+b;}
 S hole_cell()const{return 2*T_+bins_;}
public:
 struct Stats{U inserts=0,deletes=0,promotions=0,missing=0,rejected=0,staging=0,word_writes=0;};
private:
 Stats stats_;
public:
 PartnerBackyardMetadata(S m,S B,U seed,const std::vector<U>& keys)
 :bins_(m),T_(keys.size()),digits_(digits(T_,m/4)),cells_(2*T_+m+1),
 ram_(m,B,seed,std::vector<S>(m*B/10),true),back_(T_),salt_(mix(seed)){
  if(!T_||cells_*digits_>ram_.words())throw std::invalid_argument("metadata exceeds advanced RAM");
  S allow=std::numeric_limits<S>::max();U n=0;
  for(S i=0;i<T_;++i){
   U k=keys[i];if(!k||where_.contains(k))throw std::invalid_argument("keys");
   S b=bin(k),h=get(ram_,head(b));
   if(!put(ram_,next(i),h,allow,100,n)||!put(ram_,head(b),i,allow,100,n)||
      (h!=T_&&!put(ram_,prev(h),i,allow,100,n)))throw std::runtime_error("metadata init");
   back_[i]=k;where_.emplace(k,i);
  }
 }
 S bin(U k)const{return mix(k^salt_)%bins_;}
 S capacity()const{return T_;}
 S nil()const{return T_;}
 S metadata_words()const{return cells_*digits_;}
 S ram_words()const{return ram_.words();}
 S hole()const{return get(ram_,hole_cell());}
 S donor(S b)const{if(b>=bins_)throw std::out_of_range("bin");return get(ram_,head(b));}
 U key(S i)const{return back_.at(i);}
 bool contains(U k)const{return where_.contains(k);}
 Stats stats()const{return stats_;}
 bool insert(U k,S budget=100,S allowance=std::numeric_limits<S>::max()){
  S i=hole();if(!k||i==T_||contains(k))return false;
  S b=bin(k),h=donor(b);auto candidate=ram_;++stats_.staging;
  bool ok=put(candidate,next(i),h,allowance,budget,stats_.word_writes)&&
   (h==T_||put(candidate,prev(h),i,allowance,budget,stats_.word_writes))&&
   put(candidate,head(b),i,allowance,budget,stats_.word_writes)&&
   put(candidate,hole_cell(),T_,allowance,budget,stats_.word_writes);
  if(!ok){++stats_.rejected;return false;}
  ram_=std::move(candidate);back_[i]=k;where_.emplace(k,i);++stats_.inserts;return true;
 }
 bool erase(U k,S budget=100,S allowance=std::numeric_limits<S>::max(),bool promotion=false){
  auto it=where_.find(k);if(hole()!=T_||it==where_.end())return false;
  S i=it->second,b=bin(k),p=get(ram_,prev(i)),n=get(ram_,next(i));
  auto candidate=ram_;++stats_.staging;
  bool ok=put(candidate,p==T_?head(b):next(p),n,allowance,budget,stats_.word_writes)&&
   (n==T_||put(candidate,prev(n),p,allowance,budget,stats_.word_writes))&&
   put(candidate,next(i),T_,allowance,budget,stats_.word_writes)&&
   put(candidate,prev(i),T_,allowance,budget,stats_.word_writes)&&
   put(candidate,hole_cell(),i,allowance,budget,stats_.word_writes);
  if(!ok){++stats_.rejected;return false;}
  ram_=std::move(candidate);back_[i]=0;where_.erase(it);++stats_.deletes;stats_.promotions+=promotion;return true;
 }
 bool take_donor(S b,U& out,S budget=100){
  if(hole()!=T_)return false;
  S i=donor(b);if(i==T_){++stats_.missing;return false;}
  U k=back_[i];if(!erase(k,budget,std::numeric_limits<S>::max(),true))return false;
  out=k;return true;
 }
 bool same_encoding(const PartnerBackyardMetadata& x)const{
  return ram_.same_encoding(x.ram_)&&back_==x.back_&&where_==x.where_;
 }
 bool verify(const std::unordered_set<U>& oracle)const{
  if(oracle.size()!=where_.size()||oracle.size()!=T_-(hole()!=T_))return false;
  std::vector<bool> seen(T_);
  for(S b=0;b<bins_;++b){
   S p=T_;
   for(S i=donor(b);i!=T_;i=get(ram_,next(i))){
    if(i>=T_||seen[i]||!back_[i]||bin(back_[i])!=b||get(ram_,prev(i))!=p)return false;
    auto it=where_.find(back_[i]);if(it==where_.end()||it->second!=i||!oracle.contains(back_[i]))return false;
    seen[i]=true;p=i;
   }
  }
  for(S i=0;i<T_;++i){
   if(i==hole()){if(seen[i]||back_[i]||get(ram_,next(i))!=T_||get(ram_,prev(i))!=T_)return false;}
   else if(!seen[i])return false;
  }
  std::vector<S> words(ram_.words());for(S i=0;i<words.size();++i)words[i]=ram_.read(i);
  for(S i=metadata_words();i<words.size();++i)if(words[i])return false;
  return ram_.verify(words);
 }
};
}
