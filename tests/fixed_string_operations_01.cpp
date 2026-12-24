#include "../daily/string/RunStretchPlan.hpp"
#include "../daily/string/OptionalBackspaceKeys.hpp"
#include "../daily/string/CaseAbbreviationPlan.hpp"
#include "../daily/string/TandemPrefixDeletionPlan.hpp"
#include "../daily/string/ChunkQueueRefill.hpp"
#include "../daily/string/MinimumBlockErases.hpp"
#include "../daily/string/SubsequenceGapRepair.hpp"
#include "../daily/string/OrderedDeletionSubsequence.hpp"
#include "../daily/string/EqualChunkNormalForm.hpp"
#include "../daily/string/LeftmostWordCancellation.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>

using namespace eez::daily;
using S=std::string;
using Z=std::size_t;
using VS=std::vector<S>;
std::vector<S> words(int hi, S alpha="ab"){
    VS out{""};
    for(int n=0;n<hi;n++) { VS add; for(const auto& s:out) if(s.size()==static_cast<Z>(n)) for(char c:alpha) add.push_back(s+c); out.insert(out.end(),add.begin(),add.end());}
    return out;
}
bool sub(const S& q,const S& p){Z i=0;for(auto c:p) if(i<q.size() && q[i]==c)++i;return i==q.size();}
std::map<S,Z> intervals(const S& p){
    std::map<S,Z> d{{p,0}}; std::queue<S> todo;todo.push(p);
    while(!todo.empty()) {auto s=todo.front();todo.pop(); for(Z i=0;i<s.size();i++)for(Z j=i+1;j<=s.size();j++){
        auto t=s.substr(0,i)+s.substr(j);if(!d.count(t)) {d[t]=d.at(s)+1;todo.push(t);}
    }}return d;
}
int main(){
  Z comparisons=0;const auto small=words(6);
  for(auto& p:small){
    auto cuts=intervals(p);
    std::map<S,Z> keys;
    for(unsigned mask=0;mask<(1u<<p.size());mask++){
       S t;Z b=0;for(Z i=0;i<p.size();i++){if(mask&(1u<<i)){++b;if(!t.empty())t.pop_back();}else t+=p[i];}
       if(!keys.count(t)||b<keys[t])keys[t]=b;
    }
    for(auto& q:small){
       auto v=minimum_block_erases(p,q);assert(bool(v)==cuts.count(q));if(v)assert(*v==cuts[q]);++comparisons;
       auto k=optional_backspace_keys(p,q);assert(bool(k)==keys.count(q));if(k){
          S t;Z b=0;assert(k->size()==p.size());for(Z i=0;i<k->size();i++){if((*k)[i]=='T')t+=p[i];else{assert((*k)[i]=='B');if(!t.empty())t.pop_back();++b;}}
          assert(t==q&&keys[q]==b);
       }++comparisons;
       auto gap=subsequence_gap_repair(p,q);std::pair<Z,Z> best{0,q.size()};
       for(Z i=0;i<=q.size();i++)for(Z j=i;j<=q.size();j++)
          if(j-i<best.second-best.first && sub(q.substr(0,i)+q.substr(j),p))best={i,j};
       assert(best==gap);++comparisons;
       auto w=tandem_prefix_deletion_plan(p,q);std::set<Z> ds;
       auto dfs=[&](auto&& self,S s,Z n)->void{
           if(s==q) ds.insert(n);
           for(Z k=1;2*k<=s.size();k++)if(s.substr(0,k)==s.substr(k,k))self(self,s.substr(k),n+1);
       };dfs(dfs,p,0);
       assert(bool(w)==!ds.empty());if(w){assert(w->shortest.size()==*ds.begin()&&w->longest.size()==*ds.rbegin());
          for(const auto& moves:{w->shortest,w->longest}){S s=p;for(auto d:moves){assert(d&&2*d<=s.size()&&s.substr(0,d)==s.substr(d,d));s.erase(0,d);}assert(s==q);}
       }++comparisons;
    }
    for(Z k=0;k<=4;k++){
       std::set<S> seen{p};std::queue<S> todo;todo.push(p);
       while(!todo.empty()){auto s=todo.front();todo.pop();if(s.size()>=6)continue;
         for(Z i=0;i<s.size();++i){Z a=i,b=i+1;while(a&&s[a-1]==s[i])--a;while(b<s.size()&&s[b]==s[i])++b;
          if(b-a<k)continue;
          S t=s;t.insert(i,1,s[i]);if(seen.insert(t).second)todo.push(t);
         }}
       for(auto& q:small){auto w=run_stretch_plan(p,q,k);assert(bool(w)==seen.count(q));if(w){S t=p;for(auto it=w->rbegin();it!=w->rend();++it)t.insert(it->original_index,it->copies,p[it->original_index]);assert(t==q);}++comparisons;}
    }
    for(Z k=1;k<=4;k++){
       std::set<S> seen{p},ends;std::queue<S> todo;todo.push(p);
       while(!todo.empty()){
         auto s=todo.front();todo.pop();bool done=true;
         for(Z i=0;i+k<=s.size();++i)if(s.substr(i,k)==S(k,s[i])){
            auto t=s;t.erase(i,k);done=false;if(seen.insert(t).second)todo.push(t);}
         if(done)ends.insert(s);
       }assert(ends.size()==1&&equal_chunk_normal_form(p,k)==*ends.begin());++comparisons;
    }
    for(auto& pat:words(3))if(!pat.empty()){
      S t=p;Z k=0;for(;;){auto i=t.find(pat);if(i==S::npos)break;t.erase(i,pat.size());++k;}
      auto w=leftmost_word_cancellation(p,pat);assert(w.remaining==t&&w.deletions==k);++comparisons;
    }
    if(p.size()<=5 && !p.empty())for(Z k=1;k<=p.size();++k){
      VS append;for(S a:words(static_cast<int>(k)))if(a.size()==k)append.push_back(a);
      std::map<S,Z> d;std::queue<S> todo;for(const auto& a:append){auto t=p.substr(k)+a;if(d.emplace(t,1).second)todo.push(t);}
      while(!todo.empty()){auto s=todo.front();todo.pop();for(auto& a:append){auto t=s.substr(k)+a;if(d.emplace(t,d.at(s)+1).second)todo.push(t);}}
      for(const auto& [q,dist]:d){assert(chunk_queue_refill(p,q,k,true)==dist);assert(chunk_queue_refill(p,q,k)==(p==q?0:dist));comparisons+=2;}
    }
    if(p.size()<=4) {
      std::vector<Z> order(p.size());std::iota(order.begin(),order.end(),Z{0});
      do{for(Z r=0;r<=order.size();++r)for(const auto& q:words(3)){
        auto w=ordered_deletion_subsequence(p,q,std::span<const Z>(order).first(r));
        assert(bool(w)==sub(q,p));if(w){Z last=0;
          for(Z h=0;h<=r;h++){S t;for(Z i=0;i<p.size();i++) if(std::find(order.begin(),order.begin()+h,i)==order.begin()+h)t+=p[i];if(sub(q,t))last=h;}
          assert(w->cuts==last);S t;for(auto i:w->kept){assert(std::find(order.begin(),order.begin()+last,i)==order.begin()+last);t+=p.at(i);}assert(std::is_sorted(w->kept.begin(),w->kept.end())&&std::adjacent_find(w->kept.begin(),w->kept.end())==w->kept.end()&&t==q);
        }++comparisons;
      }}while(std::next_permutation(order.begin(),order.end()));
    }
  }
  for(auto& p:words(5,"abAB")){
    std::set<S> finals{""};
    for(auto c:p){std::set<S> next;for(auto&s:finals){if(c=='a'||c=='b'){next.insert(s);next.insert(s+char(c-'a'+'A'));}else next.insert(s+c);}finals=std::move(next);}
    for(auto& q:words(4,"AB")){auto w=case_abbreviation_plan(p,q);assert(bool(w)==finals.count(q));if(w){S t;for(Z i=0;i<p.size();++i){auto a=(*w)[i];if(a=='^'){assert(p[i]=='a'||p[i]=='b');t+=char(p[i]-'a'+'A');}else if(a=='='){assert(p[i]=='A'||p[i]=='B');t+=p[i];}else assert(a=='-'&&(p[i]=='a'||p[i]=='b'));}assert(t==q);}++comparisons;}
  }
  assert(!case_abbreviation_plan("123","") && !case_abbreviation_plan("a","a"));
  assert(!ordered_deletion_subsequence("a","",std::array<Z,2>{0,0}));
  assert(!ordered_deletion_subsequence("a","",std::array<Z,1>{1}));
  assert(!chunk_queue_refill("","",0) && !chunk_queue_refill("a","a",2));
  bool e=false;try{(void)minimum_block_erases("aa","a",1);}catch(const std::length_error&){e=true;}assert(e);
  e=false;try{(void)case_abbreviation_plan("a","A",1);}catch(const std::length_error&){e=true;}assert(e);
  e=false;try{(void)tandem_prefix_deletion_plan("aa","a",1);}catch(const std::length_error&){e=true;}assert(e);
  e=false;try{(void)leftmost_word_cancellation("abc","");}catch(const std::invalid_argument&){e=true;}assert(e);
  e=false;try{(void)equal_chunk_normal_form("abc",0);}catch(const std::invalid_argument&){e=true;}assert(e);
  S large(200000,'a');assert(equal_chunk_normal_form(large,1000).empty());
  assert(leftmost_word_cancellation(large+"b",S(999,'a')+"b").remaining.size()==199001);
  assert(chunk_queue_refill(large,large,493,true)==1);
  assert(subsequence_gap_repair(large,large+"b").first==large.size());
  std::cout<<comparisons<<" independent input comparisons passed\n";
}
