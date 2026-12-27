#include "../daily/string/IntervalAndInventoryWordRepairs.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static bool pal(S s){return std::equal(s.begin(),s.end(),s.rbegin());}
static void first(){
    words("01",9,[](S s){bool ok=false;for(Z l=0;l<s.size();++l){auto w=s;for(Z r=l;r<s.size();++r){w[r]=w[r]=='0'?'1':'0';ok|=pal(w);}}auto p=nonempty_binary_flip_to_palindrome(s);assert(ok==bool(p));if(p){assert(p->first<p->second&&p->second<=s.size());for(Z i=p->first;i<p->second;++i)s[i]=s[i]=='0'?'1':'0';assert(pal(s));}++checks;});
    words("ab",9,[](S s){Z best=s.size();for(Z l=0;l<=s.size();++l)for(Z r=l;r<=s.size();++r){auto w=s.substr(0,l)+s.substr(r);if(2*Z(std::count(w.begin(),w.end(),'a'))==w.size())best=std::min(best,r-l);}auto [l,r]=shortest_erase_to_balance_two_letters(s);auto w=s.substr(0,l)+s.substr(r);assert(Z(r-l)==best&&2*Z(std::count(w.begin(),w.end(),'a'))==w.size());++checks;});
    for(int a=0;a<=8;++a)for(int b=0;a+b<=8;++b)for(int c=0;a+b+c<=8;++c)for(int d=0;a+b+c+d<=8;++d){std::array<int,4> f{a,b,c,d},last;S w=S(a,'a')+S(b,'b')+S(c,'c')+S(d,'d');int ways=0;do{bool ok=true;last.fill(-1);for(unsigned i=0;i<w.size();++i){int& v=last[w[i]-'a'];if(v>=0&&v!=int(i%2))ok=false;v=int(i%2);}ways+=ok;}while(std::next_permutation(w.begin(),w.end()));assert(count_anagrams_with_single_parity_per_letter(f)==ways);++checks;}
    std::mt19937 g(378);for(int step=0;step<450;++step){int n=1+int(g()%7),mask=(1<<n)-1,initial=g()&mask;std::vector<std::pair<int,int>>is;int m=g()%5;for(int j=0;j<m;++j){int l=g()%(n+1),r=g()%(n+1);is.emplace_back(std::min(l,r),std::max(l,r));}
        auto make=[&](int s){S w;for(int i=0;i<n;++i)w+=char('0'+(s>>i&1));return w;};auto concat=[&](S w){S x;for(auto [l,r]:is)x+=w.substr(l,r-l);return x;};DynamicOrderedIntervalWordMaximum ix(make(initial),is);
        for(int j=0;j<6;++j){int pos=g()%n;if(j){initial^=1<<pos;ix.flip(pos);}S best=concat(make(initial));int dist=0;for(int t=0;t<=mask;++t)if(std::popcount(unsigned(t))==std::popcount(unsigned(initial))){auto z=concat(make(t));int d=std::popcount(unsigned(t^initial))/2;if(z>best||(z==best&&d<dist)){best=z;dist=d;}}assert(ix.swaps()==dist);++checks;}}
    for(int iter=0;iter<900;++iter){std::vector<S>ws(g()%8);for(auto& s:ws){Z n=g()%4;while(n--)s+=char('a'+g()%3);}std::uint64_t count=0;for(Z i=0;i<ws.size();++i)for(Z j=0;j<i;++j){S w=ws[i]+ws[j];std::sort(w.begin(),w.end());bool ok=false;do{ok|=pal(w);}while(!ok&&std::next_permutation(w.begin(),w.end()));count+=ok;}assert(count_pairs_with_palindromic_concatenation_anagrams(ws)==count);++checks;}
}
static void count(){
    for(int n=1;n<=5;++n){std::vector<S> all;words("ab",n,[&](S w){if(int(w.size())==n)all.push_back(w);});for(auto& a:all)for(auto& b:all)if(a!=b){
            std::set<S> both;for(Z i=0;i<=a.size();++i)for(char c:S("ab")){auto v=a.substr(0,i)+c+a.substr(i);for(Z j=0;j<v.size();++j)if(v.substr(0,j)+v.substr(j+1)==b)both.insert(v);}
            auto p=common_single_insertion_completions(a,b);assert(p.size()==both.size()&&std::set<S>(p.begin(),p.end())==both);++checks;}}
    words("ab",7,[&](S s){words("ab",3,[&](S p){if(p.empty())return;auto go=[&](auto&& self,Z i)->int{if(i==s.size())return 1;int sum=self(self,i+1);for(auto r=i+1;r<=s.size();++r)if(s.substr(i,r-i).find(p)!=s.npos)sum+=self(self,r);return sum;};assert(count_disjoint_factor_families_containing_literal(s,p)==go(go,0)-1);++checks;
            std::vector<int>best(s.size()+1);for(unsigned mask=0;mask<(1u<<s.size());++mask){S t;for(unsigned i=0;i<s.size();++i)if(mask>>i&1)t+=s[i];int copies=0;for(Z l=0;l<t.size();){if(t.substr(l,p.size())==p){++copies;l+=p.size();}else ++l;}auto d=s.size()-t.size();best[d]=std::max(best[d],copies);}assert(maximum_nonoverlapping_occurrences_by_exact_deletions(s,p)==best);++checks;});});
    words("012",4,[](S s){using P=std::pair<int,S>;std::vector<std::optional<P>> opt(s.size()+1);auto go=[&](auto&& self,S t,int cost)->void{if(t.size()==s.size()){std::array<int,10> freq{};for(char c:t)++freq[c-'0'];for(int k=0;k<=*std::max_element(freq.begin(),freq.end());++k){P p{cost,t};if(!opt[k]||p<*opt[k])opt[k]=p;}return;}for(char c='0';c<='9';++c){int d=s[t.size()]-c;self(self,t+c,cost+(d<0?-d:d));}};go(go,"",0);
        for(Z k=0;k<=s.size();++k){auto p=least_cost_to_repeat_a_digit(s,k);assert(p&&p->cost==std::uint64_t(opt[k]->first)&&p->word==opt[k]->second);++checks;}});
    words("abc",7,[](S s){std::set<std::pair<Z,Z>> ok;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r){std::set<S>v;for(auto i=l;i<r;++i)for(auto j=i+1;j<=r;++j)v.insert(s.substr(i,j-i));if(v.size()%2==0)ok.emplace(l,r);}auto p=factor_with_even_distinct_substring_count(s);assert(bool(p)==!ok.empty()&&(!p||ok.contains(*p)));++checks;});
}
int main(){first();count();std::cout<<checks<<" independent checks\n";}
