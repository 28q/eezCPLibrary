#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordRepetitionAndSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordRepetitionAndSelection.hpp.html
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
namespace word_selection_exact {
inline void add(std::uint64_t& x,std::uint64_t y){
    if(y>std::numeric_limits<std::uint64_t>::max()-x)throw std::overflow_error("exact word count exceeds uint64");
    x+=y;
}
}
// Duplicate each individual source byte zero or one extra time.
inline std::string smallest_optional_duplication(std::string_view s) {
    std::string out;
    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;
        out.append(s.substr(l,r-l));
        if(r<s.size()&&static_cast<unsigned char>(s[l])<static_cast<unsigned char>(s[r]))out.append(s.substr(l,r-l));
        l=r;}
    return out;
}

inline std::optional<std::pair<std::string,std::string>> split_sum_avoiding_digits(std::string_view number,std::string_view forbidden="4"){
    if(number.empty()||(number.size()>1&&number[0]=='0'))throw std::invalid_argument("canonical decimal required");
    for(char c:number)if(c<'0'||c>'9')throw std::invalid_argument("decimal digit required");
    std::array<bool,10> allowed;allowed.fill(true);
    for(char c:forbidden){if(c<'1'||c>'9')throw std::invalid_argument("only nonzero digits may be forbidden");allowed[c-'0']=false;}
    struct From{unsigned char prev=255,pair=0;};std::vector<std::array<From,8>> hist(number.size()+1);hist[0][0].prev=0;
    for(std::size_t i=0;i<number.size();++i){auto d=number[number.size()-1-i]-'0';
        for(unsigned st=0;st<8;++st)if(hist[i][st].prev!=255)
            for(int x=0;x<10;++x)if(allowed[x])for(int y=0;y<10;++y)if(allowed[y]){
                auto sum=x+y+int(st&1);if(sum%10!=d)continue;
                auto nxt=(sum/10)|(int(st)&6)|(x?2:0)|(y?4:0);
                if(hist[i+1][nxt].prev==255)hist[i+1][nxt]={static_cast<unsigned char>(st),static_cast<unsigned char>(10*x+y)};}}
    if(hist.back()[6].prev==255)return {};
    std::string x,y;unsigned st=6;for(auto i=number.size();i>0;--i){auto p=hist[i][st];x+=char('0'+p.pair/10);y+=char('0'+p.pair%10);st=p.prev;}
    x.erase(0,x.find_first_not_of('0'));y.erase(0,y.find_first_not_of('0'));return std::pair{std::move(x),std::move(y)};
}

struct BinaryPreferenceChoice {std::uint64_t cost;std::string word;};
// Minimize total Hamming distance to explicit preferences, excluding explicit forbidden words.
inline std::optional<BinaryPreferenceChoice> least_complaint_unlisted_word(std::size_t length,const std::vector<std::string>& preferences,
                                                                          const std::set<std::string>& forbidden){
    std::vector<std::size_t> one(length);
    auto check=[&](const std::string& w){if(w.size()!=length||w.find_first_not_of("01")!=w.npos)throw std::invalid_argument("equal-length binary words required");};
    for(auto& w:preferences){check(w);for(std::size_t i=0;i<length;++i)one[i]+=w[i]=='1';}
    for(auto& w:forbidden)check(w);
    if(length&&preferences.size()>std::numeric_limits<std::uint64_t>::max()/length)throw std::length_error("cost cap");
    using Candidate=std::pair<std::uint64_t,std::string>;std::vector<Candidate> current{{0,""}};
    for(std::size_t i=0;i<length;++i){std::vector<Candidate> next;
        for(auto& [cost,w]:current){next.emplace_back(cost+one[i],w+'0');next.emplace_back(cost+preferences.size()-one[i],w+'1');}
        std::sort(next.begin(),next.end());if(next.size()>forbidden.size()+1)next.resize(forbidden.size()+1);current=std::move(next);}
    for(auto& [c,w]:current)if(!forbidden.contains(w))return BinaryPreferenceChoice{c,std::move(w)};
    return {};
}

