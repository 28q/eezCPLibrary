---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_07.cpp
    title: tests/sequence_text2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_07_samples.cpp
    title: tests/sequence_text2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ContestWordGameAndGrowth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ContestWordGameAndGrowth.hpp
  bundledCode: "#line 2 \"daily/string/ContestWordGameAndGrowth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ContestWordGameAndGrowth.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::string> restore_embedded_literal(std::string_view\
    \ mask,std::string_view target){\n    for(char c:mask)if(c!='?'&&(c<'a'||c>'z'))throw\
    \ std::invalid_argument(\"lowercase or ? required\");\n    for(char c:target)if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase literal required\");\n    if(target.size()>mask.size())return\
    \ {};\n    std::string blank(mask);std::replace(blank.begin(),blank.end(),'?','a');\n\
    \    if(target.empty())return blank;\n    std::optional<std::string> best;\n \
    \   for(std::size_t l=0;l<=mask.size()-target.size();++l){bool ok=true;for(std::size_t\
    \ j=0;j<target.size();++j)\n            if(mask[l+j]!='?'&&mask[l+j]!=target[j]){ok=false;break;}\n\
    \        if(ok){auto candidate=blank;candidate.replace(l,target.size(),target);if(!best||candidate<*best)best=std::move(candidate);}}\n\
    \    return best;\n}\n\n// A/B wildcard completions with no palindromic fixed-length\
    \ k-window.\ninline std::uint32_t count_fixed_antipalindrome_fills(std::string_view\
    \ mask,std::size_t k,unsigned width_cap=18){\n    constexpr std::uint32_t mod=998244353;\n\
    \    if(!k)throw std::invalid_argument(\"positive window length required\");\n\
    \    std::uint32_t unconstrained=1;\n    for(char c:mask){if(c=='?'){unconstrained+=unconstrained;if(unconstrained>=mod)unconstrained-=mod;}\n\
    \        else if(c!='A'&&c!='B')throw std::invalid_argument(\"A/B/? required\"\
    );}\n    if(k>mask.size())return unconstrained;\n    if(k>width_cap||k>=31)throw\
    \ std::length_error(\"suffix budget exceeded\");\n    auto limit=std::uint32_t(1)<<(k-1);std::vector<bool>\
    \ is_pal(2*limit,true);\n    for(std::uint32_t x=0;x<2*limit;++x)for(unsigned\
    \ i=0;i<k/2;++i)\n        if(((x>>i)^(x>>(k-1-i)))&1u){is_pal[x]=false;break;}\n\
    \    std::vector<std::uint32_t> dp(limit),nx(limit);dp[0]=1;\n    for(std::size_t\
    \ i=0;i<mask.size();++i){std::fill(nx.begin(),nx.end(),0);\n        for(std::uint32_t\
    \ p=0;p<limit;++p)if(dp[p])for(unsigned b=0;b<2;++b){\n            if(mask[i]!='?'&&mask[i]!=char('A'+b))continue;\n\
    \            auto x=2*p+b;if(i+1>=k&&is_pal[x])continue;\n            auto& v=nx[x&(limit-1)];v+=dp[p];if(v>=mod)v-=mod;}\n\
    \        dp.swap(nx);}\n    std::uint32_t sum=0;for(auto v:dp){sum+=v;if(sum>=mod)sum-=mod;}return\
    \ sum;\n}\n\ninline bool seven_digit_turn_game(std::string_view digits,std::string_view\
    \ turns){\n    if(digits.size()!=turns.size())throw std::invalid_argument(\"unequal\
    \ lengths\");\n    std::array<bool,7> after{};after[0]=true;\n    for(auto i=digits.size();i>0;){--i;char\
    \ c=digits[i],who=turns[i];\n        if(c<'0'||c>'9'||(who!='T'&&who!='A'))throw\
    \ std::invalid_argument(\"invalid digits/turns\");\n        std::array<bool,7>\
    \ before{};for(int r=0;r<7;++r){bool x=after[10*r%7],y=after[(10*r+c-'0')%7];before[r]=who=='T'?x||y:x&&y;}\n\
    \        after=before;}\n    return after[0];\n}\n\nstruct MinimumLineWidth {std::uint64_t\
    \ width;std::vector<std::size_t> ends;};\ninline MinimumLineWidth minimum_space_wrap_width(const\
    \ std::vector<std::uint64_t>& lengths,std::size_t max_lines){\n    if(lengths.empty())return\
    \ {0,{}};\n    if(!max_lines||std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw\
    \ std::invalid_argument(\"positive lengths/line count required\");\n    using\
    \ U=std::uint64_t;constexpr auto max=std::numeric_limits<U>::max();auto lo=*std::max_element(lengths.begin(),lengths.end());U\
    \ hi=0;\n    for(auto w:lengths){if(hi&&hi<max)++hi;hi=hi>max-w?max:hi+w;}\n \
    \   auto wrap=[&](U width,std::vector<std::size_t>* out){std::size_t rows=1;U\
    \ used=lengths[0];\n        for(std::size_t i=1;i<lengths.size();++i){auto w=lengths[i];if(used>=width||w>width-used-1){\n\
    \            if(out)out->push_back(i);\n            used=w;if(++rows>max_lines)return\
    \ false;\n        }else used+=1+w;}\n        if(out)out->push_back(lengths.size());\n\
    \        return true;};\n    if(!wrap(hi,nullptr))throw std::overflow_error(\"\
    minimum width exceeds uint64\");\n    while(lo<hi){auto mid=lo+(hi-lo)/2;if(wrap(mid,nullptr))hi=mid;else\
    \ lo=mid+1;}\n    MinimumLineWidth ans{lo,{}};wrap(lo,&ans.ends);return ans;\n\
    }\n\nnamespace word_growth_detail {\ninline std::uint64_t repeated_length(std::size_t\
    \ n,std::uint64_t m){\n    if(m&&n>std::numeric_limits<std::uint64_t>::max()/m)throw\
    \ std::length_error(\"expanded length exceeds uint64\");\n    return std::uint64_t(n)*m;\n\
    }\n}\n// Max k such that each letter of target, repeated k times in-place, is\
    \ a subsequence\n// of source repeated copies times. This is emphatically NOT\
    \ k copies of target.\ninline std::uint64_t max_symbol_stretch_in_tape(std::string_view\
    \ source,std::uint64_t copies,std::string_view target){\n    if(target.empty())throw\
    \ std::invalid_argument(\"empty target is unbounded\");\n    auto expanded=word_growth_detail::repeated_length(source.size(),copies);\n\
    \    std::array<std::vector<std::size_t>,256> pos;\n    for(std::size_t i=0;i<source.size();++i)pos[static_cast<unsigned\
    \ char>(source[i])].push_back(i);\n    if(!copies)return 0;\n    for(unsigned\
    \ char c:target)if(pos[c].empty())return 0;\n    auto fits=[&](std::uint64_t k){\n\
    \        std::uint64_t period=0;std::size_t start=0;\n        for(unsigned char\
    \ c:target){auto& p=pos[c];auto j=std::size_t(std::lower_bound(p.begin(),p.end(),start)-p.begin());\n\
    \            if(k<=p.size()-j)start=p[j+std::size_t(k-1)]+1;\n            else{auto\
    \ z=k-(p.size()-j)-1,skip=z/p.size()+1;if(skip>=copies-period)return false;\n\
    \                period+=skip;start=p[std::size_t(z%p.size())]+1;}}\n        return\
    \ true;};\n    std::uint64_t lo=0,hi=expanded/target.size();\n    while(lo<hi){auto\
    \ d=hi-lo,mid=lo+d/2+d%2;if(fits(mid))lo=mid;else hi=mid-1;}\n    return lo;\n\
    }\n\nstruct PeriodicRepairWindow {std::uint64_t begin,end;};\n// Earliest longest\
    \ interval with <= changes occurrences of bad in a repeated tape.\ninline PeriodicRepairWindow\
    \ longest_periodic_repair_window(std::string_view word,std::uint64_t copies,std::uint64_t\
    \ changes,char bad='x'){\n    auto length=word_growth_detail::repeated_length(word.size(),copies);\n\
    \    std::vector<std::size_t> positions;for(std::size_t i=0;i<word.size();++i)if(word[i]==bad)positions.push_back(i);\n\
    \    auto count=word_growth_detail::repeated_length(positions.size(),copies);if(changes>=count)return\
    \ {0,length};\n    auto place=[&](std::uint64_t i){return i/positions.size()*word.size()+positions[std::size_t(i%positions.size())];};\n\
    \    PeriodicRepairWindow best{0,0};auto offer=[&](std::uint64_t left_count){\n\
    \        auto l=left_count?place(left_count-1)+1:0, r=(left_count==count-changes)?length:place(left_count+changes);\n\
    \        if(r-l>best.end-best.begin)best={l,r};};\n    offer(0);auto last=count-changes;for(std::uint64_t\
    \ x=1;x<=std::min<std::uint64_t>(positions.size(),last-1);++x)offer(x);\n    offer(last);return\
    \ best;\n}\n\n// Minimum substitutions first; among optimal trajectories, lexicographically\
    \ smallest list of words.\ninline std::vector<std::size_t> lexical_shortest_replacement_order(std::string_view\
    \ s,std::string_view t) {\n    if(s.size()!=t.size())throw std::invalid_argument(\"\
    unequal lengths\");\n    std::vector<std::size_t> out;\n    for(std::size_t i=0;i<s.size();++i)if(static_cast<unsigned\
    \ char>(s[i])>static_cast<unsigned char>(t[i]))out.push_back(i);\n    for(std::size_t\
    \ j=s.size();j>0;){--j;if(static_cast<unsigned char>(s[j])<static_cast<unsigned\
    \ char>(t[j]))out.push_back(j);}\n    return out;\n}\n\n// 'a' is literal; every\
    \ '*' is independently expanded into 0..limit 'b' letters.\n// Rank is among DISTINCT\
    \ expanded words. Return runs, not a potentially enormous string.\ninline std::optional<std::vector<std::pair<char,std::uint64_t>>>\
    \ ranked_star_b_word(std::string_view pattern,std::uint64_t limit,std::uint64_t\
    \ rank){\n    if(!rank)throw std::invalid_argument(\"rank is one-based\");\n \
    \   using U=std::uint64_t;std::vector<std::pair<char,U>> runs;\n    for(char c:pattern){if(c!='a'&&c!='*')throw\
    \ std::invalid_argument(\"a/* required\");\n        if(runs.empty()||runs.back().first!=c)runs.emplace_back(c,1);else\
    \ ++runs.back().second;}\n    auto rem=rank-1;for(auto it=runs.rbegin();it!=runs.rend();++it)if(it->first=='*'){\n\
    \        auto g=it->second;U take=rem;\n        if(limit&&g>rem/limit)rem=0;\n\
    \        else{auto cap=g*limit;if(cap>=rem)rem=0;else{take=rem%(cap+1);rem/=cap+1;}}\n\
    \        *it={'b',take};}\n    if(rem)return {};\n    std::vector<std::pair<char,U>>\
    \ result;\n    for(auto [c,n]:runs)if(n){if(!result.empty()&&result.back().first==c)result.back().second+=n;else\
    \ result.emplace_back(c,n);}\n    return result;\n}\n\ninline std::pair<std::string,std::string>\
    \ minimax_ternary_digit_split(std::string_view s){\n    std::string x,y;bool apart=false;for(char\
    \ c:s){if(c<'0'||c>'2')throw std::invalid_argument(\"ternary digits required\"\
    );\n        char first=apart?'0':(c=='0'?'0':'1');char second=char('0'+(c-first));x+=first;y+=second;apart|=first>second;}\n\
    \    return {std::move(x),std::move(y)};\n}\n\n// Delete as few bytes as possible\
    \ to remove both AAA and AABB (A != B).\ninline std::string erase_three_or_double_double(std::string_view\
    \ s){\n    std::string out;for(char c:s){auto n=out.size();\n        if(n>=2&&out[n-1]==c&&out[n-2]==c)continue;\n\
    \        if(n>=3&&out[n-1]==c&&out[n-2]!=c&&out[n-2]==out[n-3])continue;\n   \
    \     out+=c;}\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ContestWordGameAndGrowth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ContestWordGameAndGrowth.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::string> restore_embedded_literal(std::string_view\
    \ mask,std::string_view target){\n    for(char c:mask)if(c!='?'&&(c<'a'||c>'z'))throw\
    \ std::invalid_argument(\"lowercase or ? required\");\n    for(char c:target)if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase literal required\");\n    if(target.size()>mask.size())return\
    \ {};\n    std::string blank(mask);std::replace(blank.begin(),blank.end(),'?','a');\n\
    \    if(target.empty())return blank;\n    std::optional<std::string> best;\n \
    \   for(std::size_t l=0;l<=mask.size()-target.size();++l){bool ok=true;for(std::size_t\
    \ j=0;j<target.size();++j)\n            if(mask[l+j]!='?'&&mask[l+j]!=target[j]){ok=false;break;}\n\
    \        if(ok){auto candidate=blank;candidate.replace(l,target.size(),target);if(!best||candidate<*best)best=std::move(candidate);}}\n\
    \    return best;\n}\n\n// A/B wildcard completions with no palindromic fixed-length\
    \ k-window.\ninline std::uint32_t count_fixed_antipalindrome_fills(std::string_view\
    \ mask,std::size_t k,unsigned width_cap=18){\n    constexpr std::uint32_t mod=998244353;\n\
    \    if(!k)throw std::invalid_argument(\"positive window length required\");\n\
    \    std::uint32_t unconstrained=1;\n    for(char c:mask){if(c=='?'){unconstrained+=unconstrained;if(unconstrained>=mod)unconstrained-=mod;}\n\
    \        else if(c!='A'&&c!='B')throw std::invalid_argument(\"A/B/? required\"\
    );}\n    if(k>mask.size())return unconstrained;\n    if(k>width_cap||k>=31)throw\
    \ std::length_error(\"suffix budget exceeded\");\n    auto limit=std::uint32_t(1)<<(k-1);std::vector<bool>\
    \ is_pal(2*limit,true);\n    for(std::uint32_t x=0;x<2*limit;++x)for(unsigned\
    \ i=0;i<k/2;++i)\n        if(((x>>i)^(x>>(k-1-i)))&1u){is_pal[x]=false;break;}\n\
    \    std::vector<std::uint32_t> dp(limit),nx(limit);dp[0]=1;\n    for(std::size_t\
    \ i=0;i<mask.size();++i){std::fill(nx.begin(),nx.end(),0);\n        for(std::uint32_t\
    \ p=0;p<limit;++p)if(dp[p])for(unsigned b=0;b<2;++b){\n            if(mask[i]!='?'&&mask[i]!=char('A'+b))continue;\n\
    \            auto x=2*p+b;if(i+1>=k&&is_pal[x])continue;\n            auto& v=nx[x&(limit-1)];v+=dp[p];if(v>=mod)v-=mod;}\n\
    \        dp.swap(nx);}\n    std::uint32_t sum=0;for(auto v:dp){sum+=v;if(sum>=mod)sum-=mod;}return\
    \ sum;\n}\n\ninline bool seven_digit_turn_game(std::string_view digits,std::string_view\
    \ turns){\n    if(digits.size()!=turns.size())throw std::invalid_argument(\"unequal\
    \ lengths\");\n    std::array<bool,7> after{};after[0]=true;\n    for(auto i=digits.size();i>0;){--i;char\
    \ c=digits[i],who=turns[i];\n        if(c<'0'||c>'9'||(who!='T'&&who!='A'))throw\
    \ std::invalid_argument(\"invalid digits/turns\");\n        std::array<bool,7>\
    \ before{};for(int r=0;r<7;++r){bool x=after[10*r%7],y=after[(10*r+c-'0')%7];before[r]=who=='T'?x||y:x&&y;}\n\
    \        after=before;}\n    return after[0];\n}\n\nstruct MinimumLineWidth {std::uint64_t\
    \ width;std::vector<std::size_t> ends;};\ninline MinimumLineWidth minimum_space_wrap_width(const\
    \ std::vector<std::uint64_t>& lengths,std::size_t max_lines){\n    if(lengths.empty())return\
    \ {0,{}};\n    if(!max_lines||std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw\
    \ std::invalid_argument(\"positive lengths/line count required\");\n    using\
    \ U=std::uint64_t;constexpr auto max=std::numeric_limits<U>::max();auto lo=*std::max_element(lengths.begin(),lengths.end());U\
    \ hi=0;\n    for(auto w:lengths){if(hi&&hi<max)++hi;hi=hi>max-w?max:hi+w;}\n \
    \   auto wrap=[&](U width,std::vector<std::size_t>* out){std::size_t rows=1;U\
    \ used=lengths[0];\n        for(std::size_t i=1;i<lengths.size();++i){auto w=lengths[i];if(used>=width||w>width-used-1){\n\
    \            if(out)out->push_back(i);\n            used=w;if(++rows>max_lines)return\
    \ false;\n        }else used+=1+w;}\n        if(out)out->push_back(lengths.size());\n\
    \        return true;};\n    if(!wrap(hi,nullptr))throw std::overflow_error(\"\
    minimum width exceeds uint64\");\n    while(lo<hi){auto mid=lo+(hi-lo)/2;if(wrap(mid,nullptr))hi=mid;else\
    \ lo=mid+1;}\n    MinimumLineWidth ans{lo,{}};wrap(lo,&ans.ends);return ans;\n\
    }\n\nnamespace word_growth_detail {\ninline std::uint64_t repeated_length(std::size_t\
    \ n,std::uint64_t m){\n    if(m&&n>std::numeric_limits<std::uint64_t>::max()/m)throw\
    \ std::length_error(\"expanded length exceeds uint64\");\n    return std::uint64_t(n)*m;\n\
    }\n}\n// Max k such that each letter of target, repeated k times in-place, is\
    \ a subsequence\n// of source repeated copies times. This is emphatically NOT\
    \ k copies of target.\ninline std::uint64_t max_symbol_stretch_in_tape(std::string_view\
    \ source,std::uint64_t copies,std::string_view target){\n    if(target.empty())throw\
    \ std::invalid_argument(\"empty target is unbounded\");\n    auto expanded=word_growth_detail::repeated_length(source.size(),copies);\n\
    \    std::array<std::vector<std::size_t>,256> pos;\n    for(std::size_t i=0;i<source.size();++i)pos[static_cast<unsigned\
    \ char>(source[i])].push_back(i);\n    if(!copies)return 0;\n    for(unsigned\
    \ char c:target)if(pos[c].empty())return 0;\n    auto fits=[&](std::uint64_t k){\n\
    \        std::uint64_t period=0;std::size_t start=0;\n        for(unsigned char\
    \ c:target){auto& p=pos[c];auto j=std::size_t(std::lower_bound(p.begin(),p.end(),start)-p.begin());\n\
    \            if(k<=p.size()-j)start=p[j+std::size_t(k-1)]+1;\n            else{auto\
    \ z=k-(p.size()-j)-1,skip=z/p.size()+1;if(skip>=copies-period)return false;\n\
    \                period+=skip;start=p[std::size_t(z%p.size())]+1;}}\n        return\
    \ true;};\n    std::uint64_t lo=0,hi=expanded/target.size();\n    while(lo<hi){auto\
    \ d=hi-lo,mid=lo+d/2+d%2;if(fits(mid))lo=mid;else hi=mid-1;}\n    return lo;\n\
    }\n\nstruct PeriodicRepairWindow {std::uint64_t begin,end;};\n// Earliest longest\
    \ interval with <= changes occurrences of bad in a repeated tape.\ninline PeriodicRepairWindow\
    \ longest_periodic_repair_window(std::string_view word,std::uint64_t copies,std::uint64_t\
    \ changes,char bad='x'){\n    auto length=word_growth_detail::repeated_length(word.size(),copies);\n\
    \    std::vector<std::size_t> positions;for(std::size_t i=0;i<word.size();++i)if(word[i]==bad)positions.push_back(i);\n\
    \    auto count=word_growth_detail::repeated_length(positions.size(),copies);if(changes>=count)return\
    \ {0,length};\n    auto place=[&](std::uint64_t i){return i/positions.size()*word.size()+positions[std::size_t(i%positions.size())];};\n\
    \    PeriodicRepairWindow best{0,0};auto offer=[&](std::uint64_t left_count){\n\
    \        auto l=left_count?place(left_count-1)+1:0, r=(left_count==count-changes)?length:place(left_count+changes);\n\
    \        if(r-l>best.end-best.begin)best={l,r};};\n    offer(0);auto last=count-changes;for(std::uint64_t\
    \ x=1;x<=std::min<std::uint64_t>(positions.size(),last-1);++x)offer(x);\n    offer(last);return\
    \ best;\n}\n\n// Minimum substitutions first; among optimal trajectories, lexicographically\
    \ smallest list of words.\ninline std::vector<std::size_t> lexical_shortest_replacement_order(std::string_view\
    \ s,std::string_view t) {\n    if(s.size()!=t.size())throw std::invalid_argument(\"\
    unequal lengths\");\n    std::vector<std::size_t> out;\n    for(std::size_t i=0;i<s.size();++i)if(static_cast<unsigned\
    \ char>(s[i])>static_cast<unsigned char>(t[i]))out.push_back(i);\n    for(std::size_t\
    \ j=s.size();j>0;){--j;if(static_cast<unsigned char>(s[j])<static_cast<unsigned\
    \ char>(t[j]))out.push_back(j);}\n    return out;\n}\n\n// 'a' is literal; every\
    \ '*' is independently expanded into 0..limit 'b' letters.\n// Rank is among DISTINCT\
    \ expanded words. Return runs, not a potentially enormous string.\ninline std::optional<std::vector<std::pair<char,std::uint64_t>>>\
    \ ranked_star_b_word(std::string_view pattern,std::uint64_t limit,std::uint64_t\
    \ rank){\n    if(!rank)throw std::invalid_argument(\"rank is one-based\");\n \
    \   using U=std::uint64_t;std::vector<std::pair<char,U>> runs;\n    for(char c:pattern){if(c!='a'&&c!='*')throw\
    \ std::invalid_argument(\"a/* required\");\n        if(runs.empty()||runs.back().first!=c)runs.emplace_back(c,1);else\
    \ ++runs.back().second;}\n    auto rem=rank-1;for(auto it=runs.rbegin();it!=runs.rend();++it)if(it->first=='*'){\n\
    \        auto g=it->second;U take=rem;\n        if(limit&&g>rem/limit)rem=0;\n\
    \        else{auto cap=g*limit;if(cap>=rem)rem=0;else{take=rem%(cap+1);rem/=cap+1;}}\n\
    \        *it={'b',take};}\n    if(rem)return {};\n    std::vector<std::pair<char,U>>\
    \ result;\n    for(auto [c,n]:runs)if(n){if(!result.empty()&&result.back().first==c)result.back().second+=n;else\
    \ result.emplace_back(c,n);}\n    return result;\n}\n\ninline std::pair<std::string,std::string>\
    \ minimax_ternary_digit_split(std::string_view s){\n    std::string x,y;bool apart=false;for(char\
    \ c:s){if(c<'0'||c>'2')throw std::invalid_argument(\"ternary digits required\"\
    );\n        char first=apart?'0':(c=='0'?'0':'1');char second=char('0'+(c-first));x+=first;y+=second;apart|=first>second;}\n\
    \    return {std::move(x),std::move(y)};\n}\n\n// Delete as few bytes as possible\
    \ to remove both AAA and AABB (A != B).\ninline std::string erase_three_or_double_double(std::string_view\
    \ s){\n    std::string out;for(char c:s){auto n=out.size();\n        if(n>=2&&out[n-1]==c&&out[n-2]==c)continue;\n\
    \        if(n>=3&&out[n-1]==c&&out[n-2]!=c&&out[n-2]==out[n-3])continue;\n   \
    \     out+=c;}\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/ContestWordGameAndGrowth.hpp
  requiredBy:
  - tests/sequence_text2_07.cpp
  - tests/sequence_text2_07_samples.cpp
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ContestWordGameAndGrowth.hpp
layout: document
title: "\u6587\u5B57\u5217\u30B2\u30FC\u30E0\u30FB\u5468\u671F\u53CD\u5FA9\u30FB\u30EF\
  \u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u88DC\u5B8C"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-restore-a-literal-in-holes"></a>

