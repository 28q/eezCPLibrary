---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DownwardCascadeSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownwardCascadeSelection.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DownwardCascadeSelection.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DownwardCascadeSelection.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownwardCascadeSelection.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/MaxFlow.hpp\"\
    \nnamespace eez::daily::board {\ninline std::pair<int, Bits> downward_cascade_selection(const\
    \ Bits &a) {\n  auto [h, w] = detail::shape(a);\n  int n = h * w;\n  if (n > std::numeric_limits<int>::max()\
    \ - 3) {\n    throw std::length_error(\"graph\");\n  }\n  int src = n, dst = n\
    \ + 1, positive = 0;\n  eez::daily::MaxFlow f(n + 2);\n  for (int i = 0; i < n;\
    \ ++i) {\n    int r = i / w, c = i % w;\n    char x = a[r][c];\n    if (x == '#')\
    \ {\n      continue;\n    }\n    if (x == '+') {\n      f.add_edge(src, i, 1);\n\
    \      ++positive;\n    } else if (x == '-') {\n      f.add_edge(i, dst, 1);\n\
    \    } else {\n      throw std::invalid_argument(\"cell\");\n    }\n    for (int\
    \ j : {r ? i - w : -1, c ? i - 1 : -1, c + 1 < w ? i + 1 : -1}) {\n      if (j\
    \ >= 0 && a[j / w][j % w] != '#') {\n        f.add_edge(i, j, std::int64_t(n)\
    \ + 1);\n      }\n    }\n  }\n  int best = positive - int(f.flow(src, dst));\n\
    \  auto side = f.min_cut(src);\n  Bits mark(h, std::string(w, '0'));\n  for (int\
    \ i = 0; i < n; ++i) {\n    if (a[i / w][i % w] != '#' && side[i]) {\n      mark[i\
    \ / w][i % w] = '1';\n    }\n  }\n  return {best, std::move(mark)};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/DownwardCascadeSelection.hpp
  requiredBy:
  - tests/sequence_grid2_22.cpp
  - tests/sequence_grid2_22_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DownwardCascadeSelection.hpp
layout: document
title: "\u5DE6\u30FB\u53F3\u30FB\u4E0B\u65B9\u5411\u306E\u5230\u9054\u9589\u5305\u306E\
  \u524A\u9664\u306B\u3088\u308B\u6B8B\u5B58\u91CD\u307F\u548C\u6700\u5927\u5316"
---

正負の印と壁がある盤で、一点を選ぶとそこから壁を通らず左・右・下だけで行ける全マスが壁になる。繰り返した後に残る正負の印の合計の最大値を求める。

## API

`downward_cascade_selection(board)`。+ が1、- が−1、# は壁。返す二値盤では残した印が1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DownwardCascadeSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits board(2, std::string(1, '-'));
    board[0][0] = '+';
    const auto result = downward_cascade_selection(board);
    assert(result.first == 1 && result.second.size() == 2);
    assert(result.second[0] == "1" && result.second[1] == "0");
}
~~~
{% endraw %}

## 正当性

消えた集合は初期の有向到達関係で下流に閉じる。既に消えたマスで新しい探索が止まっても、その下流は既に消えているからである。逆に任意の下流閉集合はその各点を順に消せば実現できる。残す集合は前提（上流）を全て含む閉集合なので最大重み閉包を最小カットに帰着する。

## 計算量・制約

$S=HW$ として時間 $O(S^3)$、空間 $O(S)$（Dinic 法の一般保証）。