// Keep only paths having no proper ancestor among the listed absolute paths.
inline std::vector<std::string> minimal_listed_directory_roots(const std::vector<std::string>& paths){
    std::vector<std::string> keys;for(auto& p:paths){
        if(p.empty()||p[0]!='/'||(p.size()>1&&p.back()=='/')||p.find("//")!=p.npos)throw std::invalid_argument("canonical absolute components required");
        for(std::size_t l=1;l<p.size();){auto r=p.find('/',l);if(r==p.npos)r=p.size();auto piece=std::string_view(p).substr(l,r-l);
            if(piece=="."||piece=="..")throw std::invalid_argument("dot components are not canonical");
            l=r+1;}
        keys.push_back(p=="/"?p:p+"/");}
    std::sort(keys.begin(),keys.end());std::vector<std::string> ans;std::string last;
    for(auto& key:keys)if(last.empty()||!key.starts_with(last)){
        ans.push_back(key=="/"?key:key.substr(0,key.size()-1));last=key;}
    return ans;
}

// Distinct nonempty binary subsequences in canonical notation: only "0" may begin with 0.
inline std::uint32_t distinct_canonical_binary_subsequences(std::string_view s) {
    constexpr std::uint32_t mod=1000000007;std::uint32_t zero=0,one=0,standalone=0;
    for(char c:s){auto n=(zero+one)%mod;if(c=='1')one=(n+1)%mod;
        else if(c=='0'){zero=n;standalone=1;}else throw std::invalid_argument("two binary digits required");}
    return ((zero+one)%mod+standalone)%mod;
}

inline std::uint64_t single_substitution_substring_pairs(std::string_view a,std::string_view b){
    std::uint64_t count=0;
    auto diagonal=[&](std::size_t i,std::size_t j){std::uint64_t equal=0,one=0;
        for(;i<a.size()&&j<b.size();++i,++j){
            if(a[i]==b[j])++equal;else{one=equal+1;equal=0;}word_selection_exact::add(count,one);}
    };
    if(a.empty()||b.empty())return 0;
    for(std::size_t i=0;i<a.size();++i)diagonal(i,0);
    for(std::size_t j=1;j<b.size();++j)diagonal(0,j);
    return count;
}

inline std::size_t longest_two_source_palindromic_subsequence(std::string_view a,std::string_view b){
    if(a.empty()||b.empty())return 0;
    std::string s(a);s+=b;std::vector<std::size_t> dp(s.size());std::size_t best=0;
    for(auto i=s.size();i>0;){--i;std::size_t inner=0;dp[i]=1;
        for(auto j=i+1;j<s.size();++j){auto old=dp[j];if(s[i]==s[j]){
            dp[j]=inner+2;if(i<a.size()&&j>=a.size())best=std::max(best,dp[j]);}
            else dp[j]=std::max(old,dp[j-1]);
            inner=old;}}
    return best;
}

// For every nonempty substring, sum the maximum number of ordered, nonoverlapping
// copies of pattern obtainable as subsequences (positions may be skipped).
inline std::uint64_t sum_substring_pattern_harvest(std::string_view s,std::string_view pattern){
    if(pattern.empty())throw std::invalid_argument("empty pattern would be unbounded");
    std::vector<std::uint64_t> count(pattern.size()),next(count.size());std::uint64_t ending=0,sum=0;
    for(char c:s){++count[0];std::fill(next.begin(),next.end(),0);
        for(std::size_t phase=0;phase<count.size();++phase){
            auto q=phase;if(c==pattern[phase]&&++q==pattern.size()){q=0;word_selection_exact::add(ending,count[phase]);}
            next[q]+=count[phase];
        }
        word_selection_exact::add(sum,ending);count.swap(next);}
    return sum;
}

// Score ()=1, (A)=2*score(A), AB=score(A)+score(B).
inline std::uint64_t nested_pair_reduction_score(std::string_view s){
    std::size_t depth=0;bool was_open=false;std::uint64_t ans=0;
    for(char c:s){if(c=='('){++depth;was_open=true;}
        else if(c==')'&&depth){--depth;if(was_open){if(depth>=64)throw std::overflow_error("parenthesis score exceeds uint64");
                word_selection_exact::add(ans,std::uint64_t(1)<<depth);}was_open=false;}
        else throw std::invalid_argument("unbalanced parentheses");}
    if(depth)throw std::invalid_argument("unbalanced parentheses");
    return ans;
}

inline std::string strip_outer_primitive_pairs(std::string_view s){
    std::size_t depth=0;std::string out;for(char c:s){if(c=='('){if(depth++)out+=c;}
        else if(c==')'&&depth){if(--depth)out+=c;}else throw std::invalid_argument("unbalanced parentheses");}
    if(depth)throw std::invalid_argument("unbalanced parentheses");
    return out;
}
} // namespace eez::daily
