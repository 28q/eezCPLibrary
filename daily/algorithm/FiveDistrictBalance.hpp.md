---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FiveDistrictBalance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveDistrictBalance.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FiveDistrictBalance.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FiveDistrictBalance.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveDistrictBalance.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct FiveDistricts {\n  std::int64_t gap;\n \
    \ Cell top;\n  int d1, d2;\n  std::array<std::int64_t, 5> sum;\n};\ninline FiveDistricts\
    \ five_district_balance(const Matrix &a) {\n  auto [n, w] = detail::shape(a);\n\
    \  if (n < 3 || n > 30 || n != w) {\n    throw std::invalid_argument(\"3..30 square\"\
    );\n  }\n  std::vector<std::vector<std::int64_t>> pref(n, std::vector<std::int64_t>(n\
    \ + 1));\n  for (int i = 0; i < n; ++i) {\n    for (int j = 0; j < n; ++j) {\n\
    \      if (a[i][j] < 0) {\n        throw std::invalid_argument(\"population\"\
    );\n      }\n      pref[i][j + 1] = pref[i][j] + a[i][j];\n    }\n  }\n  FiveDistricts\
    \ best{std::numeric_limits<std::int64_t>::max(), {}, 0, 0, {}};\n  for (int r\
    \ = 0; r < n; ++r) {\n    for (int c = 0; c < n; ++c) {\n      for (int d1 = 1;\
    \ d1 <= c; ++d1) {\n        for (int d2 = 1; d2 + c < n && r + d1 + d2 < n; ++d2)\
    \ {\n          std::array<std::int64_t, 5> s{};\n          for (int i = 0; i <\
    \ n; ++i) {\n            int z = i - r, l, rgt;\n            if (z < 0) {\n  \
    \            s[0] += pref[i][c + 1];\n              s[1] += pref[i][n] - pref[i][c\
    \ + 1];\n              continue;\n            }\n            if (z > d1 + d2)\
    \ {\n              int p = c - d1 + d2;\n              s[2] += pref[i][p];\n \
    \             s[3] += pref[i][n] - pref[i][p];\n              continue;\n    \
    \        }\n            l = z <= d1 ? c - z : c - d1 + (z - d1);\n           \
    \ rgt = z <= d2 ? c + z : c + d2 - (z - d2);\n            s[z < d1 ? 0 : 2] +=\
    \ pref[i][l];\n            s[z <= d2 ? 1 : 3] += pref[i][n] - pref[i][rgt + 1];\n\
    \            s[4] += pref[i][rgt + 1] - pref[i][l];\n          }\n          auto\
    \ [lo, hi] = std::minmax_element(s.begin(), s.end());\n          auto gap = *hi\
    \ - *lo;\n          if (gap < best.gap) {\n            best = {gap, {r, c}, d1,\
    \ d2, s};\n          }\n        }\n      }\n    }\n  }\n  return best;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FiveDistrictBalance.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FiveDistrictBalance.hpp
layout: document
title: "\u659C\u3081\u5E73\u884C\u56DB\u8FBA\u5F62\u3068\u5916\u50744\u533A\u753B\u3078\
  \u306E\u91CD\u307F\u683C\u5B50\u5206\u5272\u306E\u6700\u5927\u6700\u5C0F\u5DEE\u6700\
  \u5C0F\u5316"
---

人口盤で中心地区を4本の傾き±1の辺を持つ平行四辺形とする。残るセルは4頂点の行・列を起点とした外側4区画に分ける。5区画の最大人口と最小人口の差を最小化する。

## API

`five_district_balance(a)`。辺長3..30の非負正方盤。上頂点 (r,c)、左下への長さ d1、右下への長さ d2。中央の左外は左頂点より上が地区1、それ以降が地区3。右外は右頂点の行まで地区2、それより下が地区4。上頂点より上の行は c 列までが1、下頂点より下の行は下頂点列の手前までが3。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FiveDistrictBalance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(3,std::vector<std::int32_t>(3,1));
    assert(five_district_balance(a).gap==4);
}
~~~
{% endraw %}

## 正当性

上頂点と2辺長で合法な中央部形状は一意。各行で中央部の左右端は頂点からの距離で求まる。外側の残り2区間も水平の連続区間なので、行累積和で人口を集計し全合法設定で最小差を取る。

## 計算量・制約

時間 $O(N^5)$、領域 $O(N^2)$。
