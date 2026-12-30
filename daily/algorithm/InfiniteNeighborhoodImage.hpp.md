---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InfiniteNeighborhoodImage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InfiniteNeighborhoodImage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/InfiniteNeighborhoodImage.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/InfiniteNeighborhoodImage.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InfiniteNeighborhoodImage.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\nstruct InfiniteDigitalImage {\n  bool background;\n  std::set<std::pair<std::int64_t,\
    \ std::int64_t>> exceptions;\n};\ninline InfiniteDigitalImage infinite_neighborhood_image(bool\
    \ bg, const std::vector<Cell> &points,\n                                     \
    \                   const std::string &table, int steps) {\n  if (steps < 0 ||\
    \ table.size() != 512 || table.find_first_not_of(\"01\") != std::string::npos)\
    \ {\n    throw std::invalid_argument(\"image rule\");\n  }\n  using P = std::pair<std::int64_t,\
    \ std::int64_t>;\n  std::set<P> a;\n  for (auto p : points) {\n    a.emplace(p.r,\
    \ p.c);\n  }\n  for (int step = 0; step < steps; ++step) {\n    bool next = table[bg\
    \ ? 511 : 0] == '1';\n    std::set<P> candidate, b;\n    for (auto [r, c] : a)\
    \ {\n      for (int y = -1; y <= 1; ++y) {\n        for (int x = -1; x <= 1; ++x)\
    \ {\n          candidate.emplace(r + y, c + x);\n        }\n      }\n    }\n \
    \   for (auto [r, c] : candidate) {\n      int mask = 0;\n      for (int y = -1;\
    \ y <= 1; ++y) {\n        for (int x = -1; x <= 1; ++x) {\n          mask = 2\
    \ * mask + (bg != bool(a.count({r + y, c + x})));\n        }\n      }\n      if\
    \ ((table[mask] == '1') != next) {\n        b.emplace(r, c);\n      }\n    }\n\
    \    a.swap(b);\n    bg = next;\n  }\n  return {bg, std::move(a)};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/InfiniteNeighborhoodImage.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InfiniteNeighborhoodImage.hpp
layout: document
title: "\u7121\u9650\u4E8C\u5024\u683C\u5B50\u306E\u8FD1\u508D\u30D3\u30C3\u30C8\u30D1\
  \u30BF\u30FC\u30F3\u306B\u4F9D\u5B58\u3059\u308B\u540C\u6642\u66F4\u65B0"
---

無限に同じ画素が続く背景と、その例外の有限点集合を与える。各点の3×3近傍を上から行順に9ビットとして読み、512要素表に従う次世代画素へ一斉更新する。

## API

`infinite_neighborhood_image(background,exceptions,table,steps)`。表は0/1文字列。返値の例外は64bit(行,列)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/InfiniteNeighborhoodImage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::string t(512,'0'); t[0]='1'; auto z=infinite_neighborhood_image(false,{},t,1); assert(z.background && z.exceptions.empty());
}
~~~
{% endraw %}

## 正当性

背景から離れた例外が3×3内にない点は、近傍が全背景なので新背景と必ず同じになる。新しい例外の候補は旧例外の周囲9点に限り、その近傍を厳密に照合すれば有限表現のまま無限画像を追える。

## 計算量・制約

各段の例外数を $E_t$ として、初期集合の構築後に $O(\sum_t(1+E_t\log(E_t+2)))$ 時間、$O(1+\max E_t)$ 補助空間。
