---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_53.cpp
    title: tests/sequence_transforms/range2_53.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoManhattanBudgetSequences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoManhattanBudgetSequences.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoManhattanBudgetSequences.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoManhattanBudgetSequences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoManhattanBudgetSequences.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int two_manhattan_budget_sequences(const std::vector<int> &p, const std::vector<int>\
    \ &q,\n                                          int a, int b) {\n  constexpr\
    \ int mod = 998244353;\n  if (p.size() != q.size() || a < 0 || b < 0) {\n    throw\
    \ std::invalid_argument(\"dimension or radius mismatch\");\n  }\n  if (a > std::numeric_limits<int>::max()\
    \ / 4 || b > std::numeric_limits<int>::max() / 4) {\n    throw std::length_error(\"\
    budget too large\");\n  }\n  if (p.empty()) {\n    return 1;\n  }\n  using V =\
    \ std::vector<int>;\n  using T = std::vector<V>;\n  T prev(a + 1, V(b + 1));\n\
    \  prev[0][0] = 1;\n  auto get = [&](const T &tab, int i, int j) {\n    return\
    \ i >= 0 && i <= a && j >= 0 && j <= b ? tab[i][j] : 0;\n  };\n  for (std::size_t\
    \ k = 0; k < p.size(); ++k) {\n    auto diff = std::int64_t(p[k]) - q[k];\n  \
    \  if (diff < 0) {\n      diff = -diff;\n    }\n    if (diff > std::int64_t(a)\
    \ + b) {\n      return 0;\n    }\n    int gap = int(diff);\n    T diag(a + 1,\
    \ V(b + 1)), anti = diag, next = diag;\n    for (int i = 0; i <= a; ++i) {\n \
    \     for (int j = 0; j <= b; ++j) {\n        diag[i][j] = (prev[i][j] + get(diag,\
    \ i - 1, j - 1)) % mod;\n        anti[i][j] = (prev[i][j] + get(anti, i - 1, j\
    \ + 1)) % mod;\n      }\n    }\n    for (int i = 0; i <= a; ++i) {\n      for\
    \ (int j = 0; j <= b; ++j) {\n        int lo = std::max(0, gap - j), hi = std::min(gap,\
    \ i);\n        std::int64_t v = get(diag, i - gap - 1, j - 1) + get(diag, i -\
    \ 1, j - gap - 1);\n        if (lo <= hi) {\n          v += get(anti, i - lo,\
    \ j - gap + lo) - get(anti, i - hi - 1, j - gap + hi + 1);\n        }\n      \
    \  next[i][j] = int((v + mod) % mod);\n      }\n    }\n    prev.swap(next);\n\
    \  }\n  int sum = 0;\n  for (const auto &row : prev) {\n    for (int x : row)\
    \ {\n      sum = (sum + x) % mod;\n    }\n  }\n  return sum;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoManhattanBudgetSequences.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoManhattanBudgetSequences.hpp
layout: document
title: "\u4E8C\u3064\u306E\u6574\u6570\u5217\u304B\u3089\u306E\u7D76\u5BFE\u5DEE\u7DCF\
  \u548C\u304C\u5404\u4E88\u7B97\u4EE5\u5185\u306E\u5217\u3092\u6570\u3048\u308B"
---

同じ長さの整数列 $P,Q$ と二つの予算 $A,B$ に対して、$P$ との絶対差総和が $A$ 以下かつ $Q$ との差が $B$ 以下となる整数列の個数を求める。

## API

`eez::daily::two_manhattan_budget_sequences(p,q,a,b)`

格子点数を法 998244353 で返す。2つの予算は別の値でよい。 同じ次元、非負予算。予算はそれぞれ INT_MAX/4 以下で、二次元表を確保できること。

**計算量：** $O(N(A+1)(B+1))$ 時間、$O((A+1)(B+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoManhattanBudgetSequences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_manhattan_budget_sequences({0},{3},5,5)==8);
}
~~~

## 成立する理由

各座標の二つの指定値の間で新値を選ぶと、二距離の組は逆対角線の区間を動く。その外側では通常対角線の二本の半直線を動く。直前のDP表の二方向の累積和を取れば、各新状態への寄与は定数個の差分になる。

**関連問題：** [ABC265F](https://atcoder.jp/contests/abc265/tasks/abc265_f)
