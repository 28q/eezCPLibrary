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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FairSingleExchange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FairSingleExchange.hpp
  bundledCode: "#line 2 \"daily/algorithm/FairSingleExchange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FairSingleExchange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace fair_sum_exchange_count_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace fair_sum_exchange_count_detail\ninline std::uint64_t fair_sum_exchange_count(std::span<const\
    \ std::uint32_t> p,\n                                             std::span<const\
    \ std::uint32_t> q) {\n    using namespace fair_sum_exchange_count_detail;\n\n\
    \    check(p.size());\n    check(q.size());\n    U a = 0, b = 0;\n    for (auto\
    \ x : p)\n        a += x;\n    for (auto x : q)\n        b += x;\n    if (a <\
    \ b) {\n        std::swap(a, b);\n        std::swap(p, q);\n    }\n    U d = a\
    \ - b;\n    if (d % 2)\n        return 0;\n    d /= 2;\n    std::map<U, U> f;\n\
    \    for (U y : q)\n        ++f[y];\n    U answer = 0;\n    for (U x : p)\n  \
    \      if (x >= d) {\n            auto it = f.find(x - d);\n            if (it\
    \ != f.end())\n                answer += it->second;\n        }\n    return answer;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FairSingleExchange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FairSingleExchange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace fair_sum_exchange_count_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace fair_sum_exchange_count_detail\ninline std::uint64_t fair_sum_exchange_count(std::span<const\
    \ std::uint32_t> p,\n                                             std::span<const\
    \ std::uint32_t> q) {\n    using namespace fair_sum_exchange_count_detail;\n\n\
    \    check(p.size());\n    check(q.size());\n    U a = 0, b = 0;\n    for (auto\
    \ x : p)\n        a += x;\n    for (auto x : q)\n        b += x;\n    if (a <\
    \ b) {\n        std::swap(a, b);\n        std::swap(p, q);\n    }\n    U d = a\
    \ - b;\n    if (d % 2)\n        return 0;\n    d /= 2;\n    std::map<U, U> f;\n\
    \    for (U y : q)\n        ++f[y];\n    U answer = 0;\n    for (U x : p)\n  \
    \      if (x >= d) {\n            auto it = f.find(x - d);\n            if (it\
    \ != f.end())\n                answer += it->second;\n        }\n    return answer;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FairSingleExchange.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FairSingleExchange.hpp
layout: document
title: "\u5404\u888B\u304B\u3089 1 \u500B\u305A\u3064\u4EA4\u63DB\u3057\u3066\u7DCF\
  \u548C\u3092\u7B49\u3057\u304F\u3059\u308B"
---

非負整数の 2 袋からちょうど 1 個ずつ選んで交換する。 交換後の総和が等しくなる元添字の組数を求める。

## API

名前空間は `eez::daily`。`fair_sum_exchange_count(p,q)`。空の袋を含めて組数 0 を返せる。重複した値でも異なる個体を区別する。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/FairSingleExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(fair_sum_exchange_count(A{1,1},A{2,2})==4);
}
~~~

## 正当性と計算量

$P$ から $x$、$Q$ から $y$ を出すと、総和差は $2(y-x)$ 変わる。総和差が奇数なら不可能。大きい側から必要な差額だけ小さい値を相手の頻度表で引き、個体数分を加算する。

要素数の合計 $N$、小さい総和側の異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
