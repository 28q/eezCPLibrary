---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExposedDiscPairRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExposedDiscPairRemoval.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExposedDiscPairRemoval.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExposedDiscPairRemoval.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExposedDiscPairRemoval.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct StackedColorDisc {\n  int x, y, radius, color;\n};\ninline std::vector<std::pair<int,\
    \ int>>\nexposed_disc_pair_removal(const std::vector<StackedColorDisc> &a) {\n\
    \  int n = a.size();\n  if (n > 24) {\n    throw std::length_error(\"disc count\"\
    );\n  }\n  std::vector<unsigned> above(n);\n  for (int i = 0; i < n; ++i) {\n\
    \    auto p = a[i];\n    if (std::abs(std::int64_t(p.x)) > 100000000 || std::abs(std::int64_t(p.y))\
    \ > 100000000 ||\n        p.radius < 1 || p.radius > 100000000) {\n      throw\
    \ std::invalid_argument(\"disc\");\n    }\n    for (int j = 0; j < i; ++j) {\n\
    \      std::int64_t x = std::int64_t(p.x) - a[j].x, y = std::int64_t(p.y) - a[j].y,\n\
    \                   r = std::int64_t(p.radius) + a[j].radius;\n      if (x * x\
    \ + y * y < r * r) {\n        above[i] |= 1U << j;\n      }\n    }\n  }\n  unsigned\
    \ all = (1U << n) - 1;\n  std::vector<signed char> d(all + 1, -1);\n  auto moves\
    \ = [&](unsigned m, auto fn) {\n    for (int i = 0; i < n; ++i) {\n      if ((m\
    \ >> i & 1U) && !(m & above[i])) {\n        for (int j = 0; j < i; ++j) {\n  \
    \        if ((m >> j & 1U) && !(m & above[j]) && a[j].color == a[i].color) {\n\
    \            if (fn(j, i, m ^ (1U << i) ^ (1U << j))) {\n              return;\n\
    \            }\n          }\n        }\n      }\n    }\n  };\n  auto rec = [&](auto\
    \ &&self, unsigned m) -> int {\n    if (d[m] >= 0) {\n      return d[m];\n   \
    \ }\n    int best = 0;\n    moves(m, [&](int, int, unsigned s) {\n      best =\
    \ std::max(best, 2 + self(self, s));\n      return best == std::popcount(m);\n\
    \    });\n    d[m] = static_cast<signed char>(best);\n    return best;\n  };\n\
    \  std::vector<std::pair<int, int>> out;\n  unsigned m = all;\n  while (rec(rec,\
    \ m)) {\n    moves(m, [&](int i, int j, unsigned s) {\n      if (2 + rec(rec,\
    \ s) != d[m]) {\n        return false;\n      }\n      out.emplace_back(i, j);\n\
    \      m = s;\n      return true;\n    });\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExposedDiscPairRemoval.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExposedDiscPairRemoval.hpp
layout: document
title: "\u4EA4\u5DEE\u3059\u308B\u5186\u677F\u96C6\u5408\u304B\u3089\u9732\u51FA\u3057\
  \u3066\u3044\u308B\u540C\u8272\u5BFE\u3092\u524A\u9664\u3059\u308B\u6700\u5927\u500B\
  \u6570"
---

前後順に重なる色付き円板がある。手前の残り円板と内部が重ならない二枚は同色なら同時に消せる。最大何枚を消せるか、その手順を求める。

## API

`exposed_disc_pair_removal(discs)`。先頭が手前、24枚以下、座標と半径の絶対値は1億以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExposedDiscPairRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=exposed_disc_pair_removal({{0,0,1,3},{2,0,1,3}});assert(z.size()==1);
}
~~~
{% endraw %}

## 正当性

各円を覆う先行円の集合を二乗距離で求める。残存集合から露出・同色の対のみを消し、残集合が同じ局面を同一視して全候補の最大を得る。

## 計算量・制約

訪問状態数 $S$ に対し時間 $O(SN^2)$、空間 $O(2^N+N)$。
