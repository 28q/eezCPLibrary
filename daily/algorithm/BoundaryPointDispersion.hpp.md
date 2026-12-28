---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundaryPointDispersion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundaryPointDispersion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BoundaryPointDispersion.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundaryPointDispersion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundaryPointDispersion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct BoundaryDispersion {\n  int distance;\n  std::vector<int> ids;\n};\n\
    inline BoundaryDispersion boundary_point_dispersion(int side, const std::vector<Cell>\
    \ &p, int k) {\n  if (side <= 0 || k < 4 || p.size() < std::size_t(k) ||\n   \
    \   p.size() > std::size_t(std::numeric_limits<int>::max() / 3)) {\n    throw\
    \ std::invalid_argument(\"size\");\n  }\n  using I = std::int64_t;\n  I L = 4LL\
    \ * side;\n  std::vector<std::pair<I, int>> a;\n  for (int i = 0; i < int(p.size());\
    \ ++i) {\n    auto [r, c] = p[i];\n    if (r < 0 || c < 0 || r > side || c > side\
    \ || (r > 0 && c > 0 && r < side && c < side)) {\n      throw std::invalid_argument(\"\
    not boundary\");\n    }\n    I v = r == 0 ? c : c == side ? I(side) + r : r ==\
    \ side ? 3LL * side - c : L - r;\n    a.emplace_back(v, i);\n  }\n  std::sort(a.begin(),\
    \ a.end());\n  int n = a.size();\n  for (int i = 1; i < n; ++i) {\n    if (a[i\
    \ - 1].first == a[i].first) {\n      throw std::invalid_argument(\"duplicate\"\
    );\n    }\n  }\n  std::vector<I> x(2 * n);\n  for (int i = 0; i < 2 * n; ++i)\
    \ {\n    x[i] = a[i % n].first + (i >= n ? L : 0);\n  }\n  auto evaluate = [&](int\
    \ d, bool witness) -> std::optional<std::vector<int>> {\n    int m = 2 * n, lg\
    \ = std::bit_width(unsigned(k - 1));\n    std::vector<std::vector<int>> jump(lg,\
    \ std::vector<int>(m + 1, m));\n    int j = 0;\n    for (int i = 0; i < m; ++i)\
    \ {\n      j = std::max(j, i + 1);\n      while (j < m && x[j] - x[i] < d) {\n\
    \        ++j;\n      }\n      jump[0][i] = j;\n    }\n    for (int z = 1; z <\
    \ lg; ++z) {\n      for (int i = 0; i < m; ++i) {\n        jump[z][i] = jump[z\
    \ - 1][jump[z - 1][i]];\n      }\n    }\n    for (int i = 0; i < n; ++i) {\n \
    \     int t = i;\n      for (int z = 0; z < lg; ++z) {\n        if ((k - 1) >>\
    \ z & 1) {\n          t = jump[z][t];\n        }\n      }\n      if (t < i + n\
    \ && x[i] + L - x[t] >= d) {\n        std::vector<int> ids;\n        if (witness)\
    \ {\n          for (int q = 0, u = i; q < k; ++q, u = jump[0][u]) {\n        \
    \    ids.push_back(a[u % n].second);\n          }\n        }\n        return ids;\n\
    \      }\n    }\n    return {};\n  };\n  int lo = 0;\n  I hi = I(side) + 1;\n\
    \  while (I(lo) + 1 < hi) {\n    int mid = int((lo + hi) / 2);\n    if (evaluate(mid,\
    \ false)) {\n      lo = mid;\n    } else {\n      hi = mid;\n    }\n  }\n  return\
    \ {lo, *evaluate(lo, true)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundaryPointDispersion.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundaryPointDispersion.hpp
layout: document
title: "\u6B63\u65B9\u5F62\u306E\u5883\u754C\u4E0A\u3067K\u70B9\u9593\u306E\u6700\u5C0F\
  \u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u3092\u6700\u5927\u5316\u3059\u308B"
---

正方形境界にある相異なる整数点からK個を選び、点対のマンハッタン距離の最小値を最大化する。Kは4以上。

## API

`boundary_point_dispersion(side,points,k)`。座標は[0,side]。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoundaryPointDispersion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Cell> p{{0,0},{0,3},{3,3},{3,0}};assert(boundary_point_dispersion(3,p,4).distance==3);
}
~~~
{% endraw %}

## 正当性

K≥4なので最適距離は周長/K以下、特に一辺以下。二点が同じ辺または隣辺なら近い周弧とマンハッタン距離は一致し、向かい辺ならマンハッタン距離は一辺以上。従って距離しきい値D以下の判定は各隣接周弧にDを要求することに等しい。最初の点を固定し、次を最も早い合法点にすれば閉じるための余裕が最大になる。

## 計算量・制約

$N$ 点、座標上限 $B$。時間 $O(N\log N+N\log K\log(B+1))$、空間 $O(N\log K)$。
