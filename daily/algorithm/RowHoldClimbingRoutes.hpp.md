---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowHoldClimbingRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowHoldClimbingRoutes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RowHoldClimbingRoutes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RowHoldClimbingRoutes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowHoldClimbingRoutes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t row_hold_climbing_routes(const std::vector<std::string>\
    \ &a, int d,\n                                              std::uint32_t mod\
    \ = 1000000007) {\n  auto [h, w] = detail::shape(a);\n  if (d <= 0 || !mod) {\n\
    \    throw std::invalid_argument(\"climb parameters\");\n  }\n  for (const auto\
    \ &row : a) {\n    for (char ch : row) {\n      if (ch != '.' && ch != '#') {\n\
    \        throw std::invalid_argument(\"hold\");\n      }\n    }\n  }\n  if (!h\
    \ || !w) {\n    return 0;\n  }\n  std::vector<std::uint32_t> x(w), y(w), p(w +\
    \ 1);\n  for (int c = 0; c < w; ++c) {\n    x[c] = a.back()[c] == '.' ? 1U % mod\
    \ : 0;\n  }\n  auto sum = [&](int row, int dist) {\n    for (int c = 0; c < w;\
    \ ++c) {\n      p[c + 1] = (std::uint64_t(p[c]) + x[c]) % mod;\n    }\n    for\
    \ (int c = 0; c < w; ++c) {\n      int l = std::max(0, c - dist), r = int(std::min<std::int64_t>(w,\
    \ std::int64_t(c) + dist + 1));\n      y[c] = a[row][c] == '.' ? (std::uint64_t(p[r])\
    \ + mod - p[l]) % mod : 0;\n    }\n    x.swap(y);\n  };\n  for (int r = h - 1;\
    \ r >= 0; --r) {\n    sum(r, d);\n    if (r) {\n      sum(r - 1, d - 1);\n   \
    \ }\n  }\n  std::uint64_t res = 0;\n  for (auto v : x) {\n    res = (res + v)\
    \ % mod;\n  }\n  return res;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowHoldClimbingRoutes.hpp
  requiredBy:
  - tests/sequence_grid2_33.cpp
  - tests/sequence_grid2_33_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowHoldClimbingRoutes.hpp
layout: document
title: "\u5404\u6BB5\u3067\u6A2A\u79FB\u52D5\u3092\u9AD8\u3005\u4E00\u5EA6\u4F7F\u3046\
  \u767B\u6500\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
---

足場 . と空所 # の長方形盤を最下段から最上段へ登る。一歩は距離D以内で一段上または同段の別の足場に移り、各段で同段移動を高々一度行う。足場を通る順序の総数を求める。

## API

`row_hold_climbing_routes(board,d,mod=1000000007)`。上が0行。Dは正整数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowHoldClimbingRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(row_hold_climbing_routes({"..","#."},1)==2);
}
~~~
{% endraw %}

## 正当性

各段で最初に着く列の通り数を、横差D以内で区間和して最後の足場別の通り数を得る。同じ列を選ぶ項は横移動なしに対応する。高さ1の段間移動では整数の横差は最大D−1なので、次段には半径D−1の区間和を渡す。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(W)$。
