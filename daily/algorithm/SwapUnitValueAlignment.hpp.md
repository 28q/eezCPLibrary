---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SwapUnitValueAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwapUnitValueAlignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/SwapUnitValueAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwapUnitValueAlignment.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SwapValueAlignmentAnswer{std::int64_t\
    \ cost;std::vector<std::size_t> source_for_target;};\n// Adjacent swaps cost y;\
    \ changing one integer by +/-1 costs x. Both are nonnegative.\n// Return the original\
    \ identities in target order; bubble them stably, then edit values.\ninline std::optional<SwapValueAlignmentAnswer>\
    \ swap_unit_value_alignment(\n        std::span<const int> p,std::span<const int>\
    \ q,int unit_price,int swap_price){\n    if(p.size()!=q.size() || unit_price<0\
    \ || swap_price<0)return std::nullopt;\n    const auto n=p.size();if(n>20)throw\
    \ std::length_error(\"subset alignment supports at most 20 positions\");\n   \
    \ const std::size_t states=std::size_t(1)<<n;\n    constexpr auto inf=std::numeric_limits<std::uint64_t>::max();\n\
    \    std::vector<std::uint64_t> d(states,inf);std::vector<unsigned char> which(states);d[0]=0;\n\
    \    for(std::size_t mask=0;mask<states-1;++mask){\n        const auto j=std::popcount(mask);\n\
    \        for(std::size_t i=0;i<n;++i){\n            const auto bit=std::size_t(1)<<i;if(mask&bit)continue;\n\
    \            const auto delta=std::int64_t(q[j])-p[i];const auto a=std::uint64_t(delta<0?-delta:delta)*std::uint64_t(unit_price);\n\
    \            const auto b=(i-std::size_t(std::popcount(mask&(bit-1))))*std::uint64_t(swap_price);\n\
    \            if(d[mask]==inf || d[mask]>=inf-a-b)continue;\n            const\
    \ std::size_t next=mask|bit; const std::uint64_t c=d[mask]+a+b;\n            if(c<d[next]){d[next]=c;which[next]=static_cast<unsigned\
    \ char>(i);}\n        }\n    }\n    if(d.back()>std::uint64_t(std::numeric_limits<std::int64_t>::max()))throw\
    \ std::overflow_error(\"minimum alignment cost\");\n    SwapValueAlignmentAnswer\
    \ a{std::int64_t(d.back()),{}};for(std::size_t mask=states-1;mask;){\n       \
    \ const auto i=which[mask];a.source_for_target.push_back(i);mask^=std::size_t(1)<<i;\n\
    \    }\n    std::reverse(a.source_for_target.begin(),a.source_for_target.end());return\
    \ a;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwapUnitValueAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SwapUnitValueAlignment.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SwapValueAlignmentAnswer{std::int64_t\
    \ cost;std::vector<std::size_t> source_for_target;};\n// Adjacent swaps cost y;\
    \ changing one integer by +/-1 costs x. Both are nonnegative.\n// Return the original\
    \ identities in target order; bubble them stably, then edit values.\ninline std::optional<SwapValueAlignmentAnswer>\
    \ swap_unit_value_alignment(\n        std::span<const int> p,std::span<const int>\
    \ q,int unit_price,int swap_price){\n    if(p.size()!=q.size() || unit_price<0\
    \ || swap_price<0)return std::nullopt;\n    const auto n=p.size();if(n>20)throw\
    \ std::length_error(\"subset alignment supports at most 20 positions\");\n   \
    \ const std::size_t states=std::size_t(1)<<n;\n    constexpr auto inf=std::numeric_limits<std::uint64_t>::max();\n\
    \    std::vector<std::uint64_t> d(states,inf);std::vector<unsigned char> which(states);d[0]=0;\n\
    \    for(std::size_t mask=0;mask<states-1;++mask){\n        const auto j=std::popcount(mask);\n\
    \        for(std::size_t i=0;i<n;++i){\n            const auto bit=std::size_t(1)<<i;if(mask&bit)continue;\n\
    \            const auto delta=std::int64_t(q[j])-p[i];const auto a=std::uint64_t(delta<0?-delta:delta)*std::uint64_t(unit_price);\n\
    \            const auto b=(i-std::size_t(std::popcount(mask&(bit-1))))*std::uint64_t(swap_price);\n\
    \            if(d[mask]==inf || d[mask]>=inf-a-b)continue;\n            const\
    \ std::size_t next=mask|bit; const std::uint64_t c=d[mask]+a+b;\n            if(c<d[next]){d[next]=c;which[next]=static_cast<unsigned\
    \ char>(i);}\n        }\n    }\n    if(d.back()>std::uint64_t(std::numeric_limits<std::int64_t>::max()))throw\
    \ std::overflow_error(\"minimum alignment cost\");\n    SwapValueAlignmentAnswer\
    \ a{std::int64_t(d.back()),{}};for(std::size_t mask=states-1;mask;){\n       \
    \ const auto i=which[mask];a.source_for_target.push_back(i);mask^=std::size_t(1)<<i;\n\
    \    }\n    std::reverse(a.source_for_target.begin(),a.source_for_target.end());return\
    \ a;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SwapUnitValueAlignment.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:42:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwapUnitValueAlignment.hpp
layout: document
title: "\u96A3\u63A5\u4EA4\u63DB\u3068\u4E00\u70B9\u306E\u5358\u4F4D\u5897\u6E1B\u3092\
  \u7528\u3044\u308B\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
---

隣接交換と各要素の単位増減に別々の費用があるとき、元列を目標列にする。 最小費用と、目標の各位置に運ぶ元要素 ID。

## API

`eez::daily::swap_unit_value_alignment(p,q,unit_price,swap_price)`

N≤20 の部分集合 DP。単価は非負。長さ違い・不正単価は `std::nullopt`。対応が得られたら元要素を順に左詰めし、各値を目標まで動かす。

**計算量：** $O(N2^N)$ 時間、$O(2^N)$ 空間。最適費用が int64_t の範囲を外れた場合は overflow_error。

## 使用例

~~~cpp
#include "daily/algorithm/SwapUnitValueAlignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{4,1},q{1,5};
    auto a=swap_unit_value_alignment(p,q,3,2);
    assert(a && a->cost==5 && a->source_for_target.front()==1);
}
~~~

## 成立する理由

どの手順も最終的な要素の対応（重複も ID で区別）を決める。固定対応では値の移動は絶対差、順序の移動は転倒数だけ必須で、実際に両者の和で達成できる。左から目標位置を決め、選んだ元 ID の前に残る未使用 ID の数を交換費用に加算する。値変更のタイミングは交換数を変えない。

**関連問題：** [AtCoder ABC232 F: Simple Operations on Sequence](https://atcoder.jp/contests/abc232/tasks/abc232_f)
