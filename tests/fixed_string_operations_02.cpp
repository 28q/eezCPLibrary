#include "../daily/string/ConstrainedWordErases.hpp"
#include "../daily/string/FixedWordBuildAndRewrite.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <set>
using namespace eez::daily;
using S=std::string;using Z=std::size_t;using VS=std::vector<S>;
VS words(unsigned hi,S a="ab"){VS v{""},cur{""};while(hi--){VS next;for(auto&s:cur)for(auto c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return v;}
bool sub(S s,S p){Z j=0;for(char c:p)if(j<s.size()&&s[j]==c)j++;return j==s.size();}
S sorted(S s){std::sort(s.begin(),s.end());return s;}
std::map<S,Z> raise_graph(S p) {
    std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);
    while(!todo.empty()){auto s=todo.front();todo.pop();for(char a='a';a<='b';++a)for(char b=a+1;b<='c';++b)
      for(unsigned mask=1;mask<(1u<<s.size());++mask){
        auto t=s;for(Z i=0;i<s.size();++i)if((mask>>i&1)&&s[i]==a)t[i]=b;
        if(d.emplace(t,d[s]+1).second)todo.push(t);
      }}
    return d;
}
int main(){
    Z checks=0;const auto binary=words(5),ternary=words(4,"abc");
    for(auto& p:ternary){
        auto ds=raise_graph(p);
        for(auto&q:ternary)if(p.size()==q.size()){
            auto w=subset_raises(p,q);assert(bool(w)==ds.count(q));if(w){S s=p;
                for(auto x:*w)for(Z i=0;i<s.size();i++)if(static_cast<unsigned char>(s[i])==x.from&&s[i]!=q[i])s[i]=static_cast<char>(x.to);
                assert(s==q && w->size()==ds[q]);
            }++checks;
        }
    }
    for(auto&p:binary)for(auto&q:binary){
        if(p.size()==q.size()){
            auto w=scheduled_letter_shifts(p,q);assert(w);Z cost=0;std::set<Z> slots;
            unsigned need=0;
            for(Z i=0;i<p.size();++i){auto u=(*w)[i];if(p[i]!=q[i])need|=1u<<i;
                if(u){assert(slots.insert(u).second);assert(char('a'+(p[i]-'a'+u)%26)==q[i]);cost=std::max(cost,u);}else assert(p[i]==q[i]);}
            std::vector<bool> alive(1u<<p.size());alive[0]=true;
            Z tic=0;
            while(!alive[need]){
                ++tic;
                auto nxt=alive;
                for(unsigned mask=0; mask<alive.size(); ++mask) {
                    if(!alive[mask]) continue;
                    for(Z i=0; i<p.size(); ++i) {
                        if(!(mask>>i&1) && char('a'+(p[i]-'a'+tic)%26)==q[i])
                            nxt[mask|(1u<<i)]=true;
                    }
                }
                alive.swap(nxt);
                assert(tic<=130);
            }
            assert(tic==cost);++checks;
            auto h=histogram_patch(p,q);assert(h);Z len=p.size();
            for(Z i=0;i<=p.size();++i)for(Z j=i;j<=p.size();++j){auto outside=sorted(p.substr(0,i)+p.substr(j));auto want=sorted(q);if(sub(outside,want))len=std::min(len,j-i);}
            S t=p;t.replace(h->left,h->replacement.size(),h->replacement);assert(sorted(t)==sorted(q)&&len==h->replacement.size());++checks;
        }
        auto e=deque_letter_edits(p,q);S rem=p.substr(e.drop_front,p.size()-e.drop_front-e.drop_back);
        assert(q.substr(0,e.prepend)+rem+q.substr(q.size()-e.append)==q);
        Z best=0;for(Z i=0;i<=p.size();++i)for(Z j=i;j<=p.size();++j)if(q.find(p.substr(i,j-i))!=S::npos)best=std::max(best,j-i);
        assert(e.moves()==p.size()+q.size()-2*best);++checks;
        auto f=break_literal_subsequence(p,q);if(q.empty())assert(!f);else {
            Z bestd=p.size();for(unsigned m=0;m<(1u<<p.size());m++){S t;for(Z i=0;i<p.size();i++)if(m>>i&1)t+=p[i];if(!sub(q,t))bestd=std::min(bestd,p.size()-t.size());}assert(f==bestd);
        }++checks;
    }
    for(auto&p:binary){
        std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);
        while(!todo.empty()){auto s=todo.front();todo.pop();for(S t:VS{s+"a",s+"b",s+s})if(t.size()<=5&&d.emplace(t,d[s]+1).second)todo.push(t);}
        for(auto&q:binary){auto w=whole_echo_build(p,q);assert(bool(w)==d.count(q));if(w){S t=p;for(auto m:*w){if(m.op=='*')t+=S(t);else t+=m.byte;}assert(t==q&&w->size()==d[q]);}++checks;}
    }
    std::set<S> good;
    for(auto&p:words(6,"abc")){
        S ord=sorted(p);ord.erase(std::unique(ord.begin(),ord.end()),ord.end());do{
          S s=p,log;for(auto c:ord){log+=s;s.erase(std::remove(s.begin(),s.end(),c),s.end());}
          good.insert(log);auto v=reconstruct_elimination_log(log);assert(v&&v->initial==p&&v->order==ord);++checks;
        }while(std::next_permutation(ord.begin(),ord.end()));
    }
    for(auto&log:words(6,"abc")){auto v=reconstruct_elimination_log(log);assert(bool(v)==good.count(log));++checks;}
    for(auto&p:words(6,"abc")){
        auto [l,r]=equal_end_peel(p);std::set<S> seen{p};std::queue<S>todo;todo.push(p);Z len=p.size();
        while(!todo.empty()){auto s=todo.front();todo.pop();len=std::min(len,s.size());
            for(Z a=1;a<s.size();a++)for(Z b=1;a+b<=s.size();b++) if(s.substr(0,a)==S(a,s[0])&&s.substr(s.size()-b)==S(b,s[0])){
                auto t=s.substr(a,s.size()-a-b);if(seen.insert(t).second)todo.push(t);}
        }assert(seen.count(p.substr(l,r-l))&&r-l==len);++checks;
        seen={p};todo.push(p);while(!todo.empty()){auto s=todo.front();todo.pop();for(Z i=0;i<s.size();i++)for(Z j=i+1;j<s.size();j++)if(s[i]!=s[j]){
            auto t=s;t.erase(j,1);t.erase(i,1);if(seen.insert(t).second)todo.push(t);
        }}
        for(auto&q:ternary){auto w=erase_unlike_pairs(p,q);assert(bool(w)==seen.count(q));if(w){
            std::vector<bool> dead(p.size());for(auto [i,j]:*w){assert(i!=j&&p[i]!=p[j]&&!dead[i]&&!dead[j]);dead[i]=dead[j]=true;}
            S t;for(Z i=0;i<p.size();i++)if(!dead[i])t+=p[i];assert(t==q);}++checks;}
    }
    for(auto&p:words(8,"ab*")){
        std::set<S> finals;
        auto go=[&](auto&& self,S s)->void{
            auto i=s.find('*');if(i==S::npos){finals.insert(s);return;}if(!i)return;
            auto c=*std::min_element(s.begin(),s.begin()+i);for(Z j=0;j<i;j++)if(s[j]==c){auto t=s;t.erase(i,1);t.erase(j,1);self(self,t);}
        };go(go,p);auto w=star_erase_minimum(p);assert(bool(w)==!finals.empty());if(w){assert(w->word==*finals.begin());
           std::vector<bool> dead(p.size());Z h=0;for(Z i=0;i<p.size();i++)if(p[i]=='*'){unsigned char low=255;for(Z j=0;j<i;j++)if(!dead[j])low=std::min(low,static_cast<unsigned char>(p[j]));auto pos=w->erased.at(h++);assert(pos<i&&!dead[pos]&&static_cast<unsigned char>(p[pos])==low);dead[pos]=dead[i]=true;}}
        ++checks;
    }
    assert(!subset_raises("z","a")&&!scheduled_letter_shifts("A","B")&&!histogram_patch("","a"));
    assert(whole_echo_build("a",S(1u<<17,'a'))->size()==17);
    assert(reconstruct_elimination_log(S(200000,'a'))->initial.size()==200000);
    std::cout<<checks<<" independent comparisons passed\n";
}