## 指定部分文字列を含む辞書順最小ワイルドカード補完

小文字と疑問符の列、連続して含める目標語に対し、全穴を英小文字で埋めた辞書順最小解を求める。

- **API:** `restore_embedded_literal(mask,target)`。疑問符は1個の小文字。空の目標語可。
- **根拠:** 目標の開始位置を固定し、既知の文字が矛盾する候補を除く。残った穴は全て a が最小。全開始位置の候補から最小を選ぶ。
- **計算量:** 元の長さ $N$、目標長 $M\le N$ で $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-no-palindrome-window-fill"></a>

## 指定長の回文を含まない二文字の穴埋め数

A・B・疑問符の列と正の窓長に対し、どの該当長の窓も回文でないように穴を埋める方法数を求める。

- **API:** `count_fixed_antipalindrome_fills(mask,k,width_cap=18)`。$K>N$ なら全穴が自由。$K\le N$ では $K\le\min(30,\mathrm{width\_cap})$ が必要。
- **根拠:** 末尾 $K-1$ 文字の状態に次の文字を足し、初めて完成する右端窓だけ回文か検査する。回文表を先計算して遷移を定数時間にする。
- **計算量:** $K\le N$ で $O(N2^K)$ 時間、$O(2^K)$ 空間。それ以外 $O(N)$ 時間、$O(1)$ 空間。

