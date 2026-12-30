---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_11.cpp
    title: tests/sequence_text2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_11_samples.cpp
    title: tests/sequence_text2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/AtCoderWordTransformations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/AtCoderWordTransformations.hpp
  bundledCode: "#line 2 \"daily/string/AtCoderWordTransformations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AtCoderWordTransformations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Each block is a task requiring 'need' unmatched opens\
    \ and returning 'give'.\ninline std::optional<std::vector<std::size_t>> order_into_balanced_parentheses(const\
    \ std::vector<std::string>& blocks){\n    struct Block{std::size_t need,give,id;};std::vector<Block>\
    \ order;\n    for(std::size_t i=0;i<blocks.size();++i){std::size_t need=0,give=0;for(char\
    \ c:blocks[i]){\n        if(c=='(')++give;else if(c==')'){if(give)--give;else\
    \ ++need;}else throw std::invalid_argument(\"parenthesis required\");}\n     \
    \   order.push_back({need,give,i});}\n    std::sort(order.begin(),order.end(),[](auto\
    \ x,auto y){bool up=x.give>=x.need,v=y.give>=y.need;if(up!=v)return up>v;\n  \
    \      if(up&&x.need!=y.need)return x.need<y.need;\n        if(!up&&x.give!=y.give)return\
    \ x.give>y.give;\n        return x.id<y.id;});\n    std::size_t open=0;std::vector<std::size_t>\
    \ ids;for(auto b:order){if(open<b.need)return {};\n        open-=b.need;if(open>std::numeric_limits<std::size_t>::max()-b.give)throw\
    \ std::overflow_error(\"parenthesis depth\");\n        open+=b.give;ids.push_back(b.id);}\n\
    \    return open?std::nullopt:std::optional{std::move(ids)};\n}\n\ninline std::optional<std::string>\
    \ next_nonrepeating_word(std::string_view s,std::string_view alphabet=\"abcdefghijklmnopqrstuvwxyz\"\
    ){\n    std::array<int,256> rank;rank.fill(-1);for(std::size_t j=0;j<alphabet.size();++j){auto\
    \ c=static_cast<unsigned char>(alphabet[j]);\n        if(rank[c]!=-1)throw std::invalid_argument(\"\
    duplicate alphabet symbol\");\n        rank[c]=int(j);}\n    std::array<bool,256>\
    \ used{};for(unsigned char c:s){if(rank[c]<0||used[c])throw std::invalid_argument(\"\
    input is not a diverse word\");used[c]=true;}\n    for(unsigned char c:alphabet)if(!used[c])return\
    \ std::string(s)+char(c);\n    std::array<bool,256> suffix{};for(auto j=s.size();j>0;){auto\
    \ c=static_cast<unsigned char>(s[--j]);\n        for(auto p=std::size_t(rank[c])+1;p<alphabet.size();++p)if(suffix[static_cast<unsigned\
    \ char>(alphabet[p])])return std::string(s.substr(0,j))+alphabet[p];\n       \
    \ suffix[c]=true;}\n    return {};\n}\n\ninline std::uint64_t count_reverse_two_color_readings(std::string_view\
    \ s,unsigned max_half=18){\n    if(s.size()%2)return 0;\n    const auto n=s.size()/2;if(n>std::min(max_half,22u))throw\
    \ std::length_error(\"half enumeration cap\");\n    using Key=std::pair<std::string,std::string>;std::map<Key,std::uint64_t>\
    \ left;\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key k;\n     \
    \   for(std::size_t j=0;j<n;++j)((m>>j&1)?k.first:k.second)+=s[j];\n        ++left[k];}\n\
    \    std::uint64_t answer=0;\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key\
    \ k;\n        for(std::size_t j=0;j<n;++j)((m>>j&1)?k.second:k.first)+=s[s.size()-1-j];\n\
    \        if(auto it=left.find(k);it!=left.end())answer+=it->second;}\n    return\
    \ answer;\n}\n\n// Positive word lengths; no words are materialized even if a\
    \ length is enormous.\ninline std::size_t min_alphabet_for_increasing_lengths(const\
    \ std::vector<std::size_t>& lengths){\n    if(lengths.empty())return 0;\n    if(std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw\
    \ std::invalid_argument(\"positive word lengths required\");\n    auto possible=[&](std::size_t\
    \ base){std::map<std::size_t,std::size_t> nonzero;\n        for(std::size_t i=1;i<lengths.size();++i){auto\
    \ p=lengths[i];if(p>lengths[i-1])continue;\n            if(base==1)return false;\n\
    \            nonzero.erase(nonzero.upper_bound(p),nonzero.end());\n          \
    \  for(;;){if(!p)return false;auto it=nonzero.find(p);\n                if(it==nonzero.end()){nonzero[p]=1;break;}\n\
    \                if(it->second<base-1){++it->second;break;}nonzero.erase(it);--p;}}\n\
    \        return true;};\n    std::size_t lo=1,hi=lengths.size();while(lo<hi){auto\
    \ m=lo+(hi-lo)/2;if(possible(m))hi=m;else lo=m+1;}return lo;\n}\n\ninline std::vector<std::size_t>\
    \ maximum_adjacent_distinct_factor_ends(std::string_view s){\n    // In an optimal\
    \ partition no block can have length >=5: among >=4 cuts,\n    // at most one\
    \ equals the left neighbour, one the right, and one cuts into equal halves.\n\
    \    using Row=std::array<std::size_t,5>;std::vector<Row> dp(s.size()+1);\n  \
    \  std::vector<std::array<unsigned char,5>> from(dp.size());\n    for(std::size_t\
    \ r=1;r<=s.size();++r)for(std::size_t k=1;k<=std::min<std::size_t>(4,r);++k){\n\
    \        auto l=r-k;if(!l){dp[r][k]=1;continue;}\n        for(std::size_t j=1;j<=std::min<std::size_t>(4,l);++j)if(dp[l][j]&&(j!=k||s.substr(l-j,j)!=s.substr(l,k)))\n\
    \            if(dp[r][k]<dp[l][j]+1){dp[r][k]=dp[l][j]+1;from[r][k]=static_cast<unsigned\
    \ char>(j);}}\n    std::vector<std::size_t> ends;std::size_t p=s.size(),k=std::size_t(std::max_element(dp.back().begin(),dp.back().end())-dp.back().begin());\n\
    \    while(p){ends.push_back(p);auto j=from[p][k];p-=k;k=j;}std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\n\n// A witness in coordinates of the current word, never more than\
    \ two deletions.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ erase_unequal_endpoint_intervals(std::string_view s){\n    using V=std::vector<std::pair<std::size_t,std::size_t>>;\n\
    \    if(s.empty())return V{};\n    if(s.front()!=s.back())return V{{0,s.size()}};\n\
    \    for(std::size_t i=1;i<s.size();++i)if(s[i-1]!=s.front()&&s[i]!=s.front())return\
    \ V{{0,i},{0,s.size()-i}};\n    return {};\n}\n\ninline std::uint64_t maximum_following_pair_overwrites(std::string_view\
    \ s){\n    std::array<std::uint64_t,256> count{};std::uint64_t len=0,answer=0;\n\
    \    for(auto i=s.size();i>0;){--i;auto c=static_cast<unsigned char>(s[i]);\n\
    \        if(i+1<s.size()&&s[i+1]==s[i]){auto delta=len-count[c];\n           \
    \ if(answer>std::numeric_limits<std::uint64_t>::max()-delta)throw std::overflow_error(\"\
    overwrite count\");\n            answer+=delta;count.fill(0);count[c]=len;}\n\
    \        ++count[c];++len;}\n    return answer;\n}\n\n// Replace any selected\
    \ adjacent pair by the literal \"AB\". Return a palindrome witness (not shortest).\n\
    inline std::optional<std::vector<std::size_t>> overwrite_ab_to_palindrome(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"AB\")!=s.npos)throw std::invalid_argument(\"\
    A/B word required\");\n    std::vector<std::size_t> ops;if(std::equal(s.begin(),s.end(),s.rbegin()))return\
    \ ops;\n    if(s.size()<=2||(s.front()=='A'&&s.back()=='B'))return {};\n    if(s.front()=='B'){for(std::size_t\
    \ i=1;i+1<s.size();++i)ops.push_back(i);}\n    else{for(std::size_t i=s.size()-2;i>0;){--i;ops.push_back(i);}}\n\
    \    return ops;\n}\n\ninline bool palindrome_in_both_concatenation_orders(std::string_view\
    \ s,std::uint64_t k){\n    if(s.empty())return true;\n    auto n=std::uint64_t(s.size());if(n>std::numeric_limits<std::uint64_t>::max()/3)throw\
    \ std::length_error(\"word length bound\");\n    k%=2*n;\n    auto t=[&](std::uint64_t\
    \ i){std::uint64_t j=(k>n&&i<n)?n-1-i:k-1-i;return s[std::size_t(j)];};\n    auto\
    \ value=[&](std::uint64_t i,bool before){if(before){if(i<k)return t(i);return\
    \ s[std::size_t(i-k)];}\n        if(i<n)return s[std::size_t(i)];\n        return\
    \ t(i-n);};\n    for(bool before:{false,true})for(std::uint64_t i=0;i<(n+k)/2;++i)if(value(i,before)!=value(n+k-1-i,before))return\
    \ false;\n    return true;\n}\n\nstruct RotationalOrbitRepair {std::size_t rotations,edits;std::string\
    \ word;};\ninline RotationalOrbitRepair minimize_rotations_after_substitution(std::string_view\
    \ s,std::size_t budget){\n    if(s.empty())return {1,0,{}};\n    auto n=s.size();std::vector<std::size_t>\
    \ divisors;\n    for(std::size_t d=1;d<=n/d;++d)if(n%d==0){divisors.push_back(d);if(n/d!=d)divisors.push_back(n/d);}\n\
    \    std::sort(divisors.begin(),divisors.end());\n    for(auto d:divisors){std::string\
    \ block(d,' ');std::size_t cost=0;\n        for(std::size_t r=0;r<d;++r){std::array<std::size_t,256>\
    \ count{};\n            for(auto i=r;i<n;i+=d)++count[static_cast<unsigned char>(s[i])];\n\
    \            auto it=std::max_element(count.begin(),count.end());block[r]=char(it-count.begin());cost+=n/d-*it;if(cost>budget)break;}\n\
    \        if(cost<=budget){std::string w(s);for(std::size_t i=0;i<n;++i)w[i]=block[i%d];return\
    \ {d,cost,std::move(w)};}}\n    throw std::logic_error(\"unreachable word period\"\
    );\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AtCoderWordTransformations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AtCoderWordTransformations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Each block is a task requiring 'need' unmatched opens\
    \ and returning 'give'.\ninline std::optional<std::vector<std::size_t>> order_into_balanced_parentheses(const\
    \ std::vector<std::string>& blocks){\n    struct Block{std::size_t need,give,id;};std::vector<Block>\
    \ order;\n    for(std::size_t i=0;i<blocks.size();++i){std::size_t need=0,give=0;for(char\
    \ c:blocks[i]){\n        if(c=='(')++give;else if(c==')'){if(give)--give;else\
    \ ++need;}else throw std::invalid_argument(\"parenthesis required\");}\n     \
    \   order.push_back({need,give,i});}\n    std::sort(order.begin(),order.end(),[](auto\
    \ x,auto y){bool up=x.give>=x.need,v=y.give>=y.need;if(up!=v)return up>v;\n  \
    \      if(up&&x.need!=y.need)return x.need<y.need;\n        if(!up&&x.give!=y.give)return\
    \ x.give>y.give;\n        return x.id<y.id;});\n    std::size_t open=0;std::vector<std::size_t>\
    \ ids;for(auto b:order){if(open<b.need)return {};\n        open-=b.need;if(open>std::numeric_limits<std::size_t>::max()-b.give)throw\
    \ std::overflow_error(\"parenthesis depth\");\n        open+=b.give;ids.push_back(b.id);}\n\
    \    return open?std::nullopt:std::optional{std::move(ids)};\n}\n\ninline std::optional<std::string>\
    \ next_nonrepeating_word(std::string_view s,std::string_view alphabet=\"abcdefghijklmnopqrstuvwxyz\"\
    ){\n    std::array<int,256> rank;rank.fill(-1);for(std::size_t j=0;j<alphabet.size();++j){auto\
    \ c=static_cast<unsigned char>(alphabet[j]);\n        if(rank[c]!=-1)throw std::invalid_argument(\"\
    duplicate alphabet symbol\");\n        rank[c]=int(j);}\n    std::array<bool,256>\
    \ used{};for(unsigned char c:s){if(rank[c]<0||used[c])throw std::invalid_argument(\"\
    input is not a diverse word\");used[c]=true;}\n    for(unsigned char c:alphabet)if(!used[c])return\
    \ std::string(s)+char(c);\n    std::array<bool,256> suffix{};for(auto j=s.size();j>0;){auto\
    \ c=static_cast<unsigned char>(s[--j]);\n        for(auto p=std::size_t(rank[c])+1;p<alphabet.size();++p)if(suffix[static_cast<unsigned\
    \ char>(alphabet[p])])return std::string(s.substr(0,j))+alphabet[p];\n       \
    \ suffix[c]=true;}\n    return {};\n}\n\ninline std::uint64_t count_reverse_two_color_readings(std::string_view\
    \ s,unsigned max_half=18){\n    if(s.size()%2)return 0;\n    const auto n=s.size()/2;if(n>std::min(max_half,22u))throw\
    \ std::length_error(\"half enumeration cap\");\n    using Key=std::pair<std::string,std::string>;std::map<Key,std::uint64_t>\
    \ left;\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key k;\n     \
    \   for(std::size_t j=0;j<n;++j)((m>>j&1)?k.first:k.second)+=s[j];\n        ++left[k];}\n\
    \    std::uint64_t answer=0;\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<n);++m){Key\
    \ k;\n        for(std::size_t j=0;j<n;++j)((m>>j&1)?k.second:k.first)+=s[s.size()-1-j];\n\
    \        if(auto it=left.find(k);it!=left.end())answer+=it->second;}\n    return\
    \ answer;\n}\n\n// Positive word lengths; no words are materialized even if a\
    \ length is enormous.\ninline std::size_t min_alphabet_for_increasing_lengths(const\
    \ std::vector<std::size_t>& lengths){\n    if(lengths.empty())return 0;\n    if(std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw\
    \ std::invalid_argument(\"positive word lengths required\");\n    auto possible=[&](std::size_t\
    \ base){std::map<std::size_t,std::size_t> nonzero;\n        for(std::size_t i=1;i<lengths.size();++i){auto\
    \ p=lengths[i];if(p>lengths[i-1])continue;\n            if(base==1)return false;\n\
    \            nonzero.erase(nonzero.upper_bound(p),nonzero.end());\n          \
    \  for(;;){if(!p)return false;auto it=nonzero.find(p);\n                if(it==nonzero.end()){nonzero[p]=1;break;}\n\
    \                if(it->second<base-1){++it->second;break;}nonzero.erase(it);--p;}}\n\
    \        return true;};\n    std::size_t lo=1,hi=lengths.size();while(lo<hi){auto\
    \ m=lo+(hi-lo)/2;if(possible(m))hi=m;else lo=m+1;}return lo;\n}\n\ninline std::vector<std::size_t>\
    \ maximum_adjacent_distinct_factor_ends(std::string_view s){\n    // In an optimal\
    \ partition no block can have length >=5: among >=4 cuts,\n    // at most one\
    \ equals the left neighbour, one the right, and one cuts into equal halves.\n\
    \    using Row=std::array<std::size_t,5>;std::vector<Row> dp(s.size()+1);\n  \
    \  std::vector<std::array<unsigned char,5>> from(dp.size());\n    for(std::size_t\
    \ r=1;r<=s.size();++r)for(std::size_t k=1;k<=std::min<std::size_t>(4,r);++k){\n\
    \        auto l=r-k;if(!l){dp[r][k]=1;continue;}\n        for(std::size_t j=1;j<=std::min<std::size_t>(4,l);++j)if(dp[l][j]&&(j!=k||s.substr(l-j,j)!=s.substr(l,k)))\n\
    \            if(dp[r][k]<dp[l][j]+1){dp[r][k]=dp[l][j]+1;from[r][k]=static_cast<unsigned\
    \ char>(j);}}\n    std::vector<std::size_t> ends;std::size_t p=s.size(),k=std::size_t(std::max_element(dp.back().begin(),dp.back().end())-dp.back().begin());\n\
    \    while(p){ends.push_back(p);auto j=from[p][k];p-=k;k=j;}std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\n\n// A witness in coordinates of the current word, never more than\
    \ two deletions.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ erase_unequal_endpoint_intervals(std::string_view s){\n    using V=std::vector<std::pair<std::size_t,std::size_t>>;\n\
    \    if(s.empty())return V{};\n    if(s.front()!=s.back())return V{{0,s.size()}};\n\
    \    for(std::size_t i=1;i<s.size();++i)if(s[i-1]!=s.front()&&s[i]!=s.front())return\
    \ V{{0,i},{0,s.size()-i}};\n    return {};\n}\n\ninline std::uint64_t maximum_following_pair_overwrites(std::string_view\
    \ s){\n    std::array<std::uint64_t,256> count{};std::uint64_t len=0,answer=0;\n\
    \    for(auto i=s.size();i>0;){--i;auto c=static_cast<unsigned char>(s[i]);\n\
    \        if(i+1<s.size()&&s[i+1]==s[i]){auto delta=len-count[c];\n           \
    \ if(answer>std::numeric_limits<std::uint64_t>::max()-delta)throw std::overflow_error(\"\
    overwrite count\");\n            answer+=delta;count.fill(0);count[c]=len;}\n\
    \        ++count[c];++len;}\n    return answer;\n}\n\n// Replace any selected\
    \ adjacent pair by the literal \"AB\". Return a palindrome witness (not shortest).\n\
    inline std::optional<std::vector<std::size_t>> overwrite_ab_to_palindrome(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"AB\")!=s.npos)throw std::invalid_argument(\"\
    A/B word required\");\n    std::vector<std::size_t> ops;if(std::equal(s.begin(),s.end(),s.rbegin()))return\
    \ ops;\n    if(s.size()<=2||(s.front()=='A'&&s.back()=='B'))return {};\n    if(s.front()=='B'){for(std::size_t\
    \ i=1;i+1<s.size();++i)ops.push_back(i);}\n    else{for(std::size_t i=s.size()-2;i>0;){--i;ops.push_back(i);}}\n\
    \    return ops;\n}\n\ninline bool palindrome_in_both_concatenation_orders(std::string_view\
    \ s,std::uint64_t k){\n    if(s.empty())return true;\n    auto n=std::uint64_t(s.size());if(n>std::numeric_limits<std::uint64_t>::max()/3)throw\
    \ std::length_error(\"word length bound\");\n    k%=2*n;\n    auto t=[&](std::uint64_t\
    \ i){std::uint64_t j=(k>n&&i<n)?n-1-i:k-1-i;return s[std::size_t(j)];};\n    auto\
    \ value=[&](std::uint64_t i,bool before){if(before){if(i<k)return t(i);return\
    \ s[std::size_t(i-k)];}\n        if(i<n)return s[std::size_t(i)];\n        return\
    \ t(i-n);};\n    for(bool before:{false,true})for(std::uint64_t i=0;i<(n+k)/2;++i)if(value(i,before)!=value(n+k-1-i,before))return\
    \ false;\n    return true;\n}\n\nstruct RotationalOrbitRepair {std::size_t rotations,edits;std::string\
    \ word;};\ninline RotationalOrbitRepair minimize_rotations_after_substitution(std::string_view\
    \ s,std::size_t budget){\n    if(s.empty())return {1,0,{}};\n    auto n=s.size();std::vector<std::size_t>\
    \ divisors;\n    for(std::size_t d=1;d<=n/d;++d)if(n%d==0){divisors.push_back(d);if(n/d!=d)divisors.push_back(n/d);}\n\
    \    std::sort(divisors.begin(),divisors.end());\n    for(auto d:divisors){std::string\
    \ block(d,' ');std::size_t cost=0;\n        for(std::size_t r=0;r<d;++r){std::array<std::size_t,256>\
    \ count{};\n            for(auto i=r;i<n;i+=d)++count[static_cast<unsigned char>(s[i])];\n\
    \            auto it=std::max_element(count.begin(),count.end());block[r]=char(it-count.begin());cost+=n/d-*it;if(cost>budget)break;}\n\
    \        if(cost<=budget){std::string w(s);for(std::size_t i=0;i<n;++i)w[i]=block[i%d];return\
    \ {d,cost,std::move(w)};}}\n    throw std::logic_error(\"unreachable word period\"\
    );\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/AtCoderWordTransformations.hpp
  requiredBy:
  - tests/sequence_text2_11.cpp
  - tests/sequence_text2_11_samples.cpp
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/AtCoderWordTransformations.hpp
layout: document
title: "\u8A9E\u306E\u9023\u7D50\u30FB\u5F69\u8272\u30FB\u5468\u671F\u4FEE\u5FA9"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-balanced-bracket-block-order"></a>

