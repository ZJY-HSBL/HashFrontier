#pragma once
// Figure 5 conditional fixed-key retrieval integration; NOT DMPP06.
#include "hashfrontier/partner_encoded_queue_section4.hpp"
namespace hf {
class PartnerFigure5Fixture {
 using S=std::size_t;using U=std::uint64_t;
 struct Ref {S word,group;};
 S B_,digits_,reserved_=0;
 PartnerJournalQueueRAM ram_;
 std::unordered_map<U,Ref> addresses_;
 mutable bool in_query_=false;
 mutable U queries_=0;
 S independent_read(S word)const{
  // A query can read basic RAM, but may never reenter retrieval.
  if(in_query_)throw std::logic_error("cyclic retrieval");
  in_query_=true;
  auto& d=ram_.fixture_group(0);auto& s=ram_.fixture_group(1);
  d.guard_reads(true);s.guard_reads(true);
  try{
   S v=ram_.read(word);d.guard_reads(false);s.guard_reads(false);in_query_=false;return v;
  }catch(...){d.guard_reads(false);s.guard_reads(false);in_query_=false;throw;}
 }
 std::optional<S> retrieve(U key,S g)const{
  auto it=addresses_.find(key);if(it==addresses_.end()||it->second.group!=g)return {};
  ++queries_;S offset=0;
  for(S j=digits_;j>0;--j)offset=offset*ram_.alphabet()+independent_read(it->second.word+j-1);
  if(offset>=B_)throw std::logic_error("bad encoded offset");
  return ram_.fixture_group(g).fixture_bin(key)*B_+offset;
 }
public:
 PartnerFigure5Fixture(S m,S B,U seed):B_(B),digits_(1),ram_(m,B,seed,std::vector<S>(m*B/10),true){
  for(S x=B-1;x>=ram_.alphabet();x/=ram_.alphabet())++digits_;
  // Reserve at most half of the advanced words, equal coverage per group,
  // evenly distributed over logical slots. Address selection is diagnostic.
  S per=ram_.words()/(4*digits_);
  if(!per)throw std::invalid_argument("fixture too small");
  for(S g=0;g<2;++g){
   auto keys=ram_.fixture_group(g).fixture_keys();
   for(S j=0;j<per;++j){
    auto [key,slot]=keys[j*keys.size()/per];
    if(!addresses_.emplace(key,Ref{reserved_,g}).second)throw std::logic_error("cross-group key collision");
    S value=slot%B_;
    for(S k=0;k<digits_;++k){if(!ram_.write(reserved_++,value%ram_.alphabet()))throw std::runtime_error("metadata initialization");value/=ram_.alphabet();}
   }
  }
  if(ram_.pending())throw std::runtime_error("metadata initialization backlog");
  for(S g=0;g<2;++g)ram_.fixture_group(g).set_retrieval([this,g](U key){return retrieve(key,g);});
 }
 PartnerFigure5Fixture(const PartnerFigure5Fixture&)=delete;
 PartnerFigure5Fixture& operator=(const PartnerFigure5Fixture&)=delete;
 S words()const{return ram_.words();}
 S alphabet()const{return ram_.alphabet();}
 S reserved()const{return reserved_;}
 S encoded_keys()const{return addresses_.size();}
 S total_keys()const{return ram_.fixture_group(0).size()+ram_.fixture_group(1).size();}
 U queries()const{return queries_;}
 U hits()const{return ram_.fixture_group(0).encoded_hits()+ram_.fixture_group(1).encoded_hits();}
 U fallback()const{return ram_.fixture_group(0).fallback_calls()+ram_.fixture_group(1).fallback_calls();}
 U calls()const{return ram_.fixture_group(0).retrieval_calls()+ram_.fixture_group(1).retrieval_calls();}
 bool write(S i,S v,S budget){if(i<reserved_)throw std::invalid_argument("metadata immutable");return ram_.write(i,v,budget);}
 S read(S i)const{return independent_read(i);}
 S pending()const{return ram_.pending();}
 bool verify(const std::vector<S>& ref)const{
  if(!ram_.verify(ref))return false;
  for(S g=0;g<2;++g){
   auto& group=ram_.fixture_group(g);
   for(auto [key,slot]:group.fixture_keys()){
    if(group.fixture_bin(key)!=slot/B_||group.find_partner(key)!=slot)return false;
   }
  }
  return true;
 }
};
}
