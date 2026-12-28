---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_40.cpp
    title: tests/sequence_grid2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_40_samples.cpp
    title: tests/sequence_grid2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualConnectedDistricts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualConnectedDistricts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualConnectedDistricts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualConnectedDistricts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualConnectedDistricts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DistrictAudit {\n  std::vector<int> area, components;\n  bool equal_connected;\n\
    };\ninline DistrictAudit equal_connected_districts(const Matrix &g, int k) {\n\
    \  if (k < 1) {\n    throw std::invalid_argument(\"district count\");\n  }\n \
    \ auto [h, w] = detail::shape(g);\n  DistrictAudit z{std::vector<int>(k), std::vector<int>(k),\
    \ true};\n  std::vector<bool> seen(h * w);\n  for (int p = 0; p < h * w; ++p)\
    \ {\n    int c = g[p / w][p % w];\n    if (c < 0 || c >= k) {\n      throw std::invalid_argument(\"\
    label\");\n    }\n    if (seen[p]) {\n      continue;\n    }\n    ++z.components[c];\n\
    \    std::vector<int> q{p};\n    seen[p] = true;\n    for (std::size_t j = 0;\
    \ j < q.size(); ++j) {\n      int u = q[j];\n      ++z.area[c];\n      for (int\
    \ d = 0; d < 4; ++d) {\n        int r = u / w + detail::dr[d], s = u % w + detail::dc[d];\n\
    \        if (r >= 0 && r < h && s >= 0 && s < w && !seen[r * w + s] && g[r][s]\
    \ == c) {\n          seen[r * w + s] = true;\n          q.push_back(r * w + s);\n\
    \        }\n      }\n    }\n  }\n  for (int i = 0; i < k; ++i) {\n    if (z.components[i]\
    \ != 1 || z.area[i] != z.area[0]) {\n      z.equal_connected = false;\n    }\n\
    \  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualConnectedDistricts.hpp
  requiredBy:
  - tests/sequence_grid2_40.cpp
  - tests/sequence_grid2_40_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualConnectedDistricts.hpp
layout: document
title: "\u7B49\u9762\u7A4D\u5206\u5272\u306E\u8272\u3054\u3068\u306E\u9762\u7A4D\u3068\
  \u9023\u7D50\u6210\u5206\u6570\u3092\u691C\u7B97\u3059\u308B"
---

各セルに地区番号が付いた格子を与える。指定数の全地区が同じ面積を持ち、それぞれ四近傍で連結か検査し、不正な地区を特定する。

## API

`equal_connected_districts(labels,k)`。ラベルは0以上k未満。空地区は非連結。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualConnectedDistricts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(2)); a[1][0]=a[1][1]=1; auto z=equal_connected_districts(a,2); assert(z.equal_connected);
}
~~~
{% endraw %}

## 正当性

各未訪問セルで同じ地区だけをたどる探索を一度開始する。開始回数はその地区の成分数、訪問セル数は面積であり、両方の条件はこれらの比較に等しい。

## 計算量・制約

時間・空間 $O(HW+K)$。
