---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_07_samples.cpp
    title: tests/sequence_grid2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FenceClearRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceClearRectangle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FenceClearRectangle.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FenceClearRectangle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceClearRectangle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ClearFence {\n  int area;\n  Cell upper_left, lower_right;\n};\ninline\
    \ std::optional<ClearFence> fence_clear_rectangle(const Bits &g) {\n  auto [h,\
    \ w] = detail::bits(g);\n  if (!h || !w) {\n    return std::nullopt;\n  }\n  bool\
    \ transpose = h > w;\n  int n = std::min(h, w), m = std::max(h, w);\n  auto value\
    \ = [&](int r, int c) { return transpose ? g[c][r] : g[r][c]; };\n  auto point\
    \ = [&](int r, int c) { return transpose ? Cell{c, r} : Cell{r, c}; };\n  std::optional<ClearFence>\
    \ best;\n  for (int t = 0; t < n; ++t) {\n    std::vector<bool> edge(m, true);\n\
    \    for (int b = t; b < n; ++b) {\n      int first = -1;\n      for (int j =\
    \ 0; j < m; ++j) {\n        edge[j] = edge[j] && value(b, j) == '0';\n       \
    \ if (value(t, j) == '1' || value(b, j) == '1') {\n          first = -1;\n   \
    \       continue;\n        }\n        if (!edge[j]) {\n          continue;\n \
    \       }\n        if (first < 0) {\n          first = j;\n        }\n       \
    \ int area = (b - t + 1) * (j - first + 1);\n        if (!best || area > best->area)\
    \ {\n          best = ClearFence{area, point(t, first), point(b, j)};\n      \
    \  }\n      }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FenceClearRectangle.hpp
  requiredBy:
  - tests/sequence_grid2_07_samples.cpp
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FenceClearRectangle.hpp
layout: document
title: "\u5185\u90E8\u306B\u969C\u5BB3\u7269\u3092\u8A31\u3059\u9577\u65B9\u5F62\u306E\
  \u67F5\u3092\u6700\u5927\u9762\u7A4D\u3067\u7F6E\u304F"
---

障害物のある盤面に、外周の全セルが空いている軸平行長方形を置く。内部には障害物があってもよいとき、最大面積と一つの配置を求める。

## API

`fence_clear_rectangle(g)`。空き0、障害物1。高さ1・幅1も許す。両端座標を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FenceClearRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=fence_clear_rectangle({"000","010","000"});
    assert(a&&a->area==9);
}
~~~
{% endraw %}

## 正当性

行数・列数の短い側から2本の境界線を選ぶ。境界線上に障害物があれば横方向の走査を切り、そうでなければ上下の間も通る列だけを左右の端の候補にする。各連続区間で最初と最後の通る列を使えば、その上下境界で最大の面積になる。

## 計算量・制約

時間 $O(HW\min(H,W))$、領域 $O(\max(H,W))$。
