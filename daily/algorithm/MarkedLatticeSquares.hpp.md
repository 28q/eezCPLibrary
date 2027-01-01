---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedLatticeSquares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedLatticeSquares.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MarkedLatticeSquares.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedLatticeSquares.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedLatticeSquares.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t marked_lattice_squares(const Bits &g) {\n  auto [h, w]\
    \ = detail::bits(g);\n  std::vector<std::pair<int, int>> pts;\n  for (int i =\
    \ 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      if (g[i][j] == '1')\
    \ {\n        pts.push_back({i, j});\n      }\n    }\n  }\n  std::int64_t ans =\
    \ 0;\n  auto has = [&](std::int64_t r, std::int64_t c) {\n    return r >= 0 &&\
    \ r < h && c >= 0 && c < w && g[r][c] == '1';\n  };\n  for (auto a : pts) {\n\
    \    for (auto b : pts) {\n      if (a >= b) {\n        continue;\n      }\n \
    \     std::int64_t dy = b.first - a.first, dx = b.second - a.second;\n      auto\
    \ cr = a.first + dx, cc = a.second - dy, dr = b.first + dx, dc = b.second - dy;\n\
    \      if (has(cr, cc) && has(dr, dc) && a < std::pair{int(cr), int(cc)} &&\n\
    \          a < std::pair{int(dr), int(dc)}) {\n        ++ans;\n      }\n    }\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MarkedLatticeSquares.hpp
  requiredBy:
  - tests/sequence_grid2_12.cpp
  - tests/sequence_grid2_12_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MarkedLatticeSquares.hpp
layout: document
title: "\u50BE\u304D\u81EA\u7531\u30674\u9802\u70B9\u3059\u3079\u3066\u5370\u306E\u683C\
  \u5B50\u6B63\u65B9\u5F62\u3092\u6570\u3048\u308B"
---

長方形の二値盤の印付き格子点を頂点とする正方形の個数を数える。軸平行に限らず辺が斜めの正方形も、同じ4頂点なら一度だけ数える。

## API

`marked_lattice_squares(g)`。1=候補頂点。正方形内部に別の印があってもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MarkedLatticeSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(marked_lattice_squares({"010","101","010"})==1);
}
~~~
{% endraw %}

## 正当性

異なる印2個を有向辺とし、そのベクトルを90度回して残り2頂点を得る。指定方向への回転を固定すると各正方形には同じ周回向きの辺が4本ある。辞書順で最も小さい頂点を始点とするとその1本だけになる。

## 計算量・制約

$S=HW$、印 $P$ 個で時間 $O(S+P^2)$、領域 $O(P)$。
