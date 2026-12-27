---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MazeDiameterWitness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MazeDiameterWitness.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MazeDiameterWitness.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MazeDiameterWitness.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MazeDiameterWitness.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MazeDiameterWitness {\n  int length;\n  Cell a, b;\n};\ninline std::optional<MazeDiameterWitness>\
    \ maze_diameter_witness(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n \
    \ int n = h * w;\n  std::vector<int> stamp(n, -1), dist(n), q;\n  std::optional<MazeDiameterWitness>\
    \ best;\n  for (int s = 0; s < n; ++s) {\n    if (a[s / w][s % w] == '1') {\n\
    \      continue;\n    }\n    stamp[s] = s;\n    dist[s] = 0;\n    q.assign(1,\
    \ s);\n    for (std::size_t k = 0; k < q.size(); ++k) {\n      int i = q[k];\n\
    \      if (!best || dist[i] > best->length) {\n        best = MazeDiameterWitness{dist[i],\
    \ {s / w, s % w}, {i / w, i % w}};\n      }\n      for (int d = 0; d < 4; ++d)\
    \ {\n        int r = i / w + detail::dr[d], c = i % w + detail::dc[d];\n     \
    \   if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] == '0' && stamp[r * w +\
    \ c] != s) {\n          int j = r * w + c;\n          stamp[j] = s;\n        \
    \  dist[j] = dist[i] + 1;\n          q.push_back(j);\n        }\n      }\n   \
    \ }\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MazeDiameterWitness.hpp
  requiredBy:
  - tests/sequence_grid2_26.cpp
  - tests/sequence_grid2_26_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MazeDiameterWitness.hpp
layout: document
title: "\u8FF7\u8DEF\u3067\u6700\u77ED\u8DEF\u304C\u6700\u3082\u9577\u3044\u4E8C\u70B9\
  \u3068\u8DDD\u96E2\u3092\u6C42\u3081\u308B"
---

四近傍の空きマスを始点・終点として自由に選ぶ。互いに到達できる二点間の最短距離の最大値と、その例を求める。

## API

`maze_diameter_witness(walls)`。1は壁。孤立点の直径は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MazeDiameterWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto d=maze_diameter_witness({"001","000"}); assert(d && d->length==3);
}
~~~
{% endraw %}

## 正当性

各空きマスから幅優先探索すれば、到達可能な全終点までの最短距離が確定する。全ての始点について最大を取る。木でないため単なる二回探索では代用しない。

## 計算量・制約

空きマス数 $V$、全マス数 $S=HW$ として時間 $O(S+V^2)$、空間 $O(S)$。
