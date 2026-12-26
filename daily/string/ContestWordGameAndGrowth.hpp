#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ContestWordGameAndGrowth.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ContestWordGameAndGrowth.hpp.html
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
inline std::optional<std::string> restore_embedded_literal(std::string_view mask,std::string_view target){
    for(char c:mask)if(c!='?'&&(c<'a'||c>'z'))throw std::invalid_argument("lowercase or ? required");
    for(char c:target)if(c<'a'||c>'z')throw std::invalid_argument("lowercase literal required");
    if(target.size()>mask.size())return {};
    std::string blank(mask);std::replace(blank.begin(),blank.end(),'?','a');
    if(target.empty())return blank;
    std::optional<std::string> best;
    for(std::size_t l=0;l<=mask.size()-target.size();++l){bool ok=true;for(std::size_t j=0;j<target.size();++j)
            if(mask[l+j]!='?'&&mask[l+j]!=target[j]){ok=false;break;}
        if(ok){auto candidate=blank;candidate.replace(l,target.size(),target);if(!best||candidate<*best)best=std::move(candidate);}}
    return best;
}

// A/B wildcard completions with no palindromic fixed-length k-window.
inline std::uint32_t count_fixed_antipalindrome_fills(std::string_view mask,std::size_t k,unsigned width_cap=18){
    constexpr std::uint32_t mod=998244353;
    if(!k)throw std::invalid_argument("positive window length required");
    std::uint32_t unconstrained=1;
    for(char c:mask){if(c=='?'){unconstrained+=unconstrained;if(unconstrained>=mod)unconstrained-=mod;}
        else if(c!='A'&&c!='B')throw std::invalid_argument("A/B/? required");}
    if(k>mask.size())return unconstrained;
    if(k>width_cap||k>=31)throw std::length_error("suffix budget exceeded");
    auto limit=std::uint32_t(1)<<(k-1);std::vector<bool> is_pal(2*limit,true);
    for(std::uint32_t x=0;x<2*limit;++x)for(unsigned i=0;i<k/2;++i)
        if(((x>>i)^(x>>(k-1-i)))&1u){is_pal[x]=false;break;}
    std::vector<std::uint32_t> dp(limit),nx(limit);dp[0]=1;
    for(std::size_t i=0;i<mask.size();++i){std::fill(nx.begin(),nx.end(),0);
        for(std::uint32_t p=0;p<limit;++p)if(dp[p])for(unsigned b=0;b<2;++b){
            if(mask[i]!='?'&&mask[i]!=char('A'+b))continue;
            auto x=2*p+b;if(i+1>=k&&is_pal[x])continue;
            auto& v=nx[x&(limit-1)];v+=dp[p];if(v>=mod)v-=mod;}
        dp.swap(nx);}
    std::uint32_t sum=0;for(auto v:dp){sum+=v;if(sum>=mod)sum-=mod;}return sum;
}

inline bool seven_digit_turn_game(std::string_view digits,std::string_view turns){
    if(digits.size()!=turns.size())throw std::invalid_argument("unequal lengths");
    std::array<bool,7> after{};after[0]=true;
    for(auto i=digits.size();i>0;){--i;char c=digits[i],who=turns[i];
        if(c<'0'||c>'9'||(who!='T'&&who!='A'))throw std::invalid_argument("invalid digits/turns");
        std::array<bool,7> before{};for(int r=0;r<7;++r){bool x=after[10*r%7],y=after[(10*r+c-'0')%7];before[r]=who=='T'?x||y:x&&y;}
        after=before;}
    return after[0];
}

