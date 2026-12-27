---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CampaignSpeakerSwings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CampaignSpeakerSwings.hpp
  bundledCode: "#line 2 \"daily/algorithm/CampaignSpeakerSwings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CampaignSpeakerSwings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>>\
    \ campaign_speaker_swings(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ regions){\n    if(regions.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"region count\");\n    using U=std::uint64_t;U deficit=0;std::vector<std::pair<U,std::size_t>>\
    \ gain;for(std::size_t i=0;i<regions.size();++i){auto [a,b]=regions[i];deficit+=a;gain.emplace_back(U(2)*a+b,i);}\n\
    \    std::sort(gain.begin(),gain.end(),[](auto x,auto y){return x.first!=y.first?x.first>y.first:x.second<y.second;});\n\
    \    std::vector<std::size_t> path;for(auto [g,i]:gain){path.push_back(i);if(g>deficit)return\
    \ path;deficit-=g;}return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CampaignSpeakerSwings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CampaignSpeakerSwings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>>\
    \ campaign_speaker_swings(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ regions){\n    if(regions.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"region count\");\n    using U=std::uint64_t;U deficit=0;std::vector<std::pair<U,std::size_t>>\
    \ gain;for(std::size_t i=0;i<regions.size();++i){auto [a,b]=regions[i];deficit+=a;gain.emplace_back(U(2)*a+b,i);}\n\
    \    std::sort(gain.begin(),gain.end(),[](auto x,auto y){return x.first!=y.first?x.first>y.first:x.second<y.second;});\n\
    \    std::vector<std::size_t> path;for(auto [g,i]:gain){path.push_back(i);if(g>deficit)return\
    \ path;deficit-=g;}return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CampaignSpeakerSwings.hpp
  requiredBy:
  - tests/multiset_expansion_13_samples.cpp
  - tests/multiset_expansion_13.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CampaignSpeakerSwings.hpp
layout: document
title: "\u8A2A\u554F\u5730\u306E\u652F\u6301\u7968\u3092\u79FB\u3057\u3066\u65B0\u898F\
  \u7968\u3082\u52A0\u3048\u3001\u904E\u534A\u5DEE\u3092\u9006\u8EE2\u3059\u308B\u6700\
  \u5C11\u8A2A\u554F\u6570\u3092\u6C42\u3081\u308B"
---

各地域 $i$ は初め相手に $A_i$ 票を与える。訪問するとそれらが自分に移り、さらに自分に $B_i$ 票入る。 自分の得票を相手より厳密に多くする最少訪問数の訪問先を返す。

## API

`campaign_speaker_swings(regions)`。非負32ビット票の組を受け、元の地域番号を効果順に返す。全地域訪問でも同票止まりなら `nullopt`。32ビット件数以下。

~~~cpp
#include "daily/algorithm/CampaignSpeakerSwings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {3,0},{1,1} }; auto p=campaign_speaker_swings(a); assert(p && *p==std::vector<std::size_t>{0});
}
~~~

## 正当性と計算量

訪問前の票差は $-\sum A_i$。1地域の訪問で差は $2A_i+B_i$ 増す。訪問数を固定したときこの増加量の大きい地域を選ぶのが最良なので、降順の和が必要差を初めて超えたところで打ち切る。

地域数 $N$ に対し時間 $O(N\log(N+2))$、空間 $O(N)$。
