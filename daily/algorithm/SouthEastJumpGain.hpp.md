---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SouthEastJumpGain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SouthEastJumpGain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SouthEastJumpGain.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SouthEastJumpGain.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SouthEastJumpGain.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SouthEastGain {\n  std::int64_t gain;\n  Cell from, to;\n};\ninline\
    \ std::optional<SouthEastGain> south_east_jump_gain(const Matrix &a) {\n  auto\
    \ [h, w] = detail::shape(a);\n  std::vector<Cell> prefix(w, {-1, -1});\n  auto\
    \ mincell = [&](Cell u, Cell v) {\n    if (u.r < 0) {\n      return v;\n    }\n\
    \    if (v.r < 0) {\n      return u;\n    }\n    return a[u.r][u.c] <= a[v.r][v.c]\
    \ ? u : v;\n  };\n  std::optional<SouthEastGain> z;\n  for (int i = 0; i < h;\
    \ ++i) {\n    for (int j = 0; j < w; ++j) {\n      Cell p{i, j}, m = mincell(prefix[j],\
    \ j ? prefix[j - 1] : Cell{-1, -1});\n      if (m.r >= 0) {\n        auto v =\
    \ std::int64_t(a[i][j]) - a[m.r][m.c];\n        if (!z || v > z->gain) {\n   \
    \       z = SouthEastGain{v, m, p};\n        }\n      }\n      prefix[j] = mincell(m,\
    \ p);\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SouthEastJumpGain.hpp
  requiredBy:
  - tests/sequence_grid2_42.cpp
  - tests/sequence_grid2_42_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SouthEastJumpGain.hpp
layout: document
title: "\u53F3\u30FB\u4E0B\u3078\u306E\u4EFB\u610F\u9577\u30B8\u30E3\u30F3\u30D7\u3092\
  \u4E00\u56DE\u4EE5\u4E0A\u884C\u3046\u6700\u5927\u5DEE\u76CA\u3092\u6C42\u3081\u308B"
---

各セルに値がある。同行の右方または同列の下方へ任意長移動し、移動ごとに到達値−出発値を得る。少なくとも一回移動する経路の最大合計を求める。

## API

`south_east_jump_gain(matrix)`。最大が負でも空経路を選ばない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SouthEastJumpGain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{5,2});auto z=south_east_jump_gain(a); assert(z && z->gain==-3);
}
~~~
{% endraw %}

## 正当性

各手の差は始終点差に望遠和する。終点の左上にある自身以外の最小値を知ればよい。直上と直左までの矩形最小を合わせ、その後に自身を含めて次へ渡す。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