## 括弧の語片を並べ替えて全体を均衡させる

複数の丸括弧列に対し、全てを一度ずつ連結して正しい括弧列にできるなら、その順序を求める。

- **API:** `order_into_balanced_parentheses(blocks)`。空語片可。各語片内は並べ替えない。
- **根拠:** 各片を必要な開き数と通過後に返す開き数に縮約する。純増片を必要数の小さい順に先行し、純減片を返す数の大きい順に後置する。隣接2片をこの優先順に交換しても必要な初期残高は増えない。最後に残高0か検査する。
- **計算量:** 総長 $T$・片数 $M$ で $O(T+M\log M)$ 時間、$O(M)$ 空間。

<a id="text-next-variable-distinct-letter-word"></a>

## 全ての文字が相異なる可変長文字列の辞書順次項

順序付きアルファベットと重複文字のない語に対し、同じ条件を満たす非空語のうち入力の直後にある語を求める。

- **API:** `next_nonrepeating_word(s,alphabet)`。既定英小文字。入力が空なら最小の非空語。文字集合に同一字や未知記号は許さない。
- **根拠:** 未使用字があれば最小のものを末尾に足す。全字使用時は右から初めて拡大できる位置を探し、その右側にある最小の大きい字で置換して以降を切る。これより深い共通接頭辞や小さい増分は不可能。
- **計算量:** $A\le256$、$O(A^2+N)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-reverse-color-reading-splits"></a>

