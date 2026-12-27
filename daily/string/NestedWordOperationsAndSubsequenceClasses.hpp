#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/NestedWordOperationsAndSubsequenceClasses.hpp
// https://28q.github.io/eezCPLibrary/daily/string/NestedWordOperationsAndSubsequenceClasses.hpp.html
#include "SuffixTree.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
namespace nested_words_detail {
constexpr int mod=998244353;
inline int size(std::size_t n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw std::length_error("word index");return int(n);}
inline int add(int a,int b){a+=b;if(a<0)a+=mod;if(a>=mod)a-=mod;return a;}
}
inline int count_uniquely_embedded_subsequences(std::span<const int> a){
    using namespace nested_words_detail;
    int n=nested_words_detail::size(a.size());std::vector<int> prev(n,-1),next(n,n),bit(n+1),dp(n);std::map<int,int> last;
    for(int i=0;i<n;++i){auto it=last.find(a[i]);if(it!=last.end()){prev[i]=it->second;next[it->second]=i;}last[a[i]]=i;}
    auto apply=[&](int i,int x){for(++i;i<=n;i+=i&-i)bit[i]=add(bit[i],x);};
    auto pref=[&](int i){int sum=0;for(;i;i-=i&-i)sum=add(sum,bit[i]);return sum;};
    int ans=0;for(int i=0;i<n;++i){
        if(i&&prev[i-1]>=0)apply(prev[i-1],-dp[prev[i-1]]);
        dp[i]=add(add(pref(i),-pref(std::max(0,prev[i]))),prev[i]<0);apply(i,dp[i]);if(next[i]==n)ans=add(ans,dp[i]);
    }return ans;
}
struct NestedLetterSwapPlan{std::string word;std::vector<std::pair<int,int>> pairs;};
inline NestedLetterSwapPlan least_word_by_one_subsequence_reversal(std::string s){
    int r=nested_words_detail::size(s.size());std::set<std::pair<unsigned char,int>> bag;
    for(int i=0;i<r;++i)bag.emplace(static_cast<unsigned char>(s[i]),-i);
    std::vector<std::pair<int,int>> pairs;
    for(int l=0;l<r;++l){
        bag.erase({static_cast<unsigned char>(s[l]),-l});
        if(bag.empty()||bag.begin()->first>=static_cast<unsigned char>(s[l]))continue;
        int t=-bag.begin()->second;while(r>t){--r;bag.erase({static_cast<unsigned char>(s[r]),-r});}
        pairs.emplace_back(l,t);std::swap(s[l],s[t]);
    }return {std::move(s),std::move(pairs)};
}
inline int longest_subsequence_of_distinct_equal_pairs(std::span<const int> a,int alphabet){
    if(alphabet<0||alphabet>20)throw std::invalid_argument("alphabet must fit 20 bits");
    int n=nested_words_detail::size(a.size());for(int c:a)if(c<0||c>=alphabet)throw std::invalid_argument("letter");
    std::vector<std::vector<int>> after(alphabet,std::vector<int>(n+1,n+1));std::vector<int> first(alphabet,n),second(alphabet,n);
    for(int i=n;i-->0;){int c=a[i];second[c]=first[c];first[c]=i;for(int j=0;j<alphabet;++j)after[j][i]=second[j]+1;}
    int states=1<<alphabet;std::vector<int> end(states,n+1);end[0]=0;int best=0;
    for(unsigned m=0;m<unsigned(states);++m)if(end[m]<=n){
        best=std::max(best,2*std::popcount(m));unsigned free=(states-1)^m;
        while(free){unsigned b=free&-free;free-=b;end[m|b]=std::min(end[m|b],after[std::countr_zero(b)][end[m]]);}
    }
    return best;
}
inline std::uint64_t count_factors_with_three_distinct_frequencies(std::string_view s){
    nested_words_detail::size(s.size());std::map<int,int> ab,bc,ac;std::map<std::pair<int,int>,int> all;
    int x=0,y=0,seen=1;ab[0]=bc[0]=ac[0]=all[{0,0}]=1;std::uint64_t ans=0;
    for(char c:s){if(c=='A')++x;else if(c=='B'){--x;++y;}else if(c=='C')--y;else throw std::invalid_argument("ABC");
        auto& both=all[{x,y}];auto& p=ab[x];auto& q=bc[y];auto& r=ac[x+y];ans+=seen-both-(p-both)-(q-both)-(r-both);
        ++both;++p;++q;++r;++seen;
    }return ans;
}
inline std::optional<std::vector<std::string>> minimax_column_balanced_words(std::size_t n,std::size_t width,int radix=3){
    if(!width||radix<2||radix>10)throw std::invalid_argument("positive width, radix 2..10");
    if(!n)return std::vector<std::string>{};
    auto bound=n-1;for(std::size_t j=1;j<width&&bound;++j)bound/=radix;if(bound)return {};
    if(n>std::vector<std::string>{}.max_size()/radix)throw std::length_error("output");
    std::vector<std::string> out;out.reserve(n*radix);
    for(std::size_t i=0;i<n;++i){std::string w(width,'0');w[0]=char('0'+radix-1);auto k=i;
        for(auto j=width;j>1&&k;){--j;w[j]=char('0'+k%radix);k/=radix;}
        for(int h=0;h<radix;++h){out.push_back(w);for(char& c:w)c=char('0'+(c-'0'+1)%radix);}
    }return out;
}
inline std::optional<std::uint64_t> minimum_left_toggle_burns(std::string_view s,std::string_view t){
    if(s.size()!=t.size())throw std::invalid_argument("equal lengths");
    int n=nested_words_detail::size(s.size());std::vector<int> p;for(int i=0;i<n;++i){if(s[i]=='1')p.push_back(i);else if(s[i]!='0')throw std::invalid_argument("binary");if(t[i]!='0'&&t[i]!='1')throw std::invalid_argument("binary");}
    std::uint64_t out=0;std::size_t k=0;for(int i=0;i<n;++i){
        if(t[i]=='1'){if(k==p.size())return {};out+=p[k++]-i;}
        else if(k<p.size()&&p[k]==i){if(k+1==p.size())return {};out+=p[k+1]-i;k+=2;}
    }return out;
}
class FibonacciWordLetterCounts{
    using U=std::uint64_t;using Counts=std::array<U,26>;using Positions=std::array<std::vector<U>,26>;
    std::array<Positions,2> pos_;std::vector<U> lengths_;std::vector<Counts> counts_;int root_=0;
    static int id(char c){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");return c-'a';}
    U prefix(U r,int c)const{int v=root_;U acc=0;while(v>=2){if(r<=lengths_[v-1])--v;else{r-=lengths_[v-1];acc+=counts_[v-1][c];v-=2;}}
        auto& p=pos_[v][c];return acc+(std::lower_bound(p.begin(),p.end(),r)-p.begin());}
public:
    FibonacciWordLetterCounts(std::string_view x,std::string_view y,U term,U horizon){
        if(!term||x.empty()||y.empty())throw std::invalid_argument("positive term, nonempty seeds");
        for(auto w:{x,y}){auto i=lengths_.size();lengths_.push_back(std::min<U>(w.size(),horizon));counts_.emplace_back();
            for(std::size_t j=0;j<w.size();++j){int c=id(w[j]);if(j<lengths_.back()){pos_[i][c].push_back(j);++counts_.back()[c];}}}
        auto add=[&](U a,U b){return a>=horizon-b?horizon:a+b;};
        if(term>=2){root_=1;while(U(root_+1)<term&&lengths_[root_]<horizon){
            auto u=root_;lengths_.push_back(add(lengths_[u],lengths_[u-1]));Counts cc{};
            for(int c=0;c<26;++c)cc[c]=add(counts_[u][c],counts_[u-1][c]);
            counts_.push_back(cc);++root_;
        }}
    }
    U size()const{return lengths_[root_];}
    U count(U l,U r,char c)const{int letter=id(c);if(l>r||r>size())throw std::out_of_range("Fibonacci word range");return prefix(r,letter)-prefix(l,letter);}
};
inline std::string winning_first_letters_in_substring_game(std::string_view s){
    SuffixTree st(s);auto nodes=st.nodes();std::vector<int> order{0};for(std::size_t i=0;i<order.size();++i)for(int v:nodes[order[i]].children)order.push_back(v);
    std::vector<bool> win(nodes.size());std::string letters;
    for(auto i=order.size();i-->0;){int u=order[i];for(int v:nodes[u].children){int delta=nodes[v].depth-nodes[u].depth;
            if(win[v]!=bool(delta%2)){win[u]=true;if(!u)letters.push_back(s[nodes[v].edge_begin]);}}}
    return letters;
}
inline int count_balanced_factor_mirror_words(std::string_view s){
    using namespace nested_words_detail;
    if(s.size()/2>=mod)throw std::length_error("factorials");
    const int n=int(s.size()/2);std::vector<int> fac(n+1,1),inv(n+1,1),invfac(n+1,1);
    for(int i=2;i<=n;++i){fac[i]=int(std::int64_t(fac[i-1])*i%mod);inv[i]=int(mod-std::int64_t(mod/i)*inv[mod%i]%mod);invfac[i]=int(std::int64_t(invfac[i-1])*inv[i]%mod);}
    std::map<std::vector<int>,int> ids;std::vector<std::vector<int>> open(1);std::int64_t ans=1;
    auto finish=[&](auto& kids){std::sort(kids.begin(),kids.end());ans=ans*fac[kids.size()]%mod;
        for(std::size_t l=0,r;l<kids.size();l=r){r=l+1;while(r<kids.size()&&kids[r]==kids[l])++r;ans=ans*invfac[r-l]%mod;}
        return ids.emplace(kids,int(ids.size())).first->second;};
    for(char c:s){if(c=='(')open.emplace_back();else if(c==')'&&open.size()>1){int shape=finish(open.back());open.pop_back();open.back().push_back(shape);}
        else throw std::invalid_argument("Dyck word");}if(open.size()!=1)throw std::invalid_argument("Dyck word");finish(open.back());return int(ans);
}
inline char last_letter_after_successor_partitions(std::string_view s){
    if(s.empty()||s.find_first_not_of("AB")!=s.npos)throw std::invalid_argument("nonempty AB word");
    return s.back()=='B'&&s.find("BA")==s.npos?'B':'A';
}
} // namespace eez::daily
