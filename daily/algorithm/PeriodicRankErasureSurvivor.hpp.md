---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_19.cpp
    title: tests/sequence_transforms/range2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicRankErasureSurvivor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicRankErasureSurvivor.hpp
  bundledCode: "#line 2 \"daily/algorithm/PeriodicRankErasureSurvivor.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicRankErasureSurvivor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicRankErasureSurvivor.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> periodic_rank_erasure_survivor(std::uint64_t\
    \ n,\n                                                                   std::uint64_t\
    \ divisor,\n                                                                 \
    \  std::uint64_t rounds,\n                                                   \
    \                std::uint64_t rank) {\n  if (divisor == 0) {\n    throw std::invalid_argument(\"\
    zero divisor\");\n  }\n  if (rank >= n || (divisor == 1 && rounds > 0)) {\n  \
    \  return std::nullopt;\n  }\n  if (!rounds) {\n    return rank;\n  }\n  const\
    \ auto base = divisor - 1;\n  while (rounds) {\n    const auto q = rank / base;\n\
    \    if (!q) {\n      break;\n    }\n    const auto gap = base - rank % base;\n\
    \    const auto t = std::min(rounds, 1 + (gap - 1) / q);\n    if (t > (n - 1 -\
    \ rank) / q) {\n      return std::nullopt;\n    }\n    rank += t * q;\n    rounds\
    \ -= t;\n  }\n  return rank;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicRankErasureSurvivor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicRankErasureSurvivor.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> periodic_rank_erasure_survivor(std::uint64_t\
    \ n,\n                                                                   std::uint64_t\
    \ divisor,\n                                                                 \
    \  std::uint64_t rounds,\n                                                   \
    \                std::uint64_t rank) {\n  if (divisor == 0) {\n    throw std::invalid_argument(\"\
    zero divisor\");\n  }\n  if (rank >= n || (divisor == 1 && rounds > 0)) {\n  \
    \  return std::nullopt;\n  }\n  if (!rounds) {\n    return rank;\n  }\n  const\
    \ auto base = divisor - 1;\n  while (rounds) {\n    const auto q = rank / base;\n\
    \    if (!q) {\n      break;\n    }\n    const auto gap = base - rank % base;\n\
    \    const auto t = std::min(rounds, 1 + (gap - 1) / q);\n    if (t > (n - 1 -\
    \ rank) / q) {\n      return std::nullopt;\n    }\n    rank += t * q;\n    rounds\
    \ -= t;\n  }\n  return rank;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicRankErasureSurvivor.hpp
  requiredBy:
  - tests/sequence_transforms/range2_19.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicRankErasureSurvivor.hpp
layout: document
title: "\u9806\u4F4D\u306E\u500D\u6570\u3092\u4F55\u5EA6\u3082\u540C\u6642\u6D88\u53BB\
  \u3057\u305F\u5F8C\u306E\u5143\u4F4D\u7F6E"
---

長さ $N$ の列から、現在の1始まり順位が $D$ の倍数の要素を同時に消す。この操作を $R$ 回行った後、指定順位に残る要素の元位置を求める。

## API

`eez::daily::periodic_rank_erasure_survivor(n,divisor,rounds,rank)`

引数と返す位置は0始まり。残数不足で nullopt。 長さ・回数・位置は uint64_t。$D=1$ で一回でも消去すると空になる。$D=0$ は無効。

**計算量：** $O(1+\min(R,\sqrt N\log N))$ 時間、$O(1)$ 空間（$N\ge2$。それ未満は定数時間）。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicRankErasureSurvivor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(periodic_rank_erasure_survivor(30,3,2,4)==9);
}
~~~

## 成立する理由

一回さかのぼると、0始まり位置 $z$ は $z+\lfloor z/(D-1)\rfloor$ に移る。商が変わらない複数回を一括して進める。$D-1\ge\sqrt N$ なら商の種類は高々平方根個。小さい場合は、商が $D-1$ を超えるまで高々 $D-1$ 区間、その後は倍率が $1+\Omega(1/D)$ となる。

**関連問題：** [CF2169D2](https://codeforces.com/contest/2169/problem/D2)
