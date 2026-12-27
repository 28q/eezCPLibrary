---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NestedRectangleStampDuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedRectangleStampDuel.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NestedRectangleStampDuel.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedRectangleStampDuel.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedRectangleStampDuel.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <deque>\n\
    namespace eez::daily::board {\ninline std::int64_t nested_rectangle_stamp_duel(const\
    \ Matrix &a, int A, int B, int C, int D) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (A < 1 || A > h || B < 1 || B > w || C < 1 || C > h || D < 1 || D > w) {\n\
    \    throw std::invalid_argument(\"stamp\");\n  }\n  using L = std::int64_t;\n\
    \  C = std::min(C, A);\n  D = std::min(D, B);\n  std::vector<std::vector<L>> p(h\
    \ + 1, std::vector<L>(w + 1));\n  for (int r = 0; r < h; ++r) {\n    L rowsum\
    \ = 0;\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] < 0) {\n        throw\
    \ std::invalid_argument(\"negative\");\n      }\n      rowsum += a[r][c];\n  \
    \    p[r + 1][c + 1] = p[r][c + 1] + rowsum;\n    }\n  }\n  auto sum = [&](int\
    \ r, int c, int x, int y) {\n    return (p[r + x][c + y] - p[r][c + y]) - (p[r\
    \ + x][c] - p[r][c]);\n  };\n  int rows = h - C + 1, cols = w - B + 1;\n  std::vector<std::vector<L>>\
    \ horizontal(rows, std::vector<L>(cols));\n  for (int r = 0; r < rows; ++r) {\n\
    \    std::deque<std::pair<int, L>> q;\n    for (int j = 0; j <= w - D; ++j) {\n\
    \      L s = sum(r, j, C, D);\n      while (!q.empty() && q.back().second <= s)\
    \ {\n        q.pop_back();\n      }\n      q.emplace_back(j, s);\n      int c\
    \ = j - (B - D);\n      while (q.front().first < c) {\n        q.pop_front();\n\
    \      }\n      if (c >= 0) {\n        horizontal[r][c] = q.front().second;\n\
    \      }\n    }\n  }\n  L best = 0;\n  for (int c = 0; c < cols; ++c) {\n    std::deque<int>\
    \ q;\n    for (int i = 0; i < rows; ++i) {\n      while (!q.empty() && horizontal[q.back()][c]\
    \ <= horizontal[i][c]) {\n        q.pop_back();\n      }\n      q.push_back(i);\n\
    \      int r = i - (A - C);\n      while (q.front() < r) {\n        q.pop_front();\n\
    \      }\n      if (r >= 0) {\n        best = std::max(best, sum(r, c, A, B) -\
    \ horizontal[q.front()][c]);\n      }\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NestedRectangleStampDuel.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NestedRectangleStampDuel.hpp
layout: document
title: "\u4E8C\u4EBA\u304C\u9806\u306B\u9577\u65B9\u5F62\u3092\u5857\u308B\u3068\u304D\
  \u6B8B\u308B\u91CD\u307F\u306E\u6700\u9069\u5024"
---

非負の盤に先手が指定サイズの長方形を一つ塗り、後手が別の指定サイズの長方形を一つ消す。先手は残る総和を最大化し後手は最小化するときの値を求める。

## API

`nested_rectangle_stamp_duel(weight,paint_h,paint_w,erase_h,erase_w)`。長方形は盤内に収まる正の大きさ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NestedRectangleStampDuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(nested_rectangle_stamp_duel({{1,3,4}},1,2,1,1)==3);
}
~~~
{% endraw %}

## 正当性

両長方形の交わりは、先手長方形内にあり縦横がそれぞれ両寸法の小さい方である長方形に拡大できる。その領域は実際に後手が覆え、重みが非負なので最悪の消去重みはその最大和。縦横のスライド最大で全先手位置に対し求める。

## 計算量・制約

時間・空間 $O(HW)$。
