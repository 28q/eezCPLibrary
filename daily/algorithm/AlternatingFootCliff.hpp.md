---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingFootCliff.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingFootCliff.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingFootCliff.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingFootCliff.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingFootCliff.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> alternating_foot_cliff(const Bits &b)\
    \ {\n  auto [h, w] = detail::shape(b);\n  if (std::int64_t(h) * w > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"states\");\n  }\n  using I = std::int64_t;\n\
    \  using E = std::pair<I, int>;\n  std::vector<I> d(2 * h * w, std::numeric_limits<I>::max());\n\
    \  std::priority_queue<E, std::vector<E>, std::greater<E>> q;\n  for (int p =\
    \ 0; p < h * w; ++p) {\n    char x = b[p / w][p % w];\n    if (x == 'S') {\n \
    \     d[2 * p] = d[2 * p + 1] = 0;\n      q.emplace(0, 2 * p);\n      q.emplace(0,\
    \ 2 * p + 1);\n    } else if (x != 'T' && x != 'X' && (x < '1' || x > '9')) {\n\
    \      throw std::invalid_argument(\"hold\");\n    }\n  }\n  while (!q.empty())\
    \ {\n    auto [v, k] = q.top();\n    q.pop();\n    if (v != d[k]) {\n      continue;\n\
    \    }\n    int p = k / 2;\n    if (b[p / w][p % w] == 'T') {\n      return v;\n\
    \    }\n    for (int dc = 1; dc <= 3; ++dc) {\n      for (int dr = dc - 3; dr\
    \ <= 3 - dc; ++dr) {\n        int r = p / w + dr, c = p % w + (k % 2 ? -dc : dc);\n\
    \        if (r < 0 || r >= h || c < 0 || c >= w || b[r][c] == 'X') {\n       \
    \   continue;\n        }\n        char x = b[r][c];\n        int t = 2 * (r *\
    \ w + c) + 1 - k % 2;\n        auto nv = v + (x >= '1' && x <= '9' ? x - '0' :\
    \ 0);\n        if (nv < d[t]) {\n          d[t] = nv;\n          q.emplace(nv,\
    \ t);\n        }\n      }\n    }\n  }\n  return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingFootCliff.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingFootCliff.hpp
layout: document
title: "\u5DE6\u53F3\u306E\u8DB3\u3092\u4EA4\u4E92\u306B\u7F6E\u304F\u8DB3\u5834\u76E4\
  \u306E\u6700\u5C0F\u6240\u8981\u6642\u9593\u3092\u6C42\u3081\u308B"
---

足場格子で左右どちらの足からも開始でき、以後交互に置く。右足は左足より右列で、両足のマンハッタン距離は3以下。着地点の滑り費用の総和を最小にする。

## API

`alternating_foot_cliff(board)`。S・Tは無料、Xは不可、数字1..9は費用。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingFootCliff.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("ST");assert(alternating_foot_cliff(b)==0);
}
~~~
{% endraw %}

## 正当性

次に置く足の位置は直前に置いた足の側と位置だけで決まる。これを状態とする非負辺グラフで最短距離を求める。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。
