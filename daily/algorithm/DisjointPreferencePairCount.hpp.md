---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_05_samples.cpp
    title: tests/multiset_expansion_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPreferencePairCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPreferencePairCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointPreferencePairCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPreferencePairCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n\nnamespace eez::daily {\ninline std::uint64_t disjoint_five_preference_pairs(std::span<const\
    \ std::array<std::uint32_t,5>> lists){\n    if(lists.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many participants\");\n    using A=std::array<std::uint32_t,5>;std::map<std::pair<unsigned,A>,std::uint32_t>\
    \ counts;std::uint64_t answer=0;\n    for(std::size_t i=0;i<lists.size();++i){auto\
    \ v=lists[i];std::sort(v.begin(),v.end());\n        if(std::adjacent_find(v.begin(),v.end())!=v.end())throw\
    \ std::invalid_argument(\"five distinct labels required\");\n        std::int64_t\
    \ compatible=0;\n        for(unsigned mask=1;mask<32;++mask){A key{};unsigned\
    \ k=0;for(unsigned j=0;j<5;++j)if(mask>>j&1U)key[k++]=v[j];\n            auto&\
    \ c=counts[{k,key}];compatible+=k%2?std::int64_t(c):-std::int64_t(c);++c;}\n \
    \       answer+=i-static_cast<std::size_t>(compatible);\n    }return answer;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPreferencePairCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPreferencePairCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n\nnamespace eez::daily {\ninline std::uint64_t disjoint_five_preference_pairs(std::span<const\
    \ std::array<std::uint32_t,5>> lists){\n    if(lists.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many participants\");\n    using A=std::array<std::uint32_t,5>;std::map<std::pair<unsigned,A>,std::uint32_t>\
    \ counts;std::uint64_t answer=0;\n    for(std::size_t i=0;i<lists.size();++i){auto\
    \ v=lists[i];std::sort(v.begin(),v.end());\n        if(std::adjacent_find(v.begin(),v.end())!=v.end())throw\
    \ std::invalid_argument(\"five distinct labels required\");\n        std::int64_t\
    \ compatible=0;\n        for(unsigned mask=1;mask<32;++mask){A key{};unsigned\
    \ k=0;for(unsigned j=0;j<5;++j)if(mask>>j&1U)key[k++]=v[j];\n            auto&\
    \ c=counts[{k,key}];compatible+=k%2?std::int64_t(c):-std::int64_t(c);++c;}\n \
    \       answer+=i-static_cast<std::size_t>(compatible);\n    }return answer;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointPreferencePairCount.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  - tests/multiset_expansion_05_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointPreferencePairCount.hpp
layout: document
title: "\u5171\u901A\u306E\u597D\u7269\u304C\u4E00\u3064\u3082\u306A\u3044\u4E8C\u4EBA\
  \u306E\u7D44\u3092\u6570\u3048\u308B"
---

各人が相異なる五つの好物ラベルを持つ。異なる二人の好物集合に共通要素がなければ、その二人を一組として選べる。 選べる順序なしペアの個数を求める。

## API

`disjoint_five_preference_pairs(lists)`。要素は `array<uint32_t,5>` で行内重複は不正。人数は $2^{32}-1$ 以下。

~~~cpp
#include "daily/algorithm/DisjointPreferencePairCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,5>> f{ {0,1,2,3,4},{5,6,7,8,9},{4,10,11,12,13} }; assert(disjoint_five_preference_pairs(f)==2);
}
~~~

## 正当性と計算量

一人ずつ追加する。現在の人と既出の人が共有する各ラベルの事象に包除原理を適用する。各非空部分集合を過去に包含した人数を記録すれば、共通ラベルが一つ以上ある人数が求まる。部分集合は5枠のうち何枠有効かも鍵に含め、ラベル値 0 も正しく扱う。

時間 $O(2^5 N\log(N+2))$、空間 $O(2^5N)$。ラベル数は各人固定の5個である。
