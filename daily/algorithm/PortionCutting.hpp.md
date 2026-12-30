---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PortionCutting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortionCutting.hpp
  bundledCode: "#line 2 \"daily/algorithm/PortionCutting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PortionCutting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace maximum_equal_portion_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace maximum_equal_portion_detail\n\
    inline std::uint64_t maximum_equal_portion(std::span<const std::uint32_t> a, std::uint64_t\
    \ k) {\n    using namespace maximum_equal_portion_detail;\n\n    check(a.size());\n\
    \    if (!k)\n        throw std::invalid_argument(\"positive group count required\"\
    );\n    if (a.empty())\n        return 0;\n    U lo = 0, hi = U(*std::max_element(a.begin(),\
    \ a.end())) + 1;\n    while (lo + 1 < hi) {\n        U m = (lo + hi) / 2, s =\
    \ 0;\n        for (auto x : a)\n            s += x / m;\n        if (s >= k)\n\
    \            lo = m;\n        else\n            hi = m;\n    }\n    return lo;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortionCutting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PortionCutting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace maximum_equal_portion_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace maximum_equal_portion_detail\n\
    inline std::uint64_t maximum_equal_portion(std::span<const std::uint32_t> a, std::uint64_t\
    \ k) {\n    using namespace maximum_equal_portion_detail;\n\n    check(a.size());\n\
    \    if (!k)\n        throw std::invalid_argument(\"positive group count required\"\
    );\n    if (a.empty())\n        return 0;\n    U lo = 0, hi = U(*std::max_element(a.begin(),\
    \ a.end())) + 1;\n    while (lo + 1 < hi) {\n        U m = (lo + hi) / 2, s =\
    \ 0;\n        for (auto x : a)\n            s += x / m;\n        if (s >= k)\n\
    \            lo = m;\n        else\n            hi = m;\n    }\n    return lo;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PortionCutting.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PortionCutting.hpp
layout: document
title: "\u5206\u5272\u53EF\u80FD\u306A\u975E\u8CA0\u91CF\u304B\u3089\u540C\u30B5\u30A4\
  \u30BA K \u500B\u3092\u53D6\u308A\u51FA\u3059\u6700\u5927\u30B5\u30A4\u30BA"
---

山を自由に整数サイズに切れるが、別の山どうしを合体できない。余りを捨てて、同じ正のサイズの取り分を $K$ 個以上作る。 取り分サイズの最大値を求める。

## API

名前空間は `eez::daily`。`maximum_equal_portion(piles,k)`。$K>0$ が必要（0 は `invalid_argument`）。不可能なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/PortionCutting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_equal_portion(A{5,8,6},3)==5);
}
~~~

## 正当性と計算量

サイズ $s$ の取り分を山 $x$ から $\lfloor x/s\rfloor$ 個まで得られ、各山は独立。個数の総和が $K$ 以上かを調べれば必要十分。条件は $s$ に関して単調なので二分探索する。

山数 $N$、最大値 $M$ に対して時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
