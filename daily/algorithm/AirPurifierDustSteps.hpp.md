---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_07_samples.cpp
    title: tests/sequence_grid2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AirPurifierDustSteps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirPurifierDustSteps.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AirPurifierDustSteps.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AirPurifierDustSteps.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirPurifierDustSteps.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::vector<std::int64_t>> air_purifier_dust_steps(const\
    \ Matrix &a, int upper,\n                                                    \
    \                  int t) {\n  auto [h, w] = detail::shape(a);\n  if (h < 4 ||\
    \ w < 2 || upper < 1 || upper >= h - 2 || t < 0 || a[upper][0] || a[upper + 1][0])\
    \ {\n    throw std::invalid_argument(\"filter or time\");\n  }\n  std::vector<std::vector<std::int64_t>>\
    \ dust;\n  for (auto &row : a) {\n    for (auto x : row) {\n      if (x < 0) {\n\
    \        throw std::invalid_argument(\"negative dust\");\n      }\n    }\n   \
    \ dust.emplace_back(row.begin(), row.end());\n  }\n  for (int tick = 0; tick <\
    \ t; ++tick) {\n    auto next = dust;\n    for (int i = 0; i < h; ++i) {\n   \
    \   for (int j = 0; j < w; ++j) {\n        auto share = dust[i][j] / 5;\n    \
    \    if (share == 0) {\n          continue;\n        }\n        for (int d = 0;\
    \ d < 4; ++d) {\n          int r = i + detail::dr[d], c = j + detail::dc[d];\n\
    \          if (r < 0 || r >= h || c < 0 || c >= w || (c == 0 && (r == upper ||\
    \ r == upper + 1))) {\n            continue;\n          }\n          next[i][j]\
    \ -= share;\n          next[r][c] += share;\n        }\n      }\n    }\n    for\
    \ (int half = 0; half < 2; ++half) {\n      int base = upper + half, end = half\
    \ ? h - 1 : 0, dir = half ? 1 : -1;\n      std::int64_t carry = 0;\n      auto\
    \ shift = [&](int r, int c) { std::swap(carry, next[r][c]); };\n      for (int\
    \ j = 1; j < w; ++j) {\n        shift(base, j);\n      }\n      for (int i = base\
    \ + dir; i != end + dir; i += dir) {\n        shift(i, w - 1);\n      }\n    \
    \  for (int j = w - 2; j >= 0; --j) {\n        shift(end, j);\n      }\n     \
    \ for (int i = end - dir; i != base; i -= dir) {\n        shift(i, 0);\n     \
    \ }\n    }\n    dust = std::move(next);\n  }\n  return dust;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AirPurifierDustSteps.hpp
  requiredBy:
  - tests/sequence_grid2_07_samples.cpp
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AirPurifierDustSteps.hpp
layout: document
title: "\u5FAE\u5875\u3092\u540C\u6642\u62E1\u6563\u3057\u4E0A\u4E0B\u4E8C\u3064\u306E\
  \u5FAA\u74B0\u8DEF\u3067\u53D6\u308A\u9664\u304F"
---

空気清浄機が左端の連続二段にある。毎秒、各室の微塵の5分の1を通行可能な四近傍の各室へ同時に移し、次いで上室では反時計回り・下室では時計回りの外周循環で微塵を除去する。指定手数後の水準を求める。

## API

`air_purifier_dust_steps(a,upper,t)`。清浄機は (upper,0),(upper+1,0)、両位置の初期値は0。上側・下側に各1行以上の空間、幅2以上が必要。非負32ビット初期量。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AirPurifierDustSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=air_purifier_dust_steps({{0,0},{0,1},{0,0},{0,0}},1,1);
    assert(a[0][1]==1&&a[1][1]==0);
}
~~~
{% endraw %}

## 正当性

拡散は元盤の値から別の盤に移し、同時刻の流入を再拡散しない。循環は噴出口から外周をたどるごとに直前にあった量と交換すると、噴出口には濾過済みの0が入り、吸入口直前の量が除去される。

## 計算量・制約

$T$ 秒、$N=HW$ として時間 $O(N+TN)$、領域 $O(N)$。全量は64ビット。
