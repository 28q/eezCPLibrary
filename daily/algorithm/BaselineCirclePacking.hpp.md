---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BaselineCirclePacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BaselineCirclePacking.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BaselineCirclePacking.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BaselineCirclePacking.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BaselineCirclePacking.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct BaselineCircleLayout {\n  long double width;\n\
    \  std::vector<long double> x;\n};\ninline BaselineCircleLayout baseline_circle_packing(const\
    \ std::vector<long double> &r) {\n  if (r.size() > 9) {\n    throw std::length_error(\"\
    at most 9\");\n  }\n  if (r.empty()) {\n    return {0, {}};\n  }\n  for (auto\
    \ v : r) {\n    if (!std::isfinite(v) || v <= 0) {\n      throw std::invalid_argument(\"\
    positive radius\");\n    }\n  }\n  int n = r.size();\n  std::vector<int> p(n);\n\
    \  for (int i = 0; i < n; ++i) {\n    p[i] = i;\n  }\n  BaselineCircleLayout ans{std::numeric_limits<long\
    \ double>::infinity(), {}};\n  do {\n    std::vector<long double> x(n);\n    long\
    \ double width = 0;\n    for (int i = 0; i < n; ++i) {\n      int u = p[i];\n\
    \      x[u] = r[u];\n      for (int j = 0; j < i; ++j) {\n        int v = p[j];\n\
    \        x[u] = std::max(x[u], x[v] + 2 * std::sqrt(r[u]) * std::sqrt(r[v]));\n\
    \      }\n      width = std::max(width, x[u] + r[u]);\n    }\n    if (width <\
    \ ans.width) {\n      ans = {width, std::move(x)};\n    }\n  } while (std::next_permutation(p.begin(),\
    \ p.end()));\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BaselineCirclePacking.hpp
  requiredBy:
  - tests/sequence_grid2_44.cpp
  - tests/sequence_grid2_44_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BaselineCirclePacking.hpp
layout: document
title: "\u5168\u5186\u3092\u5E95\u8FBA\u306B\u63A5\u3057\u3066\u7BB1\u306B\u7D0D\u3081\
  \u308B\u6700\u5C0F\u5E45\u3068\u914D\u7F6E\u3092\u6C42\u3081\u308B"
---

正の半径の円を、同じ水平底辺に接し内部が交わらないように置く。中心の並び順も自由なとき必要な最小箱幅と中心x座標を求める。

## API

`baseline_circle_packing(radii)`。最大9円。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BaselineCirclePacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=baseline_circle_packing({1,1});assert(std::abs(z.width-4)<1e-10L);
}
~~~
{% endraw %}

## 正当性

半径a,bの円の水平距離は少なくとも $2\sqrt{ab}$。左から右の順を固定すれば各円の最早位置は左壁と全先行円の下界の最大。全順序を調べると最適。

## 計算量・制約

時間 $O(N!N^2)$、空間 $O(N)$。
