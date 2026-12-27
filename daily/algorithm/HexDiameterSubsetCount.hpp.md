---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HexDiameterSubsetCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HexDiameterSubsetCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HexDiameterSubsetCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/HexDiameterSubsetCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HexDiameterSubsetCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\n#include\
    \ <numeric>\nnamespace eez::daily::board {\ninline std::uint32_t hex_diameter_subset_count(const\
    \ std::vector<std::pair<int, int>> &a,\n                                     \
    \          std::int64_t d, std::uint32_t mod) {\n  using I = std::int64_t;\n \
    \ using U = std::uint64_t;\n  if (d < 0 || !mod) {\n    throw std::invalid_argument(\"\
    diameter or modulus\");\n  }\n  if (a.size() > 2000) {\n    throw std::length_error(\"\
    point count\");\n  }\n  int n = a.size();\n  if (std::set<std::pair<int, int>>(a.begin(),\
    \ a.end()).size() != a.size()) {\n    throw std::invalid_argument(\"duplicate\
    \ point\");\n  }\n  std::vector<int> ord(n);\n  std::iota(ord.begin(), ord.end(),\
    \ 0);\n  auto z = [&](int i) { return I(a[i].first) - a[i].second; };\n  std::sort(ord.begin(),\
    \ ord.end(),\n            [&](int i, int j) { return std::pair{z(i), i} < std::pair{z(j),\
    \ j}; });\n  std::vector<std::uint32_t> pw(n + 1);\n  pw[0] = 1 % mod;\n  for\
    \ (int i = 0; i < n; ++i) {\n    pw[i + 1] = 2ULL * pw[i] % mod;\n  }\n  U ans\
    \ = 0;\n  std::vector<int> q;\n  for (int i = 0; i < n; ++i) {\n    for (int j\
    \ = 0; j < n; ++j) {\n      q.clear();\n      int pi = -1, pj = -1;\n      for\
    \ (int k : ord) {\n        I x = I(a[k].first) - a[i].first, y = I(a[k].second)\
    \ - a[j].second;\n        if (x < 0 || x > d || y < 0 || y > d || (!x && k < i)\
    \ || (!y && k < j)) {\n          continue;\n        }\n        if (k == i) {\n\
    \          pi = q.size();\n        }\n        if (k == j) {\n          pj = q.size();\n\
    \        }\n        q.push_back(k);\n      }\n      if (pi < 0 || pj < 0) {\n\
    \        continue;\n      }\n      int right = 0;\n      for (int l = 0; l <=\
    \ std::min(pi, pj); ++l) {\n        while (right < int(q.size()) && z(q[right])\
    \ - z(q[l]) <= d) {\n          ++right;\n        }\n        if (right <= std::max(pi,\
    \ pj)) {\n          continue;\n        }\n        int must = 1 + (i != j) + (q[l]\
    \ != i && q[l] != j);\n        ans = (ans + pw[right - l - must]) % mod;\n   \
    \   }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HexDiameterSubsetCount.hpp
  requiredBy:
  - tests/sequence_grid2_26_samples.cpp
  - tests/sequence_grid2_26.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HexDiameterSubsetCount.hpp
layout: document
title: "\u516D\u89D2\u683C\u5B50\u4E0A\u3067\u76F4\u5F84\u304C D \u4EE5\u4E0B\u3068\
  \u306A\u308B\u70B9\u306E\u9078\u3073\u65B9\u3092\u6570\u3048\u308B"
---

六角格子の相異なる点と距離上限 D に対し、選んだどの二点間の最短距離も D 以下となる空でない部分集合を数える。

## API

`hex_diameter_subset_count(points,d,mod)`。整数座標の隣接差は(±1,0),(0,±1),(1,1),(−1,−1)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/HexDiameterSubsetCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(hex_diameter_subset_count({{0,0},{0,1},{1,0}},1,1000)==5);
}
~~~
{% endraw %}

## 正当性

距離は x、y、x−y の差の絶対値の最大。x・y の各最小を達成する最若番号を固定して他の点を絞る。x−y 順の窓で第三の最小を固定し、三つの担当点を含み残りを自由に選べば各部分集合を一度だけ数える。

## 計算量・制約

$N$ 点で時間 $O(N^3)$、追加空間 $O(N)$。
