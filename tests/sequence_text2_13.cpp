#include "../daily/string/DivisibilityAndPeriodEdits.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using V=std::vector<std::size_t>;
static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static std::set<S> closure(const S& s,bool binary){
    std::set<S> all{s};std::vector<S> q{s};while(!q.empty()){
        auto t=q.back();q.pop_back();for(std::size_t j=0;j<t.size();++j){
            bool ok=binary?((j&&t[j-1]=='1'&&t[j]=='0')||(j+1<t.size()&&t[j]=='1'&&t[j+1]=='0')):
                ((j&&t[j-1]+1==t[j])||(j+1<t.size()&&t[j+1]+1==t[j]));
            if(ok){auto u=t;u.erase(j,1);if(all.insert(u).second)q.push_back(std::move(u));}
        }}return all;
}
static void deletion(){
    words("01",9,[](auto s){auto all=closure(s,true);auto best=*std::min_element(all.begin(),all.end(),[](auto&a,auto&b){return std::pair{a.size(),a}<std::pair{b.size(),b};});
        assert(shortest_then_least_after_ten_deletions(s)==best);++tests;});
    words("abcd",6,[](auto s){auto all=closure(s,false);std::size_t n=s.size();for(auto& w:all)n=std::min(n,w.size());
        auto e=erase_next_to_alphabet_predecessor(s);assert(e.size()+n==s.size());V idx;for(std::size_t i=0;i<s.size();++i)idx.push_back(i);
        for(auto j:e){auto it=std::find(idx.begin(),idx.end(),j);assert(it!=idx.end());assert((it!=idx.begin()&&s[*(it-1)]+1==s[j])||(it+1!=idx.end()&&s[*(it+1)]+1==s[j]));idx.erase(it);}++tests;});
    words("ab",9,[](auto s){std::set<S> old{s},front{s};int d=0;S goal(s.size(),'a');while(!old.contains(goal)&&!front.empty()){
        std::set<S> next;for(auto& w:front)for(std::size_t x=1;x<=s.size();++x){auto t=w;for(std::size_t j=0;j<t.size();++j)if((j+1)%x)t[j]='a';if(old.insert(t).second)next.insert(t);}
        front=std::move(next);++d;}
        auto plan=uniform_by_nondivisible_overwrites(s,'a');assert(bool(plan)==old.contains(goal));if(plan){assert(int(plan->size())==d);auto t=s;for(auto x:*plan){assert(x>=1&&x<=s.size());for(std::size_t j=0;j<t.size();++j)if((j+1)%x)t[j]='a';}assert(t==goal);}++tests;});
}
static void construct(){
    words("01?",7,[](auto s){for(std::size_t k=1;k<=s.size()+1;++k){std::optional<S> best;
        const int lim=1<<std::count(s.begin(),s.end(),'?');for(int m=0;m<lim;++m){int j=0;auto t=s;for(auto& c:t)if(c=='?')c=char('0'+((m>>j++)&1));
            bool ok=true;for(std::size_t i=0;i+k<=t.size();++i)if(2*std::size_t(std::count(t.begin()+i,t.begin()+i+k,'1'))!=k)ok=false;
            if(ok&&(!best||t<*best))best=t;}
        assert(complete_all_balanced_windows(s,k)==best);++tests;}});
    words("0123",5,[](auto s){V p;for(char c:s)p.push_back(c-'0');auto a=words_with_consecutive_lcps(p);assert(a.size()==p.size()+1);
        for(std::size_t i=0;i<p.size();++i){auto len=std::mismatch(a[i].begin(),a[i].end(),a[i+1].begin()).first-a[i].begin();assert(static_cast<std::size_t>(len)==p[i]);}++tests;});
    words("01",7,[](auto s){if(s.empty())return;for(int x=-12;x<=12;++x){int bal=0,first=0,second=0;
        for(std::size_t i=0;i<s.size()*80;++i){if(bal==x)(i<s.size()*40?first:second)++;bal+=s[i%s.size()]=='0'?1:-1;}
        auto ans=count_repeated_word_prefix_balance(s,x);assert(ans.unbounded==bool(second));if(!second)assert(ans.finite_count==std::size_t(first));++tests;}});
    assert(count_repeated_word_prefix_balance("1",std::numeric_limits<std::int64_t>::min()).finite_count==1);
    assert(count_repeated_word_prefix_balance("0",std::numeric_limits<std::int64_t>::max()).finite_count==1);
    std::mt19937 rng(182);for(int z=0;z<180;++z){int n=1+int(rng()%5),k=1+int(rng()%5);S s(n,'a');for(char& c:s)c=char('v'+rng()%5);
        auto t=s;std::optional<S> want;if(n%k==0)while(true){
            std::array<int,26> cnt{};for(char c:t)++cnt[c-'a'];bool ok=true;for(int v:cnt)if(v%k)ok=false;if(ok){want=t;break;}
            auto pos=t.find_last_not_of('z');if(pos==S::npos)break;++t[pos];for(++pos;pos<t.size();++pos)t[pos]='a';}
        assert(least_word_with_divisible_frequencies(s,k)==want);++tests;}
}
static void decimal(){
    words("0189",6,[](auto s){if(s.empty())return;for(std::size_t k=1;k<=s.size();++k){
        auto prefix=s.substr(0,k);std::optional<S> best;for(int j=0;j<=1;++j){S t=s;for(std::size_t i=0;i<s.size();++i)t[i]=prefix[i%k];if(t>=s)best=best?std::min(*best,t):t;
            auto v=std::stoll(prefix)+1;auto p=std::to_string(v);if(p.size()>k)break;prefix=S(k-p.size(),'0')+p;}
        assert(best&&least_decimal_periodic_ceiling(s,k)==*best);++tests;}
        if(s[0]!='0'){std::optional<std::pair<std::int64_t,std::size_t>> best;for(std::size_t i=1;i<s.size();++i)if(s[i]!='0'){
            std::pair<std::int64_t,std::size_t> t{std::stoll(s.substr(0,i))+std::stoll(s.substr(i)),i};if(!best||t<*best)best=t;}
            auto ans=minimum_positive_decimal_split(s);assert(bool(ans)==bool(best));if(ans)assert(ans->cut==best->second&&ans->sum==std::to_string(best->first));++tests;}});
    for(std::uint64_t n=0;n<4000;++n){auto s=word_with_1337_subsequence_count(n);std::string pat="1337";std::array<std::uint64_t,5> dp{1,0,0,0,0};
        for(auto c:s)for(std::size_t j=4;j>0;--j)if(c==pat[j-1])dp[j]+=dp[j-1];
        assert(dp[4]==n);if(n){assert(word_with_1337_subsequence_count(n,s.size())==s);bool fail=false;try{(void)word_with_1337_subsequence_count(n,s.size()-1);}catch(const std::length_error&){fail=true;}assert(fail);}++tests;}
}
int main(){deletion();construct();decimal();std::cout<<tests<<" independent comparisons\n";}
