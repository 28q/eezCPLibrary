#include "../daily/string/BinaryWordBudgetsAndAssemblies.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using U=std::uint64_t;using Z=std::size_t;static Z checked;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S& w){return std::equal(w.begin(),w.end(),w.rbegin());}
static U collisions(const S& s){U p=0;for(Z i=1;i<s.size();++i)for(Z j=1;j<i;++j)p+=s[i]==s[j]&&s[i-1]==s[j-1];return p;}
static U penalty(const S& s,U a,U b){U out=0;for(Z i=0;i<s.size();++i)for(Z j=0;j<i;++j)if(s[i]!=s[j])out+=s[j]=='0'?a:b;return out;}
static U adj(const S& s){U out=0;for(Z i=1;i<s.size();++i)out+=10*(s[i-1]-'0')+(s[i]-'0');return out;}
static void small(){for(int k=1;k<=3;++k){Z n=8;std::vector<U> best(n+1,~U{});words(S("abc").substr(0,k),int(n),[&](S s){best[s.size()]=std::min(best[s.size()],collisions(s));});for(Z i=0;i<=n;++i){
            auto ans=minimize_equal_adjacent_bigram_collisions(i,k);assert(ans.size()==i&&ans.find_first_not_of(S("abc").substr(0,k))==S::npos&&collisions(ans)==best[i]);++checked;}}
    words("01?",6,[](S s){for(auto [a,b]:std::vector<std::pair<unsigned,unsigned>>{{0,0},{0,4},{7,2},{2,4},{3,3}}){U best=~U{};auto go=[&](auto&&self,S t)->void{auto i=t.find('?');
            if(i==t.npos){best=std::min(best,penalty(t,a,b));return;}t[i]='0';self(self,t);t[i]='1';self(self,t);};go(go,s);auto [cost,w]=fill_binary_holes_minimizing_pair_penalties(s,a,b);
            assert(cost==best&&penalty(w,a,b)==best&&w.find('?')==w.npos);for(Z i=0;i<s.size();++i)assert(s[i]=='?'||s[i]==w[i]);++checked;}});
    std::mt19937 g(3001);for(int z=0;z<3500;++z){std::vector<S> a(g()%9);for(auto& w:a){Z n=1+g()%3;for(Z i=0;i<n;++i)w+=char('a'+g()%3);}bool yes=false;
        for(unsigned m=1;m<(1u<<a.size());++m){S w;for(Z i=0;i<a.size();++i)if(m&(1u<<i))w+=a[i];yes|=pal(w);}auto plan=palindrome_from_ordered_short_pieces(a);assert(bool(plan)==yes);
        if(plan){S w;std::optional<Z> last;for(auto i:*plan){assert(!last||*last<i);last=i;w+=a.at(i);}assert(!w.empty()&&pal(w));}++checked;}
    words("01",7,[](S s){std::map<S,int> dist{{s,0}};std::vector<S> q{s};for(Z p=0;p<q.size();++p){auto v=q[p];for(Z i=1;i<v.size();++i){std::swap(v[i-1],v[i]);if(dist.try_emplace(v,dist.at(q[p])+1).second)q.push_back(v);std::swap(v[i-1],v[i]);}}
        for(U k=0;k<=8;++k){U best=~U{};for(auto& [w,d]:dist)if(U(d)<=k)best=std::min(best,adj(w));auto p=minimize_adjacent_binary_decimal_sum(s,k);assert(p.sum==best&&p.used==U(dist.at(p.word))&&p.used<=k&&adj(p.word)==best);++checked;}
        if(!s.empty()){std::set<S> cur{s};for(U k=0;k<=5;++k){auto p=lex_greatest_after_all_but_one_bit_flips(s,k);assert(p.word==*cur.rbegin());U sum=0;for(Z i=0;i<s.size();++i){sum+=p.except.at(i);assert((s[i]!=p.word[i])==bool((k-p.except[i])%2));}assert(sum==k);++checked;
                std::set<S> next;for(auto w:cur)for(Z j=0;j<w.size();++j){auto v=w;for(Z i=0;i<v.size();++i)if(i!=j)v[i]=v[i]=='0'?'1':'0';next.insert(v);}cur=std::move(next);}}
        auto mask=bit_flip_cardinalities_for_palindrome(s);std::vector<bool> want(s.size()+1);for(unsigned m=0;m<(1u<<s.size());++m){auto w=s;Z num=0;for(Z i=0;i<w.size();++i)if(m&(1u<<i)){w[i]=w[i]=='0'?'1':'0';++num;}if(pal(w))want[num]=true;}assert(mask==want);++checked;});
    auto flat=[](const S& s){std::map<char,int> f;for(char c:s)++f[c];for(auto p:f)if(p.second!=f.begin()->second)return false;return true;};for(int n=1;n<=5;++n){std::vector<S> candidates;words("abcde",n,[&](S s){if(int(s.size())==n&&flat(s))candidates.push_back(s);});
        words("abc",n,[&](S s){if(int(s.size())!=n)return;Z best=n;auto distance=[](auto& x,auto& y){Z d=0;for(Z i=0;i<x.size();++i)d+=x[i]!=y[i];return d;};for(auto& v:candidates)best=std::min(best,distance(s,v));auto [v,w]=replace_to_equal_positive_letter_counts(s);assert(flat(w)&&w.size()==s.size()&&v==best&&distance(s,w)==v);++checked;});}
    for(int z=0;z<2000;++z){int k=2+g()%5;std::vector<S> w(g()%14);for(auto& s:w){Z l=g()%15;for(Z i=0;i<l;++i)s+=char('a'+g()%k);}U count=0;for(Z i=0;i<w.size();++i)for(Z j=0;j<i;++j){
            std::vector<int> f(k);for(char c:w[i]+w[j])++f[c-'a'];count+=std::count(f.begin(),f.end(),0)==1&&std::all_of(f.begin(),f.end(),[](int x){return x==0||x%2;});}
        assert(count_word_pairs_missing_one_with_odd_counts(w,k)==count);++checked;}
    words("abc",8,[](S s){U want=0;for(Z i=0;i<s.size();++i)for(Z j=i+1;j<=s.size();++j){auto w=s.substr(i,j-i);std::set<char> a(w.begin(),w.end());bool ok=true;for(char c:a)if(Z(std::count(w.begin(),w.end(),c))>a.size())ok=false;want+=ok;}assert(count_factors_with_no_frequency_above_diversity(s)==want);++checked;});
    std::vector<int> special;for(int i=1;i<=1000000;++i){auto s=std::to_string(i);if(!pal(s))continue;bool ok=true;for(char c:s)ok&=std::count(s.begin(),s.end(),c)==c-'0';if(ok)special.push_back(i);}
    for(int z=0;z<800;++z){int lo=int(g()%special.back());auto hi=*std::upper_bound(special.begin(),special.end(),lo);assert(next_palindromic_decimal_with_self_counted_digits("00"+std::to_string(lo))==std::to_string(hi));++checked;}
    assert(!next_palindromic_decimal_with_self_counted_digits(S(100,'9')));
}
int main(){small();std::cout<<checked<<" independent checks\n";}
