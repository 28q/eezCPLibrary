---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricTeachingPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsymmetricTeachingPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/AsymmetricTeachingPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricTeachingPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t asymmetric_teaching_pairs(std::vector<std::vector<std::uint32_t>>\
    \ profiles){\n    if(profiles.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"people\");\n    std::map<std::vector<std::uint32_t>,std::size_t>\
    \ freq;for(auto&v:profiles){if(v.size()>8)throw std::length_error(\"at most eight\
    \ listed skills\");std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());++freq[v];}\n\
    \    std::uint64_t total=0;for(auto const&v:profiles){auto can=profiles.size();std::vector<std::uint32_t>\
    \ sub;for(unsigned m=0;m<(1u<<v.size());++m){sub.clear();for(unsigned i=0;i<v.size();++i)if(m>>i&1)sub.push_back(v[i]);auto\
    \ it=freq.find(sub);if(it!=freq.end())can-=it->second;}total+=can;}return total;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsymmetricTeachingPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricTeachingPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t asymmetric_teaching_pairs(std::vector<std::vector<std::uint32_t>>\
    \ profiles){\n    if(profiles.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"people\");\n    std::map<std::vector<std::uint32_t>,std::size_t>\
    \ freq;for(auto&v:profiles){if(v.size()>8)throw std::length_error(\"at most eight\
    \ listed skills\");std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());++freq[v];}\n\
    \    std::uint64_t total=0;for(auto const&v:profiles){auto can=profiles.size();std::vector<std::uint32_t>\
    \ sub;for(unsigned m=0;m<(1u<<v.size());++m){sub.clear();for(unsigned i=0;i<v.size();++i)if(m>>i&1)sub.push_back(v[i]);auto\
    \ it=freq.find(sub);if(it!=freq.end())can-=it->second;}total+=can;}return total;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AsymmetricTeachingPairs.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AsymmetricTeachingPairs.hpp
layout: document
title: "\u4E00\u4EBA\u304C\u3082\u3046\u4E00\u4EBA\u306B\u672A\u77E5\u306E\u6280\u80FD\
  \u3092\u5C11\u306A\u304F\u3068\u3082\u4E00\u3064\u6559\u3048\u3089\u308C\u308B\u9806\
  \u5E8F\u5BFE\u6570\u3092\u6C42\u3081\u308B"
---

各人が習得した少数の技能の集合が与えられる。$A$ が持ち $B$ が持たない技能があれば $A$ は $B$ に教えられる。 教える側・学ぶ側を区別した人物対数を返す。

## API

`asymmetric_teaching_pairs(profiles)`。技能番号は32ビット、各人の記載は高々8個（重複は無視）。人数は32ビット以下。

~~~cpp
#include "daily/algorithm/AsymmetricTeachingPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> a{ {1},{1,2},{} }; assert(asymmetric_teaching_pairs(a)==3);
}
~~~

## 正当性と計算量

教えられない側は、教え手の技能集合が相手の部分集合のときに限る。学び手を固定し、その技能集合の全部分集合を列挙して、各集合と技能が完全一致する人数を引く。自分自身は常に引かれるため別に補正しない。

一人当たり技能数上限を $S$ として時間 $O(N2^S S\log(N+2))$、空間 $O(NS)$。
