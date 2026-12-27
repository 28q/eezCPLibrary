---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelRectangleSectionCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelRectangleSectionCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ParallelRectangleSectionCuts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelRectangleSectionCuts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelRectangleSectionCuts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct ParallelSectionCuts {\n  int axis;\n  std::vector<int>\
    \ lines;\n};\ninline std::optional<ParallelSectionCuts>\nparallel_rectangle_section_cuts(const\
    \ std::vector<std::array<int, 4>> &boxes, int k) {\n  if (k < 1) {\n    throw\
    \ std::invalid_argument(\"parts\");\n  }\n  for (auto b : boxes) {\n    if (b[0]\
    \ >= b[2] || b[1] >= b[3]) {\n      throw std::invalid_argument(\"rectangle\"\
    );\n    }\n  }\n  if (boxes.size() < std::size_t(k)) {\n    return {};\n  }\n\
    \  for (int axis = 0; axis < 2; ++axis) {\n    std::vector<std::pair<int, int>>\
    \ v;\n    for (auto b : boxes) {\n      v.emplace_back(b[axis], b[axis + 2]);\n\
    \    }\n    std::sort(v.begin(), v.end());\n    int end = v.front().second;\n\
    \    ParallelSectionCuts res{axis, {}};\n    for (std::size_t i = 1; i < v.size();\
    \ ++i) {\n      if (end <= v[i].first && int(res.lines.size()) < k - 1) {\n  \
    \      res.lines.push_back(end);\n      }\n      end = std::max(end, v[i].second);\n\
    \    }\n    if (int(res.lines.size()) == k - 1) {\n      return res;\n    }\n\
    \  }\n  return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelRectangleSectionCuts.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelRectangleSectionCuts.hpp
layout: document
title: "\u9577\u65B9\u5F62\u3092\u6A2A\u65AD\u305B\u305A\u306B\u5E73\u884C\u7DDA\u3067\
  \u6307\u5B9A\u6570\u306E\u975E\u7A7A\u533A\u753B\u3078\u5206\u3051\u308B"
---

軸平行の長方形の集合に対し、水平または垂直な平行線をK−1本引き、どの長方形の内部も切らずに各区画に1個以上が属する分割を求める。

## API

`parallel_rectangle_section_cuts(rects,k)`。各長方形は [x1,y1,x2,y2]、幅・高さは正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelRectangleSectionCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=parallel_rectangle_section_cuts({{0,0,1,1},{1,0,2,1},{2,0,3,1}},3); assert(p && p->axis==0 && p->lines.size()==2);
}
~~~
{% endraw %}

## 正当性

軸に投影し、内部の重なる区間を連結成分へまとめる。同じ成分の間を切るとどれかの長方形を横断する。成分の両端がただ接する点なら切断でき、成分がK個以上あるときだけ必要本数を選べる。

## 計算量・制約

長方形数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。
