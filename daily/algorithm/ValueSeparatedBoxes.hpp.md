---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ValueSeparatedBoxes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueSeparatedBoxes.hpp
  bundledCode: "#line 2 \"daily/algorithm/ValueSeparatedBoxes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueSeparatedBoxes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_value_separated_boxes_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_value_separated_boxes_detail\ninline std::pair<std::uint64_t,\
    \ std::vector<std::size_t>>\nminimum_value_separated_boxes(std::span<const std::uint32_t>\
    \ a, std::uint32_t d) {\n    using namespace minimum_value_separated_boxes_detail;\n\
    \n    check(a.size());\n    std::vector<std::pair<U, std::size_t>> order;\n  \
    \  for (std::size_t i = 0; i < a.size(); ++i)\n        order.emplace_back(a[i],\
    \ i);\n    std::sort(order.begin(), order.end());\n    std::vector<std::pair<U,\
    \ std::size_t>> active;\n    std::vector<std::size_t> owner(a.size());\n    std::size_t\
    \ head = 0, count = 0;\n    for (auto [x, i] : order) {\n        std::size_t g;\n\
    \        if (head < active.size() && x - active[head].first >= d)\n          \
    \  g = active[head++].second;\n        else\n            g = count++;\n      \
    \  owner[i] = g;\n        active.emplace_back(x, g);\n    }\n    return {count,\
    \ owner};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueSeparatedBoxes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ValueSeparatedBoxes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_value_separated_boxes_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_value_separated_boxes_detail\ninline std::pair<std::uint64_t,\
    \ std::vector<std::size_t>>\nminimum_value_separated_boxes(std::span<const std::uint32_t>\
    \ a, std::uint32_t d) {\n    using namespace minimum_value_separated_boxes_detail;\n\
    \n    check(a.size());\n    std::vector<std::pair<U, std::size_t>> order;\n  \
    \  for (std::size_t i = 0; i < a.size(); ++i)\n        order.emplace_back(a[i],\
    \ i);\n    std::sort(order.begin(), order.end());\n    std::vector<std::pair<U,\
    \ std::size_t>> active;\n    std::vector<std::size_t> owner(a.size());\n    std::size_t\
    \ head = 0, count = 0;\n    for (auto [x, i] : order) {\n        std::size_t g;\n\
    \        if (head < active.size() && x - active[head].first >= d)\n          \
    \  g = active[head++].second;\n        else\n            g = count++;\n      \
    \  owner[i] = g;\n        active.emplace_back(x, g);\n    }\n    return {count,\
    \ owner};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ValueSeparatedBoxes.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ValueSeparatedBoxes.hpp
layout: document
title: "\u540C\u3058\u7BB1\u5185\u306E\u3069\u306E 2 \u5024\u3082\u8DDD\u96E2 D \u4EE5\
  \u4E0A\u306B\u3057\u3066\u8A70\u3081\u308B"
---

整数の多重集合を、同じ箱の任意の 2 個の値が少なくとも $D$ 離れるように分ける。 全個体を詰める最少箱数と、各個体に使う箱番号を返す。

## API

名前空間は `eez::daily`。`minimum_value_separated_boxes(values,d)`。箱番号は 0 始まり。$D=0$ なら全品を 1 箱に入れられる（空は 0 箱）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ValueSeparatedBoxes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto w=minimum_value_separated_boxes(A{1,1,3,4,5},2); assert(w.first==2);
}
~~~

## 正当性と計算量

値を昇順に処理する。箱の最終値が現在値より $D$ 以上小さければ、その箱を再利用できる。最終値が最小の箱ですら再利用できなければ、新しい箱が必要。この瞬間は各箱の最終値と今回の値のどの 2 個も距離 $D$ 未満なので、最終的な箱数の下界を実際に達成している。

要素数 $N$ として時間 $O(N\log N)$、出力を含む追加空間 $O(N)$。