struct MinimumLineWidth {std::uint64_t width;std::vector<std::size_t> ends;};
inline MinimumLineWidth minimum_space_wrap_width(const std::vector<std::uint64_t>& lengths,std::size_t max_lines){
    if(lengths.empty())return {0,{}};
    if(!max_lines||std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw std::invalid_argument("positive lengths/line count required");
    using U=std::uint64_t;constexpr auto max=std::numeric_limits<U>::max();auto lo=*std::max_element(lengths.begin(),lengths.end());U hi=0;
    for(auto w:lengths){if(hi&&hi<max)++hi;hi=hi>max-w?max:hi+w;}
    auto wrap=[&](U width,std::vector<std::size_t>* out){std::size_t rows=1;U used=lengths[0];
        for(std::size_t i=1;i<lengths.size();++i){auto w=lengths[i];if(used>=width||w>width-used-1){
            if(out)out->push_back(i);
            used=w;if(++rows>max_lines)return false;
        }else used+=1+w;}
        if(out)out->push_back(lengths.size());
        return true;};
    if(!wrap(hi,nullptr))throw std::overflow_error("minimum width exceeds uint64");
    while(lo<hi){auto mid=lo+(hi-lo)/2;if(wrap(mid,nullptr))hi=mid;else lo=mid+1;}
    MinimumLineWidth ans{lo,{}};wrap(lo,&ans.ends);return ans;
}

namespace word_growth_detail {
inline std::uint64_t repeated_length(std::size_t n,std::uint64_t m){
    if(m&&n>std::numeric_limits<std::uint64_t>::max()/m)throw std::length_error("expanded length exceeds uint64");
    return std::uint64_t(n)*m;
}
}
// Max k such that each letter of target, repeated k times in-place, is a subsequence
// of source repeated copies times. This is emphatically NOT k copies of target.
inline std::uint64_t max_symbol_stretch_in_tape(std::string_view source,std::uint64_t copies,std::string_view target){
    if(target.empty())throw std::invalid_argument("empty target is unbounded");
    auto expanded=word_growth_detail::repeated_length(source.size(),copies);
    std::array<std::vector<std::size_t>,256> pos;
    for(std::size_t i=0;i<source.size();++i)pos[static_cast<unsigned char>(source[i])].push_back(i);
    if(!copies)return 0;
    for(unsigned char c:target)if(pos[c].empty())return 0;
    auto fits=[&](std::uint64_t k){
        std::uint64_t period=0;std::size_t start=0;
        for(unsigned char c:target){auto& p=pos[c];auto j=std::size_t(std::lower_bound(p.begin(),p.end(),start)-p.begin());
            if(k<=p.size()-j)start=p[j+std::size_t(k-1)]+1;
            else{auto z=k-(p.size()-j)-1,skip=z/p.size()+1;if(skip>=copies-period)return false;
                period+=skip;start=p[std::size_t(z%p.size())]+1;}}
        return true;};
    std::uint64_t lo=0,hi=expanded/target.size();
    while(lo<hi){auto d=hi-lo,mid=lo+d/2+d%2;if(fits(mid))lo=mid;else hi=mid-1;}
    return lo;
}

struct PeriodicRepairWindow {std::uint64_t begin,end;};
// Earliest longest interval with <= changes occurrences of bad in a repeated tape.
inline PeriodicRepairWindow longest_periodic_repair_window(std::string_view word,std::uint64_t copies,std::uint64_t changes,char bad='x'){
    auto length=word_growth_detail::repeated_length(word.size(),copies);
    std::vector<std::size_t> positions;for(std::size_t i=0;i<word.size();++i)if(word[i]==bad)positions.push_back(i);
    auto count=word_growth_detail::repeated_length(positions.size(),copies);if(changes>=count)return {0,length};
    auto place=[&](std::uint64_t i){return i/positions.size()*word.size()+positions[std::size_t(i%positions.size())];};
    PeriodicRepairWindow best{0,0};auto offer=[&](std::uint64_t left_count){
        auto l=left_count?place(left_count-1)+1:0, r=(left_count==count-changes)?length:place(left_count+changes);
        if(r-l>best.end-best.begin)best={l,r};};
    offer(0);auto last=count-changes;for(std::uint64_t x=1;x<=std::min<std::uint64_t>(positions.size(),last-1);++x)offer(x);
    offer(last);return best;
}

// Minimum substitutions first; among optimal trajectories, lexicographically smallest list of words.
inline std::vector<std::size_t> lexical_shortest_replacement_order(std::string_view s,std::string_view t) {
    if(s.size()!=t.size())throw std::invalid_argument("unequal lengths");
    std::vector<std::size_t> out;
    for(std::size_t i=0;i<s.size();++i)if(static_cast<unsigned char>(s[i])>static_cast<unsigned char>(t[i]))out.push_back(i);
    for(std::size_t j=s.size();j>0;){--j;if(static_cast<unsigned char>(s[j])<static_cast<unsigned char>(t[j]))out.push_back(j);}
    return out;
}

// 'a' is literal; every '*' is independently expanded into 0..limit 'b' letters.
// Rank is among DISTINCT expanded words. Return runs, not a potentially enormous string.
inline std::optional<std::vector<std::pair<char,std::uint64_t>>> ranked_star_b_word(std::string_view pattern,std::uint64_t limit,std::uint64_t rank){
    if(!rank)throw std::invalid_argument("rank is one-based");
    using U=std::uint64_t;std::vector<std::pair<char,U>> runs;
    for(char c:pattern){if(c!='a'&&c!='*')throw std::invalid_argument("a/* required");
        if(runs.empty()||runs.back().first!=c)runs.emplace_back(c,1);else ++runs.back().second;}
    auto rem=rank-1;for(auto it=runs.rbegin();it!=runs.rend();++it)if(it->first=='*'){
        auto g=it->second;U take=rem;
        if(limit&&g>rem/limit)rem=0;
        else{auto cap=g*limit;if(cap>=rem)rem=0;else{take=rem%(cap+1);rem/=cap+1;}}
        *it={'b',take};}
    if(rem)return {};
    std::vector<std::pair<char,U>> result;
    for(auto [c,n]:runs)if(n){if(!result.empty()&&result.back().first==c)result.back().second+=n;else result.emplace_back(c,n);}
    return result;
}

inline std::pair<std::string,std::string> minimax_ternary_digit_split(std::string_view s){
    std::string x,y;bool apart=false;for(char c:s){if(c<'0'||c>'2')throw std::invalid_argument("ternary digits required");
        char first=apart?'0':(c=='0'?'0':'1');char second=char('0'+(c-first));x+=first;y+=second;apart|=first>second;}
    return {std::move(x),std::move(y)};
}

// Delete as few bytes as possible to remove both AAA and AABB (A != B).
inline std::string erase_three_or_double_double(std::string_view s){
    std::string out;for(char c:s){auto n=out.size();
        if(n>=2&&out[n-1]==c&&out[n-2]==c)continue;
        if(n>=3&&out[n-1]==c&&out[n-2]!=c&&out[n-2]==out[n-3])continue;
        out+=c;}
    return out;
}
} // namespace eez::daily
