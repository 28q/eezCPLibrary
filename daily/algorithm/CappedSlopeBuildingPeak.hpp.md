---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_33.cpp
    title: tests/sequence_transforms/range2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSlopeBuildingPeak.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSlopeBuildingPeak.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CappedSlopeBuildingPeak.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSlopeBuildingPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSlopeBuildingPeak.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct CappedBuildingPeak {\n  int position, height;\n};\ninline\
    \ CappedBuildingPeak capped_slope_building_peak(int n, std::vector<std::pair<int,\
    \ int>> caps) {\n  if (n <= 0) {\n    throw std::invalid_argument(\"no positions\"\
    );\n  }\n  using I = std::int64_t;\n  caps.emplace_back(0, 0);\n  std::sort(caps.begin(),\
    \ caps.end());\n  std::vector<std::pair<int, int>> v;\n  for (auto [p, h] : caps)\
    \ {\n    if (p < 0 || p >= n || h < 0) {\n      throw std::invalid_argument(\"\
    invalid upper bound\");\n    }\n    if (!v.empty() && v.back().first == p) {\n\
    \      continue;\n    }\n    v.emplace_back(p, h);\n  }\n  for (std::size_t i\
    \ = 1; i < v.size(); ++i) {\n    v[i].second = int(std::min<I>(v[i].second, I(v[i\
    \ - 1].second) + v[i].first - v[i - 1].first));\n  }\n  for (std::size_t i = v.size()\
    \ - 1; i > 0; --i) {\n    v[i - 1].second =\n        int(std::min<I>(v[i - 1].second,\
    \ I(v[i].second) + v[i].first - v[i - 1].first));\n  }\n  CappedBuildingPeak out{0,\
    \ 0};\n  for (std::size_t i = 1; i < v.size(); ++i) {\n    auto [l, x] = v[i -\
    \ 1];\n    auto [r, y] = v[i];\n    int high = int((I(x) + y + r - l) / 2);\n\
    \    if (high > out.height) {\n      out = {l + (high - x), high};\n    }\n  }\n\
    \  auto [p, h] = v.back();\n  int last = h + (n - 1 - p);\n  if (last > out.height)\
    \ {\n    out = {n - 1, last};\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedSlopeBuildingPeak.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedSlopeBuildingPeak.hpp
layout: document
title: "\u9AD8\u3055\u4E0A\u9650\u3068\u96A3\u63A5\u5DEE\u5236\u7D04\u306E\u3082\u3068\
  \u3067\u6700\u3082\u9AD8\u304F\u3067\u304D\u308B\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
---

最初の高さが 0、隣接する整数高さの差が高々 1 の非負列に、いくつかの位置の上限が与えられる。到達可能な最大の高さと位置を求める。

## API

`eez::daily::capped_slope_building_peak(n,caps)`

最大高さと 0 始まりの達成位置。全列を作らず、位置数が大きくても制約数に比例した領域を使う。 $N\ge1$。上限は {位置,高さ} で同じ位置を複数回指定できる。高さ上限は非負 int。

**計算量：** $O(M\log M)$ 時間、$O(M)$ 空間（制約数 $M$）。

## 使用例

~~~cpp
#include "daily/algorithm/CappedSlopeBuildingPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=capped_slope_building_peak(5,{ {1,1},{3,1} }); assert(q.height==2);
}
~~~

## 成立する理由

上限を位置順に左右二回伝播すれば、制約点で達成できる最大高さが決まる。二点間の高さは左・右の傾き 1 の上限線の小さい側であり、交差の前後で局所最大になる。

**関連問題：** [LC1840](https://leetcode.com/problems/maximum-building-height/)