<a id="text-zero-or-digit-seven-game"></a>

## 各桁を0か元の数字にする7倍数ゲーム

十進数字と手番列に対し、各手番が左から次の桁を0または元の数字にする。最終値が7の倍数になることをT側が強制できるか求める。

- **API:** `seven_digit_turn_game(digits,turns)`。手番は T/A。Aは7の倍数を避ける。先頭0可。
- **根拠:** 残りを開く直前の剰余について後ろ向きDP。Tの手番は選択肢の論理和、Aの手番は論理積。終端では剰余0のみTの勝ち。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-minimum-width-for-line-budget"></a>

## 行数上限内で単語を折り返す最小の幅

正の単語幅の列と最大行数に対し、順序を保ち行内を1幅の空白でつなぐ折返しのうち、必要幅の最小値を求める。

- **API:** `minimum_space_wrap_width(lengths,max_lines)`。空の文は幅0。語のあるときは正の行数が必要。最適幅が uint64 を超える場合に限り overflow_error。
- **根拠:** 幅を固定し、各行へ入るだけ詰めると各行末の到達点が最大、したがって行数が最小になる。この条件が単調なので幅を二分探索する。
- **計算量:** 幅の探索幅を $W$ とし $O(N\log(W+2))$ 時間、出力以外 $O(1)$ 空間（64ビットでは走査高々64回）。

