#include "../daily/string/EditorHistoryOperations.hpp"
#include "../daily/string/KeypadDisplayOperations.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;
using S=std::string;using Z=std::size_t;using VS=std::vector<S>;
VS words(unsigned hi,S a){VS v{""},cur{""};while(hi--){VS next;for(auto&s:cur)for(auto c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return v;}
int main(){
 Z checks=0;std::mt19937 rng(494828);
 auto bin=words(3,"ab");
 for(auto&p:bin)for(bool empty:{false,true}){
   std::set<S> level{p};
   for(Z k=0;k<=7;++k){for(auto&q:bin){auto w=exact_end_edit_budget(p,q,k,empty);assert(bool(w)==level.count(q));
       if(w){S s=p.substr(0,p.size()-w->drop);if(w->empty_backspaces)assert(empty&&s.empty());s+=q.substr(q.size()-w->append);
           assert(s==q&&w->drop+w->append+2*w->neutral_pairs+w->empty_backspaces==k);}++checks;}
       std::set<S>next;for(auto&s:level){next.insert(s+"a");next.insert(s+"b");if(!s.empty())next.insert(s.substr(0,s.size()-1));else if(empty)next.insert(s);}
       level=std::move(next);
   }
 }
 for(int rep=0;rep<120;++rep){CopyAppendHistory e("abcd");S s="abcd";std::vector<Z> origins{0,1,2,3};
   for(int st=0;st<35;++st){Z l=rng()%s.size(),len=rng()%(std::min<Z>(s.size()-l,15)+1);bool rev=rng()%2;
      auto t=s.substr(l,len);std::vector<Z>a(origins.begin()+l,origins.begin()+l+len);if(rev){std::reverse(t.begin(),t.end());std::reverse(a.begin(),a.end());}
      e.append(l,l+len,rev);s+=t;origins.insert(origins.end(),a.begin(),a.end());assert(e.size()==s.size());for(Z i=0;i<s.size();++i){assert(e.at(i)==s[i]&&e.origin(i)==origins[i]);++checks;}
   }assert(!e.at(s.size()));
 }
 CopyAppendHistory wide("a");for(unsigned j=0;j<63;++j)wide.append(0,wide.size());assert(wide.size()==(UINT64_C(1)<<63));
 bool bad=false;try{wide.append(0,wide.size());}catch(const std::overflow_error&){bad=true;}assert(bad);
 for(int rep=0;rep<150;++rep){UndoCommandEditor e;VS versions{""};
   for(int st=0;st<120;++st){if(rng()%3){char c=char('a'+rng()%3);e.type(c);versions.push_back(versions.back()+c);}
      else{auto t=rng()%versions.size();auto val=versions[versions.size()-1-t];e.undo(t);versions.push_back(val);}
      const auto&s=versions.back();assert(e.commands()+1==versions.size()&&e.size()==s.size()&&!e.at(s.size()));for(Z i=0;i<s.size();i++){assert(e.at(i)==s[i]);++checks;}
   }
 }
 const VS pool{"","a","b","aa","ab","ba","bbb"};
 for(unsigned mask=0;mask<(1u<<pool.size());mask++){
    std::vector<std::string_view> chosen;for(unsigned i=0;i<pool.size();i++)if(mask>>i&1)chosen.push_back(pool[i]);
    if(!chosen.empty())chosen.push_back(chosen[0]);
    std::sort(chosen.begin(),chosen.end());auto want=chosen;auto w=print_all_words(chosen);
    S s;VS printed;for(auto o:w)if(o.op=='+')s+=o.byte;else if(o.op=='-'){assert(!s.empty());s.pop_back();}else printed.push_back(s);
    std::sort(printed.begin(),printed.end());assert(printed.size()==want.size()&&std::equal(printed.begin(),printed.end(),want.begin()));
    Z best=999;do{Z steps=0;std::string_view last;for(auto x:chosen){Z h=0;while(h<last.size()&&h<x.size()&&x[h]==last[h])++h;steps+=last.size()-h+x.size()-h+1;last=x;}best=std::min(best,steps);}while(std::next_permutation(chosen.begin(),chosen.end()));
    assert(w.size()==best);++checks;
 }
 for(auto&keys:words(7,"ab[]")){S s;Z at=0;for(char c:keys)if(c=='[')at=0;else if(c==']')at=s.size();else{s.insert(at,1,c);++at;}assert(home_end_editor(keys)==s);++checks;}
 for(auto&keys:words(9,"abi")){S s;for(char c:keys)if(c=='i')std::reverse(s.begin(),s.end());else s+=c;assert(reversal_key_editor(keys)==s);++checks;}
 for(auto&p:words(6,"aA"))for(unsigned x=0;x<=3;x++)for(unsigned y=0;y<=3;y++)for(unsigned z=0;z<=3;z++){
   Z best=999;for(unsigned mask=0;mask<(1u<<p.size());++mask){bool caps=false;Z cost=0;for(Z i=0;i<p.size();i++){if(mask>>i&1){cost+=z;caps=!caps;}cost+=(caps==(p[i]=='A'))?x:y;}best=std::min(best,cost);}
   auto w=caps_shift_typing(p,x,y,z);assert(w&&w->cost==best);bool caps=false;Z replay=0;for(Z i=0;i<p.size();i++){if(w->toggled[i]){caps=!caps;replay+=z;}replay+=(caps==(p[i]=='A'))?x:y;}assert(replay==best);++checks;
 }
 assert(caps_shift_typing("a",UINT64_MAX,UINT64_MAX,UINT64_MAX)->cost==UINT64_MAX);
 for(auto&p:words(5,"abc"))for(unsigned k=1;k<=3;k++){
    std::array<char,3> ord{'a','b','c'};Z best=999;do{Z sum=0;for(char c:p){auto j=std::find(ord.begin(),ord.end(),c)-ord.begin();sum+=Z(j)/k+1;}best=std::min(best,sum);}while(std::next_permutation(ord.begin(),ord.end()));
    auto w=best_multitap_layout(p,k);assert(w&&w->presses==best);std::set<std::pair<Z,Z>>used;Z val=0;
    for(auto a:w->bindings){assert(used.emplace(a.key,a.taps).second);val+=a.taps*Z(std::count(p.begin(),p.end(),char(a.byte)));}assert(val==best);++checks;
 }
 for(auto&p:words(8,"27")){Z ways=0;for(unsigned mask=0;mask<(1u<<p.size());mask++){
      if(!p.empty()&&!(mask>>(p.size()-1)&1))continue;
      bool valid=true;Z j=0;for(Z i=0;i<p.size();++i)if(mask>>i&1){auto len=i-j+1;valid=valid&&len<=unsigned(p[i]=='7'?4:3)&&p.substr(j,len)==S(len,p[i]);j=i+1;}ways+=valid;
    }for(auto m:{UINT64_C(1),UINT64_C(7),UINT64_MAX}){assert(multitap_message_count(p,m)==ways%m);++checks;}
 }
 // Independent enumeration spells the digits via named lit segments (no shared mask table).
 const VS names{"abcdef","bc","abdeg","abcdg","bcfg","acdfg","acdefg","abc","abcdefg","abcdfg"};std::array<unsigned,10> masks{};
 for(Z d=0;d<10;d++)for(char c:names[d])masks[d]|=1u<<(c-'a');
 for(int rep=0;rep<550;rep++){unsigned n=unsigned(rep%4);std::vector<std::uint8_t> a(n);for(auto& v:a)v=std::uint8_t(rng()%128);
    std::vector<std::optional<S>> best(7*n+1);auto dfs=[&](auto&& self,Z i,unsigned cost,S s)->void{if(i==n){if(!best[cost]||s>*best[cost])best[cost]=s;return;}
         for(unsigned d=0;d<10;d++)if((a[i]&masks[d])==a[i])self(self,i+1,cost+std::popcount(a[i]^masks[d]),s+char('0'+d));};dfs(dfs,0,0,"");
    for(unsigned k=0;k<=7*n;++k){assert(brighten_seven_segments(a,k)==best[k]);++checks;}
 }
 assert(!best_multitap_layout("x",0)&&!multitap_message_count("0",2)&&!caps_shift_typing("2",1,1,1));
 std::cout<<checks<<" independent comparisons passed\n";
}
