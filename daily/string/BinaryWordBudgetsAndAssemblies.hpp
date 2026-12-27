#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryWordBudgetsAndAssemblies.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BinaryWordBudgetsAndAssemblies.hpp.html
#include "WordMorphismsAndCutProfiles.hpp"
#include <algorithm>
#include <array>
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
inline std::string minimize_equal_adjacent_bigram_collisions(std::size_t n,int alphabet){
    if(alphabet<1||alphabet>26)throw std::invalid_argument("alphabet size");
    std::vector<int> edge(alphabet),walk{0},vertices;while(!walk.empty()){auto u=walk.back();if(edge[u]<alphabet){walk.push_back(edge[u]++);}else{vertices.push_back(u);walk.pop_back();}}
    std::reverse(vertices.begin(),vertices.end());vertices.pop_back();std::string ans;ans.reserve(n);for(std::size_t i=0;i<n;++i)ans+=static_cast<char>('a'+vertices[i%vertices.size()]);return ans;
}
inline std::pair<std::uint64_t,std::string> fill_binary_holes_minimizing_pair_penalties(std::string s,std::uint32_t c01,std::uint32_t c10){
    using I=std::int64_t;using U=std::uint64_t;if(s.find_first_not_of("01?")!=s.npos)throw std::invalid_argument("binary wildcard word");
    auto n=s.size();bool inv=c01>c10;if(inv){std::swap(c01,c10);for(auto& c:s)if(c!='?')c=c=='0'?'1':'0';}
    std::size_t a=n,b=n?n-1:0;if(a%2)b/=2;else a/=2;constexpr U lim=std::numeric_limits<I>::max();
    if(n>lim||(c10&&a&&b>lim/c10/a))throw std::length_error("pair cost bound");
    I A=0,B=0,value=0;for(char c:s){if(c=='0'){value+=B*c10;++A;}else{value+=A*c01;++B;}}
    I left0=0,left1=0,best=value;std::size_t split=0;for(std::size_t i=0;i<n;++i){if(s[i]=='?'){
            auto right0=A-left0,right1=B-left1-1;value-=left0*c01+right0*c10;value+=left1*c10+right1*c01;++A;--B;++left0;
            if(value<best){best=value;split=i+1;}}else if(s[i]=='0')++left0;else ++left1;}
    for(std::size_t i=0;i<n;++i){if(s[i]=='?')s[i]=i<split?'0':'1';if(inv)s[i]=s[i]=='0'?'1':'0';}return {U(best),s};
}
inline std::optional<std::vector<std::size_t>> palindrome_from_ordered_short_pieces(const std::vector<std::string>& w){
    for(auto& s:w)if(s.empty()||s.size()>3||s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("words of length 1..3");
    std::map<std::string,std::size_t> seen;for(std::size_t i=0;i<w.size();++i){auto s=w[i],r=s;std::reverse(r.begin(),r.end());if(s==r)return std::vector<std::size_t>{i};
        auto find=[&](const auto& key)->std::optional<std::vector<std::size_t>>{auto p=seen.find(key);if(p==seen.end())return {};return std::vector<std::size_t>{p->second,i};};
        if(auto p=find(r))return p;
        if(s.size()==3){if(auto p=find(r.substr(0,2)))return p;}else if(s.size()==2){for(char c='a';c<='z';++c)if(auto p=find(r+c))return p;}
        seen.try_emplace(s,i);}return {};
}
struct BinaryNeighborSumPlan{std::uint64_t sum,used;std::string word;};
inline BinaryNeighborSumPlan minimize_adjacent_binary_decimal_sum(std::string s,std::uint64_t budget){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary");
    auto n=s.size();if(n<2)return {0,0,s};std::uint64_t used=0;auto r=s.rfind('1');if(r!=s.npos&&n-1-r<=budget){used=n-1-r;std::swap(s.back(),s[r]);}
    auto l=s.find('1');if(l<n-1&&l<=budget-used){used+=l;std::swap(s.front(),s[l]);}
    std::uint64_t sum=0;for(std::size_t j=1;j<n;++j){unsigned delta=10*(s[j-1]-'0')+s[j]-'0';if(sum>std::numeric_limits<std::uint64_t>::max()-delta)throw std::overflow_error("adjacent sum");sum+=delta;}return {sum,used,std::move(s)};
}
struct ExceptOneFlipSchedule{std::string word;std::vector<std::uint64_t> except;};
inline ExceptOneFlipSchedule lex_greatest_after_all_but_one_bit_flips(std::string s,std::uint64_t rounds){
    if(s.find_first_not_of("01")!=s.npos||(s.empty()&&rounds))throw std::invalid_argument("binary and selectable index");
    std::vector<std::uint64_t> count(s.size());auto left=rounds;
    for(std::size_t i=0;i<s.size();++i){int bit=(s[i]-'0')^int(rounds%2);if(i+1==s.size()){count[i]=left;bit^=int(left%2);}else if(!bit&&left){count[i]=1;--left;bit=1;}s[i]=char('0'+bit);}
    return {s,std::move(count)};
}
inline std::pair<std::size_t,std::string> replace_to_equal_positive_letter_counts(std::string s){
    std::array<std::size_t,26> freq{};for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");++freq[c-'a'];}
    if(s.empty())return {0,s};
    std::array<int,26> order{};for(int i=0;i<26;++i)order[i]=i;
    std::sort(order.begin(),order.end(),[&](int a,int b){return freq[a]!=freq[b]?freq[a]>freq[b]:a<b;});
    std::size_t retained=0;int kinds=1;for(int d=1;d<=26;++d)if(s.size()%d==0){std::size_t keep=0;for(int i=0;i<d;++i)keep+=std::min(freq[order[i]],s.size()/d);if(keep>retained){retained=keep;kinds=d;}}
    std::array<std::size_t,26> need{};for(int i=0;i<kinds;++i)need[order[i]]=s.size()/kinds;std::vector<std::size_t> holes;
    for(std::size_t i=0;i<s.size();++i){int c=s[i]-'a';if(need[c])--need[c];else holes.push_back(i);}
    for(int c=0;c<26;++c)while(need[c]){--need[c];s[holes.back()]=char('a'+c);holes.pop_back();}
    return {s.size()-retained,s};
}
inline std::uint64_t count_word_pairs_missing_one_with_odd_counts(const std::vector<std::string>& words,int alphabet=26){
    if(alphabet<2||alphabet>26)throw std::invalid_argument("alphabet size");
    using M=std::uint32_t;std::vector<std::pair<M,M>> masks;M full=(M(1)<<alphabet)-1;for(auto& s:words){M exists=0,odd=0;for(char c:s){
            if(c<'a'||c>='a'+alphabet)throw std::invalid_argument("outside alphabet");
            M bit=M(1)<<(c-'a');exists|=bit;odd^=bit;}masks.emplace_back(exists,odd);}
    std::uint64_t total=0;for(int k=0;k<alphabet;++k){M bit=M(1)<<k;std::map<M,std::uint64_t> seen;for(auto [exists,odd]:masks)if(!(exists&bit)){
            auto it=seen.find(full^bit^odd);if(it!=seen.end()){if(total>std::numeric_limits<std::uint64_t>::max()-it->second)throw std::overflow_error("word pair count");total+=it->second;}++seen[odd];}}
    return total;
}
inline std::uint64_t count_factors_with_no_frequency_above_diversity(std::string_view s){
    std::array<bool,256> exist{};std::size_t sigma=0;for(unsigned char c:s)if(!exist[c]){exist[c]=true;++sigma;}
    std::uint64_t total=0;for(std::size_t i=0;i<s.size();++i){std::array<std::size_t,256> cnt{};std::size_t d=0,mx=0;
        for(std::size_t j=0;j<std::min(s.size()-i,sigma*sigma);++j){auto& n=cnt[static_cast<unsigned char>(s[i+j])];if(!n)++d;mx=std::max(mx,++n);if(mx<=d){
                if(total==std::numeric_limits<std::uint64_t>::max())throw std::overflow_error("substring count");
                ++total;}}}return total;
}
inline std::vector<bool> bit_flip_cardinalities_for_palindrome(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary");
    auto n=s.size();std::size_t bad=0;for(std::size_t i=0;i<n/2;++i)bad+=s[i]!=s[n-i-1];
    std::vector<bool> res(n+1);for(std::size_t k=bad;k<=n-bad;++k)res[k]=(n%2!=0||(k-bad)%2==0);return res;
}
inline std::optional<std::string> next_palindromic_decimal_with_self_counted_digits(std::string_view bound){
    if(bound.empty()||bound.find_first_not_of("0123456789")!=bound.npos)throw std::invalid_argument("nonempty decimal");
    auto pos=bound.find_first_not_of('0');bound=pos==bound.npos?bound.substr(bound.size()-1):bound.substr(pos);std::optional<std::string> best;
    for(unsigned mask=1;mask<512;++mask){std::string half,center,bag;for(int d=1;d<=9;++d)if(mask&(1u<<(d-1))){half.append(d/2,char('0'+d));if(d%2)center+=char('0'+d);bag.append(d,char('0'+d));}
        if(center.size()>1||bag.size()<bound.size()||(best&&best->size()<bag.size()))continue;
        std::optional<std::string> cand;if(bag.size()==bound.size())cand=least_palindromic_bag_above_target(bag,bound);else{auto r=half;std::reverse(r.begin(),r.end());cand=half+center+r;}
        if(cand&&(!best||cand->size()<best->size()||(cand->size()==best->size()&&*cand<*best)))best=std::move(cand);}
    return best;
}
} // namespace eez::daily
