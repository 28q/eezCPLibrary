---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMagicPatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestMagicPatch.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LargestMagicPatch.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMagicPatch.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestMagicPatch.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MagicPatch {\n  int side;\n  Cell upper_left;\n  std::int64_t sum;\n\
    };\ninline MagicPatch largest_magic_patch(const Matrix &a) {\n  auto [h, w] =\
    \ detail::shape(a);\n  if (h == 0 || w == 0) {\n    return {0, {0, 0}, 0};\n \
    \ }\n  using V = std::vector<std::vector<std::int64_t>>;\n  V rows(h + 1, std::vector<std::int64_t>(w\
    \ + 1)), cols = rows, diag = rows, anti = rows;\n  for (int r = 0; r < h; ++r)\
    \ {\n    for (int c = 0; c < w; ++c) {\n      auto x = a[r][c];\n      rows[r][c\
    \ + 1] = rows[r][c] + x;\n      cols[r + 1][c] = cols[r][c] + x;\n      diag[r\
    \ + 1][c + 1] = diag[r][c] + x;\n      anti[r + 1][c] = anti[r][c + 1] + x;\n\
    \    }\n  }\n  std::vector<int> rr(h * w), cc(h * w);\n  for (int k = std::min(h,\
    \ w); k > 0; --k) {\n    auto row = [&](int r, int c) { return rows[r][c + k]\
    \ - rows[r][c]; };\n    auto col = [&](int r, int c) { return cols[r + k][c] -\
    \ cols[r][c]; };\n    for (int r = h - 1; r >= 0; --r) {\n      for (int c = w\
    \ - k; c >= 0; --c) {\n        rr[r * w + c] = (r + 1 < h && row(r, c) == row(r\
    \ + 1, c)) ? rr[(r + 1) * w + c] + 1 : 1;\n      }\n    }\n    for (int r = h\
    \ - k; r >= 0; --r) {\n      for (int c = w - 1; c >= 0; --c) {\n        cc[r\
    \ * w + c] = (c + 1 < w && col(r, c) == col(r, c + 1)) ? cc[r * w + c + 1] + 1\
    \ : 1;\n      }\n    }\n    for (int r = 0; r <= h - k; ++r) {\n      for (int\
    \ c = 0; c <= w - k; ++c) {\n        auto s = row(r, c);\n        if (rr[r * w\
    \ + c] >= k && cc[r * w + c] >= k && s == col(r, c) &&\n            s == diag[r\
    \ + k][c + k] - diag[r][c] && s == anti[r + k][c] - anti[r][c + k]) {\n      \
    \    return {k, {r, c}, s};\n        }\n      }\n    }\n  }\n  throw std::logic_error(\"\
    one cell is magic\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestMagicPatch.hpp
  requiredBy:
  - tests/sequence_grid2_10.cpp
  - tests/sequence_grid2_10_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestMagicPatch.hpp
layout: document
title: "\u7E26\u30FB\u6A2A\u30FB\u5BFE\u89D2\u306E\u548C\u304C\u5168\u3066\u7B49\u3057\
  \u3044\u6700\u5927\u306E\u6B63\u65B9\u5F62\u3092\u9078\u3076"
---

整数盤の連続した正方部分のうち、各行・各列と2本の対角線の和がすべて等しいものの最大辺長・位置・共通和を求める。値の重複や負数も許す。

## API

`largest_magic_patch(a)`。空なら辺長0。各辺長について左上座標は行優先で調べる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LargestMagicPatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=largest_magic_patch({{2,7,6},{9,5,1},{4,3,8}});
    assert(v.side==3 && v.sum==15);
}
~~~
{% endraw %}

## 正当性

辺長 k を固定する。横向き長さ k の和が下へ連続一致する区間長、縦向き長さ k の和が右へ連続一致する区間長を計算する。双方が k 以上で先頭の和が一致し、さらに対角の2和も一致すれば必要十分。全長・全位置を調べる。

## 計算量・制約

$K=\min(H,W)$、時間 $O(HWK)$、領域 $O(HW)$。
