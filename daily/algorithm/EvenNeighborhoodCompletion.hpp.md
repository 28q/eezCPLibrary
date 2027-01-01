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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EvenNeighborhoodCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenNeighborhoodCompletion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EvenNeighborhoodCompletion.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenNeighborhoodCompletion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenNeighborhoodCompletion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct EvenNeighborFill {\n  int added;\n  Bits board;\n};\ninline std::optional<EvenNeighborFill>\
    \ even_neighborhood_completion(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n\
    \  if (w > 20) {\n    throw std::length_error(\"width\");\n  }\n  if (!h || !w)\
    \ {\n    return EvenNeighborFill{0, a};\n  }\n  unsigned lim = 1U << w, mask =\
    \ lim - 1;\n  std::vector<unsigned> v(h), best;\n  for (int r = 0; r < h; ++r)\
    \ {\n    for (int c = 0; c < w; ++c) {\n      v[r] |= unsigned(a[r][c] - '0')\
    \ << c;\n    }\n  }\n  int score = std::numeric_limits<int>::max();\n  std::vector<unsigned>\
    \ row(h);\n  for (unsigned f = 0; f < lim; ++f) {\n    unsigned prev = 0, cur\
    \ = f;\n    int cnt = 0, i = 0;\n    for (; i < h; ++i) {\n      if ((cur & v[i])\
    \ != v[i]) {\n        break;\n      }\n      row[i] = cur;\n      cnt += std::popcount(cur\
    \ ^ v[i]);\n      unsigned next = (prev ^ (cur >> 1) ^ (cur << 1)) & mask;\n \
    \     prev = cur;\n      cur = next;\n    }\n    if (i == h && !cur && cnt < score)\
    \ {\n      score = cnt;\n      best = row;\n    }\n  }\n  if (best.empty()) {\n\
    \    return {};\n  }\n  Bits b = a;\n  for (int i = 0; i < h; ++i) {\n    for\
    \ (int j = 0; j < w; ++j) {\n      b[i][j] = char('0' + ((best[i] >> j) & 1));\n\
    \    }\n  }\n  return EvenNeighborFill{score, std::move(b)};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EvenNeighborhoodCompletion.hpp
  requiredBy:
  - tests/sequence_grid2_44_samples.cpp
  - tests/sequence_grid2_44.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EvenNeighborhoodCompletion.hpp
layout: document
title: "\u5404\u30BB\u30EB\u306E\u4E0A\u4E0B\u5DE6\u53F3\u306E1\u306E\u500B\u6570\u3092\
  \u5076\u6570\u306B\u3059\u308B\u6700\u5C11\u8FFD\u52A0\u3092\u6C42\u3081\u308B"
---

0/1盤の既存の1を残し、0を1に変えて各セルの上下左右にある1の個数をすべて偶数にする。最少の追加数と一つの完成盤を求める。

## API

`even_neighborhood_completion(board)`。列数20以下。盤外は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EvenNeighborhoodCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("1");assert(even_neighborhood_completion(b)->added==0);
}
~~~
{% endraw %}

## 正当性

先頭行の完成形を選ぶと、直前行の各パリティ条件から次行が一意に定まる。既存の1・最終行の外側ゼロ条件を検査し全候補の最小を取る。

## 計算量・制約

時間 $O(2^W H+HW)$（幅20以下のビット演算）、空間 $O(HW)$。
