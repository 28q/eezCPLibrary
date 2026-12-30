---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrideLabelGridDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideLabelGridDistance.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StrideLabelGridDistance.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StrideLabelGridDistance.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrideLabelGridDistance.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass StrideLabelGridDistance {\n  int d;\n  std::vector<std::int64_t> pref;\n\
    \npublic:\n  StrideLabelGridDistance(const Matrix &a, int stride) : d(stride)\
    \ {\n    auto [h, w] = detail::shape(a);\n    if (d <= 0) {\n      throw std::invalid_argument(\"\
    stride\");\n    }\n    int n = h * w;\n    std::vector<Cell> pos(n + 1, {-1, -1});\n\
    \    pref.resize(n + 1);\n    for (int r = 0; r < h; ++r) {\n      for (int c\
    \ = 0; c < w; ++c) {\n        int v = a[r][c];\n        if (v < 1 || v > n ||\
    \ pos[v].r != -1) {\n          throw std::invalid_argument(\"labels\");\n    \
    \    }\n        pos[v] = {r, c};\n      }\n    }\n    for (int j = 1; j <= n;\
    \ ++j) {\n      if (j > d) {\n        auto p = pos[j], q = pos[j - d];\n     \
    \   pref[j] = pref[j - d] + std::abs(p.r - q.r) + std::abs(p.c - q.c);\n     \
    \ }\n    }\n  }\n  std::int64_t distance(int l, int r) const {\n    if (l < 1\
    \ || r < l || r >= static_cast<int>(pref.size()) || (r - l) % d) {\n      throw\
    \ std::invalid_argument(\"label range\");\n    }\n    return pref[r] - pref[l];\n\
    \  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrideLabelGridDistance.hpp
  requiredBy:
  - tests/sequence_grid2_19.cpp
  - tests/sequence_grid2_19_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrideLabelGridDistance.hpp
layout: document
title: "\u6DFB\u5B57\u304C D \u305A\u3064\u5897\u3048\u308B\u5EA7\u6A19\u5217\u306E\
  \u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u548C\u30AF\u30A8\u30EA"
---

1 から HW を一度ずつ書いた格子と間隔 D に対し、L, L+D, …, R の順にラベル間をマンハッタン距離で移動する。各区間の総距離を求める。

## API

`StrideLabelGridDistance(labels,d)`、`distance(l,r)`。ラベルは1始まり。端点は同じ剰余類の昇順。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StrideLabelGridDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    StrideLabelGridDistance s({{1,4},{3,2}},2); assert(s.distance(1,3)==1);
}
~~~
{% endraw %}

## 正当性

各ラベルの座標を逆引きし、D だけ離れた先行ラベルとの距離を剰余類ごとに累積する。求める区間は同じ累積列の二点の差である。

## 計算量・制約

構築時間・空間 $O(HW)$、問い合わせ $O(1)$。
