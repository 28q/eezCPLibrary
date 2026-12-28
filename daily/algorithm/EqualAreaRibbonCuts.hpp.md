---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualAreaRibbonCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualAreaRibbonCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualAreaRibbonCuts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualAreaRibbonCuts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualAreaRibbonCuts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct RibbonPoint {\n  long double x, y;\n};\n\
    struct RibbonSlices {\n  long double area;\n  std::vector<long double> cuts;\n\
    };\ninline RibbonSlices equal_area_ribbon_cuts(const std::vector<RibbonPoint>\
    \ &lo,\n                                           const std::vector<RibbonPoint>\
    \ &hi, int g) {\n  if (g < 1 || lo.size() < 2 || hi.size() < 2 || lo.front().x\
    \ != hi.front().x ||\n      lo.back().x != hi.back().x) {\n    throw std::invalid_argument(\"\
    endpoints\");\n  }\n  std::vector<long double> x;\n  for (auto *p : {&lo, &hi})\
    \ {\n    for (std::size_t i = 0; i < p->size(); ++i) {\n      auto a = (*p)[i];\n\
    \      if (!std::isfinite(a.x) || !std::isfinite(a.y) || (i && a.x <= (*p)[i -\
    \ 1].x)) {\n        throw std::invalid_argument(\"order\");\n      }\n      x.push_back(a.x);\n\
    \    }\n  }\n  std::sort(x.begin(), x.end());\n  x.erase(std::unique(x.begin(),\
    \ x.end()), x.end());\n  auto at = [](auto &v, long double t, std::size_t &k)\
    \ {\n    while (k + 2 < v.size() && t >= v[k + 1].x) {\n      ++k;\n    }\n  \
    \  auto a = v[k], b = v[k + 1];\n    return a.y + (b.y - a.y) * ((t - a.x) / (b.x\
    \ - a.x));\n  };\n  std::vector<long double> y(x.size()), pre(x.size());\n  std::size_t\
    \ u = 0, v = 0;\n  for (std::size_t i = 0; i < x.size(); ++i) {\n    y[i] = at(hi,\
    \ x[i], u) - at(lo, x[i], v);\n    if (y[i] < 0) {\n      throw std::invalid_argument(\"\
    crossing\");\n    }\n    if (i) {\n      pre[i] = pre[i - 1] + (x[i] - x[i - 1])\
    \ * (y[i] + y[i - 1]) / 2;\n    }\n  }\n  if (!std::isfinite(pre.back()) || pre.back()\
    \ <= 0) {\n    throw std::invalid_argument(\"area\");\n  }\n  RibbonSlices z{pre.back(),\
    \ {}};\n  std::size_t k = 0;\n  for (int i = 1; i < g; ++i) {\n    auto target\
    \ = z.area * (static_cast<long double>(i) / g);\n    while (k + 2 < x.size() &&\
    \ pre[k + 1] < target) {\n      ++k;\n    }\n    long double a = 0, b = 1, dx\
    \ = x[k + 1] - x[k];\n    for (int j = 0; j < 80; ++j) {\n      auto t = (a +\
    \ b) / 2;\n      if (pre[k] + dx * t * (y[k] + t * (y[k + 1] - y[k]) / 2) < target)\
    \ {\n        a = t;\n      } else {\n        b = t;\n      }\n    }\n    z.cuts.push_back(x[k]\
    \ + dx * (a + b) / 2);\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualAreaRibbonCuts.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualAreaRibbonCuts.hpp
layout: document
title: "\u4E8C\u6298\u308C\u7DDA\u306E\u9593\u3092\u7B49\u9762\u7A4D\u306E\u7E26\u5207\
  \u7247\u306B\u5206\u3051\u308B"
---

同じx区間を覆う上下の区分線形グラフと個数Gを与える。間の領域を左からG等面積に分ける切断位置を求める。

## API

`equal_area_ribbon_cuts(lower,upper,g)`。両折れ線はx厳密増加で、交差不可・正面積。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualAreaRibbonCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=equal_area_ribbon_cuts({{0,0},{6,0}},{{0,3},{6,3}},3);assert(std::abs(z.cuts.back()-4)<1e-9L);
}
~~~
{% endraw %}

## 正当性

上下の折れ点を統合すると区間内の厚みは線形なので面積は台形積算。各目標を含む区間を順に見つけ、局所累積面積の単調二次式を二分探索で反転する。

## 計算量・制約

折れ点合計 $V$、二分回数 $I=80$ に対し時間 $O(V\log V+GI)$、空間 $O(V+G)$。
