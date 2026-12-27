---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedCardValueReplacements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedCardValueReplacements.hpp
  bundledCode: "#line 2 \"daily/algorithm/LimitedCardValueReplacements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedCardValueReplacements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CardReplacementResult{std::uint64_t\
    \ sum=0;std::vector<std::uint32_t> final_values;};\ninline CardReplacementResult\
    \ limited_card_value_replacements(std::span<const std::uint32_t> cards,std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ offers){\n    if(cards.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"card count\");\n    std::vector<std::size_t> ids(cards.size());std::iota(ids.begin(),ids.end(),std::size_t(0));\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return cards[i]<cards[j];});std::sort(offers.begin(),offers.end(),[](auto\
    \ x,auto y){return x.second>y.second;});\n    CardReplacementResult out{0,{cards.begin(),cards.end()}};std::size_t\
    \ k=0;\n    for(auto [count,value]:offers){if(k==ids.size()||cards[ids[k]]>=value)break;while(count&&k<ids.size()&&cards[ids[k]]<value){out.final_values[ids[k++]]=value;--count;}}\n\
    \    out.sum=std::accumulate(out.final_values.begin(),out.final_values.end(),std::uint64_t(0));return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedCardValueReplacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedCardValueReplacements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CardReplacementResult{std::uint64_t\
    \ sum=0;std::vector<std::uint32_t> final_values;};\ninline CardReplacementResult\
    \ limited_card_value_replacements(std::span<const std::uint32_t> cards,std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ offers){\n    if(cards.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"card count\");\n    std::vector<std::size_t> ids(cards.size());std::iota(ids.begin(),ids.end(),std::size_t(0));\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return cards[i]<cards[j];});std::sort(offers.begin(),offers.end(),[](auto\
    \ x,auto y){return x.second>y.second;});\n    CardReplacementResult out{0,{cards.begin(),cards.end()}};std::size_t\
    \ k=0;\n    for(auto [count,value]:offers){if(k==ids.size()||cards[ids[k]]>=value)break;while(count&&k<ids.size()&&cards[ids[k]]<value){out.final_values[ids[k++]]=value;--count;}}\n\
    \    out.sum=std::accumulate(out.final_values.begin(),out.final_values.end(),std::uint64_t(0));return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LimitedCardValueReplacements.hpp
  requiredBy:
  - tests/multiset_expansion_14.cpp
  - tests/multiset_expansion_14_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LimitedCardValueReplacements.hpp
layout: document
title: "\u4E0A\u66F8\u304D\u3067\u304D\u308B\u679A\u6570\u306B\u4E0A\u9650\u304C\u3042\
  \u308B\u5024\u672D\u3067\u624B\u672D\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

各提案は手札から高々 $b$ 枚を選び、値を $c$ に上書きできる。使わない提案や同じ札への複数回の使用も許す。 最終的な手札の最大総和と、それを達成する元の順番の値列を返す。

## API

`limited_card_value_replacements(cards,offers)`。`offers` は `{個数,値}`、全値32ビット非負、手札枚数32ビット以下。

~~~cpp
#include "daily/algorithm/LimitedCardValueReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{5,1,3}; auto p=limited_card_value_replacements(a,{ {1,4},{2,2} }); assert(p.sum==12);
}
~~~

## 正当性と計算量

手札 $N$ 個の元値と、提案ごとの $b$ 個の値を合わせたとき、最良値は上位 $N$ 個の和。元値を小さい順、提案を値の大きい順に処理し、改善できる間だけその枠を使えば、元の添字のまま上位 $N$ 個を実現できる。

手札 $N$、提案 $M$ として時間 $O(N\log N+M\log M)$、空間 $O(N+M)$。
