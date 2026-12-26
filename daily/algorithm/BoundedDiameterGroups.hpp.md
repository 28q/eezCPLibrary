---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedDiameterGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedDiameterGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t>\
    \ bounded_width_groups(std::span<const std::int32_t> values,std::uint32_t k){\n\
    \    std::vector<std::size_t> order(values.size()),owner(values.size());std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return values[i]<values[j];});if(order.empty())return\
    \ owner;\n    std::size_t group=0;auto low=values[order.front()];for(auto i:order){if(std::int64_t(values[i])-low>k){++group;low=values[i];}owner[i]=group;}\n\
    \    return owner;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedDiameterGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t>\
    \ bounded_width_groups(std::span<const std::int32_t> values,std::uint32_t k){\n\
    \    std::vector<std::size_t> order(values.size()),owner(values.size());std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return values[i]<values[j];});if(order.empty())return\
    \ owner;\n    std::size_t group=0;auto low=values[order.front()];for(auto i:order){if(std::int64_t(values[i])-low>k){++group;low=values[i];}owner[i]=group;}\n\
    \    return owner;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedDiameterGroups.hpp
  requiredBy:
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedDiameterGroups.hpp
layout: document
title: "\u5404\u7D44\u306E\u5024\u5E45\u304C\u4E0A\u9650\u4EE5\u4E0B\u306B\u306A\u308B\
  \u3088\u3046\u6700\u5C11\u6570\u306E\u7D44\u306B\u5206\u3051\u308B"
---

全品を空でないグループへ分け、同じ組の最大値と最小値の差を $K$ 以下にする。元の位置順の制約はない。 必要な最少グループ数と、各品の所属を求める。

## API

`bounded_width_groups(values,k)` は元順の組番号。番号は値の小さい側から0始まり。空なら空列、非空なら最大番号に1を足すと最小組数。値は符号付き32ビット、$K$ は非負32ビット。

~~~cpp
#include "daily/algorithm/BoundedDiameterGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{3,6,1,2,5}; auto g=bounded_width_groups(a,2); assert(*std::max_element(g.begin(),g.end())+1==2);
}
~~~

## 正当性と計算量

未所属の最小値 $x$ が属す組に入れられるのは $[x,x+K]$ の中だけ。他の組からその範囲内の要素を全て移しても制約を破らず、組数を増やさない。よってこの範囲を一組にして取り除くことを繰り返せば最適。

時間 $O(N\log N)$、空間 $O(N)$。
