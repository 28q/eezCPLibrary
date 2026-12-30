---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSeatPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSeatPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoSeatPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSeatPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_two_seat_containers_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_two_seat_containers_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_two_seat_containers(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint64_t cap) {\n  \
    \  using namespace minimum_two_seat_containers_detail;\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    if (!a.empty() && a.back() > cap)\n        return std::nullopt;\n\
    \    U num = 0;\n    std::size_t l = 0, r = a.size();\n    while (l < r) {\n \
    \       --r;\n        ++num;\n        if (l < r && U(a[l]) + a[r] <= cap)\n  \
    \          ++l;\n    }\n    return num;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSeatPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSeatPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_two_seat_containers_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_two_seat_containers_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_two_seat_containers(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint64_t cap) {\n  \
    \  using namespace minimum_two_seat_containers_detail;\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    if (!a.empty() && a.back() > cap)\n        return std::nullopt;\n\
    \    U num = 0;\n    std::size_t l = 0, r = a.size();\n    while (l < r) {\n \
    \       --r;\n        ++num;\n        if (l < r && U(a[l]) + a[r] <= cap)\n  \
    \          ++l;\n    }\n    return num;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoSeatPacking.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoSeatPacking.hpp
layout: document
title: "\u5404\u7D44\u30B5\u30A4\u30BA2\u4EE5\u4E0B\u30FB\u548C\u306E\u4E0A\u9650\u4ED8\
  \u304D\u306E\u6700\u5C11\u7D44\u6570"
---

各品物の重さと容量 $C$ が与えられる。各容器には 2 品まで入れられ、合計は $C$ 以下とする。 すべてを入れる最小容器数を求める。

## API

名前空間は `eez::daily`。`minimum_two_seat_containers(weights,capacity)`。単独でも入らない品があれば `nullopt`。容量は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoSeatPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_two_seat_containers(A{2,3,7,8},10)==2);
}
~~~

## 正当性と計算量

最重量品と最軽量品が同乗できなければ、最重量品は必ず単独。できるならその 2 品を組にしてよい。もし両者が別々の相手と組んでいても、残された 2 品の組は最重量品の元の組以下の重量にできる（最軽量品の元相手は最重量品以下）。この交換で組数は減らない。

品数 $N$ に対し時間 $O(N\log N)$、追加空間 $O(N)$。