<a id="text-symbolwise-stretch-in-repetitions"></a>

## 目標文字列の各文字を K 回複製した列が周期反復列の部分列となる最大 K

基礎文字列 S とその反復回数および目標文字列 T が与えられる。T の各文字を K 個ずつ複製した列が S の反復列の部分列となる最大 K を求める。

- **API:** `max_symbol_stretch_in_tape(source,copies,target)`。展開テープの全長は uint64 内。足りないとき0。
- **根拠:** 倍率を固定し、各文字の必要個数を最も早く取り終える位置に進む。出現位置表上の二分探索と周期を飛ばす商・余りで、出現を1個ずつ消費せずに済む。実現可能な倍率は下に閉じる。
- **計算量:** 基礎語長 $N$、目標長 $M$、倍率上界 $U$ で $O(N+M\log(N+2)\log(U+2))$ 時間、$O(N+256)$ 空間。

<a id="text-periodic-tape-repair-window"></a>

## 周期反復文字列における指定文字が K 個以下の最長区間

基礎文字列と複製数、指定文字、個数上限 K が与えられる。反復列を展開せず、指定文字の出現が K 個以下となる最長連続区間を求める。

- **API:** `longest_periodic_repair_window(word,copies,changes,bad='x')`。全長は uint64 内。空テープは [0,0)。
- **根拠:** 最適な左端は最初か印の直後、右端は次に許されない印か末尾。両端が内部のとき同じ位相の候補長は周期的に一致するため、最初の1周期と左右境界だけを比較する。
- **計算量:** 基礎語長 $N$ に対し $O(N)$ 時間・空間。複製数に比例しない。

