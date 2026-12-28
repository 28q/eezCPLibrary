---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatedPatchOccurrences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatedPatchOccurrences.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RotatedPatchOccurrences.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatedPatchOccurrences.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatedPatchOccurrences.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\ninline std::array<std::vector<Cell>, 4> rotated_patch_occurrences(const\
    \ Bits &a, Bits p) {\n  auto [h, w] = detail::shape(a);\n  auto [u, v] = detail::shape(p);\n\
    \  if (!u || !v) {\n    throw std::invalid_argument(\"patch\");\n  }\n  std::array<std::vector<Cell>,\
    \ 4> z;\n  for (int t = 0; t < 4; ++t) {\n    for (int r = 0; r <= h - u; ++r)\
    \ {\n      for (int c = 0; c <= w - v; ++c) {\n        int k = 0;\n        while\
    \ (k < u && a[r + k].compare(c, v, p[k]) == 0) {\n          ++k;\n        }\n\
    \        if (k == u) {\n          z[t].push_back({r, c});\n        }\n      }\n\
    \    }\n    if (t < 3) {\n      Bits b(v, std::string(u, ' '));\n      for (int\
    \ i = 0; i < u; ++i) {\n        for (int j = 0; j < v; ++j) {\n          b[j][u\
    \ - 1 - i] = p[i][j];\n        }\n      }\n      p = std::move(b);\n      std::swap(u,\
    \ v);\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatedPatchOccurrences.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatedPatchOccurrences.hpp
layout: document
title: "\u9577\u65B9\u5F62\u30E2\u30C1\u30FC\u30D5\u306E\u56DB\u56DE\u8EE2\u305D\u308C\
  \u305E\u308C\u306E\u51FA\u73FE\u4F4D\u7F6E\u3092\u5217\u6319\u3059\u308B"
---

文字盤に対し、長方形パターンを時計回りに0・90・180・270度回して一致する左上座標を各角度で求める。重なる出現も数える。

## API

`rotated_patch_occurrences(board,pattern)`。パターンは非空、文字は任意。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatedPatchOccurrences.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a;a.emplace_back("abb");Bits p;p.emplace_back("ab");assert(rotated_patch_occurrences(a,p)[0].size()==1);
}
~~~
{% endraw %}

## 正当性

各向きで全行が一致する左上座標を調べる。90度ごとに高さと幅を交換し、向きが対称でもそれぞれの結果を保つ。

## 計算量・制約

盤 $H\times W$、パッチ $h\times w$ に対し時間 $O(HWhw+hw)$、補助空間 $O(hw)$ と出力。
