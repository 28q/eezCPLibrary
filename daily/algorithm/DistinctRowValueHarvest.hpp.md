---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctRowValueHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctRowValueHarvest.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctRowValueHarvest.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctRowValueHarvest.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctRowValueHarvest.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DistinctRowHarvest {\n  std::int64_t score;\n  std::vector<Cell> cells;\n\
    };\ninline DistinctRowHarvest distinct_row_value_harvest(const Matrix &a) {\n\
    \  auto [h, w] = detail::shape(a);\n  if (h > 12 || w > 100) {\n    throw std::length_error(\"\
    row-harvest size\");\n  }\n  std::map<int, std::vector<Cell>> groups;\n  for (int\
    \ r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] >\
    \ 0) {\n        auto &v = groups[a[r][c]];\n        if (v.empty() || v.back().r\
    \ != r) {\n          v.push_back({r, c});\n        }\n      }\n    }\n  }\n  int\
    \ M = 1 << h;\n  std::vector<std::int64_t> dp(M, -1);\n  dp[0] = 0;\n  std::vector<std::vector<signed\
    \ char>> take;\n  for (auto &[value, opts] : groups) {\n    auto next = dp;\n\
    \    take.emplace_back(M, -1);\n    for (int mask = 0; mask < M; ++mask) {\n \
    \     if (dp[mask] >= 0) {\n        for (auto p : opts) {\n          if (!(mask\
    \ >> p.r & 1)) {\n            int t = mask | 1 << p.r;\n            if (dp[mask]\
    \ + value > next[t]) {\n              next[t] = dp[mask] + value;\n          \
    \    take.back()[t] = static_cast<signed char>(p.r);\n            }\n        \
    \  }\n        }\n      }\n    }\n    dp.swap(next);\n  }\n  int m = std::max_element(dp.begin(),\
    \ dp.end()) - dp.begin();\n  DistinctRowHarvest out{dp[m], {}};\n  int i = take.size();\n\
    \  for (auto it = groups.rbegin(); it != groups.rend(); ++it) {\n    int r = take[--i][m];\n\
    \    if (r < 0) {\n      continue;\n    }\n    for (auto p : it->second) {\n \
    \     if (p.r == r) {\n        out.cells.push_back(p);\n        break;\n     \
    \ }\n    }\n    m ^= 1 << r;\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctRowValueHarvest.hpp
  requiredBy:
  - tests/sequence_grid2_33_samples.cpp
  - tests/sequence_grid2_33.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctRowValueHarvest.hpp
layout: document
title: "\u540C\u884C\u3068\u540C\u5024\u306E\u91CD\u8907\u3092\u7981\u6B62\u3057\u3066\
  \u76E4\u4E0A\u306E\u5024\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数盤から一行につき高々1セルを選び、選択セルの値が互いに異なるようにする。得られる値の総和の最大を求める。

## API

`distinct_row_value_harvest(matrix)`。最大12行・各行100列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctRowValueHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=distinct_row_value_harvest({{1,3},{3,4}}); assert(p.score==7 && p.cells.size()==2);
}
~~~
{% endraw %}

## 正当性

値ごとに使用可能な行とその代表セルをまとめる。値を一つずつ処理し、使った行の集合に対して、値を捨てるか、未使用で対応する一行に割当てるかを比較する。処理順により同一値の再利用は起きない。

## 計算量・制約

正の異なる値数を $D$ として時間 $O(HW\log(D+2)+DH2^H)$、復元表を含む空間 $O(D2^H+HW)$。
