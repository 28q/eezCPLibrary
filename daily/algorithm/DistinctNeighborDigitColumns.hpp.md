---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctNeighborDigitColumns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctNeighborDigitColumns.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctNeighborDigitColumns.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctNeighborDigitColumns.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctNeighborDigitColumns.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct DigitColumnPlan {\n  int changes;\n  std::vector<int>\
    \ digits;\n};\ninline DigitColumnPlan distinct_neighbor_digit_columns(const Matrix\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  if (!w) {\n    return {0, {}};\n\
    \  }\n  std::vector<std::array<int, 10>> parent(w);\n  std::array<int, 10> dp{},\
    \ next{};\n  for (int c = 0; c < w; ++c) {\n    std::array<int, 10> freq{};\n\
    \    for (int r = 0; r < h; ++r) {\n      int x = a[r][c];\n      if (x < 0 ||\
    \ x > 9) {\n        throw std::invalid_argument(\"digit\");\n      }\n      ++freq[x];\n\
    \    }\n    for (int d = 0; d < 10; ++d) {\n      int best = d == 0 ? 1 : 0;\n\
    \      for (int j = 0; j < 10; ++j) {\n        if (j != d && dp[j] < dp[best])\
    \ {\n          best = j;\n        }\n      }\n      parent[c][d] = best;\n   \
    \   next[d] = dp[best] + (h - freq[d]);\n    }\n    dp = next;\n  }\n  int d =\
    \ static_cast<int>(std::min_element(dp.begin(), dp.end()) - dp.begin());\n  DigitColumnPlan\
    \ out{dp[d], std::vector<int>(w)};\n  for (int c = w - 1; c >= 0; --c) {\n   \
    \ out.digits[c] = d;\n    d = parent[c][d];\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctNeighborDigitColumns.hpp
  requiredBy:
  - tests/sequence_grid2_14_samples.cpp
  - tests/sequence_grid2_14.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctNeighborDigitColumns.hpp
layout: document
title: "\u5404\u5217\u3092\u5358\u8272\u306B\u3057\u96A3\u308A\u5408\u3046\u5217\u3092\
  \u7570\u8272\u306B\u3059\u308B\u6700\u5C11\u6570\u5B57\u5909\u66F4"
---

0..9の数字盤からセルの値を個別に変え、各列内が全て同じで、隣接する列の値が異なるようにする。最少変更数と採用する各列の数字を求める。

## API

`distinct_neighbor_digit_columns(a)`。空盤なら変更0、列色は空。縦方向が同値、横方向だけ異値。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctNeighborDigitColumns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=distinct_neighbor_digit_columns({{1,2,2},{1,2,3}});
    assert(v.changes==1);
}
~~~
{% endraw %}

## 正当性

列 c を数字 d にすると、必要変更数は高さから元々 d のセル数を引いた値で確定する。直前列の数字が d ではない各最適状態を比べ、選んだ遷移を逆に辿れば達成する列色が得られる。

## 計算量・制約

時間 $O(HW+10^2W)$、領域 $O(10W)$。
