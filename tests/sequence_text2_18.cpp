#include "../daily/string/WordCollectionsAndParenthesisPlans.hpp"
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool valid(const S& s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return false;}return !h;}
static void rank(){
    std::mt19937 rng(6723);W bank{"","a","b","ab","ba","aa","abb","ababa","aba","abab"};
    for(int z=0;z<2500;++z){W w;for(unsigned n=rng()%7;n--;)w.push_back(bank[rng()%bank.size()]);std::vector<std::size_t> ids(w.size());std::iota(ids.begin(),ids.end(),0);
        W all;do{S s;for(auto i:ids)s+=w[i];all.push_back(std::move(s));}while(std::next_permutation(ids.begin(),ids.end()));std::sort(all.begin(),all.end());
        auto p=second_word_block_permutation(w);assert(bool(p)==(w.size()>=2));if(p)assert(*p==all[1]);++tests;}
    for(int z=0;z<500;++z){W a;for(unsigned n=1+rng()%4;n--;)a.push_back(bank[1+rng()%(bank.size()-1)]);
        unsigned k=rng()%5;W all{""};for(unsigned t=0;t<k;++t){W next;for(auto& s:all)for(auto& v:a)next.push_back(s+v);all=std::move(next);}
        std::sort(all.begin(),all.end());for(std::size_t i=1;i<=all.size()+1;++i){auto p=ranked_fixed_count_word_concatenation(a,k,i);assert(bool(p)==(i<=all.size()));if(p)assert(*p==all[i-1]);++tests;}}
    assert(ranked_fixed_count_word_concatenation({"a","a"},65,std::numeric_limits<U>::max())==S(65,'a'));
}
static void brackets(){
    std::mt19937 rng(6488);for(int z=0;z<400;++z){
        int n=int(rng()%5)*2;std::vector<std::int64_t>a(n);for(auto& x:a)x=int(rng()%20)-10;
        std::int64_t best=0;auto score=[&](const S& s){std::int64_t val=0;std::vector<int> st;for(int j=0;j<n;++j){if(s[j]=='(')st.push_back(j);else{val+=std::abs(a[st.back()]-a[j]);st.pop_back();}}return val;};
        words("()",n,[&](auto s){if(int(s.size())==n&&valid(s))best=std::max(best,score(s));});
        auto p=maximize_matched_value_difference(a);assert(valid(p.brackets)&&p.score==U(best)&&score(p.brackets)==best);++tests;}
    words("()",6,[](auto s){for(unsigned A=0;A<4;++A)for(unsigned B=0;B<4;++B){
        auto n=s.size();unsigned lim=1u<<n,init=0;for(std::size_t j=0;j<n;++j)init|=unsigned(s[j]=='(')<<j;
        std::vector<U> cost(lim,9999);cost[init]=0;using Edge=std::pair<U,unsigned>;std::priority_queue<Edge,std::vector<Edge>,std::greater<Edge>> q;q.emplace(0,init);std::optional<U> best;
        while(!q.empty()){auto [c,m]=q.top();q.pop();if(c!=cost[m])continue;S cur(n,')');for(std::size_t j=0;j<n;++j)if(m>>j&1)cur[j]='(';
            if(valid(cur)){best=c;break;}auto relax=[&](unsigned t,U newc){if(cost[t]>newc){cost[t]=newc;q.emplace(newc,t);}};
            for(std::size_t j=0;j<n;++j){relax(m^(1u<<j),c+B);for(std::size_t l=0;l<j;++l)if(cur[j]!=cur[l])relax(m^(1u<<j)^(1u<<l),c+A);}}
        auto p=cheapest_dyck_by_swaps_or_flips(s,A,B);assert(bool(p)==bool(best));if(p){auto t=s;for(auto [i,j]:p->swaps)std::swap(t[i],t[j]);for(auto i:p->flips)t[i]=t[i]=='('?')':'(';
            assert(valid(t)&&t==p->word&&p->cost==*best&&p->swaps.size()*A+p->flips.size()*B==*best);}++tests;}});
}
static void words_count(){
    words("abc",6,[](auto s){S t=s;std::sort(t.begin(),t.end());for(std::size_t k=1;k<=s.size()+1;++k){U count=0;do{bool ok=true;
        for(std::size_t j=0;j+k<=t.size();++j){auto w=t.substr(j,k);if(std::equal(w.begin(),w.end(),w.rbegin()))ok=false;}count+=ok;
        }while(std::next_permutation(t.begin(),t.end()));assert(count_palindrome_window_free_permutations(s,k)==count);++tests;}});
    std::mt19937 rng(234);for(int z=0;z<3000;++z){S s;for(unsigned j=0,n=rng()%11;j<n;++j)s+=char('0'+rng()%4);
        auto good=[](const S& w){if(w.empty()||w.size()%2)return false;auto h=w.size()/2;return w[h]==w[0]+1&&w.substr(0,h)==S(h,w[0])&&w.substr(h)==S(h,w[h]);};
        U a=0,b=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j)a+=good(s.substr(i,j-i));
        for(unsigned m=1;m<(1u<<s.size());++m){S w;for(std::size_t j=0;j<s.size();++j)if(m>>j&1)w+=s[j];b+=good(w);}
        auto ans=equal_halves_with_successor_digit(s,101);assert(ans.substrings==a&&ans.subsequences_mod==b%101);++tests;}
    W all;words("012",3,[&](auto s){all.push_back(s);});for(auto& s:all)if(!s.empty())for(auto& t:all){
        std::set<S> states{s};for(char c:t){std::set<S> nx;for(auto& w:states)for(std::size_t j=0;j<w.size();++j){auto v=w;v[j]=c;nx.insert(v);}states=std::move(nx);}assert(greatest_after_mandatory_decimal_writes(s,t)==*states.rbegin());++tests;}
    W bank;words("AB",3,[&](auto s){bank.push_back(s);});for(int z=0;z<400;++z){BinaryPrefixCoverSubsetCounter v(101);W a;
        for(unsigned q=0;q<8;++q){a.push_back(bank[rng()%bank.size()]);unsigned count=0;
            for(unsigned m=0;m<(1u<<a.size());++m){bool ok=true;for(auto& w:bank)if(w.size()==3){bool covered=false;for(std::size_t j=0;j<a.size();++j)if((m>>j&1)&&w.starts_with(a[j]))covered=true;if(!covered){ok=false;break;}}count+=ok;}
            assert(v.add(a.back())==count%101);++tests;}}
}
static void alignment(){
    std::mt19937 rng(199);for(int z=0;z<1800;++z){unsigned n=rng()%8;W a;std::size_t ones=rng()%(n+1);S seed(ones,'1');seed+=S(n-ones,'0');
        for(unsigned c=1+rng()%7;c--;){std::shuffle(seed.begin(),seed.end(),rng);a.push_back(seed);}
        std::optional<U> best;auto score=[&](const S& s){U sum=0;for(auto& t:a){int excess=0;for(std::size_t i=0;i<s.size();++i){excess+=(s[i]=='1')-(t[i]=='1');sum+=std::abs(excess);}}return sum;};
        words("01",int(n),[&](auto s){if(s.size()==n&&std::size_t(std::count(s.begin(),s.end(),'1'))==ones){auto v=score(s);if(!best||v<*best)best=v;}});
        auto ans=median_for_adjacent_binary_swaps(a);assert(ans&&ans->total==*best&&score(ans->center)==*best);++tests;}
    words("12/",5,[](auto s){SlashBalancedSubsequenceIndex index(s);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){std::size_t best=0;
        for(unsigned m=0;m<(1u<<(r-l));++m){S w;for(std::size_t j=l;j<r;++j)if(m>>(j-l)&1)w+=s[j];if(w.size()%2&&w==S(w.size()/2,'1')+"/"+S(w.size()/2,'2'))best=std::max(best,w.size());}
        assert(index.longest(l,r)==best);++tests;}});
}
int main(){rank();brackets();words_count();alignment();std::cout<<tests<<" independent comparisons\n";}
