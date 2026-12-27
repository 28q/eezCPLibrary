#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderedWordChoiceAndRotationProfiles.hpp
// https://28q.github.io/eezCPLibrary/daily/string/OrderedWordChoiceAndRotationProfiles.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::optional<std::string> least_concatenation_of_exactly_k_word_cards(std::vector<std::string> w,std::size_t k){
    if(k>w.size())return {};
    std::stable_sort(w.begin(),w.end(),[](const auto& a,const auto& b){if(a.empty()!=b.empty())return a.empty();return a+b<b+a;});
    std::vector<std::optional<std::string>> dp(k+1);dp[0]="";for(auto i=w.size();i-- >0;)for(auto j=k;j>0;--j)if(dp[j-1]){auto v=w[i]+*dp[j-1];if(!dp[j]||v<*dp[j])dp[j]=std::move(v);}return dp[k];
}
inline std::uint64_t count_ordered_rotation_pairs_not_greater(std::string_view a,std::string_view b){
    if(a.size()!=b.size())throw std::invalid_argument("equal length");
    auto n=a.size();if(!n)return 0;if(n>std::size_t(std::numeric_limits<int>::max()/4))throw std::length_error("suffix index");
    std::string text;text.reserve(4*n);text.append(a).append(a).append(b).append(b);SuffixIndex ix(text);std::vector<int> p;for(int j=0;j<int(n);++j){p.push_back(j);p.push_back(2*int(n)+j);}
    std::sort(p.begin(),p.end(),[&](int x,int y){return ix.rank(x)<ix.rank(y);});std::uint64_t seen=0,out=0;
    for(std::size_t i=0,j;i<p.size();i=j){j=i+1;while(j<p.size()&&ix.lce(p[i],p[j])>=int(n))++j;std::uint64_t bs=0;for(auto h=i;h<j;++h)if(p[h]<int(n))++seen;else ++bs;out+=seen*bs;}return out;
}
struct OutsideQuoteRewrite{std::string word;std::vector<std::size_t> changed;};
inline std::optional<OutsideQuoteRewrite> rewrite_delimiters_outside_paired_quotes(std::string s,char delimiter=',',char quote='"',char to='.'){
    if(delimiter==quote)throw std::invalid_argument("distinct delimiter and quote");
    bool inside=false;std::vector<std::size_t> ids;
    for(std::size_t i=0;i<s.size();++i){if(s[i]==quote)inside=!inside;else if(!inside&&s[i]==delimiter){s[i]=to;ids.push_back(i);}}if(inside)return {};return OutsideQuoteRewrite{std::move(s),std::move(ids)};
}
inline std::vector<std::size_t> all_shifts_initial_derangement_lengths(std::string_view s){
    auto n=s.size();std::vector<std::size_t> lengths(n?n-1:0);for(std::size_t d=1;d<n;++d){std::size_t k=0;while(k<n-d&&s[k]!=s[k+d])++k;lengths[d-1]=k;}return lengths;
}
class DynamicSortedWordFactorIndex{
    std::string s_;std::array<std::set<std::size_t>,26> pos_;std::set<std::size_t> falls_;
    static int id(char c){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");return c-'a';}
    void refresh(std::size_t i){if(i&&i<s_.size()){if(s_[i-1]>s_[i])falls_.insert(i);else falls_.erase(i);}}
public:
    explicit DynamicSortedWordFactorIndex(std::string_view s):s_(s){for(std::size_t i=0;i<s_.size();++i){pos_[id(s_[i])].insert(i);refresh(i);}}
    void assign(std::size_t at,char c){int y=id(c);if(at>=s_.size())throw std::out_of_range("letter");int x=id(s_[at]);pos_[x].erase(at);pos_[y].insert(at);s_[at]=c;refresh(at);refresh(at+1);}
    bool is_sorted_global_factor(std::size_t l,std::size_t r)const{if(l>r||r>s_.size())throw std::out_of_range("substring");if(l==r)return true;
        auto p=falls_.upper_bound(l);if(p!=falls_.end()&&*p<r)return false;for(int c=id(s_[l])+1;c<id(s_[r-1]);++c)if(!pos_[c].empty()&&(*pos_[c].begin()<l||*pos_[c].rbegin()>=r))return false;return true;}
};
struct RotateAndPalindromize{std::uint64_t cost;std::size_t shifts;std::string word;};
inline RotateAndPalindromize minimize_left_rotation_and_palindrome_replacements(std::string_view s,std::uint32_t rotate,std::uint32_t replace){
    using U=std::uint64_t;auto n=s.size();if(!n)return {0,0,""};if(n>std::numeric_limits<std::size_t>::max()/2)throw std::length_error("index");constexpr U lim=std::numeric_limits<U>::max();
    std::optional<U> best;std::size_t at=0;for(std::size_t d=0;d<n;++d){if(rotate&&d>lim/rotate)break;U val=U(d)*rotate;if(best&&val>=*best)break;
        std::size_t bad=0;for(std::size_t i=0;i<n/2;++i)bad+=s[(d+i)%n]!=s[(d+n-i-1)%n];if(replace&&bad>(lim-val)/replace)continue;val+=U(bad)*replace;if(!best||val<*best){best=val;at=d;}}
    if(!best)throw std::overflow_error("minimum cost");
    std::string w(s.substr(at));w+=s.substr(0,at);for(std::size_t i=0;i<n/2;++i)w[n-i-1]=w[i];return {*best,at,w};
}
struct OrderedWordBagsPlan{std::vector<std::pair<std::size_t,std::size_t>> choices;};
inline std::optional<OrderedWordBagsPlan> minimum_ordered_bag_word_assembly(std::string_view t,const std::vector<std::vector<std::string>>& bags){
    auto n=t.size(),m=bags.size();std::vector<std::size_t>d(n+1,m+1);d[0]=0;std::vector<std::vector<std::size_t>> chosen;chosen.reserve(m);
    for(auto& bag:bags){auto next=d;chosen.emplace_back(n+1,bag.size());for(std::size_t i=0;i<=n;++i)if(d[i]<=m)for(std::size_t j=0;j<bag.size();++j){auto l=bag[j].size();
            if(l<=n-i&&d[i]+1<next[i+l]&&t.substr(i,l)==bag[j]){next[i+l]=d[i]+1;chosen.back()[i+l]=j;}}
        d.swap(next);}
    if(d[n]>m)return {};
    OrderedWordBagsPlan p;for(auto i=m;i-- >0;){auto j=chosen[i][n];if(j<bags[i].size()){p.choices.emplace_back(i,j);n-=bags[i][j].size();}}std::reverse(p.choices.begin(),p.choices.end());return p;
}
class EarlierWordEndEditIndex{
    struct Node{std::array<std::size_t,26> next{};std::size_t length=std::string::npos,word=0;};std::vector<Node> nodes_{1};std::size_t words_=0;
public:
    struct Answer{std::size_t cost;std::optional<std::size_t> prior;std::size_t shared;};
    Answer nearest_then_insert(std::string_view s){if(s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase");
        Answer best{s.size(),{},0};std::size_t v=0;for(std::size_t i=0;i<s.size();++i){int c=s[i]-'a';auto child=nodes_[v].next[c];if(!child){child=nodes_.size();nodes_[v].next[c]=child;nodes_.emplace_back();}v=child;
            auto& node=nodes_[v];if(node.length!=s.npos){auto add=node.length-(i+1),rem=s.size()-(i+1);if(add<=best.cost&&rem<best.cost-add)best={rem+add,node.word,i+1};}
            if(s.size()<node.length){node.length=s.size();node.word=words_;}}++words_;return best;}
};
inline std::uint32_t count_distinct_nonempty_square_subsequence_roots(std::string_view s,std::uint32_t mod=998244353){
    if(!mod)throw std::invalid_argument("positive modulus");
    using U=std::uint64_t;auto n=s.size();U answer=0;
    for(std::size_t p=1;p<n;++p){auto m=n-p;std::vector<std::vector<std::uint32_t>> d(p+1,std::vector<std::uint32_t>(m+1,1%mod));std::array<std::size_t,256> earlier{};
        for(std::size_t i=1;i<=p;++i){auto c=static_cast<unsigned char>(s[i-1]);std::size_t last=0;for(std::size_t j=1;j<=m;++j){
                if(s[i-1]==s[p+j-1])last=j;
                U v=d[i-1][j];if(last){v+=d[i-1][last-1];if(earlier[c])v+=U(mod)-d[earlier[c]-1][last-1];}d[i][j]=std::uint32_t(v%mod);}earlier[c]=i;}
        answer=(answer+d[p][m]+mod-d[p-1][m])%mod;}return std::uint32_t(answer);
}
struct ScopeLetterError{std::size_t position;std::optional<std::size_t> previous;};
inline std::optional<ScopeLetterError> first_scoped_letter_conflict(std::string_view s){
    std::array<std::size_t,26> active;active.fill(s.npos);std::vector<std::vector<int>> scopes(1);std::vector<std::size_t> opens;
    for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c=='('){scopes.emplace_back();opens.push_back(i);}else if(c==')'){if(scopes.size()==1)return ScopeLetterError{i,{}};for(int x:scopes.back())active[x]=s.npos;scopes.pop_back();opens.pop_back();}
        else if(c>='a'&&c<='z'){int x=c-'a';if(active[x]!=s.npos)return ScopeLetterError{i,active[x]};active[x]=i;scopes.back().push_back(x);}else return ScopeLetterError{i,{}};}
    if(!opens.empty())return ScopeLetterError{opens.front(),{}};
    return {};
}
} // namespace eez::daily
