---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRoundRobinPlacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetRoundRobinPlacement.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetRoundRobinPlacement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRoundRobinPlacement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RoundRobinPlacement {\n    std::size_t rank;\n    std::vector<std::size_t>\
    \ victories;\n};\ninline RoundRobinPlacement budget_round_robin_placement(std::span<const\
    \ std::uint32_t> costs,\n                                                    \
    \    std::uint64_t budget) {\n    auto n = costs.size();\n    if (n > 1000000)\n\
    \        throw std::length_error(\"opponents\");\n    std::vector<std::size_t>\
    \ p(n);\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return costs[i] < costs[j]; });\n    std::uint64_t\
    \ spent = 0;\n    std::size_t w = 0;\n    for (; w < n && costs[p[w]] <= budget\
    \ - spent; ++w)\n        spent += costs[p[w]];\n    p.resize(w);\n    if (w ==\
    \ n)\n        return {1, p};\n    bool special = std::find(p.begin(), p.end(),\
    \ w) != p.end();\n    if (!special && w && costs[w] <= budget - (spent - costs[p.back()]))\
    \ {\n        p.back() = w;\n        special = true;\n    }\n    return {n - w\
    \ + 1 - static_cast<unsigned>(special), p};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetRoundRobinPlacement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRoundRobinPlacement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RoundRobinPlacement {\n    std::size_t rank;\n    std::vector<std::size_t>\
    \ victories;\n};\ninline RoundRobinPlacement budget_round_robin_placement(std::span<const\
    \ std::uint32_t> costs,\n                                                    \
    \    std::uint64_t budget) {\n    auto n = costs.size();\n    if (n > 1000000)\n\
    \        throw std::length_error(\"opponents\");\n    std::vector<std::size_t>\
    \ p(n);\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return costs[i] < costs[j]; });\n    std::uint64_t\
    \ spent = 0;\n    std::size_t w = 0;\n    for (; w < n && costs[p[w]] <= budget\
    \ - spent; ++w)\n        spent += costs[p[w]];\n    p.resize(w);\n    if (w ==\
    \ n)\n        return {1, p};\n    bool special = std::find(p.begin(), p.end(),\
    \ w) != p.end();\n    if (!special && w && costs[w] <= budget - (spent - costs[p.back()]))\
    \ {\n        p.back() = w;\n        special = true;\n    }\n    return {n - w\
    \ + 1 - static_cast<unsigned>(special), p};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetRoundRobinPlacement.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetRoundRobinPlacement.hpp
layout: document
title: "\u76F8\u624B\u9593\u306E\u52DD\u6557\u306F\u756A\u53F7\u9806\u3067\u6C7A\u307E\
  \u308B\u7DCF\u5F53\u305F\u308A\u6226\u3067\u3001\u7DF4\u7FD2\u4E88\u7B97\u5185\u306E\
  \u6700\u9AD8\u9806\u4F4D\u3092\u6C42\u3081\u308B"
---

番号が大きい相手は小さい相手に必ず勝つ。自分は相手ごとの費用を払えばその試合に勝ち、払わなければ負ける。順位は勝数が自分より多い人数+1。 予算で達成できる最良順位と、勝つ相手の添字を返す。

## API

`budget_round_robin_placement(costs,budget)`。番号は0始まり、各費用は非負32ビット、相手100万以下。

~~~cpp
#include "daily/algorithm/BudgetRoundRobinPlacement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,3,1};auto z=budget_round_robin_placement(a,4);assert(z.rank==1 && z.victories.size()==2);
}
~~~

## 正当性と計算量

最安順に勝てる最大試合数 $w$ を求める。自分に勝っても負けても、番号 $i>w$ の相手は上位、$i<w$ は上位にならない。境界の番号 $w$ も同勝数に下げるにはその相手を $w$ 人に含める必要があり、最大費用の一人との入替で判定できる。勝数を減らしてもこれより上の順位にはならない。

時間 $O(N\log N)$、空間 $O(N)$。