<a id="text-lexical-substitution-trajectory"></a>

## 最小一点置換回数の途中状態列の辞書順最小化

等長2語に対し、1回に1文字を置換して目標へ移る最短手順のうち、各手後の語の列が辞書順最小のものを求める。

- **API:** `lexical_shortest_replacement_order(s,t)`。文字順は符号なしバイト順。同じ語は空手順。
- **根拠:** 最短なら不一致位置をちょうど1回ずつ目標に直す。減少する修正がある間は左端を変えるのが、次の語を最小化する。増加する修正だけになれば右端を変えるのが最小。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。全中間語を展開する場合はその出力長に比例。

<a id="text-unrank-star-b-runs"></a>

## 各 * を指定上限の個数の b に置換する文字列の辞書順 K 番目

aと星の列、星1個が出せるbの上限と順位に対し、相異なる完成語を辞書順に並べた指定順位の語を求める。

- **API:** `ranked_star_b_word(pattern,limit,rank)`。rank は1始まりの uint64。limit=0 可。結果は長くても展開しない。
- **根拠:** 連続した星 $G$ 個は0から $GK$ 個のbをちょうど全部表せる。前の星群のb数が少ないほど、次のaが早く現れる（尾なら短い語が先）。各群を基数 $GK+1$ の桁とし、順位から商と余りを逆順に取り出す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-ternary-minimax-digit-split"></a>

