#include "../daily/string/WordQuotaRepairsAndBlockStatistics.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using Z=std::size_t;using S=std::string;static Z checks;
template<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static void words1(){words("01",8,[](S s){int best=0;auto check=[&](S w){for(Z l=0;l<w.size();++l){int sum=0;for(auto r=l;r<w.size();++r){sum+=w[r]=='0'?1:-1;if(!sum)best=std::max(best,int(r-l+1));}}};check(s);for(Z i=0;i<s.size();++i)for(auto j=i+1;j<s.size();++j){auto w=s;std::swap(w[i],w[j]);check(w);}
    auto p=longest_balanced_factor_after_one_swap(s);assert(p.r-p.l==best);if(p.exchange){auto [i,j]=*p.exchange;assert(i>=0&&j>=0&&Z(i)<s.size()&&Z(j)<s.size());std::swap(s[i],s[j]);}assert(2*std::count(s.begin()+p.l,s.begin()+p.r,'1')==best);++checks;
});words("abc",6,[](S s){std::uint64_t triples=0;for(Z i=0;i<s.size();++i){std::set<char> a;for(auto j=i;j<s.size();++j){a.insert(s[j]);std::set<char> b;for(auto k=j+1;k<s.size();++k){b.insert(s[k]);triples+=a.size()==b.size();}}}assert(count_adjacent_factor_pairs_with_equal_diversities(s)==triples);++checks;
    S best;auto p=least_word_predecessor_interval(s);for(Z l=0;l<s.size();++l){auto w=s;for(auto r=l;r<s.size();++r){w[r]=w[r]=='a'?'z':char(w[r]-1);if(best.empty()||w<best)best=w;}}
    assert(bool(p)==!s.empty());if(p){auto w=s;for(auto i=p->first;i<p->second;++i)w[i]=w[i]=='a'?'z':char(w[i]-1);assert(w==best);}++checks;
});words("012",8,[](S w){std::uint64_t ans=0;for(Z a=0;a<w.size();++a)for(Z b=a+1;b<w.size();++b)for(Z c=b+1;c<w.size();++c)for(Z d=c+1;d<w.size();++d)for(Z e=d+1;e<w.size();++e)ans+=w[a]==w[e]&&w[b]==w[d];assert(count_five_digit_palindrome_extractions(w)==ans);++checks;});}
static void outlines(){std::mt19937 rng(4242);for(int z=0;z<700;++z){std::vector<S> bag;words("ab",3,[&](S w){if(w.size()==3&&rng()%3!=0)bag.push_back(w);});std::shuffle(bag.begin(),bag.end(),rng);
    std::vector<std::array<S,4>> want,got;for(auto& t:bag)for(auto& l:bag)for(auto& r:bag)for(auto& b:bag){std::set<S>s{t,l,r,b};if(s.size()==4&&t.front()==l.front()&&t.back()==r.front()&&b.front()==l.back()&&b.back()==r.back())want.push_back({t,l,r,b});}
    std::sort(want.begin(),want.end());enumerate_distinct_word_rims(bag,[&](auto ids){got.push_back({bag[ids[0]],bag[ids[1]],bag[ids[2]],bag[ids[3]]});});assert(got==want);++checks;}
    for(int n=0;n<=9;++n)for(int cap=0;cap<=n*n;++cap){std::vector<S> want,actual;words("01",n,[&](S w){if(int(w.size())!=n||w.find("11")!=S::npos)return;int cost=0;for(int i=0;i<n;++i)if(w[i]=='1')cost+=i;if(cost<=cap)want.push_back(w);});enumerate_cost_limited_nonadjacent_one_words(n,cap,[&](auto w){actual.emplace_back(w);});assert(want==actual);++checks;}
    for(int n=0;n<=18;++n){std::set<S> seen;std::vector<S> todo{S(n,'a')};for(Z i=0;i<todo.size();++i){auto w=todo[i];if(!seen.insert(w).second)continue;for(Z j=1;j<w.size();++j)if(w[j]==w[j-1]&&w[j]!='z'){auto t=w;++t[j-1];t.erase(j,1);todo.push_back(t);}}
        S got;for(auto [c,k]:greatest_word_from_adjacent_double_promotions(n))got.append(k,c);assert(got==*seen.rbegin());++checks;}
    auto x=greatest_word_from_adjacent_double_promotions(std::numeric_limits<std::uint64_t>::max());assert(x.size()==26&&x.front().first=='z'&&x.front().second==(std::numeric_limits<std::uint64_t>::max()>>25));++checks;
}
static void grammar(){std::mt19937 rng(4201);for(int z=0;z<1100;++z){S s;std::vector<S> expanded;auto make=[&](auto&& self,int depth)->void{int terms=1+rng()%2;while(terms--){int k=1+rng()%3;const auto at=expanded.size();if(depth&&rng()%2){s+='(';self(self,depth-1);s+=')';}else{std::array<S,4> names{"X","Xx","Al","He"};auto sym=names[rng()%4];s+=sym;expanded.push_back(sym);}if(k>1)s+=std::to_string(k);
            std::vector<S> copy(expanded.begin()+at,expanded.end());for(int i=1;i<k;++i)expanded.insert(expanded.end(),copy.begin(),copy.end());}};make(make,3);
        std::map<S,std::uint64_t> counts;for(auto& w:expanded)++counts[w];assert(count_symbols_in_grouped_formula(s)==counts);++checks;}
    for(auto s:{"","()","(A","A)","2","a","A01","(A)0","(A)18446744073709551615B2A"}){bool fail=false;try{(void)count_symbols_in_grouped_formula(s);}catch(const std::exception&){fail=true;}assert(fail);++checks;}
    for(int mask=0;mask<64;++mask){S digits;for(int i=0;i<6;++i)if(mask>>i&1)digits+=char('0'+i);std::uint64_t ans=0;for(int n=0;n<480;++n){if(n&&std::to_string(n).find_first_not_of(digits)==S::npos)++ans;assert(count_positive_decimals_using_digits_at_most(n,digits)==ans);++checks;}}
    auto cap=std::numeric_limits<std::uint64_t>::max();assert(count_positive_decimals_using_digits_at_most(cap,"0123456789")==cap);++checks;
}
// Exact Levenshtein distance to the 6..20 length regular policy, restricted alphabet suffices for the test input alphabet.
static int policy_oracle(const S&s){constexpr int A=6,SZ=8*(1+A*2),inf=999;const S abc="abAB01";auto key=[](int mask,int last,int run){return mask*(1+A*2)+(last==A?0:1+2*last+run-1);};const int n=int(s.size());
    std::vector<int> old((n+1)*SZ,inf),now(old.size());for(int i=0;i<=n;++i)old[i*SZ]=i;int answer=inf;
    for(int length=1;length<=20;++length){std::fill(now.begin(),now.end(),inf);
        for(int i=0;i<=n;++i){for(int state=0;state<SZ;++state){int mask=state/(1+A*2),v=state%(1+A*2),last=v?((v-1)/2):A,run=v?((v-1)%2+1):0;
            if(i)now[i*SZ+state]=std::min(now[i*SZ+state],now[(i-1)*SZ+state]+1);
            int ins=old[i*SZ+state]+1,prev=i?old[(i-1)*SZ+state]:inf;if(std::min(ins,prev)>=inf)continue;
            for(int c=0;c<A;++c){if(last==c&&run==2)continue;auto& dest=now[i*SZ+key(mask|(1<<(c/2)),c,last==c?run+1:1)];dest=std::min({dest,ins,prev+(i&&s[i-1]!=abc[c])});}
        }}
        if(length>=6)for(int st=7*(1+A*2);st<SZ;++st)answer=std::min(answer,now[n*SZ+st]);
        old.swap(now);
    }return answer;
}
int main(){words1();outlines();grammar();std::mt19937 g(42);for(int z=0;z<54;++z){S w;int n=g()%31;while(n--){if(w.empty()||g()%6==0)w+="abAB01"[g()%6];else w+=w.back();}assert(minimum_ascii_word_policy_edits(w)==policy_oracle(w));++checks;}std::cout<<checks<<" independent checks\n";}
