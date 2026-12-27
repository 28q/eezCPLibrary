---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RevisitCaptureExpectation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RevisitCaptureExpectation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RevisitCaptureExpectation.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RevisitCaptureExpectation.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RevisitCaptureExpectation.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CaptureWalk {\n  long double expected;\n  std::string path;\n};\n\
    inline std::optional<CaptureWalk>\nrevisit_capture_expectation(const std::vector<std::vector<long\
    \ double>> &a, Cell start, int steps) {\n  auto [h, w] = detail::shape(a);\n \
    \ if (start.r < 0 || start.c < 0 || start.r >= h || start.c >= w || steps < 0\
    \ || steps > 12) {\n    throw std::invalid_argument(\"walk bounds\");\n  }\n \
    \ for (auto &r : a) {\n    for (auto x : r) {\n      if (!(x >= 0 && x <= 1))\
    \ {\n        throw std::invalid_argument(\"probability\");\n      }\n    }\n \
    \ }\n  std::vector<long double> failure(h * w, 1.L);\n  std::string path;\n  std::optional<CaptureWalk>\
    \ best;\n  auto f = [&](auto &&self, int r, int c, long double score) -> void\
    \ {\n    if (int(path.size()) == steps) {\n      if (!best || best->expected <\
    \ score) {\n        best = CaptureWalk{score, path};\n      }\n      return;\n\
    \    }\n    for (int d = 0; d < 4; ++d) {\n      int y = r + detail::dr[d], x\
    \ = c + detail::dc[d];\n      if (y < 0 || x < 0 || y >= h || x >= w) {\n    \
    \    continue;\n      }\n      int i = y * w + x;\n      long double old = failure[i],\
    \ gain = old * a[y][x];\n      failure[i] = old - gain;\n      path += \"NESW\"\
    [d];\n      self(self, y, x, score + gain);\n      path.pop_back();\n      failure[i]\
    \ = old;\n    }\n  };\n  f(f, start.r, start.c, 0.L);\n  return best;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RevisitCaptureExpectation.hpp
  requiredBy:
  - tests/sequence_grid2_31.cpp
  - tests/sequence_grid2_31_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RevisitCaptureExpectation.hpp
layout: document
title: "\u5404\u5730\u70B9\u3067\u4E00\u5EA6\u3060\u3051\u6210\u529F\u3059\u308B\u8A66\
  \u884C\u306E\u671F\u5F85\u53CE\u96C6\u6570\u3092\u6700\u5927\u5316\u3059\u308B\u7D4C\
  \u8DEF"
---

セルごとの独立な成功確率、開始点と歩数 S に対し、上下左右へ S 回歩く固定経路を選ぶ。入るたびに未収集のセルで試行し、成功時はそのセルを以後収集できないときの最大期待収集数を求める。

## API

`revisit_capture_expectation(probabilities,start,steps)`。開始地点は最初の到着と数えない。確率は long double の0から1。S≤12。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RevisitCaptureExpectation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=revisit_capture_expectation({{0.5L,1.L}},{0,0},3); assert(p && p->expected==1.5L && p->path=="EWE");
}
~~~
{% endraw %}

## 正当性

セルへの k 回目の訪問の限界期待値は、前の k−1 回すべて失敗し今回成功する確率 p(1−p)^(k−1)。セルごとに未収集確率を更新・巻き戻ししながら全固定経路を調べ、期待値の線形性で足す。

## 計算量・制約

時間 $O(HW+4^S)$、空間 $O(HW+S)$。観測に応じて経路を変える戦略は扱わない。
