#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixErasureAndScreenPlans.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PrefixErasureAndScreenPlans.hpp.html
#include "Manacher.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::vector<std::size_t> count_first_or_second_erasure_words_by_length(std::string_view s){
    auto n=s.size();std::vector<std::size_t> ans(n+1);ans[0]=1;std::array<bool,256> seen{};std::size_t count=0;
    for(std::size_t i=0;i<n;++i){auto c=static_cast<unsigned char>(s[i]);if(!seen[c]){seen[c]=true;++count;}ans[n-i]=count;}return ans;
}
struct DisagreeingPrefixBag {std::size_t deletions;std::string word;};
inline DisagreeingPrefixBag minimum_deletions_to_disagree_with_prefix(std::string_view s){
    std::array<std::size_t,256> supply{},demand{};for(unsigned char c:s)++supply[c];auto n=s.size();std::size_t k=0;
    for(;k<n;++k){auto c=static_cast<unsigned char>(s[k]);if(demand[c]==n-supply[c])break;++demand[c];}
    std::string t;t.reserve(k);auto rem=n;
    for(std::size_t i=0;i<k;++i){auto bad=static_cast<unsigned char>(s[i]);std::size_t forced=256,any=256;
        for(std::size_t c=0;c<256;++c)if(c!=bad&&supply[c]){if(any==256)any=c;if(demand[c]==rem-supply[c])forced=c;}
        auto c=forced==256?any:forced;if(c==256)throw std::logic_error("assignment feasibility");
        t+=static_cast<char>(c);--demand[bad];--supply[c];--rem;}
    return {n-k,std::move(t)};
}
struct LargestSubsequenceRotationSort {std::size_t moves;std::vector<std::size_t> first_indices;};
inline std::optional<LargestSubsequenceRotationSort> sort_by_largest_subsequence_rotations(std::string s){
    auto n=s.size();std::vector<std::size_t> p;int high=-1;for(std::size_t i=n;i-- >0;){int c=static_cast<unsigned char>(s[i]);if(c>=high){p.push_back(i);high=c;}}
    std::reverse(p.begin(),p.end());std::size_t m=0;for(auto j:p)m+=static_cast<unsigned char>(s[j])==high;
    for(std::size_t j=0;j<p.size()/2;++j)std::swap(s[p[j]],s[p[p.size()-1-j]]);
    if(!std::is_sorted(s.begin(),s.end(),[](char a,char b){return static_cast<unsigned char>(a)<static_cast<unsigned char>(b);}))return {};
    return LargestSubsequenceRotationSort{p.size()-m,std::move(p)};
}
inline std::uint64_t total_lengths_after_boundary_pair_collapses(const std::vector<std::string>& words){
    using U=std::uint64_t;struct Node{std::array<std::size_t,26> child{};U count=0;};
    std::vector<Node> trie(1);U total=0;for(auto& w:words){std::size_t v=0;if(w.size()>std::numeric_limits<U>::max()-total)throw std::overflow_error("word length sum");total+=w.size();
        for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument("lowercase words required");int d=c-'a';auto q=trie[v].child[d];
            if(!q){q=trie.size();trie.emplace_back();trie[v].child[d]=q;}v=q;++trie[v].count;}}
    U ans=0;for(auto& w:words){U removed=0;std::size_t v=0;for(auto it=w.rbegin();it!=w.rend();++it){v=trie[v].child[*it-'a'];if(!v)break;removed+=trie[v].count;}
        // For fixed a, sum_b LCP(reverse(a),b) <= sum_b |b|.
        U right=total-removed;
        // |a|*M-removed can exceed uint64 before subtraction even if the total would fit;
        // compute as a sum over depth of M - matching_count instead.
        U left=0;v=0;bool active=true;for(auto it=w.rbegin();it!=w.rend();++it){
            if(active){v=trie[v].child[*it-'a'];active=v!=0;}U amount=words.size()-(active?trie[v].count:0);
            if(amount>std::numeric_limits<U>::max()-left)throw std::overflow_error("collapse length");
            left+=amount;}
        if(left>std::numeric_limits<U>::max()-ans||right>std::numeric_limits<U>::max()-ans-left)throw std::overflow_error("collapse length");
        ans+=left+right;}
    return ans;
}
inline std::string edit_by_case_sensitive_backspaces(std::string_view keys){
    std::array<std::size_t,2> skip{};std::string rev;for(auto it=keys.rbegin();it!=keys.rend();++it){char c=*it;
        if(c=='b'||c=='B'){++skip[c=='B'];continue;}bool upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))throw std::invalid_argument("ASCII letter keys required");
        if(skip[upper])--skip[upper];else rev+=c;}
    return {rev.rbegin(),rev.rend()};
}
class NonpalindromicLengthSumIndex {
    Manacher pal_;std::vector<std::size_t> dist1_,dist2_;
public:
    explicit NonpalindromicLengthSumIndex(std::string_view s):pal_(s),dist1_(s.size()+1),dist2_(s.size()+1){
        for(std::size_t i=0;i<s.size();++i){dist1_[i+1]=dist1_[i]+(i&&s[i]!=s[i-1]);dist2_[i+1]=dist2_[i]+(i>=2&&s[i]!=s[i-2]);}}
    std::uint64_t sum(std::size_t l,std::size_t r)const{if(l>r||r>=dist1_.size())throw std::out_of_range("word interval");
        auto n=r-l;if(n<2||dist1_[r]==dist1_[l+1])return 0;
        using U=std::uint64_t;U half=n/2;auto times=[](U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error("length sum");return a*b;};
        if(n<=2||dist2_[r]==dist2_[l+2])return times(half,half+1);
        U even=n%2?(n-1)/2:n/2,odd=n%2?n:n-1;U base=times(even,odd)-1;
        if(!pal_.is_palindrome(l,r)){if(n>std::numeric_limits<U>::max()-base)throw std::overflow_error("length sum");base+=n;}
        return base;
    }
};
struct SortedBinaryCutPlan {std::vector<std::pair<std::size_t,std::size_t>> pieces;std::vector<std::size_t> order;};
inline SortedBinaryCutPlan minimum_pieces_for_sorted_binary_rearrangement(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary word required");
    SortedBinaryCutPlan plan;std::array<std::vector<std::size_t>,3> groups;bool used=false;
    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;std::size_t kind=s[l]=='0'?0:2;
        if(!used&&!kind&&r<s.size()){used=true;kind=1;while(r<s.size()&&s[r]=='1')++r;}
        groups[kind].push_back(plan.pieces.size());plan.pieces.emplace_back(l,r);l=r;}
    for(auto& group:groups)plan.order.insert(plan.order.end(),group.begin(),group.end());
    return plan;
}
struct FactorAndSubsequenceSuperword {std::string word;std::size_t factor_start;};
inline FactorAndSubsequenceSuperword shortest_containing_factor_and_subsequence(std::string_view factor,std::string_view embedded){
    std::size_t best=0,l=0;for(std::size_t i=0;i<embedded.size()&&embedded.size()-i>best;++i){auto j=i;for(char c:factor){if(c==embedded[j]){++j;if(j==embedded.size())break;}}
        if(j-i>best){l=i;best=j-i;}}
    auto pre=std::string(embedded.substr(0,l));pre+=factor;pre+=embedded.substr(l+best);return {std::move(pre),l};
}
struct TwoDisplayTyping {std::size_t seconds,shared_prefix;};
inline TwoDisplayTyping minimum_two_display_typing(std::string_view a,std::string_view b){
    std::size_t l=0;while(l<a.size()&&l<b.size()&&a[l]==b[l])++l;auto copy=l>1?l:0;
    auto right=b.size()-copy;if(copy)++right;
    if(a.size()>std::numeric_limits<std::size_t>::max()-right)throw std::overflow_error("typing count");
    return {a.size()+right,copy};
}
struct DecrementLeftSwapPlan {std::string word;std::vector<std::pair<std::size_t,std::size_t>> moves;};
inline DecrementLeftSwapPlan greatest_decimal_by_paid_left_steps(std::string s){
    if(s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("decimal digits required");
    DecrementLeftSwapPlan out{};for(std::size_t i=0;i<s.size();++i){auto best=i;int value=s[i]-'0';
        for(std::size_t d=1;d<=9&&d<s.size()-i;++d){int cand=(s[i+d]-'0')-int(d);if(cand>value){best=i+d;value=cand;}}
        if(best!=i){std::rotate(s.begin()+i,s.begin()+best,s.begin()+best+1);s[i]=char('0'+value);out.moves.emplace_back(best,i);}}
    out.word=std::move(s);return out;
}
}
