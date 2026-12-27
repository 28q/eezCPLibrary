---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_30.cpp
    title: tests/sequence_grid2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_30_samples.cpp
    title: tests/sequence_grid2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSpiralShortcuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSpiralShortcuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IncreasingSpiralShortcuts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingSpiralShortcuts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingSpiralShortcuts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<std::pair<int, int>>> increasing_spiral_shortcuts(int\
    \ n, int k) {\n  if (n < 1 || n > 9999 || n % 2 == 0) {\n    throw std::invalid_argument(\"\
    odd board\");\n  }\n  if (k < n - 1 || k > n * n - 1 || k % 2 != 0) {\n    return\
    \ {};\n  }\n  auto first = [&](int layer) {\n    int z = n - 2 * layer;\n    return\
    \ n * n - z * z + 1;\n  };\n  auto point = [&](int label) {\n    int lo = 0, hi\
    \ = n / 2;\n    while (lo < hi) {\n      int m = (lo + hi + 1) / 2;\n      if\
    \ (first(m) <= label) {\n        lo = m;\n      } else {\n        hi = m - 1;\n\
    \      }\n    }\n    int side = n - 2 * lo - 1, t = label - first(lo);\n    if\
    \ (t <= side) {\n      return Cell{lo, lo + t};\n    }\n    if (t <= 2 * side)\
    \ {\n      return Cell{lo + t - side, lo + side};\n    }\n    if (t <= 3 * side)\
    \ {\n      return Cell{lo + side, lo + 3 * side - t};\n    }\n    return Cell{lo\
    \ + 4 * side - t, lo};\n  };\n  auto number = [&](Cell p) {\n    int m = std::min({p.r,\
    \ p.c, n - 1 - p.r, n - 1 - p.c}), d = n - 2 * m - 1, f = first(m);\n    if (p.r\
    \ == m) {\n      return f + p.c - m;\n    }\n    if (p.c == m + d) {\n      return\
    \ f + d + p.r - m;\n    }\n    if (p.r == m + d) {\n      return f + 3 * d - p.c\
    \ + m;\n    }\n    return f + 4 * d - p.r + m;\n  };\n  auto dist = [&](Cell p)\
    \ { return std::abs(p.r - n / 2) + std::abs(p.c - n / 2); };\n  int lo = 1, hi\
    \ = n * n;\n  while (lo < hi) {\n    int m = (lo + hi) / 2;\n    if (m - 1 + dist(point(m))\
    \ >= k) {\n      hi = m;\n    } else {\n      lo = m + 1;\n    }\n  }\n  int cur\
    \ = lo;\n  Cell p = point(cur);\n  std::vector<std::pair<int, int>> out;\n  while\
    \ (dist(p)) {\n    int next = INT32_MAX;\n    Cell target{};\n    for (int d =\
    \ 0; d < 4; ++d) {\n      Cell q{p.r + detail::dr[d], p.c + detail::dc[d]};\n\
    \      if (q.r >= 0 && q.r < n && q.c >= 0 && q.c < n && dist(q) < dist(p)) {\n\
    \        int v = number(q);\n        if (cur < v && v < next) {\n          next\
    \ = v;\n          target = q;\n        }\n      }\n    }\n    if (next == INT32_MAX)\
    \ {\n      throw std::logic_error(\"spiral descent\");\n    }\n    if (next !=\
    \ cur + 1) {\n      out.emplace_back(cur, next);\n    }\n    cur = next;\n   \
    \ p = target;\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingSpiralShortcuts.hpp
  requiredBy:
  - tests/sequence_grid2_30_samples.cpp
  - tests/sequence_grid2_30.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingSpiralShortcuts.hpp
layout: document
title: "\u6642\u8A08\u56DE\u308A\u306E\u87BA\u65CB\u756A\u53F7\u3092\u5897\u52A0\u3055\
  \u305B\u306A\u304C\u3089\u6307\u5B9A\u624B\u6570\u3067\u4E2D\u592E\u3078\u5230\u9054"
---

奇数辺長 N の正方格子に左上から時計回りの渦巻き順で番号1からN²を付ける。番号の大きい隣接マスだけへ移動し、ちょうど K 手で中央に到達する経路を構成する。

## API

`increasing_spiral_shortcuts(n,k)`。各番号は1始まり。連番をそのまま歩く部分は出力しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IncreasingSpiralShortcuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=increasing_spiral_shortcuts(5,4); assert(p && !p->empty()); assert(!increasing_spiral_shortcuts(5,3));
}
~~~
{% endraw %}

## 正当性

螺旋を t 手進んだ地点から中央までのマンハッタン距離を足した f(t) は、1手ごとに0または2だけ増える。最初は N−1、最後は N²−1。各マスには（中央を除き）大きい番号かつ中央に近い隣室があるため、f(t)=K の位置から距離を毎回1減らせばよい。輪の角でも周に沿って次の番号へ進む側は中央に近い。

## 計算量・制約

時間 $O(N+\log^2 N)$、出力を除く空間 $O(1)$。N は1から9999までの奇数。
