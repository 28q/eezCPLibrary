---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_45.cpp
    title: tests/sequence_transforms/range2_45.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborConsensus.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborConsensus.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CircularNeighborConsensus.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborConsensus.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborConsensus.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct\
    \ CircularConsensusTime {\n  int value, rounds;\n};\ninline std::vector<CircularConsensusTime>\
    \ circular_neighbor_consensus(const std::vector<int> &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"ring too long\");\n  }\n  int n = int(a.size());\n\
    \  std::map<int, std::vector<int>> positions;\n  for (int i = 0; i < n; ++i) {\n\
    \    positions[a[i]].push_back(i);\n  }\n  std::vector<CircularConsensusTime>\
    \ out;\n  for (const auto &[v, p] : positions) {\n    int gap = n + p.front()\
    \ - p.back();\n    for (int j = 1; j < int(p.size()); ++j) {\n      gap = std::max(gap,\
    \ p[j] - p[j - 1]);\n    }\n    out.push_back({v, gap / 2});\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularNeighborConsensus.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularNeighborConsensus.hpp
layout: document
title: "\u5186\u74B0\u4E0A\u306E\u5DE6\u53F3\u96A3\u63A5\u5024\u306E\u540C\u6642\u30B3\
  \u30D4\u30FC\u306B\u3088\u308B\u7B49\u5024\u5316\u306E\u6700\u5C0F\u56DE\u6570\uFF08\
  \u5024\u5225\uFF09"
---

整数の円環が与えられる。各操作で全点が同時に自分または左右隣の直前の値を選ぶ。各出現値について円環全体をその値にする最小操作回数を求める。

## API

`eez::daily::circular_neighbor_consensus(a)`

値の昇順で (value, rounds) を返す。 未出現の値にすることはできない。空列では空の結果。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularNeighborConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=circular_neighbor_consensus({1,2,2,1,2}); assert(t.size()==2 && t[0].value==1 && t[0].rounds==1);
}
~~~

## 成立する理由

最初に目標値を持つ各点から、目標値を保ちつつ左右に毎回一歩ずつ広げる。連続する初期点の円周上の距離が $g$ なら、その間の最遠点まで $\lfloor g/2\rfloor$ ラウンドが必要かつ十分。

**関連問題：** [LC2808](https://leetcode.com/problems/minimum-seconds-to-equalize-a-circular-array/)
