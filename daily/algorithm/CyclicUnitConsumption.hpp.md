---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicUnitConsumption.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicUnitConsumption.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicUnitConsumption.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicUnitConsumption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicUnitConsumption.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ cyclic_unit_consumption(const std::vector<int> &a, std::uint64_t k) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int lo = 0, hi =\
    \ 0;\n  std::uint64_t total = 0;\n  for (int x : a) {\n    if (x < 0) {\n    \
    \  throw std::invalid_argument(\"negative inventory\");\n    }\n    hi = std::max(hi,\
    \ x);\n    total += static_cast<unsigned>(x);\n  }\n  if (k >= total) {\n    return\
    \ std::vector<int>(a.size(), 0);\n  }\n  auto spent = [&](int h) {\n    std::uint64_t\
    \ s = 0;\n    for (int x : a) {\n      s += static_cast<unsigned>(std::min(x,\
    \ h));\n    }\n    return s;\n  };\n  while (lo < hi) {\n    int m = static_cast<int>((std::int64_t(lo)\
    \ + hi + 1) / 2);\n    if (spent(m) <= k) {\n      lo = m;\n    } else {\n   \
    \   hi = m - 1;\n    }\n  }\n  k -= spent(lo);\n  std::vector<int> out = a;\n\
    \  for (int &x : out) {\n    x = std::max(0, x - lo);\n    if (x && k) {\n   \
    \   --x;\n      --k;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicUnitConsumption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicUnitConsumption.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ cyclic_unit_consumption(const std::vector<int> &a, std::uint64_t k) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int lo = 0, hi =\
    \ 0;\n  std::uint64_t total = 0;\n  for (int x : a) {\n    if (x < 0) {\n    \
    \  throw std::invalid_argument(\"negative inventory\");\n    }\n    hi = std::max(hi,\
    \ x);\n    total += static_cast<unsigned>(x);\n  }\n  if (k >= total) {\n    return\
    \ std::vector<int>(a.size(), 0);\n  }\n  auto spent = [&](int h) {\n    std::uint64_t\
    \ s = 0;\n    for (int x : a) {\n      s += static_cast<unsigned>(std::min(x,\
    \ h));\n    }\n    return s;\n  };\n  while (lo < hi) {\n    int m = static_cast<int>((std::int64_t(lo)\
    \ + hi + 1) / 2);\n    if (spent(m) <= k) {\n      lo = m;\n    } else {\n   \
    \   hi = m - 1;\n    }\n  }\n  k -= spent(lo);\n  std::vector<int> out = a;\n\
    \  for (int &x : out) {\n    x = std::max(0, x - lo);\n    if (x && k) {\n   \
    \   --x;\n      --k;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicUnitConsumption.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicUnitConsumption.hpp
layout: document
title: "\u5186\u74B0\u3092\u5DE1\u3063\u3066\u7A7A\u306E\u70B9\u3092\u98DB\u3070\u3057\
  \ K \u500B\u6D88\u8CBB\u3057\u305F\u5F8C\u306E\u6B8B\u91CF"
---

非負在庫列を位置 0 から円環順に巡る。空でない点からだけ一つずつ取り、合計 $K$ 個取ったときの全在庫を求める。

## API

`eez::daily::cyclic_unit_consumption(a, k)`

元の順序の残量列。在庫が $K$ に満たなければ全て 0。 在庫が負なら `invalid_argument`。$K$ は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大在庫 $U$ として時間 $O(N\log(U+2))$、出力以外の領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicUnitConsumption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(cyclic_unit_consumption({2,1,4},5)==std::vector<int>({0,0,2}));
}
~~~

## 成立する理由

全ての点を $h$ 周処理すると点 $i$ から $\min(a_i,h)$ 個取れる。これを合計した単調関数で、予算内の最大の完全周数を二分探索する。残りは一巡未満なので、まだ正の点だけを左から一個ずつ消費すればよい。

**関連問題：** [ABC270E](https://atcoder.jp/contests/abc270/tasks/abc270_e)
