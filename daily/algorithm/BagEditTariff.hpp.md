---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BagEditTariff.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagEditTariff.hpp
  bundledCode: "#line 2 \"daily/algorithm/BagEditTariff.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BagEditTariff.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_multiset_edit_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_multiset_edit_cost_detail\ninline std::uint64_t minimum_multiset_edit_cost(std::span<const\
    \ std::uint32_t> p,\n                                                std::span<const\
    \ std::uint32_t> q, std::uint32_t ins,\n                                     \
    \           std::uint32_t del, std::uint32_t sub) {\n    using namespace minimum_multiset_edit_cost_detail;\n\
    \n    check(p.size());\n    check(q.size());\n    std::map<std::uint32_t, std::int64_t>\
    \ net;\n    for (auto x : p)\n        ++net[x];\n    for (auto x : q)\n      \
    \  --net[x];\n    U u = 0, v = 0;\n    for (auto [x, d] : net) {\n        (void)x;\n\
    \        if (d >= 0)\n            u += U(d);\n        else\n            v += U(-d);\n\
    \    }\n    U paired = std::min(u, v), a = paired * std::min<U>(sub, U(ins) +\
    \ del),\n      b = (u - paired) * del + (v - paired) * ins;\n    if (a > std::numeric_limits<U>::max()\
    \ - b)\n        throw std::overflow_error(\"edit cost overflow\");\n    return\
    \ a + b;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagEditTariff.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BagEditTariff.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_multiset_edit_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_multiset_edit_cost_detail\ninline std::uint64_t minimum_multiset_edit_cost(std::span<const\
    \ std::uint32_t> p,\n                                                std::span<const\
    \ std::uint32_t> q, std::uint32_t ins,\n                                     \
    \           std::uint32_t del, std::uint32_t sub) {\n    using namespace minimum_multiset_edit_cost_detail;\n\
    \n    check(p.size());\n    check(q.size());\n    std::map<std::uint32_t, std::int64_t>\
    \ net;\n    for (auto x : p)\n        ++net[x];\n    for (auto x : q)\n      \
    \  --net[x];\n    U u = 0, v = 0;\n    for (auto [x, d] : net) {\n        (void)x;\n\
    \        if (d >= 0)\n            u += U(d);\n        else\n            v += U(-d);\n\
    \    }\n    U paired = std::min(u, v), a = paired * std::min<U>(sub, U(ins) +\
    \ del),\n      b = (u - paired) * del + (v - paired) * ins;\n    if (a > std::numeric_limits<U>::max()\
    \ - b)\n        throw std::overflow_error(\"edit cost overflow\");\n    return\
    \ a + b;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BagEditTariff.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BagEditTariff.hpp
layout: document
title: "\u633F\u5165\u30FB\u524A\u9664\u30FB\u7F6E\u63DB\u3067\u76EE\u6A19\u306E\u591A\
  \u91CD\u96C6\u5408\u306B\u3059\u308B"
---

多重集合 $P,Q$ と、個体 1 個の挿入・削除・別ラベルへの置換にかかる一律料金が与えられる。 変換の最小総費用を求める。

## API

名前空間は `eez::daily`。`minimum_multiset_edit_cost(p,q,insert,erase,replace)`。各料金は 32 bit。最小費用が 64 bit を超える場合は `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BagEditTariff.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_multiset_edit_cost(A{1,2,2},A{2,3},4,2,3)==5);
}
~~~

## 正当性と計算量

両者に共通な個体を最大限無料で対応させる。余剰個数 $u$ と不足個数 $v$ につき、置換で両方を 1 減らす費用と、削除・挿入の和を比較すればよい。余分な中間ラベルを介しても、料金非負かつ同じ操作の定額制なので節約にならない。

両袋の要素数の合計 $N$、値の種類 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
