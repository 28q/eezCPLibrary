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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGestureMatches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicGestureMatches.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicGestureMatches.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGestureMatches.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\nnamespace cyclic_gesture_win_range_detail {\nusing U\
    \ = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace cyclic_gesture_win_range_detail\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\ncyclic_gesture_win_range(std::span<const std::uint32_t> a,\
    \ std::span<const std::uint32_t> b) {\n    using namespace cyclic_gesture_win_range_detail;\n\
    \n    check(a.size());\n    check(b.size());\n    if (a.size() != 3 || b.size()\
    \ != 3)\n        return std::nullopt;\n    U n = U(a[0]) + a[1] + a[2];\n    if\
    \ (n != U(b[0]) + b[1] + b[2])\n        return std::nullopt;\n    U low = 0, high\
    \ = 0;\n    for (unsigned i = 0; i < 3; ++i) {\n        U target = b[(i + 1) %\
    \ 3], other = n - target;\n        high += std::min<U>(a[i], target);\n      \
    \  if (a[i] > other)\n            low = std::max<U>(low, a[i] - other);\n    }\n\
    \    return std::pair{low, high};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicGestureMatches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGestureMatches.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\nnamespace cyclic_gesture_win_range_detail {\nusing U\
    \ = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace cyclic_gesture_win_range_detail\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\ncyclic_gesture_win_range(std::span<const std::uint32_t> a,\
    \ std::span<const std::uint32_t> b) {\n    using namespace cyclic_gesture_win_range_detail;\n\
    \n    check(a.size());\n    check(b.size());\n    if (a.size() != 3 || b.size()\
    \ != 3)\n        return std::nullopt;\n    U n = U(a[0]) + a[1] + a[2];\n    if\
    \ (n != U(b[0]) + b[1] + b[2])\n        return std::nullopt;\n    U low = 0, high\
    \ = 0;\n    for (unsigned i = 0; i < 3; ++i) {\n        U target = b[(i + 1) %\
    \ 3], other = n - target;\n        high += std::min<U>(a[i], target);\n      \
    \  if (a[i] > other)\n            low = std::max<U>(low, a[i] - other);\n    }\n\
    \    return std::pair{low, high};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicGestureMatches.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicGestureMatches.hpp
layout: document
title: "\u4E09\u30E9\u30D9\u30EB\u306E\u5FAA\u74B0\u52DD\u6557\u95A2\u4FC2\u306B\u304A\
  \u3051\u308B\u4E00\u5BFE\u4E00\u5BFE\u5FDC\u306E\u6700\u5C0F\u30FB\u6700\u5927\u52DD\
  \u6570"
---

両者の 3 種の手の枚数が与えられ、カードを 1 対 1 に組んで使い切る。手 $i$ は $(i+1)\bmod3$ にだけ勝つ。 左側の勝ち数の最小値と最大値を求める。

## API

名前空間は `eez::daily`。`cyclic_gesture_win_range(left,right)`。3 要素ずつで同じ総枚数が必要。違反は `nullopt`。引き分けは勝ちに含めない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CyclicGestureMatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=cyclic_gesture_win_range(A{2,0,0},A{0,1,1}); assert(r && r->first==1 && r->second==1);
}
~~~

## 正当性と計算量

勝つ相手は一意なので最多勝数は各勝ち組の頻度の小さい方の和。最少勝数では勝たない組だけを最大限対応させる。左の同じ手 $i$ は、右の負け手以外のカード数を超えた分だけ勝ちが必須。相異なる 2 種以上の左の手には、勝たずに当てられる相手の和集合が右全体となるため、ホールの条件で他の不足は生じない。

時間・追加空間とも $O(1)$。
