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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LatticeRopeTrace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatticeRopeTrace.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LatticeRopeTrace.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LatticeRopeTrace.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatticeRopeTrace.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    #include <set>\nnamespace eez::daily::board {\nstruct LatticeRope {\n  std::vector<Cell>\
    \ knots;\n  std::set<std::pair<int, int>> tail;\n};\ninline LatticeRope lattice_rope_trace(int\
    \ k, const std::vector<std::pair<char, int>> &commands,\n                    \
    \                  int limit = 10000000) {\n  if (k < 1 || limit < 0) {\n    throw\
    \ std::invalid_argument(\"rope bounds\");\n  }\n  LatticeRope out{std::vector<Cell>(k,\
    \ Cell{0, 0}), {{0, 0}}};\n  int remain = limit;\n  for (auto [ch, n] : commands)\
    \ {\n    auto d = std::string_view(\"URDL\").find(ch);\n    if (d == std::string_view::npos\
    \ || n < 0) {\n      throw std::invalid_argument(\"rope move\");\n    }\n    if\
    \ (n > remain) {\n      throw std::length_error(\"rope steps\");\n    }\n    remain\
    \ -= n;\n    for (int j = 0; j < n; ++j) {\n      auto &p = out.knots[0];\n  \
    \    p.r += detail::dr[d];\n      p.c += detail::dc[d];\n      for (int i = 1;\
    \ i < k; ++i) {\n        auto z = out.knots[i - 1];\n        auto &v = out.knots[i];\n\
    \        int y = z.r - v.r, x = z.c - v.c;\n        if (std::max(std::abs(y),\
    \ std::abs(x)) <= 1) {\n          break;\n        }\n        v.r += (y > 0) -\
    \ (y < 0);\n        v.c += (x > 0) - (x < 0);\n      }\n      auto q = out.knots.back();\n\
    \      out.tail.emplace(q.r, q.c);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LatticeRopeTrace.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LatticeRopeTrace.hpp
layout: document
title: "\u30C1\u30A7\u30D3\u30B7\u30A7\u30D5\u8DDD\u96E2\u5236\u7D04\u3092\u4FDD\u3064\
  \u70B9\u5217\u306E\u79FB\u52D5\u8FFD\u5F93\u3068\u672B\u5C3E\u8ECC\u8DE1"
---

すべて原点にあるK個の結び目の先頭を命令に従い上下左右に一歩ずつ進める。後続は前の結び目とチェビシェフ距離2以上なら、各座標で前の結び目へ一歩近づく。末尾が訪れた格子点を求める。

## API

`lattice_rope_trace(knots,commands,step_limit=10000000)`。命令は {UDLRの文字,回数}。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LatticeRopeTrace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=lattice_rope_trace(2,{{'R',4}}); assert(v.tail.size()==4 && v.knots.back().c==3);
}
~~~
{% endraw %}

## 正当性

一歩後の頭から末尾へ順に処理すると、各後続の更新が参照する直前の結び目はその時刻の確定位置である。各単位ステップの後と初期時刻に末尾の座標を集合へ追加する。

## 計算量・制約

歩数 $T$、結び目数 $K$、異なる訪問数 $V$ 。時間 $O(T(K+\log(V+2))+K)$、空間 $O(K+V)$。