## 順方向と逆方向で等しい二部分列への分割数

文字列の添字集合を二つの部分集合に分け、それぞれ順方向と逆方向に読む。二つの読み出し列が等しい分割数を求める。

- **API:** `count_reverse_two_color_readings(s,max_half=18)`。奇数長は0。偶数長 $2H$ は $H$ が既定18、設定しても22まで。
- **根拠:** 左右半分で赤青数の等式を使うと、左赤は右青の逆列、左青は右赤の逆列と同じ長さになり、それぞれ完全一致が必要十分。左半の列対の頻度表へ、右半を逆向きに読み替えて照会する。
- **計算量:** 平衡木と文字列比較込みで $O(H^2 2^H)$ 時間、$O((H+1)2^H)$ 空間。

<a id="text-minimum-alphabet-for-word-lengths"></a>

## 指定長列の狭義辞書順増加を満たす最小アルファベット数

正の長さの列に対し、指定長を持つ語を順に狭義辞書順増加で選ぶための最小アルファベット数を求める。

- **API:** `min_alphabet_for_increasing_lengths(lengths)`。空列は0。実際の語は展開しない。
- **根拠:** 文字種数を固定して常に最小の可能な語を選ぶ。次の長さが大きければ最小字で延長し、小さいか等しければ切り詰めてから、その長さの基数表記を1増やす。非零桁のみを写像で持ち、消す桁は挿入回数以上に生じない。単調な可否を二分探索する。
- **計算量:** 語数 $M$ に対し $O(M\log^2(M+2))$ 時間、$O(M)$ 空間。指定長の和に依存しない。

