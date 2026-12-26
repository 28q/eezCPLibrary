#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSamplingAndLocalMoves.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordSamplingAndLocalMoves.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::string normalize_chase_pair(std::string_view s,char left='W',char mover='A',char trail='C'){
    if(left==mover||left==trail||mover==trail)throw std::invalid_argument("three distinct bytes required");
    std::string out;out.reserve(s.size());std::size_t run=0;
    for(char c:s){if(c==left)++run;else if(c==mover){out+=mover;out.append(run,trail);run=0;}else{out.append(run,left);run=0;out+=c;}}
    out.append(run,left);return out;
}
inline char repeated_case_complement_letter(std::string_view validated_base,std::uint64_t zero_based){
    if(validated_base.empty())throw std::invalid_argument("nonempty base required");
    auto n=validated_base.size();char c=validated_base[zero_based%n];bool flip=std::popcount(zero_based/n)%2!=0;
    if(c>='a'&&c<='z')return flip?char('A'+(c-'a')):c;
    if(c>='A'&&c<='Z')return flip?char('a'+(c-'A')):c;
    throw std::invalid_argument("queried base symbol is not an ASCII letter");
}
inline std::uint32_t distinct_nonadjacent_source_subsequences(std::string_view s,std::uint32_t mod=1'000'000'007){
    if(!mod)throw std::invalid_argument("positive modulus");
    std::array<std::uint32_t,256> ends{};std::uint32_t total=1%mod,earlier=total;
    for(unsigned char c:s){auto next=static_cast<std::uint32_t>((std::uint64_t(total)+mod-ends[c]+earlier)%mod);ends[c]=earlier;earlier=total;total=next;}
    return static_cast<std::uint32_t>((std::uint64_t(total)+mod-1)%mod);
}
class PrefixBlockedWordInventory {
    struct Node{std::array<int,26> next{};std::size_t free=0;bool blocked=false;};std::vector<Node> nodes_{1};
    static void check(std::string_view s){for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument("lowercase required");}
    std::optional<std::vector<int>> path(std::string_view s){
        check(s);int v=0;std::vector<int> p{v};if(nodes_[v].blocked)return {};
        for(char c:s){auto k=c-'a';int u=nodes_[v].next[k];if(!u){
            if(nodes_.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error("trie too large");
            u=int(nodes_.size());nodes_.emplace_back();nodes_[v].next[k]=u;}v=u;if(nodes_[v].blocked)return {};p.push_back(v);}
        return p;
    }
public:
    std::size_t count()const{return nodes_[0].free;}
    std::size_t add_word(std::string_view s){auto p=path(s);if(!p)return count();
        if(count()==std::numeric_limits<std::size_t>::max())throw std::overflow_error("word multiplicity");
        for(int v:*p)++nodes_[v].free;
        return count();}
    std::size_t block_prefix(std::string_view s){auto p=path(s);if(!p)return count();
        int v=p->back();auto n=nodes_[v].free;nodes_[v].blocked=true;for(int x:*p)nodes_[x].free-=n;return count();}
};
struct RotateSingleWordInterval {std::size_t left,right;std::string word;};
inline RotateSingleWordInterval least_after_one_left_interval_rotation(std::string s){
    auto n=s.size();std::size_t l=0;while(l+1<n&&static_cast<unsigned char>(s[l])<=static_cast<unsigned char>(s[l+1]))++l;
    if(l+1>=n)return {0,n?1u:0u,std::move(s)};
    std::size_t r=l+1;while(r<n&&static_cast<unsigned char>(s[r])<=static_cast<unsigned char>(s[l]))++r;
    std::rotate(s.begin()+l,s.begin()+l+1,s.begin()+r);return {l,r,std::move(s)};
}
inline std::uint64_t count_substrings_avoiding_subsequence(std::string_view s,std::string_view t){
    using U=std::uint64_t;if(t.empty())return 0;std::array<std::vector<std::size_t>,256> ranks;
    for(std::size_t j=t.size();j-- >0;)ranks[static_cast<unsigned char>(t[j])].push_back(j);
    std::vector<std::size_t> newest(t.size());U ans=0;for(std::size_t i=0;i<s.size();++i){
        for(auto j:ranks[static_cast<unsigned char>(s[i])])newest[j]=j?newest[j-1]:i+1;
        auto extra=i+1-newest.back();if(extra>std::numeric_limits<U>::max()-ans)throw std::overflow_error("substring count");ans+=extra;}
    return ans;
}
inline std::uint64_t count_substrings_repairable_by_one_mirror_change(std::string_view s){
    if(s.size()>=std::size_t(std::numeric_limits<int>::max())/2)throw std::length_error("mirror LCE input limit");
    const int n=static_cast<int>(s.size());std::string joined(s);joined.append(s.rbegin(),s.rend());SuffixIndex idx(joined);
    auto radius=[&](int left,int right){
        int bound=std::min(left,n-right);if(!bound)return 0;
        int rev=2*n-left;int a=std::min(bound,idx.lce(rev,right));if(a==bound)return a;
        ++a;if(a<bound)a+=std::min(bound-a,idx.lce(rev+a,right+a));return a;};
    std::uint64_t ans=n;for(int i=0;i<n;++i){ans+=radius(i,i+1);ans+=radius(i,i);}return ans;
}
inline std::string exact_sum_of_decimal_substrings(std::string_view s){
    using U=std::uint64_t;constexpr auto top=std::numeric_limits<U>::max();
    U active=0;for(std::size_t j=0;j<s.size();++j){if(s[j]<'0'||s[j]>'9')throw std::invalid_argument("decimal digits required");
        U d=s[j]-'0';if(d&&(j+1)>(top-active)/d)throw std::overflow_error("decimal column accumulator");
        active+=U(j+1)*d;}
    U carry=0;std::string rev;for(std::size_t j=s.size();j>0;--j){
        // Split into tens/ones before summing to avoid overflow in active+carry.
        U ones=active%10+carry%10;rev+=char('0'+ones%10);carry=active/10+carry/10+ones/10;active-=U(j)*U(s[j-1]-'0');}
    while(carry){rev+=char('0'+carry%10);carry/=10;}while(rev.size()>1&&rev.back()=='0')rev.pop_back();
    if(rev.empty())return "0";
    return std::string(rev.rbegin(),rev.rend());
}
inline std::optional<std::uint64_t> shortest_common_regular_sampling_length(std::string_view a,std::string_view b){
    if(a.empty()||b.empty())throw std::invalid_argument("nonempty sampled words required");
    auto n=a.size(),m=b.size(),g=std::gcd(n,m);
    for(std::size_t i=0;i<g;++i)if(a[i*(n/g)]!=b[i*(m/g)])return {};
    if(n/g>std::numeric_limits<std::uint64_t>::max()/m)throw std::overflow_error("sampling period");
    return std::uint64_t(n/g)*m;
}
struct SplitCDirectedSwaps {std::string converted;std::uint64_t adjacent_swaps;};
inline std::optional<SplitCDirectedSwaps> convert_c_then_slide_a_right(std::string_view x,std::string_view y){
    if(x.find_first_not_of("ABC")!=x.npos||y.find_first_not_of("ABC")!=y.npos)throw std::invalid_argument("ABC words required");
    if(x.size()!=y.size())return {};
    std::string w(x);std::uint64_t moves=0;std::size_t l=0;for(std::size_t r=0;r<=w.size();++r){
        if(r<w.size()&&y[r]!='C')continue;
        if(r<w.size()&&w[r]!='C')return {};
        std::size_t src=0,tgt=0,supply=0;for(auto j=l;j<r;++j){src+=w[j]=='A';supply+=w[j]=='C';tgt+=y[j]=='A';}
        if(src>tgt||tgt-src>supply)return {};
        auto need=tgt-src;for(auto j=l;j<r;++j)if(w[j]=='C'){if(need){w[j]='A';--need;}else w[j]='B';}
        std::size_t next=l;for(auto j=l;j<r;++j)if(y[j]=='A'){
            while(next<r&&w[next]!='A')++next;
            if(next>j)return {};
            if(j-next>std::numeric_limits<std::uint64_t>::max()-moves)throw std::overflow_error("swap count");
            moves+=j-next;++next;}
        if(r==w.size())break;
        l=r+1;
    }return SplitCDirectedSwaps{std::move(w),moves};
}
}
