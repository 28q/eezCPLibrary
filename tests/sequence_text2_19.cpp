#include "../daily/string/BoundariesAndLetterWindows.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}
static void ranges(){
    words("abc",7,[](auto s){
        std::set<S> seen{s};W q{s};std::size_t min=s.size();for(std::size_t z=0;z<q.size();++z){auto w=q[z];
            for(std::size_t l=1;l<w.size()&&w[l-1]==w.front();++l)for(auto r=w.size();r>l;){--r;if(w[r]!=w.front())break;
                auto t=w.substr(l,r-l);min=std::min(min,t.size());if(seen.insert(t).second)q.push_back(t);}}
        auto [l,r]=shortest_after_matching_end_run_erasures(s);assert(r-l==min&&seen.contains(s.substr(l,r-l)));++tests;
        for(std::size_t k=1;k<=s.size();++k){S best;unsigned count=1u<<(s.size()-1);for(unsigned m=0;m<count;++m)if(std::size_t(std::popcount(m))+1==k){
            std::size_t p=0;for(std::size_t i=0;i<s.size();++i)if((m>>i&1)||i+1==s.size()){best=std::max(best,s.substr(p,i+1-p));p=i+1;}}
            auto v=largest_fragment_among_k_pieces(s,k);assert(v&&s.substr(v->first,v->second-v->first)==best);++tests;}
        auto sorted=[](S t){std::sort(t.begin(),t.end());return t;};std::size_t best=s.size();
        for(std::size_t w=1;w<s.size();++w)if(s.size()%w==0){auto b=sorted(s.substr(0,w));bool ok=true;for(std::size_t i=w;i<s.size();i+=w)if(sorted(s.substr(i,w))!=b)ok=false;if(ok){best=w;break;}}
        assert(shortest_equal_anagram_block_width(s)==best);++tests;
    });
    W blocks{"","a","b","ab","aa","bab"};words("ab",6,[&](auto s){for(auto& a:blocks)for(auto& b:blocks)for(auto& c:blocks){
        std::optional<std::pair<std::size_t,std::size_t>> best;for(std::size_t len=0;len<=s.size()&&!best;++len)for(std::size_t l=0;l+len<=s.size()&&!best;++l){
            auto w=s.substr(l,len);if(w.size()<a.size()+b.size()+c.size()||!w.starts_with(a)||!w.ends_with(c))continue;
            auto mid=w.substr(a.size(),w.size()-a.size()-c.size());if(mid.find(b)!=S::npos)best=std::pair{l,l+len};}
        assert(shortest_three_literal_gap_match(s,a,b,c)==best);++tests;}});
    words("01639",6,[](auto s){U count=0;for(std::size_t i=0;i<s.size();++i){U x=0;for(std::size_t j=i;j<s.size();++j){unsigned d=s[j]-'0';x=10*x+d;count+=d&&x%d==0;}}
        assert(count_decimal_substrings_divisible_by_last_digit(s)==count);++tests;});
}
static void dictionaries(){
    W pool;words("abc",3,[&](auto s){pool.push_back(s);});std::mt19937 rng(283);
    for(int z=0;z<1000;++z){W words;for(unsigned n=rng()%15;n--;)words.push_back(pool[rng()%pool.size()]);LongestSuffixDictionaryChoice idx(words);
        for(auto& w:pool){std::optional<std::size_t> best;std::size_t len=0;for(std::size_t i=0;i<words.size();++i){auto& u=words[i];std::size_t k=0;while(k<w.size()&&k<u.size()&&w[w.size()-1-k]==u[u.size()-1-k])++k;
            if(!best||k>len||(k==len&&u.size()<words[*best].size())){best=i;len=k;}}assert(idx.choose(w)==best);++tests;}
        S text;for(unsigned n=rng()%20;n--;)text+=char('a'+rng()%4);
        std::pair<std::size_t,std::size_t> opt{0,0};for(std::size_t l=0;l<text.size();++l)for(std::size_t r=l+1;r<=text.size();++r){auto t=text.substr(l,r-l);bool ok=true;
            for(auto& p:words)if(t.find(p)!=t.npos)ok=false;
            if(ok&&r-l>opt.second-opt.first)opt={l,r};}
        assert(longest_window_without_dictionary_factor(text,words)==opt);++tests;
        std::set<S> unique(words.begin(),words.end());unique.erase("");words.assign(unique.begin(),unique.end());std::size_t count=0;
        for(auto& x:words)for(auto& y:words){auto a=x,b=y;std::swap(a[0],b[0]);count+=!unique.contains(a)&&!unique.contains(b);}
        assert(count_legal_initial_swap_name_pairs(words)==count);++tests;}
}
static void pack(){
    words("abc",6,[](auto s){std::size_t best=0;unsigned lim=1u<<s.size();std::vector<bool> good(lim);for(unsigned m=0;m<lim;++m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];good[m]=pal(w);}
        for(unsigned a=1;a<lim;++a)if(good[a])for(unsigned b=1;b<lim;++b)if(!(a&b)&&good[b])best=std::max(best,std::size_t(std::popcount(a)*std::popcount(b)));
        auto p=maximum_disjoint_subsequence_palindrome_product(s);assert(p.product==best&&p.left.size()*p.right.size()==best);
        S a,b;std::set<std::size_t> used;for(auto j:p.left){assert(used.insert(j).second);a+=s.at(j);}for(auto j:p.right){assert(used.insert(j).second);b+=s.at(j);}assert(pal(a)&&pal(b));++tests;});
    words("abdf",6,[](auto s){for(unsigned k=1;k<=4;++k){U count=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){std::array<unsigned,26> f{};bool ok=true;
        for(auto h=i;h<j;++h){++f[s[h]-'a'];if(h>i&&std::abs(s[h]-s[h-1])>2)ok=false;}for(auto x:f)if(x&&x!=k)ok=false;count+=ok;}
        assert(count_uniform_repetitions_with_local_jumps(s,k)==count);++tests;}});
}

static void cross_swap_oracle(){
    W input;words("abc",4,[&](const S& s){input.push_back(s);});
    input.push_back(S(1,static_cast<char>(255)));input.push_back(S("a\0b",3));
    for(const auto& a:input){for(const auto& b:input){
        auto eq=[](const S& x,const S& y){return std::set<char>(x.begin(),x.end()).size()==std::set<char>(y.begin(),y.end()).size();};
        auto x=a,y=b;bool ok=false;
        for(std::size_t i=0;i<a.size();++i){for(std::size_t j=0;j<b.size();++j){
            std::swap(x[i],y[j]);ok|=eq(x,y);std::swap(x[i],y[j]);
        }}
        auto witness=one_cross_swap_balancing_alphabets(a,b);
        assert(bool(witness)==ok);if(witness){auto [i,j]=*witness;std::swap(x.at(i),y.at(j));assert(eq(x,y));}
        ++tests;
    }}
}
int main(){cross_swap_oracle();ranges();dictionaries();pack();std::cout<<tests<<" independent comparisons\n";}