<a id="text-neighbor-unequal-factor-partition"></a>

## 隣接部分文字列が相異なる最大連続分割数

文字列を非空連続片に分け、隣り合う片だけが等しくない条件で片数を最大化する。

- **API:** `maximum_adjacent_distinct_factor_ends(s)`。非隣接の片は同じでもよい。空列なら空の分割。
- **根拠:** 長さ5以上の片には4個以上の切れ目がある。左片が前の片と等しい、右片が次の片と等しい、左右片が等しいという不都合ごとに切れ目は高々1個なので、どれかで分割数を増やせる。よって長さ4以下の直前・末尾片だけを比べるDPで厳密。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-unequal-ends-substring-deletion"></a>

## 両端が異なる区間を消し尽くす最少手順

文字列に対し、先頭と末尾の文字が異なる連続片だけを削除して空にする最少手順を求める。

- **API:** `erase_unequal_endpoint_intervals(s)`。空入力0手。可能なときは高々2手。
- **根拠:** 両端が異なれば全体を消す。同じ文字 $x$ の場合、隣り合う非 $x$ の2字があればそこで分けた前後を順に消せる。なければ両端 $x$ かつ非 $x$ が孤立する性質は、異なる両端の区間を消しても保たれ、空にできない。
- **計算量:** $O(N)$ 時間、 $O(1)$ 空間。

