---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BatchRectangleCoverageDepth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchRectangleCoverageDepth.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BatchRectangleCoverageDepth.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchRectangleCoverageDepth.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchRectangleCoverageDepth.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct ClosedCoverageRect {\n  int x0, y0, x1,\
    \ y1;\n};\ninline std::vector<int> batch_rectangle_coverage_depth(const std::vector<ClosedCoverageRect>\
    \ &a,\n                                                       const std::vector<Cell>\
    \ &p) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 4) ||\n\
    \      p.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {\n    throw\
    \ std::length_error(\"size\");\n  }\n  using E = std::array<int, 4>;\n  std::vector<E>\
    \ events;\n  std::vector<int> ys;\n  for (auto r : a) {\n    if (r.x0 > r.x1 ||\
    \ r.y0 > r.y1) {\n      throw std::invalid_argument(\"bounds\");\n    }\n    events.push_back({r.x0,\
    \ 0, r.y0, r.y1});\n    events.push_back({r.x1, 2, r.y0, r.y1});\n  }\n  for (int\
    \ i = 0; i < int(p.size()); ++i) {\n    ys.push_back(p[i].r);\n    events.push_back({p[i].c,\
    \ 1, p[i].r, i});\n  }\n  std::sort(events.begin(), events.end());\n  std::sort(ys.begin(),\
    \ ys.end());\n  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());\n  std::vector<int>\
    \ bit(ys.size() + 1), z(p.size());\n  auto add = [&](int i, int v) {\n    for\
    \ (++i; i < int(bit.size()); i += i & -i) {\n      bit[i] += v;\n    }\n  };\n\
    \  for (auto e : events) {\n    int i = std::lower_bound(ys.begin(), ys.end(),\
    \ e[2]) - ys.begin();\n    if (e[1] == 1) {\n      int x = 0;\n      for (++i;\
    \ i; i -= i & -i) {\n        x += bit[i];\n      }\n      z[e[3]] = x;\n    }\
    \ else {\n      int r = std::upper_bound(ys.begin(), ys.end(), e[3]) - ys.begin();\n\
    \      int t = e[1] == 0 ? 1 : -1;\n      add(i, t);\n      add(r, -t);\n    }\n\
    \  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BatchRectangleCoverageDepth.hpp
  requiredBy:
  - tests/sequence_grid2_43_samples.cpp
  - tests/sequence_grid2_43.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BatchRectangleCoverageDepth.hpp
layout: document
title: "\u8907\u6570\u306E\u9589\u9577\u65B9\u5F62\u304C\u5404\u554F\u3044\u5408\u308F\
  \u305B\u70B9\u3092\u4F55\u91CD\u306B\u8986\u3046\u304B\u4E00\u62EC\u8A08\u7B97\u3059\
  \u308B"
---

整数の軸平行閉長方形列と問い合わせ点列を与える。各点について、その点を境界も含めて覆う長方形の個数を求める。線分・点に退化した長方形も許す。

## API

`batch_rectangle_coverage_depth(rects,points)`。座標差や面積に依存しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BatchRectangleCoverageDepth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<ClosedCoverageRect>a{{-1,0,1,2},{0,1,0,1}}; auto v=batch_rectangle_coverage_depth(a,{{1,0},{0,-1}});assert(v[0]==2 && v[1]==1);
}
~~~
{% endraw %}

## 正当性

xを昇順に掃引し、同じxで開始・点問合せ・終了の順に処理すると閉区間の両端を正しく含む。yの閉区間を差分Fenwickで加減し、各点の接頭和が被覆枚数。

## 計算量・制約

長方形 $R$ 枚・点 $Q$ 個として時間 $O((R+Q)\log(R+Q+1))$、空間 $O(R+Q)$。
