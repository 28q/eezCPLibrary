---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForestEdgeSightProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForestEdgeSightProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ForestEdgeSightProfile.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ForestEdgeSightProfile.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForestEdgeSightProfile.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ForestSight {\n  int visible;\n  std::uint64_t max_score;\n  std::vector<std::vector<std::uint64_t>>\
    \ score;\n};\ninline ForestSight forest_edge_sight_profile(const Matrix &a) {\n\
    \  auto [h, w] = detail::shape(a);\n  ForestSight out{0, 0,\n                \
    \  std::vector<std::vector<std::uint64_t>>(h, std::vector<std::uint64_t>(w, 1))};\n\
    \  std::vector<bool> seen(h * w);\n  auto scan = [&](int n, auto at) {\n    std::vector<int>\
    \ st;\n    for (int i = 0; i < n; ++i) {\n      auto p = at(i);\n      while (!st.empty())\
    \ {\n        auto q = at(st.back());\n        if (a[q.r][q.c] >= a[p.r][p.c])\
    \ {\n          break;\n        }\n        st.pop_back();\n      }\n      int dist\
    \ = st.empty() ? i : i - st.back();\n      if (st.empty() && !seen[p.r * w + p.c])\
    \ {\n        seen[p.r * w + p.c] = true;\n        ++out.visible;\n      }\n  \
    \    out.score[p.r][p.c] *= dist;\n      st.push_back(i);\n    }\n  };\n  for\
    \ (int r = 0; r < h; ++r) {\n    scan(w, [&](int i) { return Cell{r, i}; });\n\
    \    scan(w, [&](int i) { return Cell{r, w - 1 - i}; });\n  }\n  for (int c =\
    \ 0; c < w; ++c) {\n    scan(h, [&](int i) { return Cell{i, c}; });\n    scan(h,\
    \ [&](int i) { return Cell{h - 1 - i, c}; });\n  }\n  for (auto &r : out.score)\
    \ {\n    for (auto v : r) {\n      out.max_score = std::max(out.max_score, v);\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForestEdgeSightProfile.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForestEdgeSightProfile.hpp
layout: document
title: "\u5916\u304B\u3089\u898B\u3048\u308B\u6728\u3068\u56DB\u65B9\u306E\u8996\u8DDD\
  \u96E2\u306E\u7A4D\u3092\u6C42\u3081\u308B"
---

高さ盤で各木から四方向を見て、初めて自分以上の高さに出会うまでの距離（その木を含む。無ければ外周まで）を調べる。方向のどれかで遮られない木の数と、四距離の積の最大を求める。

## API

`forest_edge_sight_profile(heights)`。端で外方向を見た距離は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ForestEdgeSightProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=forest_edge_sight_profile({{3,3,3},{3,1,3},{3,3,3}}); assert(v.visible==8 && v.max_score==1);
}
~~~
{% endraw %}

## 正当性

各行と列の両向きについて、高さが非増加になる位置スタックを維持し、自分より低い末尾を外す。最も近い同高以上が残ればそれまでの距離、空なら外周まででその方向から見える。各セルは各向きで一度ずつスタックに入出する。

## 計算量・制約

時間・空間ともに $O(HW)$。
