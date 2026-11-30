#include "hashfrontier/partner_encoded_queue_section4.hpp"
#include <iostream>
#include <random>
#include <string>
using S=std::size_t;using U=std::uint64_t;
static void ck(bool x){if(!x)throw std::runtime_error("paired journal invariant");}
static void rollback_test(){
 hf::PartnerRAMSection3 ram(8,40,7);
 S b=100;ck(ram.write_budgeted(0,1,b));
 auto prior=ram;
 {
  hf::PartnerSparseEdit<true> edit(ram);
  b=0;ck(edit.ram().write_budgeted(0,std::nullopt,b,edit.log()));
  b=100;ck(edit.ram().write_budgeted(1,2,b,edit.log()));
  b=0;ck(!edit.ram().write_budgeted(2,3,b,edit.log()));
  ck(edit.entries()==2);
 }
 ck(ram.same_encoding(prior)&&ram.read(0)==1&&!ram.read(1));
 {
  hf::PartnerSparseEdit<true> edit(ram);
  b=100;ck(edit.ram().write_budgeted(0,2,b,edit.log()));
  b=100;ck(edit.ram().write_budgeted(0,3,b,edit.log()));
 }
 ck(ram.same_encoding(prior));
 {
  hf::PartnerSparseEdit<true> edit(ram);
  b=100;ck(edit.ram().write_budgeted(0,2,b,edit.log()));edit.commit();
 }
 ck(ram.read(0)==2&&!ram.same_encoding(prior));
 std::cout<<"PASS forced partial failure, repeated-slot reverse rollback, RNG restoration, commit\n";
}
static void row(S m,S B,S seed,S budget){
 std::mt19937_64 rng(seed);std::vector<S> ref(m*B/10);for(auto& v:ref)v=rng()%(m/4);
 hf::PartnerImplicitQueueRAM copy(m,B,seed,ref);hf::PartnerJournalQueueRAM journal(m,B,seed,ref);
 ck(copy.verify(ref)&&journal.verify(ref)&&copy.same_encoding(journal));U checks=1;
 for(S j=0;j<300;++j){
  S i=j%3==0?0:rng()%ref.size(),v=rng()%copy.alphabet();
  bool c=copy.write(i,v,budget),l=journal.write(i,v,budget);
  ck(c==l);if(c)ref[i]=v;
  ck(copy.verify(ref)&&journal.verify(ref)&&copy.same_encoding(journal));++checks;
 }
 auto c=copy.stats();auto l=journal.stats();
 ck(c.attempts==l.attempts&&c.accepted==l.accepted&&c.queue_full==l.queue_full&&c.stage_failed==l.stage_failed&&c.pop_failed==l.pop_failed&&c.overwrites==l.overwrites&&c.drained==l.drained&&c.dense_stops==l.dense_stops&&c.dense_samples==l.dense_samples&&c.queue_samples==l.queue_samples&&c.max_dense_samples==l.max_dense_samples&&c.max_pending==l.max_pending);
 ck(c.staging_copies==l.journal_transactions&&l.staging_copies==0&&l.journal_rollbacks==l.stage_failed+l.pop_failed+l.dense_stops);
 ck(l.max_journal_entries<=copy.queue_cells()+1);
 std::cout<<m<<','<<B<<','<<seed<<','<<budget<<','<<c.attempts<<','<<c.accepted<<','<<c.queue_full<<','<<c.stage_failed<<','<<c.pop_failed<<','<<c.drained<<','<<c.dense_stops<<','<<c.dense_samples<<','<<c.queue_samples<<','<<copy.pending()<<','<<c.staging_copies<<','<<l.staging_copies<<','<<l.journal_transactions<<','<<l.journal_entries<<','<<l.max_journal_entries<<','<<l.journal_rollbacks<<','<<checks<<'\n';
}
int main(int argc,char**argv){
 if(argc>1&&std::string(argv[1])=="--test"){rollback_test();row(16,40,1,1);row(16,40,1,100);return 0;}
 std::cout<<"m,B,seed,budget,attempts,accepted,queue_full,stage_failed,pop_failed,drained,dense_stops,dense_samples,queue_samples,pending,copy_full_copies,journal_full_copies,journal_transactions,journal_entries,max_journal_entries,journal_rollbacks,paired_checks\n";
 for(S m:{16u,32u,64u})for(S B:{40u,80u})for(S s=1;s<=3;++s)for(S b:{0u,1u,4u,100u})row(m,B,s,b);
}
