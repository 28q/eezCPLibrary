#include "../daily/string/BracketEditOperations.hpp"
#include "../daily/string/PalindromeEditOperations.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <set>
using namespace eez::daily;
using S=std::string;using Z=std::size_t;using VS=std::vector<S>;
VS words(unsigned hi,S a){VS v{""},cur{""};while(hi--){VS next;for(auto&s:cur)for(auto c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return v;}
bool sub(const S& a,const S& s){Z j=0;for(char c:s)if(j<a.size()&&a[j]==c)j++;return j==a.size();}
bool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}
bool balanced(const S& s){S st;for(auto c:s){if(c=='('||c=='['||c=='{')st+=c;else{
    if(st.empty())return false;
    char a=st.back();st.pop_back();if(!((a=='('&&c==')')||(a=='['&&c==']')||(a=='{'&&c=='}')))return false;
}}return st.empty();}
template<class Edges> std::map<S,Z> graph(S p,Edges edges){std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);
 while(!todo.empty()){auto s=todo.front();todo.pop();for(auto t:edges(s))if(d.emplace(t,d[s]+1).second)todo.push(t);}return d;}
int main(){
 Z checks=0;auto par=words(8,"()");VS valid;
 for(auto&s:par)if(balanced(s))valid.push_back(s);
 for(const auto&p:par){
    auto d=graph(p,[](S s){VS v;for(Z i=1;i<s.size();i++){S t=s;std::swap(t[i-1],t[i]);v.push_back(t);}return v;});
    auto w=balance_bracket_slides(p);Z opt=9999;for(auto&v:valid)if(d.count(v))opt=std::min(opt,d.at(v));
    assert(bool(w)==(opt!=9999));if(w){S t=p;Z sum=0;for(auto [i,j]:w->left_moves){assert(i>j&&t[i]=='(');for(auto h=i;h>j;h--){std::swap(t[h],t[h-1]);++sum;}}
        assert(sum==opt&&w->swaps==opt&&balanced(t));}++checks;
    auto reach=graph(p,[](const S&s){VS v;for(Z i=0;i+1<s.size();i++)if(s.substr(i,2)=="()"){S t=s;t.erase(i,2);v.push_back(t);}return v;});
    for(auto&q:par){auto x=adjacent_bracket_pair_erases(p,q);assert(bool(x)==reach.count(q));if(x){auto t=p;for(auto it=x->rbegin();it!=x->rend();++it){auto [l,r]=*it;assert(balanced(p.substr(l,r-l)));t.erase(l,r-l);}assert(t==q);}++checks;}
 }
 VS type;for(auto&s:words(8,"()[]"))if(balanced(s))type.push_back(s);
 for(auto&p:words(4,"()[]")){Z len=999;for(auto&t:type)if(sub(p,t))len=std::min(len,t.size());auto w=typed_bracket_insertions(p);assert(w&&w->size()==len&&sub(p,*w)&&balanced(*w));++checks;}
 assert(typed_bracket_insertions("}").value()=="{}");
 for(auto&p:words(7,"()*")){
   Z best=999;auto rec=[&](auto&& self,Z i,S t,Z n)->void{if(i==p.size()){if(balanced(t))best=std::min(best,n);return;}
       if(p[i]=='*'){self(self,i+1,t,n);self(self,i+1,t+"(",n+1);self(self,i+1,t+")",n+1);}else self(self,i+1,t+p[i],n);};rec(rec,0,"",0);
   auto w=nullable_bracket_stars(p);assert(bool(w)==(best!=999));if(w){S t;Z n=0;for(Z i=0;i<p.size();i++){if((*w)[i]!='.'){t+=(*w)[i];n+=p[i]=='*';}if(p[i]!='*')assert((*w)[i]==p[i]);}assert(n==best&&balanced(t));}++checks;
 }
 // Enumerate all ordinary balanced words with at most six pairs, then expand EACH closing token.
 VS shapes;for(auto&s:words(12,"()"))if(balanced(s))shapes.push_back(s);
 for(Z k=1;k<=3;k++){VS targets;for(auto&s:shapes){S t;for(auto c:s)t.append(c=='('?1:k,c);targets.push_back(t);}
    for(auto&p:words(6,"()")){Z len=999;for(auto&t:targets)if(sub(p,t))len=std::min(len,t.size());
       auto w=closing_group_insertions(p,k);assert(w);S t;Z j=0;for(Z i=0;i<=p.size();++i){while(j<w->size()&&(*w)[j].before==i){t.append((*w)[j].count,(*w)[j].byte);++j;}if(i<p.size())t+=p[i];}
       assert(j==w->size()&&t.size()==len&&std::find(targets.begin(),targets.end(),t)!=targets.end());++checks;
    }
 }
 for(auto&p:words(7,"abc")){
   Z best=999;for(unsigned m=0;m<(1u<<p.size());++m){S rem,erased;for(Z i=0;i<p.size();++i)((m>>i&1)?erased:rem)+=p[i];
        if(pal(rem)&&(erased.empty()||erased.find_first_not_of(erased[0])==S::npos))best=std::min(best,erased.size());}
   auto x=mono_palindrome_erase(p);assert(bool(x)==(best!=999));if(x){S t;std::set<Z>ix(x->erased.begin(),x->erased.end());assert(ix.size()==best);for(Z i=0;i<p.size();++i){if(!ix.count(i))t+=p[i];else assert(static_cast<unsigned char>(p[i])==x->byte);}assert(pal(t));}++checks;
   Z gap=p.size();for(Z l=0;l<=p.size();++l)for(Z r=l;r<=p.size();++r)if(pal(p.substr(0,l)+p.substr(r)))gap=std::min(gap,r-l);
   auto [l,r]=palindrome_gap_erase(p);assert(gap==r-l&&pal(p.substr(0,l)+p.substr(r)));++checks;
   auto ds=graph(p,[](S s){VS v;for(Z l=0;l<s.size();++l)for(Z r=l+1;r<=s.size();++r)if(pal(s.substr(l,r-l))){auto t=s;t.erase(l,r-l);v.push_back(t);}return v;});assert(palindrome_block_erases(p)==ds.at(""));++checks;
   if(p.size()<=6){
       auto d=graph(p,[](const S& s){VS v;for(char a='a';a<='c';++a)for(char b='a';b<='c';++b){S t=s;std::replace(t.begin(),t.end(),a,b);v.push_back(t);}return v;});Z cost=999;
       for(auto&[q,num]:d)if(pal(q))cost=std::min(cost,num);
       auto w=palindrome_letter_merges(p);auto t=p;for(auto [a,b]:w)std::replace(t.begin(),t.end(),char(a),char(b));assert(pal(t)&&w.size()==cost);++checks;
   }
 }
 auto binary=words(6,"ab");
 for(auto&p:binary){std::vector<Z> best(p.size()+1,999);
   for(auto&q:binary)if(q.size()==p.size()){Z changes=0;for(Z i=0;i<p.size();++i)changes+=p[i]!=q[i];
     for(unsigned mask=0;mask<(1u<<q.size());++mask){if(!q.empty()&&!(mask>>(q.size()-1)&1))continue;
       bool ok=true;Z start=0,k=0;for(Z i=0;i<q.size();++i)if(mask>>i&1){ok=ok&&pal(q.substr(start,i+1-start));start=i+1;++k;}if(ok)best[k]=std::min(best[k],changes);}
   }
   for(Z k=0;k<=p.size();++k){auto w=substitute_palindrome_parts(p,k);assert(bool(w)==(best[k]!=999));if(w){Z cost=0,last=0;for(Z i=0;i<p.size();++i)cost+=p[i]!=w->word[i];
      assert(cost==best[k]&&w->changes==cost&&w->ends.size()==k);for(auto e:w->ends){assert(e>last&&pal(w->word.substr(last,e-last)));last=e;}assert(last==p.size());}++checks;}
 }
 assert(!nullable_bracket_stars("x")&&!typed_bracket_insertions("x")&&!closing_group_insertions("(",0));
 assert(!adjacent_bracket_pair_erases("X",""));S giant(100000,'x');giant+='q';assert(palindrome_gap_erase(giant).second==giant.size());
 std::cout<<checks<<" exhaustive comparisons passed\n";
}
