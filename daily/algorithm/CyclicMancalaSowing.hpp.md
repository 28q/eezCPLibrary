---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_13.cpp
    title: tests/sequence_transforms/range2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicMancalaSowing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicMancalaSowing.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicMancalaSowing.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicMancalaSowing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicMancalaSowing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ cyclic_mancala_sowing(const std::vector<int> &a,\n                         \
    \                              const std::vector<int> &moves) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  int n = (int)a.size();\n  std::vector<L> bit(n + 1);\n  auto upd = [&](int\
    \ i, L d) {\n    for (++i; i <= n; i += i & -i) {\n      bit[i] += d;\n    }\n\
    \  };\n  auto get = [&](int i) {\n    L s = 0;\n    for (++i; i; i -= i & -i)\
    \ {\n      s += bit[i];\n    }\n    return s;\n  };\n  auto add = [&](int l, int\
    \ r, L x) {\n    if (l < r) {\n      upd(l, x);\n      upd(r, -x);\n    }\n  };\n\
    \  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative stones\");\n    }\n    add(i, i + 1, a[i]);\n  }\n  for (int x : moves)\
    \ {\n    if (x < 0 || x >= n) {\n      throw std::out_of_range(\"invalid pit\"\
    );\n    }\n    L s = get(x);\n    add(x, x + 1, -s);\n    add(0, n, s / n);\n\
    \    int rest = (int)(s % n), right = std::min(n, x + 1 + rest);\n    add(x +\
    \ 1, right, 1);\n    add(0, rest - (right - x - 1), 1);\n  }\n  std::vector<L>\
    \ ans(n);\n  for (int i = 0; i < n; ++i) {\n    ans[i] = get(i);\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicMancalaSowing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicMancalaSowing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ cyclic_mancala_sowing(const std::vector<int> &a,\n                         \
    \                              const std::vector<int> &moves) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  int n = (int)a.size();\n  std::vector<L> bit(n + 1);\n  auto upd = [&](int\
    \ i, L d) {\n    for (++i; i <= n; i += i & -i) {\n      bit[i] += d;\n    }\n\
    \  };\n  auto get = [&](int i) {\n    L s = 0;\n    for (++i; i; i -= i & -i)\
    \ {\n      s += bit[i];\n    }\n    return s;\n  };\n  auto add = [&](int l, int\
    \ r, L x) {\n    if (l < r) {\n      upd(l, x);\n      upd(r, -x);\n    }\n  };\n\
    \  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative stones\");\n    }\n    add(i, i + 1, a[i]);\n  }\n  for (int x : moves)\
    \ {\n    if (x < 0 || x >= n) {\n      throw std::out_of_range(\"invalid pit\"\
    );\n    }\n    L s = get(x);\n    add(x, x + 1, -s);\n    add(0, n, s / n);\n\
    \    int rest = (int)(s % n), right = std::min(n, x + 1 + rest);\n    add(x +\
    \ 1, right, 1);\n    add(0, rest - (right - x - 1), 1);\n  }\n  std::vector<L>\
    \ ans(n);\n  for (int i = 0; i < n; ++i) {\n    ans[i] = get(i);\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicMancalaSowing.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicMancalaSowing.hpp
layout: document
title: "\u9078\u3093\u3060\u5C71\u3092\u7A7A\u306B\u3057\u3066\u5DE1\u56DE\u914D\u5E03\
  \u3057\u305F\u5F8C\u306E\u500B\u6570"
---

石の山が円形に並ぶ。指定された山の石をすべて取り、その右隣から一つずつ巡回して配る。指示列の後の石の個数を求める。

## API

`eez::daily::cyclic_mancala_sowing(stones,moves)`

各山の最終個数。何周しても一周ずつは処理しない。 石は非負、山番号は0始まり。空の盤と空の操作は許し、盤外の指示は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicMancalaSowing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cyclic_mancala_sowing({0,5,0},{1}); assert((p==std::vector<std::int64_t>{2,1,2}));
}
~~~

## 成立する理由

$s$ 個を配ると各山が $\lfloor s/N\rfloor$ 個ずつ受け取り、余りは右から連続する区間に一個ずつ入る。取り出しと巡回加算を差分の Fenwick 木で管理する。

**関連問題：** [ABC340E](https://atcoder.jp/contests/abc340/tasks/abc340_e)
