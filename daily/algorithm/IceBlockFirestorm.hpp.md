---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_08_samples.cpp
    title: tests/sequence_grid2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IceBlockFirestorm.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IceBlockFirestorm.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IceBlockFirestorm.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/IceBlockFirestorm.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IceBlockFirestorm.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FirestormResult {\n  Matrix board;\n  std::int64_t total;\n  int largest;\n\
    };\ninline FirestormResult ice_block_firestorm(Matrix a, const std::vector<int>\
    \ &levels) {\n  auto [h, w] = detail::shape(a);\n  if (!h || h != w || !std::has_single_bit(static_cast<unsigned>(h)))\
    \ {\n    throw std::invalid_argument(\"power-of-two square\");\n  }\n  for (auto\
    \ &row : a) {\n    for (auto x : row) {\n      if (x < 0) {\n        throw std::invalid_argument(\"\
    ice\");\n      }\n    }\n  }\n  auto neighbors = [&](int r, int c, auto op) {\n\
    \    for (int d = 0; d < 4; ++d) {\n      int i = r + detail::dr[d], j = c + detail::dc[d];\n\
    \      if (i >= 0 && i < h && j >= 0 && j < w) {\n        op(i, j);\n      }\n\
    \    }\n  };\n  for (int level : levels) {\n    if (level < 0 || level >= static_cast<int>(std::bit_width(static_cast<unsigned>(h))))\
    \ {\n      throw std::invalid_argument(\"level\");\n    }\n    int side = 1 <<\
    \ level;\n    Matrix next(h, std::vector<std::int32_t>(w));\n    for (int i =\
    \ 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        int y = i / side\
    \ * side, x = j / side * side;\n        next[y + (j - x)][x + side - 1 - (i -\
    \ y)] = a[i][j];\n      }\n    }\n    std::vector<Cell> less;\n    for (int i\
    \ = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        if (next[i][j])\
    \ {\n          int cnt = 0;\n          neighbors(i, j, [&](int r, int c) { cnt\
    \ += next[r][c] > 0; });\n          if (cnt < 3) {\n            less.push_back({i,\
    \ j});\n          }\n        }\n      }\n    }\n    for (auto [r, c] : less) {\n\
    \      --next[r][c];\n    }\n    a = std::move(next);\n  }\n  std::int64_t total\
    \ = 0;\n  int largest = 0;\n  std::vector<char> seen(h * w);\n  for (int v = 0;\
    \ v < h * w; ++v) {\n    total += a[v / w][v % w];\n    if (seen[v] || !a[v /\
    \ w][v % w]) {\n      continue;\n    }\n    std::vector<int> group{v};\n    seen[v]\
    \ = 1;\n    for (std::size_t j = 0; j < group.size(); ++j) {\n      neighbors(group[j]\
    \ / w, group[j] % w, [&](int i, int c) {\n        if (a[i][c] && !seen[i * w +\
    \ c]) {\n          seen[i * w + c] = 1;\n          group.push_back(i * w + c);\n\
    \        }\n      });\n    }\n    largest = std::max(largest, static_cast<int>(group.size()));\n\
    \  }\n  return {std::move(a), total, largest};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IceBlockFirestorm.hpp
  requiredBy:
  - tests/sequence_grid2_08_samples.cpp
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IceBlockFirestorm.hpp
layout: document
title: "\u4E8C\u51AA\u30B5\u30A4\u30BA\u90E8\u5206\u6B63\u65B9\u5F62\u306E\u56DE\u8EE2\
  \u3068\u6B63\u8FD1\u508D\u6570\u306B\u3088\u308B\u6E1B\u7B97\u53CD\u5FA9"
---

辺長が2の冪の氷盤と指数列を与える。各手で盤を辺長 $2^L$ の正方形に分け、個別に90度時計回りに回す。その後、正の氷がある四近傍が3個未満の正セルは氷を1失う。最後の盤・氷の総量・最大連結氷面積を求める。

## API

`ice_block_firestorm(a,levels)`。非負の正方形盤。$0\le L\le\log_2 H$。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IceBlockFirestorm.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=ice_block_firestorm({{1,2},{3,4}},{1});
    assert((x.board==Matrix{{2,0},{3,1}})&&x.total==6&&x.largest==3);
}
~~~
{% endraw %}

## 正当性

各ブロックの回転後座標を計算して別盤へ写す。その盤の近傍だけから減少対象をまとめて決めるため、同じ手の途中の融解を誤って二度反映しない。最後に四連結成分を巡回して面積を比較する。

## 計算量・制約

セル数 $N=HW$、手数 $K$ で時間 $O(N+KN)$、領域 $O(N)$。
