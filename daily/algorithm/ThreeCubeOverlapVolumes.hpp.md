---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCubeOverlapVolumes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCubeOverlapVolumes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeCubeOverlapVolumes.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCubeOverlapVolumes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCubeOverlapVolumes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<std::array<std::array<int,\
    \ 3>, 3>> three_cube_overlap_volumes(int l, int v1,\n                        \
    \                                                           int v2, int v3) {\n\
    \  if (l < 1 || l > 7) {\n    throw std::invalid_argument(\"side\");\n  }\n  if\
    \ (v1 < 0 || v2 < 0 || v3 < 0 ||\n      std::int64_t(v1) + 2 * std::int64_t(v2)\
    \ + 3 * std::int64_t(v3) != 3 * l * l * l) {\n    return std::nullopt;\n  }\n\
    \  using A = std::array<int, 3>;\n  using K = std::array<int, 4>;\n  std::map<K,\
    \ A> patterns;\n  A perm{0, 1, 2};\n  do {\n    for (int i = 0; i <= l; ++i) {\n\
    \      for (int j = 0; j <= l; ++j) {\n        A a{};\n        a[perm[1]] = i;\n\
    \        a[perm[2]] = i + j;\n        auto ov = [&](int p, int q) { return std::max(0,\
    \ l - std::abs(a[p] - a[q])); };\n        K k{ov(0, 1), ov(0, 2), ov(1, 2), std::max(0,\
    \ l - i - j)};\n        patterns.try_emplace(k, a);\n      }\n    }\n  } while\
    \ (std::next_permutation(perm.begin(), perm.end()));\n  for (auto const &[x, a]\
    \ : patterns) {\n    for (auto const &[y, b] : patterns) {\n      for (auto const\
    \ &[z, c] : patterns) {\n        int three = x[3] * y[3] * z[3];\n        if (three\
    \ != v3) {\n          continue;\n        }\n        int sum = 0;\n        for\
    \ (int j = 0; j < 3; ++j) {\n          sum += x[j] * y[j] * z[j];\n        }\n\
    \        if (sum - 3 * three == v2) {\n          return std::array<A, 3>{A{a[0],\
    \ b[0], c[0]}, A{a[1], b[1], c[1]}, A{a[2], b[2], c[2]}};\n        }\n      }\n\
    \    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeCubeOverlapVolumes.hpp
  requiredBy:
  - tests/sequence_grid2_23.cpp
  - tests/sequence_grid2_23_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeCubeOverlapVolumes.hpp
layout: document
title: "\u91CD\u306A\u308A\u306E\u591A\u91CD\u5EA6\u5225\u4F53\u7A4D\u304B\u3089\u540C\
  \u3058\u5927\u304D\u3055\u306E\u4E09\u7ACB\u65B9\u4F53\u3092\u7F6E\u304F"
---

一辺 L の三つの軸平行な立方体を整数座標に置く。ちょうど1個・2個・3個に含まれる体積が指定値になる配置を求める。

## API

`three_cube_overlap_volumes(l,v1,v2,v3)`。$1\le L\le7$。返す各軸座標は0から2L。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeCubeOverlapVolumes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=three_cube_overlap_volumes(2,0,0,8); assert(p && (*p)[0]==(*p)[2]);
}
~~~
{% endraw %}

## 正当性

各軸で三つの始点を並べ、連続するすき間を L に切り詰めても、二本・三本の長さ L 区間の交差長は変わらない。順列と二つのすき間を全列挙し、交差長が同一の軸配置は一つにまとめる。三軸の組で三重体積と二者交差体積和を計算すれば三つの指定値を照合できる。

## 計算量・制約

異なる一次元交差パターン数 $P=O(L^2)$ として時間 $O(L^2\log P+P^3)$、空間 $O(P)$。
