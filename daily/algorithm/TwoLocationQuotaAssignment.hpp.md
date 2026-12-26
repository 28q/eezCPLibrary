---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLocationQuotaAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLocationQuotaAssignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoLocationQuotaAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLocationQuotaAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> first_site_assignment(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> costs,std::size_t k){\n    if(k>costs.size())throw\
    \ std::invalid_argument(\"site quota\");\n    std::vector<std::size_t> ids(costs.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    auto delta=[&](auto i){return std::int64_t(costs[i].first)-costs[i].second;};\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return delta(i)<delta(j);});ids.resize(k);return\
    \ ids;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLocationQuotaAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLocationQuotaAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> first_site_assignment(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> costs,std::size_t k){\n    if(k>costs.size())throw\
    \ std::invalid_argument(\"site quota\");\n    std::vector<std::size_t> ids(costs.size());std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    auto delta=[&](auto i){return std::int64_t(costs[i].first)-costs[i].second;};\n\
    \    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return delta(i)<delta(j);});ids.resize(k);return\
    \ ids;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoLocationQuotaAssignment.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoLocationQuotaAssignment.hpp
layout: document
title: "\u4E8C\u4F1A\u5834\u306E\u5B9A\u54E1\u3092\u6E80\u305F\u3059\u6700\u5C0F\u8CBB\
  \u7528\u306E\u914D\u5C5E\u3092\u6C42\u3081\u308B"
---

全員を二会場のいずれかへ派遣する。人ごとに両会場への非負費用があり、第一会場にはちょうど $K$ 人を送る。 合計費用が最小となる第一会場の人の添字を求める。

## API

`first_site_assignment(costs,k)` は第一会場に送る添字を返す。入力費用は32ビット、$0\le K\le N$。和を取らないため最適配属の計算に総費用の幅は不要。

~~~cpp
#include "daily/algorithm/TwoLocationQuotaAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {10,20},{30,200},{400,50},{30,20} };
    auto p=first_site_assignment(a,2); assert(p[0]==1 && p[1]==0);
}
~~~

## 正当性と計算量

全員を第二会場に割り当てたと仮定すると、第一会場へ変更する追加費用は $a_i-b_i$。追加費用の小さい順に $K$ 個を選べばよく、逆転があれば交換して改善できる。

時間 $O(N\log N)$、空間 $O(N)$。
