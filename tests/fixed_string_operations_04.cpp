#include "../daily/string/KeyboardSpellingOperations.hpp"
#include "../daily/string/LiteralExpansionOperations.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
using namespace eez::daily;
using S=std::string;using Z=std::size_t;using VS=std::vector<S>;
VS words(unsigned hi,S a){VS v{""},cur{""};while(hi--){VS next;for(auto&s:cur)for(auto c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return v;}
bool sub(const S&a,const S&b){Z j=0;for(auto c:b)if(j<a.size()&&a[j]==c)++j;return j==a.size();}
std::optional<Z> opt(Z x){return x==999?std::nullopt:std::optional<Z>{x};}
int main(){
 Z checks=0;auto bin=words(5,"ab");
 for(auto&p:bin)for(auto&q:bin){
    for(int first=-1;first<=1;++first){
        Z best=q.empty()?0:999;
        auto dfs=[&](auto&& self,int i,Z j,int dir,Z change)->void{
            if(j==q.size()){best=std::min(best,change);return;}
            for(int v:{-1,1}){int k=i+v;if(k<0 || k>=int(p.size()) || (j==1&&first&&first!=v) || p[k]!=q[j])continue;self(self,k,j+1,v,change+(dir&&v!=dir));}
        };
        if(!q.empty())for(int i=0;i<int(p.size());i++)if(p[i]==q[0])dfs(dfs,i,1,0,0);
        assert(spelling_walk_turns(p,q,first)==opt(best));++checks;
    }
    Z min_dial=999;auto dial=[&](auto&& self,Z i,Z j,Z cost)->void{
        if(j==q.size()){min_dial=std::min(min_dial,cost);return;}
        for(Z t=0;t<p.size();t++)if(p[t]==q[j]){auto d=std::max(t,i)-std::min(t,i);self(self,t,j+1,cost+std::min(d,p.size()-d)+1);}
    };dial(dial,0,0,0);assert(ring_dial_spelling(p,q)==opt(min_dial));++checks;
    S rev(p.rbegin(),p.rend());std::vector<Z>d(q.size()+1,999);d[0]=0;
    for(Z i=0;i<q.size();i++)for(Z j=i+1;j<=q.size();j++){S t=q.substr(i,j-i);if(sub(t,p)||sub(t,rev))d[j]=std::min(d[j],d[i]+1);}
    auto w=bidirectional_spelling_passes(p,q);assert(bool(w)==(d.back()!=999));if(w){assert(w->size()==d.back());Z l=0;for(auto pass:*w){assert(l<pass.end&&sub(q.substr(l,pass.end-l),pass.backwards?rev:p));l=pass.end;}assert(l==q.size());}++checks;
 }
 const std::array<std::string_view,6> all{"a","b","aa","bb","ab","bbb"};
 for(unsigned m=0;m<64;m++){std::vector<std::string_view> stickers;for(unsigned i=0;i<6;i++)if(m>>i&1)stickers.push_back(all[i]);
    for(auto&q:bin){Z a=std::count(q.begin(),q.end(),'a'),b=q.size()-a;std::map<std::pair<Z,Z>,Z>d{{{0,0},0}};std::queue<std::pair<Z,Z>>todo;todo.push({0,0});
       while(!todo.empty()){auto u=todo.front();todo.pop();for(auto s:stickers){Z x=std::count(s.begin(),s.end(),'a');std::pair<Z,Z> v{std::min(a,u.first+x),std::min(b,u.second+s.size()-x)};if(d.emplace(v,d.at(u)+1).second)todo.push(v);}}
       auto w=sticker_spelling(stickers,q);auto it=d.find({a,b});assert(bool(w)==(it!=d.end()));if(w){assert(w->size()==it->second);S t;for(auto i:*w)t+=stickers.at(i);assert(Z(std::count(t.begin(),t.end(),'a'))>=a&&Z(std::count(t.begin(),t.end(),'b'))>=b);}++checks;
    }
 }
 for(auto&q:words(5,"AFG"))for(unsigned width=1;width<=9;width++){
   Z best=999;for(unsigned mask=0;mask<(1u<<q.size());++mask){int pos[2]={-1,-1};Z sum=0;for(Z j=0;j<q.size();++j){int& u=pos[(mask>>j)&1];int v=q[j]-'A';if(u>=0)sum+=std::abs(u/int(width)-v/int(width))+std::abs(u%int(width)-v%int(width));u=v;}best=std::min(best,sum);}
   assert(two_finger_spelling(q,width)==best);++checks;
 }
 auto rle=[](S s){Z len=0;for(Z i=0;i<s.size();){Z j=i+1;while(j<s.size()&&s[j]==s[i])++j;len+=1+(j-i>1?std::to_string(j-i).size():0);i=j;}return len;};
 for(auto&s:words(8,"ab")){for(Z k=0;k<=s.size();++k){Z best=s.size();for(unsigned mask=0;mask<(1u<<s.size());++mask){S t;for(Z i=0;i<s.size();i++)if(mask>>i&1)t+=s[i];if(s.size()-t.size()<=k)best=std::min(best,rle(t));}assert(shortest_rle_after_deletions(s,k)==best);++checks;}}
 assert(shortest_rle_after_deletions(S(10,'a'),1)==2&&shortest_rle_after_deletions(S(100,'a'),1)==3);
 std::map<S,Z> memo;auto boxes=[&](auto&& self,const S& s)->Z{if(auto it=memo.find(s);it!=memo.end())return it->second;Z best=0;
    for(Z l=0;l<s.size();l++)for(Z r=l;r<s.size()&&s[r]==s[l];r++){auto len=r+1-l;best=std::max(best,len*len+self(self,s.substr(0,l)+s.substr(r+1)));}
    return memo[s]=best;};
 for(auto&s:words(7,"abc")){assert(square_run_removal_score(s)==boxes(boxes,s));++checks;}
 auto expansions=[](const S&s){std::set<S>out;auto go=[&](auto&& self,Z i,S t)->void{
      if(i==s.size()){out.insert(t);return;}
      if(s[i]=='a'||s[i]=='b'){self(self,i+1,t+s[i]);return;}
      int num=0;for(Z j=i;j<s.size()&&s[j]>='1'&&s[j]<='2';++j){num=num*10+s[j]-'0';self(self,j+1,t+S(num,'?'));}
    };go(go,0,"");return out;};
 std::map<S,std::set<S>> ex;for(auto&s:words(3,"ab12"))ex.emplace(s,expansions(s));
 for(auto& [a,x]:ex)for(auto& [b,y]:ex){bool ok=false;for(auto& u:x)for(auto& v:y)if(u.size()==v.size()){
      bool match=true;for(Z i=0;i<u.size();++i)if(u[i]!='?'&&v[i]!='?'&&u[i]!=v[i])match=false;
      ok=ok||match;
    }assert(abbreviated_words_intersect(a,b)==ok);++checks;}
 for(auto&s:words(3,"ABC")){TernaryExpansionWord op(s);auto brute=s;for(unsigned t=0;t<=6;t++){
    for(Z i=0;i<brute.size();++i){assert(op.at(t,i)==brute[i]);++checks;}assert(!op.at(t,brute.size()));
    S next;for(char c:brute){next.push_back('A'+(c-'A'+1)%3);next.push_back('A'+(c-'A'+2)%3);}brute=next;
 }}
 assert(TernaryExpansionWord("A").at(UINT64_MAX,UINT64_MAX)=='B');
 for(auto&w:words(3,"ab"))if(!w.empty()){
   std::set<S>seen{""};std::queue<S>todo;todo.push("");while(!todo.empty()){auto s=todo.front();todo.pop();if(s.size()+w.size()>8)continue;for(Z i=0;i<=s.size();++i){auto t=s.substr(0,i)+w+s.substr(i);if(seen.insert(t).second)todo.push(t);}}
   for(auto&s:words(8,"ab")){assert(nested_literal_insertions(s,w)==bool(seen.count(s)));++checks;}
 }
 bool fail=false;try{(void)abbreviated_words_intersect("1111","a");}catch(const std::invalid_argument&){fail=true;}assert(fail);
 fail=false;try{(void)nested_literal_insertions("abab","ab",2);}catch(const std::length_error&){fail=true;}assert(fail);
 assert(!two_finger_spelling("abc"));assert(!ring_dial_spelling("","a"));assert(ring_dial_spelling("abc","")==0);
 std::cout<<checks<<" independent comparisons passed\n";
}
