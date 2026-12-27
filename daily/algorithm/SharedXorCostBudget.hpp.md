---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedXorCostBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedXorCostBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedXorCostBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedXorCostBudget.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <optional>\n#include <span>\n\n\
    namespace eez::daily {\ninline std::optional<std::uint64_t> shared_xor_cost_budget(std::span<const\
    \ std::uint64_t> a,\n                                                        \
    \   std::uint64_t budget) {\n    using U = std::uint64_t;\n    std::array<U, 64>\
    \ ones{};\n    for (auto x : a)\n        for (unsigned j = 0; j < 64; ++j)\n \
    \           ones[j] += (x >> j) & 1U;\n    auto charge = [&](unsigned j, bool\
    \ bit, U avail) -> std::optional<U> {\n        U n = bit ? a.size() - ones[j]\
    \ : ones[j], w = U{1} << j;\n        if (n > avail / w)\n            return std::nullopt;\n\
    \        return n * w;\n    };\n    std::array<U, 65> low{};\n    for (unsigned\
    \ j = 0; j < 64; ++j) {\n        auto z = charge(j, ones[j] > a.size() - ones[j],\
    \ budget - low[j]);\n        if (!z)\n            return std::nullopt;\n     \
    \   low[j + 1] = low[j] + *z;\n    }\n    U res = 0;\n    for (unsigned j = 64;\
    \ j--;) {\n        auto x = charge(j, true, budget - low[j]);\n        if (x)\
    \ {\n            res |= U{1} << j;\n            budget -= *x;\n        } else\n\
    \            budget -= *charge(j, false, budget - low[j]);\n    }\n    return\
    \ res;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedXorCostBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedXorCostBudget.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <optional>\n#include <span>\n\n\
    namespace eez::daily {\ninline std::optional<std::uint64_t> shared_xor_cost_budget(std::span<const\
    \ std::uint64_t> a,\n                                                        \
    \   std::uint64_t budget) {\n    using U = std::uint64_t;\n    std::array<U, 64>\
    \ ones{};\n    for (auto x : a)\n        for (unsigned j = 0; j < 64; ++j)\n \
    \           ones[j] += (x >> j) & 1U;\n    auto charge = [&](unsigned j, bool\
    \ bit, U avail) -> std::optional<U> {\n        U n = bit ? a.size() - ones[j]\
    \ : ones[j], w = U{1} << j;\n        if (n > avail / w)\n            return std::nullopt;\n\
    \        return n * w;\n    };\n    std::array<U, 65> low{};\n    for (unsigned\
    \ j = 0; j < 64; ++j) {\n        auto z = charge(j, ones[j] > a.size() - ones[j],\
    \ budget - low[j]);\n        if (!z)\n            return std::nullopt;\n     \
    \   low[j + 1] = low[j] + *z;\n    }\n    U res = 0;\n    for (unsigned j = 64;\
    \ j--;) {\n        auto x = charge(j, true, budget - low[j]);\n        if (x)\
    \ {\n            res |= U{1} << j;\n            budget -= *x;\n        } else\n\
    \            budget -= *charge(j, false, budget - low[j]);\n    }\n    return\
    \ res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedXorCostBudget.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedXorCostBudget.hpp
layout: document
title: "\u5168\u8981\u7D20\u3068\u306E\u30D3\u30C3\u30C8\u76F8\u9055\u8CBB\u7528\u306E\
  \u548C\u304C\u4E88\u7B97\u3092\u8D85\u3048\u306A\u3044\u6700\u5927\u306E\u5171\u901A\
  \u5024\u3092\u6C42\u3081\u308B"
---

公開の非負整数列と予算 $M$ に対し、全ての $a_i$ と同じ値 $k$ とのビットごとの差を二進重みで課金する。 相違費用の総和が予算以下となる最大の符号なし64ビット整数を返し、実現不能なら解なし。

## API

`shared_xor_cost_budget(values,budget)`。和の制限は $\sum_i(a_i\mathbin{\mathrm{xor}}k)\le M$。空列では64ビット最大値。

~~~cpp
#include "daily/algorithm/SharedXorCostBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,2}; assert(shared_xor_cost_budget(a,3)==3);
}
~~~

## 正当性と計算量

各ビットの0・1で課金される総額を個別に計算できる。下位ビットで不可避の最小支払額を先に計算し、上位から1を採っても残りを払えるなら1、さもなくば0を選ぶ。残額との除算比較で64ビットを超える中間積を作らない。

ビット幅 $W$ として時間 $O(WN+W)$、空間 $O(W)$。
