#include "../daily/string/WordSamplingAndLocalMoves.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static void locals(){
    words("WAXC",7,[](auto s){auto w=s;while(true){auto i=w.find("WA");if(i==w.npos)break;w.replace(i,2,"AC");}
        assert(normalize_chase_pair(s)==w);++tests;});
    words("aBZ",3,[](auto s){if(s.empty())return;auto w=s;for(int i=0;i<6;++i){auto z=w;for(auto& c:z)c=(c>='a'&&c<='z')?char(c-'a'+'A'):char(c-'A'+'a');w+=z;}
        for(std::size_t k=0;k<w.size();++k){assert(repeated_case_complement_letter(s,k)==w[k]);++tests;}});
    words("abc",7,[](auto s){std::set<S> variants;for(unsigned m=1;m<(1u<<s.size());++m)if(!(m&(m<<1))){S x;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)x+=s[i];variants.insert(x);}
        assert(distinct_nonadjacent_source_subsequences(s,19)==variants.size()%19);++tests;
        S best=s;for(std::size_t i=0;i<s.size();++i)for(std::size_t r=i+1;r<=s.size();++r){S w=s;std::rotate(w.begin()+i,w.begin()+i+1,w.begin()+r);best=std::min(best,w);}
        auto q=least_after_one_left_interval_rotation(s);assert(q.word==best);auto w=s;if(!w.empty())std::rotate(w.begin()+q.left,w.begin()+q.left+1,w.begin()+q.right);assert(w==best);++tests;
        U cnt=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){auto x=s.substr(i,j-i);std::size_t diff=0;for(std::size_t z=0;z<x.size()/2;++z)diff+=x[z]!=x[x.size()-1-z];cnt+=diff<=1;}
        assert(count_substrings_repairable_by_one_mirror_change(s)==cnt);++tests;});
    words("0129",6,[](auto s){U sum=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t r=i+1;r<=s.size();++r)sum+=std::stoull(s.substr(i,r-i));
        assert(exact_sum_of_decimal_substrings(s)==std::to_string(sum));++tests;});
    words("abc",5,[](auto s){words("abc",3,[&](auto t){U count=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){
            std::size_t k=0;for(auto z=i;z<j&&k<t.size();++z)if(s[z]==t[k])++k;count+=k<t.size();}
        assert(count_substrings_avoiding_subsequence(s,t)==count);++tests;});});
}
static void inventories(){
    std::mt19937 rng(9853);W bank;words("ab",3,[&](auto w){bank.push_back(w);});
    for(unsigned z=0;z<1000;++z){PrefixBlockedWordInventory inv;W bans,items;for(int q=0;q<40;++q){auto s=bank[rng()%bank.size()];bool forbid=rng()%4==0;if(forbid)bans.push_back(s);else items.push_back(s);
        const auto observed=forbid?inv.block_prefix(s):inv.add_word(s);std::size_t want=0;for(auto& word:items){bool ok=true;for(auto& b:bans)if(word.starts_with(b))ok=false;want+=ok;}
        assert(want==observed&&want==inv.count());++tests;}}
    for(auto& a:bank)for(auto& b:bank)if(!a.empty()&&!b.empty()){
        std::optional<std::size_t> best;for(std::size_t n=1;n<=a.size()*b.size()&&!best;++n)if(n%a.size()==0&&n%b.size()==0){
            words("ab",int(n),[&](auto w){if(w.size()!=n)return;S x,y;for(std::size_t j=0;j<n;j+=n/a.size())x+=w[j];for(std::size_t j=0;j<n;j+=n/b.size())y+=w[j];if(x==a&&y==b)best=n;});}
        assert(shortest_common_regular_sampling_length(a,b)==best);++tests;}
    words("ABC",5,[](auto s){std::set<S> seen{s};W queue{s};for(std::size_t k=0;k<queue.size();++k){
        auto x=queue[k];for(std::size_t j=0;j<x.size();++j){auto add=[&](S t){if(seen.insert(t).second)queue.push_back(std::move(t));};if(x[j]=='C')for(char c:{'A','B'}){auto w=x;w[j]=c;add(w);}
            if(j+1<x.size()&&x[j]=='A'&&x[j+1]=='B'){auto w=x;std::swap(w[j],w[j+1]);add(w);}}}
        words("ABC",int(s.size()),[&](auto t){if(t.size()!=s.size())return;auto p=convert_c_then_slide_a_right(s,t);assert(bool(p)==seen.contains(t));
            if(p){auto w=p->converted;for(std::size_t i=0;i<w.size();++i)assert(w[i]==s[i]||s[i]=='C');U steps=0;
                for(std::size_t i=t.size();i-- >0;)if(w[i]!=t[i]){assert(t[i]=='A'&&w[i]=='B');auto j=i;while(j&&w[j]!='A'){assert(w[j]=='B');--j;}assert(w[j]=='A');while(j<i){std::swap(w[j],w[j+1]);++j;++steps;}}
                assert(w==t&&steps==p->adjacent_swaps);}
            ++tests;});});
}
int main(){locals();inventories();std::cout<<tests<<" independent comparisons\n";}
