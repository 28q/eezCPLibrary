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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StepMatchedBags.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StepMatchedBags.hpp
  bundledCode: "#line 2 \"daily/algorithm/StepMatchedBags.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StepMatchedBags.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_step_bag_moves_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_step_bag_moves_detail\ninline std::optional<std::uint64_t>\
    \ minimum_step_bag_moves(std::span<const std::uint32_t> p,\n                 \
    \                                          std::span<const std::uint32_t> q,\n\
    \                                                           std::uint32_t h,\n\
    \                                                           bool increase_only\
    \ = false) {\n    using namespace minimum_step_bag_moves_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    if (p.size() != q.size())\n        return std::nullopt;\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end()), b(q.begin(), q.end());\n\
    \    auto less = [h](auto x, auto y) {\n        if (h && x % h != y % h)\n   \
    \         return x % h < y % h;\n        return x < y;\n    };\n    std::sort(a.begin(),\
    \ a.end(), less);\n    std::sort(b.begin(), b.end(), less);\n    U steps = 0;\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) {\n        U x = a[i], y = b[i];\n\
    \        if (x == y)\n            continue;\n        if (!h || x % h != y % h\
    \ || (increase_only && x > y))\n            return std::nullopt;\n        steps\
    \ += (x > y ? x - y : y - x) / h;\n    }\n    return steps;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StepMatchedBags.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StepMatchedBags.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_step_bag_moves_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_step_bag_moves_detail\ninline std::optional<std::uint64_t>\
    \ minimum_step_bag_moves(std::span<const std::uint32_t> p,\n                 \
    \                                          std::span<const std::uint32_t> q,\n\
    \                                                           std::uint32_t h,\n\
    \                                                           bool increase_only\
    \ = false) {\n    using namespace minimum_step_bag_moves_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    if (p.size() != q.size())\n        return std::nullopt;\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end()), b(q.begin(), q.end());\n\
    \    auto less = [h](auto x, auto y) {\n        if (h && x % h != y % h)\n   \
    \         return x % h < y % h;\n        return x < y;\n    };\n    std::sort(a.begin(),\
    \ a.end(), less);\n    std::sort(b.begin(), b.end(), less);\n    U steps = 0;\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) {\n        U x = a[i], y = b[i];\n\
    \        if (x == y)\n            continue;\n        if (!h || x % h != y % h\
    \ || (increase_only && x > y))\n            return std::nullopt;\n        steps\
    \ += (x > y ? x - y : y - x) / h;\n    }\n    return steps;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StepMatchedBags.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StepMatchedBags.hpp
layout: document
title: "\u56FA\u5B9A\u5DEE\u306E\u52A0\u6E1B\u7B97\u3068\u81EA\u7531\u306A\u9806\u5E8F\
  \u5909\u66F4\u306B\u3088\u308B\u591A\u91CD\u96C6\u5408\u5909\u63DB"
---

多重集合 $P,Q$ の各個体に、固定の幅 $h$ の加算または減算を繰り返せる。非負範囲を保つ。 到達可能なら最小手数を返す。

## API

名前空間は `eez::daily`。`minimum_step_bag_moves(p,q,step,increase_only=false)`。単調増加のみのモードも選べる。要素数不一致または不可能は `nullopt`。幅 0 は同一袋のみ 0 手。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/StepMatchedBags.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_step_bag_moves(A{1,8,3},A{5,4,3},2)==4);
}
~~~

## 正当性と計算量

各個体の剰余は変わらないから、まず剰余で分ける。各クラスを昇順に対応させると、絶対差の和の交差は交換で解消できる。増加限定でも、可能な交差対応から順序対応に交換しても可能のまま。各組の距離を $h$ で割った和は同じ対応で実現できる。

片方の要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
