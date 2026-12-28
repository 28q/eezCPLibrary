#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BoundariesAndLetterWindows.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BoundariesAndLetterWindows.hpp.html
#include "AhoCorasick.hpp"
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {

// Return input positions, not byte values. A same-byte cross swap is legal.
inline std::optional<std::pair<std::size_t,std::size_t>> one_cross_swap_balancing_alphabets(
        std::string_view a,std::string_view b) {
    std::array<std::size_t,256> ac{},bc{},ai{},bi{};
    int ad=0,bd=0;
    for(std::size_t i=0;i<a.size();++i){unsigned char x=a[i];if(!ac[x]++){ai[x]=i;++ad;}}
    for(std::size_t i=0;i<b.size();++i){unsigned char x=b[i];if(!bc[x]++){bi[x]=i;++bd;}}
    for(unsigned x=0;x<256;++x) if(ac[x]) {
        for(unsigned y=0;y<256;++y) if(bc[y]) {
            bool ok=x==y ? ad==bd : ad-int(ac[x]==1)+int(!ac[y])==bd-int(bc[y]==1)+int(!bc[x]);
            if(ok)return std::pair{ai[x],bi[y]};
        }
    }
    return std::nullopt;
}
inline std::pair<std::size_t,std::size_t> shortest_after_matching_end_run_erasures(std::string_view s){
    std::size_t l=0,r=s.size();while(r-l>=2&&s[l]==s[r-1]){
        char c=s[l];while(l<r&&s[l]==c)++l;
        while(l<r&&s[r-1]==c)--r;
    }return {l,r};
}
inline std::optional<std::pair<std::size_t,std::size_t>> largest_fragment_among_k_pieces(std::string_view s,std::size_t k){
    auto n=s.size();if(!k||k>n)return {};
    if(k==1)return std::pair<std::size_t,std::size_t>{0,n};
    std::size_t i=0,j=1,d=0;while(j+d<n){auto a=static_cast<unsigned char>(s[i+d]),b=static_cast<unsigned char>(s[j+d]);
        if(a==b){++d;continue;}if(a<b){i=std::max(i+d+1,j);j=i+1;}else j+=d+1;d=0;}
    return std::pair{i,i+std::min(n-i,n-k+1)};
}
inline std::optional<std::pair<std::size_t,std::size_t>> shortest_three_literal_gap_match(std::string_view s,std::string_view left,
                                                                                        std::string_view middle,std::string_view right){
    auto a=kmp_occurrences(s,left),b=kmp_occurrences(s,middle),c=kmp_occurrences(s,right);std::size_t x=0,y=0;
    std::optional<std::pair<std::size_t,std::size_t>> ans;for(auto j:b){
        while(x<a.size()&&a[x]+left.size()<=j)++x;
        while(y<c.size()&&c[y]<j+middle.size())++y;
        if(x&&y<c.size()){auto l=a[x-1],r=c[y]+right.size();if(!ans||r-l<ans->second-ans->first||(r-l==ans->second-ans->first&&l<ans->first))ans=std::pair{l,r};}
    }return ans;
}
inline std::uint64_t count_decimal_substrings_divisible_by_last_digit(std::string_view s){
    using U=std::uint64_t;U ans=0;std::array<std::array<U,9>,10> dp{};
    for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument("decimal digits required");unsigned d=c-'0';
        for(unsigned m=1;m<=9;++m){std::array<U,9> row{};row[d%m]=1;
            for(unsigned r=0;r<m;++r)row[(10*r+d)%m]+=dp[m][r];
            dp[m]=row;}
        if(d){if(dp[d][0]>std::numeric_limits<U>::max()-ans)throw std::overflow_error("substring count");ans+=dp[d][0];}}
    return ans;
}
inline std::uint64_t count_legal_initial_swap_name_pairs(const std::vector<std::string>& names){
    using U=std::uint64_t;std::map<std::string,std::uint32_t> mask;std::array<U,26> totals{};std::array<std::array<U,26>,26> both{};
    for(auto& s:names){if(s.empty()||s[0]<'a'||s[0]>'z')throw std::invalid_argument("nonempty name with lowercase initial required");
        unsigned c=s[0]-'a';auto& v=mask[s.substr(1)];if(v&(1u<<c))throw std::invalid_argument("duplicate input name");v|=1u<<c;++totals[c];}
    for(auto& [suffix,v]:mask){(void)suffix;for(auto x=v;x;x&=x-1){auto i=std::countr_zero(x);for(auto y=x&(x-1);y;y&=y-1)++both[i][std::countr_zero(y)];}}
    U ans=0;for(int i=0;i<26;++i)for(int j=i+1;j<26;++j){auto a=totals[i]-both[i][j],b=totals[j]-both[i][j];
        if(a&&b>((std::numeric_limits<U>::max()-ans)/2)/a)throw std::overflow_error("naming pairs");
        ans+=2*a*b;}
    return ans;
}
struct DisjointPalindromeEmbeddings {std::size_t product;std::vector<std::size_t> left,right;};
inline DisjointPalindromeEmbeddings maximum_disjoint_subsequence_palindrome_product(std::string_view s,unsigned max_n=21){
    auto n=s.size();if(n>max_n||n>24)throw std::length_error("subset DP length cap");
    using M=std::uint32_t;M lim=M(1)<<n;std::vector<bool> pal(lim);pal[0]=true;std::vector<M> best(lim);
    for(M m=1;m<lim;++m){auto l=std::countr_zero(m);int r=int(std::bit_width(m))-1;pal[m]=(l==r)||(s[l]==s[r]&&pal[m^(M(1)<<l)^(M(1)<<r)]);
        if(pal[m])best[m]=m;else for(M v=m;v;v&=v-1){auto p=best[m^(v&(~v+1))];if(std::popcount(p)>std::popcount(best[m]))best[m]=p;}}
    M x=0,y=0;std::size_t top=0;for(M m=1;m<lim;++m)if(pal[m]){M q=best[(lim-1)^m];auto score=std::size_t(std::popcount(m))*std::popcount(q);if(score>top){top=score;x=m;y=q;}}
    DisjointPalindromeEmbeddings out{top,{},{}};for(std::size_t i=0;i<n;++i){if(x>>i&1)out.left.push_back(i);if(y>>i&1)out.right.push_back(i);}return out;
}
inline std::pair<std::size_t,std::size_t> longest_window_without_dictionary_factor(std::string_view s,const std::vector<std::string>& forbidden){
    AhoCorasick ac(forbidden);std::vector<std::size_t> shortest(ac.states(),s.npos);for(std::size_t i=0;i<forbidden.size();++i)shortest[ac.terminal_state(i)]=std::min(shortest[ac.terminal_state(i)],forbidden[i].size());
    for(int v:ac.bfs_order())if(v)shortest[v]=std::min(shortest[v],shortest[ac.failure(v)]);
    std::pair<std::size_t,std::size_t> best{0,0};std::size_t l=0;int v=0;for(std::size_t j=0;j<s.size();++j){
        v=ac.advance(v,s[j]);auto h=shortest[v];if(!h)continue;
        if(h!=s.npos)l=std::max(l,j+2-h);
        if(j+1-l>best.second-best.first)best={l,j+1};}return best;
}
class LongestSuffixDictionaryChoice {
    struct Node{std::array<std::size_t,26> child{};std::size_t len=std::string::npos,id=std::string::npos;};std::vector<Node> nodes_{1};
public:
    explicit LongestSuffixDictionaryChoice(const std::vector<std::string>& words){
        for(std::size_t i=0;i<words.size();++i){auto& s=words[i];std::size_t v=0;auto offer=[&](){if(s.size()<nodes_[v].len){nodes_[v].len=s.size();nodes_[v].id=i;}};offer();
            for(auto it=s.rbegin();it!=s.rend();++it){if(*it<'a'||*it>'z')throw std::invalid_argument("lowercase dictionary");int d=*it-'a';auto w=nodes_[v].child[d];
                if(!w){w=nodes_.size();nodes_.emplace_back();nodes_[v].child[d]=w;}v=w;offer();}}}
    std::optional<std::size_t> choose(std::string_view s)const{if(s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase query");
        std::size_t v=0;for(auto it=s.rbegin();it!=s.rend();++it){auto j=nodes_[v].child[*it-'a'];if(!j)break;v=j;}
        if(nodes_[v].id==s.npos)return {};
        return nodes_[v].id;}
};
inline std::uint64_t count_uniform_repetitions_with_local_jumps(std::string_view s,std::size_t k,unsigned max_jump=2){
    if(!k||s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase word and positive repeat count required");
    using U=std::uint64_t;U ans=0;for(std::size_t groups=1;groups<=26&&groups<=s.size()/k;++groups){
        auto len=groups*k;std::array<std::size_t,26> count{};std::size_t exact=0,l=0;
        auto touch=[&](unsigned c,bool add){auto& z=count[c];exact-=z==k;if(add)++z;else --z;exact+=z==k;};
        for(std::size_t i=0;i<s.size();++i){if(i&&std::size_t(std::max(s[i],s[i-1])-std::min(s[i],s[i-1]))>max_jump){
                while(l<i)touch(s[l++]-'a',false);}
            touch(s[i]-'a',true);if(i-l+1>len)touch(s[l++]-'a',false);
            if(i-l+1==len&&exact==groups){if(ans==std::numeric_limits<U>::max())throw std::overflow_error("window count");++ans;}}
    }return ans;
}
inline std::size_t shortest_equal_anagram_block_width(std::string_view s){
    auto n=s.size();if(!n)return 0;for(std::size_t w=1;w<n;++w)if(n%w==0){
        std::array<std::size_t,256> first{};for(std::size_t i=0;i<w;++i)++first[static_cast<unsigned char>(s[i])];bool ok=true;
        for(auto j=w;j<n&&ok;j+=w){std::array<std::size_t,256> count{};for(auto i=j;i<j+w;++i)++count[static_cast<unsigned char>(s[i])];ok=count==first;}if(ok)return w;}
    return n;
}
}
