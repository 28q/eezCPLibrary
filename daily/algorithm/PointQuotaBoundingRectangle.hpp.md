---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PointQuotaBoundingRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointQuotaBoundingRectangle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PointQuotaBoundingRectangle.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PointQuotaBoundingRectangle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointQuotaBoundingRectangle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct QuotaRectangle {\n  std::uint64_t area;\n  Cell lo, hi;\n};\ninline\
    \ std::optional<QuotaRectangle> point_quota_bounding_rectangle(std::vector<Cell>\
    \ p, int k) {\n  if (k < 1) {\n    throw std::invalid_argument(\"quota\");\n \
    \ }\n  if (std::size_t(k) > p.size()) {\n    return {};\n  }\n  std::vector<int>\
    \ xs;\n  for (auto a : p) {\n    xs.push_back(a.c);\n  }\n  std::sort(xs.begin(),\
    \ xs.end());\n  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());\n  std::sort(p.begin(),\
    \ p.end(), [](auto a, auto b) { return a.r < b.r; });\n  std::optional<QuotaRectangle>\
    \ out;\n  std::vector<int> ys;\n  ys.reserve(p.size());\n  for (std::size_t i\
    \ = 0; i < xs.size(); ++i) {\n    for (std::size_t j = i; j < xs.size(); ++j)\
    \ {\n      ys.clear();\n      for (auto a : p) {\n        if (xs[i] <= a.c &&\
    \ a.c <= xs[j]) {\n          ys.push_back(a.r);\n        }\n      }\n      for\
    \ (std::size_t r = k - 1; r < ys.size(); ++r) {\n        int lo = ys[r - (k -\
    \ 1)], hi = ys[r];\n        auto area =\n            std::uint64_t(std::int64_t(xs[j])\
    \ - xs[i]) * std::uint64_t(std::int64_t(hi) - lo);\n        if (!out || area <\
    \ out->area) {\n          out = QuotaRectangle{area, {lo, xs[i]}, {hi, xs[j]}};\n\
    \        }\n      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PointQuotaBoundingRectangle.hpp
  requiredBy:
  - tests/sequence_grid2_38.cpp
  - tests/sequence_grid2_38_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PointQuotaBoundingRectangle.hpp
layout: document
title: "K\u70B9\u4EE5\u4E0A\u3092\u542B\u3080\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u306E\
  \u6700\u5C0F\u9762\u7A4D\u3068\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
---

格子上の点列とKに対し、境界を含めK個以上の点が入る軸平行長方形の面積を最小化する。重複点は別々に数え、一直線上なら面積0を許す。

## API

`point_quota_bounding_rectangle(points,k)`。座標は signed 32bit、kは正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PointQuotaBoundingRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=point_quota_bounding_rectangle({{1,1},{1,3},{3,1}},2); assert(p && p->area==0);
}
~~~
{% endraw %}

## 正当性

最適解の左右を内側へ縮めて両端を入力点のx座標に合わせられる。その縦帯内のy座標を順に並べれば、K個の連続区間から最短の幅を選ぶだけで最適な上下端が決まる。

## 計算量・制約

点数 $N$。時間 $O(N^3)$、空間 $O(N)$。
