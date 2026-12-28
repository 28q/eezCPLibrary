---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HorizontalRunFallScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HorizontalRunFallScore.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HorizontalRunFallScore.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/HorizontalRunFallScore.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HorizontalRunFallScore.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct HorizontalFallScore {\n  Matrix board;\n  std::int64_t total;\n  std::vector<std::int64_t>\
    \ rounds;\n};\ninline HorizontalFallScore horizontal_run_fall_score(Matrix a,\
    \ int k = 3) {\n  auto [h, w] = detail::shape(a);\n  if (k <= 0) {\n    throw\
    \ std::invalid_argument(\"length\");\n  }\n  for (auto &r : a) {\n    for (int\
    \ x : r) {\n      if (x < 0) {\n        throw std::invalid_argument(\"score\"\
    );\n      }\n    }\n  }\n  HorizontalFallScore z{{}, 0, {}};\n  for (;;) {\n \
    \   std::int64_t score = 0;\n    for (auto &r : a) {\n      for (int l = 0; l\
    \ < w;) {\n        int e = l + 1;\n        while (e < w && r[e] == r[l]) {\n \
    \         ++e;\n        }\n        if (r[l] && e - l >= k) {\n          score\
    \ += std::int64_t(e - l) * r[l];\n          std::fill(r.begin() + l, r.begin()\
    \ + e, 0);\n        }\n        l = e;\n      }\n    }\n    if (!score) {\n   \
    \   break;\n    }\n    z.total += score;\n    z.rounds.push_back(score);\n   \
    \ for (int j = 0; j < w; ++j) {\n      int pos = h;\n      for (int i = h - 1;\
    \ i >= 0; --i) {\n        if (a[i][j]) {\n          a[--pos][j] = a[i][j];\n \
    \       }\n      }\n      while (pos) {\n        a[--pos][j] = 0;\n      }\n \
    \   }\n  }\n  z.board = std::move(a);\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HorizontalRunFallScore.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HorizontalRunFallScore.hpp
layout: document
title: "\u540C\u5024\u306E\u6C34\u5E73\u30E9\u30F3\u306E\u4E00\u6589\u6D88\u53BB\u3068\
  \u843D\u4E0B\u3067\u751F\u3058\u308B\u9023\u9396\u5F97\u70B9\u3092\u6C42\u3081\u308B"
---

値の盤で、長さK以上の水平同値ランだけを全て同時に消し、残ったセルを各列で下に詰める。消せなくなるまでの得点と最終盤を求める。

## API

`horizontal_run_fall_score(board,k=3)`。0は空き、正整数は得点。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/HorizontalRunFallScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{3,3,3,2});assert(horizontal_run_fall_score(a).total==9);
}
~~~
{% endraw %}

## 正当性

各行についてランを確定してからまとめて消す。各列の残存セル順序を保ち下へ移すことで次ラウンドを再現し、非空の回は必ずセルが減る。

## 計算量・制約

セル数 $V$、消去回数 $R$ として時間 $O((R+1)V)$、空間 $O(V)$。