<a id="text-equal-pair-rightward-overwrite-count"></a>

## aab→aaa（a≠b）の反復置換による最大操作回数

文字列中の aab（a≠b）を aaa に書き換える。可能な最大操作回数を求める。

- **API:** `maximum_following_pair_overwrites(s)`。バイト単位。正確な回数がuint64を超えれば overflow_error。
- **根拠:** 右端の同字ランから順に右の接尾部全体を同色にすれば、より左の染めで右側の種を消さずに利用できる。厳密な上界は[公式のポテンシャル証明](https://atcoder.jp/contests/arc113/editorial/787)による。この順なら各段で変わる数は接尾部長から同色数を引いたものなので、頻度を右から集約して求める。
- **計算量:** バイト集合で $O(256N)$ 時間、$O(256)$ 空間。

<a id="text-literal-ab-overwrite-palindrome"></a>

## 隣接2字をABに上書きして回文へ変換

AとBの列に対し、任意の隣接2字を固定語ABにする操作で回文にできるか判定し、可能なら一例を求める。

- **API:** `overwrite_ab_to_palindrome(s)`。既に回文なら0手。
- **根拠:** 先頭AはBに、末尾BはAに変更できない。両端がA/Bなら不可。長さ3以上かつ先頭Bなら2文字目から順に右向きに塗り、両端B・内部Aにできる。末尾Aの場合は対称の左向き手順。長さ2以下は直接判定。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-palindrome-in-both-orders"></a>

## ST と TS が共に回文となる長さ K の補助文字列 T の存在判定

語Sと非負の長さKに対し、長さKの同じ語Tを使ってSTとTSの両方を回文にできるか求める。

- **API:** `palindrome_in_both_concatenation_orders(s,k)`。$K$ はuint64。空のSでも可。補助語を展開しない。
- **根拠:** $K\ge2N$ ならTは両端にSの逆列Rを持つ。T=RURと書いて共通の両端を除くとRUとURが回文である問題になり、全反転でSに戻せる。ゆえに $K\bmod 2N$ に短縮可能。残るTはS由来の強制された逆向き接頭辞・接尾辞で全位置が覆われるので両順で直接比較する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-substitute-for-fewest-rotations"></a>

## 置換予算内で相異なる回転語の個数を最小化

語と一点置換の上限に対し、置換後の語の全循環シフトのうち相異なるものの個数を最小化する。

- **API:** `minimize_rotations_after_substitution(s,budget)`。空列の回転は空列1種。
- **根拠:** 個数は長さNを割り切る最小周期。候補約数を小さい順に試し、各剰余類を最頻字へ揃える最少編集数が予算内か確認する。最初に通る約数が答え。
- **計算量:** 約数数を $D$ として $O(256ND+\sqrt N+D\log D)$ 時間、出力を含め $O(N+D)$ 空間。

## 使用例

~~~cpp
#include "daily/string/AtCoderWordTransformations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(order_into_balanced_parentheses({")","("})==std::vector<std::size_t>({1,0}));
    assert(next_nonrepeating_word("ba","abc")=="bac");
    assert(count_reverse_two_color_readings("aa")==2);
    assert(min_alphabet_for_increasing_lengths({2,2,1})==2);
    assert(maximum_adjacent_distinct_factor_ends("aaaaa").size()==3);
    assert(erase_unequal_endpoint_intervals("abba")->size()==2);
    assert(maximum_following_pair_overwrites("aabbc")==4);
    assert(overwrite_ab_to_palindrome("BABA"));
    assert(palindrome_in_both_concatenation_orders("ab",2));
    assert(minimize_rotations_after_substitution("abacab",2).rotations==2);
}
~~~
