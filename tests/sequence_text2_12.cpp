#include "../daily/string/WordCatalogAndIntervals.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}
static bool bracket(const S&s){int h=0;for(char c:s){h+=(c=='(')?1:-1;if(h<0)return false;}return h==0;}
static void dictionaries(){
    W pool{"a","ab","abb","aa","bb","ba","bba","cc","ac","bbca","caab","bbab"};std::mt19937 g(7196);
    for(int z=0;z<2500;++z){W w;std::vector<U>p;std::vector<std::int64_t> wt;for(unsigned n=g()%6,i=0;i<n;++i){w.push_back(pool[g()%pool.size()]);p.push_back(1+g()%4);wt.push_back(int(g()%14)-3);}
        std::optional<U> best;
        auto dfs=[&](auto&&self,const S&s,U cost)->void{if(!s.empty()&&pal(s)){if(!best||cost<*best)best=cost;return;}
            for(std::size_t j=0;j<w.size();++j)if(cost+p[j]<=8)self(self,s+w[j],cost+p[j]);};dfs(dfs,"",0);
        auto got=cheapest_palindrome_block_concatenation(w,p);if(got&&*got>8)got.reset();assert(best==got);++tests;
        std::int64_t optimum=0;auto ok=[&](const auto& selected){for(auto i:selected)for(auto j:selected)if(i!=j&&w[i].find(w[j])!=w[i].npos)return false;return true;};
        for(unsigned m=0;m<(1u<<w.size());++m){std::vector<std::size_t> chosen;std::int64_t value=0;for(std::size_t i=0;i<w.size();++i)if(m>>i&1){chosen.push_back(i);value+=wt[i];}
            if(ok(chosen))optimum=std::max(optimum,value);}
        auto select=max_weight_substring_incomparable_set(w,wt);assert(select.weight==optimum&&ok(select.selected));
        std::int64_t actual=0;std::set<std::size_t> seen;for(auto i:select.selected){assert(i<w.size()&&seen.insert(i).second);actual+=wt[i];}assert(actual==optimum);++tests;
    }
    assert(!cheapest_palindrome_block_concatenation({"ab","ac","abc"},{0,1,2}));
    assert(cheapest_palindrome_block_concatenation({"ab","ba"},{~U(0)/200,0})==~U(0)/200);
    for(unsigned mode=0;mode<1200;++mode){std::vector<std::pair<S,std::int64_t>> rules;
        words("ab",3,[&](const S&s){if(!s.empty()&&g()%3)rules.emplace_back(s,int(g()%8)-4);});
        auto score=[&](const S&s){std::int64_t val=0;for(auto&[pat,p]:rules)for(std::size_t i=0;i+pat.size()<=s.size();++i)if(s.compare(i,pat.size(),pat)==0)val+=p;return val;};
        bool unbounded=false;words("ab",4,[&](const S&s){if(s.empty())return;S three=s+s+s;unbounded|=score(three+s)>score(three);});
        auto sol=maximum_trigram_word_beauty(rules,"ab");assert(sol.unbounded==unbounded);
        if(!unbounded){std::optional<std::int64_t> bound;words("ab",6,[&](const S&s){if(!s.empty()){auto v=score(s);if(!bound||v>*bound)bound=v;}});assert(sol.value==bound);}
        ++tests;
    }
}
static void windows(){
    words("abc",7,[](const S&s){std::vector<std::size_t> want;for(std::size_t i=1;i<s.size();++i)if(s.substr(0,i)<s.substr(i))want.push_back(i);
        assert(increasing_two_factor_cuts(s)==want);++tests;
        std::array<int,256> have{};for(unsigned char c:s)++have[c];auto got=minimum_changes_then_smallest_palindrome(s);std::optional<std::pair<std::size_t,S>> best;
        words("abc",int((s.size()+1)/2),[&](const S&half){if(half.size()!=(s.size()+1)/2)return;
            auto start=half.substr(0,s.size()/2);S w=half+S(start.rbegin(),start.rend());std::array<int,256> count{};for(unsigned char c:w)++count[c];std::size_t diff=0;
            for(int c='a';c<='c';++c)diff+=std::max(0,count[c]-have[c]);
            auto v=std::pair{diff,w};if(!best||v<*best)best=v;});
        assert(got.substitutions==best->first&&got.palindrome==best->second);++tests;
    });
    std::mt19937 g(73192);for(int trial=0;trial<1300;++trial){S s(g()%20,'a');for(auto& c:s)c+=g()%7;ShiftedNoPalindromeIndex index(s);
        for(unsigned j=0;j<35;++j){std::size_t l=g()%(s.size()+1),r=g()%(s.size()+1);if(l>r)std::swap(l,r);int k=int(g()%101)-50;index.shift(l,r,k);
            for(std::size_t p=l;p<r;++p)s[p]=char('a'+(s[p]-'a'+k+52)%26);
            l=g()%(s.size()+1);r=g()%(s.size()+1);if(l>r)std::swap(l,r);bool ok=true;
            for(std::size_t a=l;a<r;++a)for(auto b=a+2;b<=r;++b)if(pal(s.substr(a,b-a)))ok=false;
            assert(index.no_nontrivial_palindrome(l,r)==ok);++tests;}
    }
}
static void supply(){
    std::mt19937 g(99821);for(int z=0;z<4200;++z){W t;for(unsigned n=g()%9,i=0;i<n;++i){S w(1+g()%8,'0');for(auto& c:w)c+=g()%10;t.push_back(w);}
        U divisor=static_cast<unsigned>(1+g()%60);if(z%4==0)divisor=4294967295u;
        U match=0,lucky=0;for(std::size_t i=0;i<t.size();++i)for(std::size_t j=0;j<t.size();++j){auto w=t[i]+t[j];U v=0;int sum=0;for(std::size_t p=0;p<w.size();++p){
            v=(10*v+(w[p]-'0'))%divisor;sum+=(p<w.size()/2?1:-1)*(w[p]-'0');}
            match+=i!=j&&!v;lucky+=w.size()%2==0&&!sum;}
        assert(match==divisible_ordered_decimal_joins(t,std::uint32_t(divisor))&&lucky==balanced_half_digit_joins(t));tests+=2;
    }
    W words4{"aa","ab","ba","bb"};for(int z=0;z<520;++z){W w(g()%8);for(auto& t:w)t=words4[g()%4];
        std::size_t best=0;auto brute=[&](auto&& f,unsigned used,const S&s)->void{if(pal(s))best=std::max(best,s.size()/2);
            for(unsigned j=0;j<w.size();++j)if(!(used>>j&1))f(f,used|(1u<<j),s+w[j]);};brute(brute,0,"");
        auto out=longest_palindrome_of_fixed_blocks(w);S joined;std::set<std::size_t> seen;
        for(auto i:out){assert(i<w.size()&&seen.insert(i).second);joined+=w[i];}assert(out.size()==best&&pal(joined));++tests;
    }
    words("()",9,[](const S&s){auto good=[](const S&t){return bracket(t)||bracket(S(t.rbegin(),t.rend()));};int best=3;if(s.empty())best=0;else if(good(s))best=1;else{
        for(unsigned m=1;m<(1u<<s.size())-1;++m){S a,b;for(std::size_t i=0;i<s.size();++i)(m>>i&1?a:b)+=s[i];if(good(a)&&good(b))best=2;}}
        auto out=fewest_forward_or_reverse_balanced_groups(s);assert(bool(out)==(best<3));if(out){assert(out->colors==best&&out->assigned.size()==s.size());W parts(best);
            for(std::size_t i=0;i<s.size();++i)parts.at(out->assigned[i])+=s[i];
            for(auto& p:parts)assert(!p.empty()&&good(p));}++tests;});
}
int main(){dictionaries();windows();supply();std::cout<<tests<<" independent checks\n";}
