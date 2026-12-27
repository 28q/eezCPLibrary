#include "../daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static bool sub(const S&s,const S&t){Z j=0;for(char c:s)if(j<t.size()&&t[j]==c)++j;return j==t.size();}
static bool prime_ok(const S&s){for(Z p=2;p<=s.size();++p){bool prime=true;for(Z d=2;d<p;++d)if(p%d==0)prime=false;if(prime)for(Z i=p;i<=s.size();i+=p)if(s[i-1]!=s[p-1])return false;}return true;}
static void permutations(){for(int a=0;a<=8;++a)for(int b=0;a+b<=8;++b)for(int c=0;a+b+c<=8;++c){
    S s=S(a,'a')+S(b,'b')+S(c,'c'),w=s;bool can=false;std::map<S,S> ans;do{can|=prime_ok(w);S t="abc";do{if(!sub(w,t)&&!ans.contains(t))ans[t]=w;}while(std::next_permutation(t.begin(),t.end()));}while(std::next_permutation(w.begin(),w.end()));
    auto p=anagram_equal_on_prime_multiples(s);assert(bool(p)==can);if(p){assert(prime_ok(*p));std::sort(p->begin(),p->end());assert(*p==s);}++checks;
    for(auto& [t,best]:ans){assert(least_lowercase_anagram_avoiding_abc_permutation(s,t)==best);++checks;}
}}
static void sorterase(){
    words("abc",5,[](S s){std::set<S> seen{s};std::vector<S> todo{s};for(Z at=0;at<todo.size();++at){auto w=todo[at];auto visit=[&](S z){if(seen.insert(z).second)todo.push_back(z);};
        for(Z i=0;i<w.size();++i){auto z=w;z.erase(i,1);visit(z);for(auto j=i+1;j<w.size();++j){z=w;std::sort(z.begin()+i,z.begin()+j+1);visit(z);}}
    }words("abc",4,[&](S t){assert(can_sort_factors_and_erase_to_word(s,t)==seen.contains(t));++checks;});});
}
static void range_digits(){std::mt19937 g(4040);for(int z=0;z<5400;++z){int n=g()%14,m=g()%6;S s,lo,hi;while(n--)s+=char('0'+g()%3);for(int j=0;j<m;++j){char x=char('0'+g()%3),y=char('0'+g()%3);lo+=std::min(x,y);hi+=std::max(x,y);}
    bool any=false;auto rec=[&](auto&& self,S t)->void{if(t.size()==lo.size()){any|=!sub(s,t);return;}for(char c=lo[t.size()];c<=hi[t.size()];++c)self(self,t+c);};rec(rec,S{});auto got=absent_subsequence_with_digit_ranges(s,lo,hi);assert(bool(got)==any);
    if(got){assert(!sub(s,*got)&&got->size()==lo.size());for(Z j=0;j<lo.size();++j)assert(lo[j]<=(*got)[j]&&(*got)[j]<=hi[j]);}++checks;
}}
static bool alt(const S&s){return std::adjacent_find(s.begin(),s.end())==s.end();}
static void towers(){words("ab",4,[](S a){words("ab",4,[&](S b){using P=std::pair<S,S>;std::set<P>seen;std::vector<P>todo{{a,b}};std::vector<Z>dist{0};std::optional<Z> want;for(Z i=0;i<todo.size();++i){auto [x,y]=todo[i];if(!seen.insert({x,y}).second)continue;if(alt(x)&&alt(y)){want=dist[i];break;}
        auto move=[&](bool rev){auto u=x,v=y;if(rev){u+=v.back();v.pop_back();}else{v+=u.back();u.pop_back();}todo.emplace_back(u,v);dist.push_back(dist[i]+1);};if(!x.empty())move(false);if(!y.empty())move(true);
    }auto p=nearest_alternating_tower_split(a,b);assert(bool(p)==bool(want));if(p){auto w=a+S(b.rbegin(),b.rend());assert(p->moves==*want&&alt(w.substr(0,p->left_size))&&alt(w.substr(p->left_size)));}++checks;});});}
static void mark(){std::mt19937 g(4041);for(int z=0;z<2000;++z){Z m=1+g()%11,k=g()%9;std::vector<Z> a(k);for(auto& i:a)i=g()%m;S best(m,'B');for(unsigned mask=0;mask<(1u<<k);++mask){S w(m,'B');for(Z j=0;j<k;++j)w[(mask>>j&1)?a[j]:m-1-a[j]]='A';best=std::min(best,w);}assert(lexicographically_mark_mirror_pairs(m,a)==best);++checks;}}
static void factors(){words("abc",6,[](S s){std::map<S,unsigned>count;for(Z i=0;i<s.size();++i){++count[s.substr(i,1)];for(Z step=1;i+step<s.size();++step){S w(1,s[i]);for(Z j=i+step;j<s.size();j+=step){w+=s[j];++count[w];}}}
    unsigned best=0;for(const auto& [p,c]:count){(void)p;best=std::max(best,c);}auto x=most_frequent_arithmetic_step_word(s);assert(x.count==best&&count[x.word]==best);++checks;
    std::set<S> gapped;for(unsigned mask=1;mask<(1u<<s.size());++mask){int first=std::countr_zero(mask),last=int(std::bit_width(mask))-1;if(last-first+1==std::popcount(mask))continue;S w;for(Z j=0;j<s.size();++j)if(mask>>j&1)w+=s[j];gapped.insert(w);}
    GappedFactorEmbeddingIndex ix(S(s.size(),'x'));for(Z j=0;j<s.size();++j)ix.set(j,s[j]);for(Z l=0;l<=s.size();++l)for(auto r=l;r<=s.size();++r){auto got=ix.move_endpoint(l,r);assert(bool(got)==gapped.contains(s.substr(l,r-l)));if(got){auto [k,j]=*got;assert(s[k]==s[j]&&((k==l&&j<l)||(k==r-1&&j>=r)));}++checks;}
    std::set<S> good;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r){auto p=s.substr(l,r-l);if(p=="a")continue;std::vector<std::array<bool,2>> dp(s.size()+1);dp[0][0]=true;for(Z i=0;i<s.size();++i)for(int b=0;b<=1;++b)if(dp[i][b]){if(s[i]=='a')dp[i+1][b]=true;if(s.compare(i,p.size(),p)==0)dp[i+p.size()][1]=true;}if(dp.back()[1])good.insert(p);}
    assert(count_repeatable_word_with_neutral_fill(s)==good.size());++checks;
});}
static void syllables(){words("bcax",7,[](S s){std::vector<std::vector<Z>> ways;std::vector<Z> path;auto rec=[&](auto&&self,Z i)->void{if(i==s.size()){ways.push_back(path);return;}for(auto pattern:{"ba","ca","bab","bac","cab","cac"}){S w(pattern);if(s.compare(i,w.size(),w)!=0)continue;path.push_back(i+w.size());self(self,path.back());path.pop_back();}};
    rec(rec,0);auto got=split_cv_cvc_syllables(s,"a","bc");assert(ways.size()<=1&&bool(got)==!ways.empty());if(got)assert(*got==ways.front());++checks;});}
int main(){permutations();sorterase();range_digits();towers();mark();factors();syllables();std::cout<<checks<<" independent checks\n";}