## 三進の各桁和を保ち大きい方を最小化

三進数字列に対し、各桁和が3を法として元の桁になり、辞書順で大きい方が最小となる等長2列を求める。

- **API:** `minimax_ternary_digit_split(s)`。比較は同じ長さの三進表記。先頭0可。元の先頭が2なら両方とも1で始まる。
- **根拠:** まだ同点なら桁2は1と1へ、0は0と0へ分ける。最初の1ではどちらかだけが大きくなるので、以後は大きい側に全て0を置けばその語を最小化できる。和が3以上の候補は同点部分での最大桁を改善しない。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-erase-typing-triples-and-double-pairs"></a>

## aaa と aabb（a≠b）を含まない最小文字削除数

文字列に対し、同じ文字3連続と、異なる文字での AABB をどちらも含まないように、最少の文字を削除する。

- **API:** `erase_three_or_double_double(s)`。A,Bは任意の異なるバイト。
- **根拠:** 各元ランから残せるのは高々2字。連続する元ランを両方2字残すことはできない。各ランを1字残し、長さ2以上のランの連なりで左から1つおきに2字残せばこの上界に達する。追記時に禁則ができる文字だけを飛ばして実現する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/ContestWordGameAndGrowth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(restore_embedded_literal("?tc????","coder")=="atcoder");
    assert(count_fixed_antipalindrome_fills("???",2)==2);
    assert(seven_digit_turn_game("7","T"));
    assert(minimum_space_wrap_width({3,2,4},2).width==6);
    assert(max_symbol_stretch_in_tape("aabb",2,"ab")==2);
    auto w=longest_periodic_repair_window("ox",4,1); assert(w.begin==0 && w.end==3);
    assert(lexical_shortest_replacement_order("abc","cba")==std::vector<std::size_t>({2,0}));
    auto ranked=ranked_star_b_word("a**a",1,3); assert(ranked && ranked->at(1).second==2);
    auto t=minimax_ternary_digit_split("212"); assert(t.first=="110" && t.second=="102");
    assert(erase_three_or_double_double("aaabbbb")=="aab");
}
~~~
