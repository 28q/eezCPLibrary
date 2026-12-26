---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AllIncreasingGridWalks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllIncreasingGridWalks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AllIncreasingGridWalks.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AllIncreasingGridWalks.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AllIncreasingGridWalks.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <numeric>\n\
    namespace eez::daily::board {\nstruct IncreasingWalkCounts {\n  std::uint32_t\
    \ total;\n  std::vector<std::vector<std::uint32_t>> ending;\n};\ninline IncreasingWalkCounts\
    \ all_increasing_grid_walks(const Matrix &a, std::uint32_t mod) {\n  auto [h,\
    \ w] = detail::shape(a);\n  if (!mod) {\n    throw std::invalid_argument(\"zero\
    \ modulus\");\n  }\n  int n = h * w;\n  std::vector<int> order(n);\n  std::iota(order.begin(),\
    \ order.end(), 0);\n  std::sort(order.begin(), order.end(),\n            [&](int\
    \ x, int y) { return a[x / w][x % w] < a[y / w][y % w]; });\n  IncreasingWalkCounts\
    \ z{0,\n                         std::vector<std::vector<std::uint32_t>>(h, std::vector<std::uint32_t>(w))};\n\
    \  for (int v : order) {\n    int r = v / w, c = v % w;\n    std::uint64_t val\
    \ = 1;\n    for (int d = 0; d < 4; ++d) {\n      int y = r + detail::dr[d], x\
    \ = c + detail::dc[d];\n      if (y >= 0 && y < h && x >= 0 && x < w && a[y][x]\
    \ < a[r][c]) {\n        val += z.ending[y][x];\n      }\n    }\n    z.ending[r][c]\
    \ = static_cast<std::uint32_t>(val % mod);\n    z.total = static_cast<std::uint32_t>((std::uint64_t(z.total)\
    \ + z.ending[r][c]) % mod);\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AllIncreasingGridWalks.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AllIncreasingGridWalks.hpp
layout: document
title: "4\u8FD1\u508D\u3092\u72ED\u7FA9\u5897\u52A0\u3067\u9032\u3080\u4EFB\u610F\u59CB\
  \u7D42\u70B9\u306E\u5168\u7D4C\u8DEF\u6570"
---

整数盤から任意のセルで始まり、上下左右に隣接するより大きな値のセルへ何度でも進む。出発から終了までの全セル列の個数を、1セルのみの列も含め指定法で求める。

## API

`all_increasing_grid_walks(a,mod)`。法は1以上の32bit整数で合成数も可。同値セル間の移動は不可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AllIncreasingGridWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=all_increasing_grid_walks({{1,2},{2,3}},100);
    assert(v.total==10 && v.ending[1][1]==5);
}
~~~
{% endraw %}

## 正当性

値が増える向きの辺は閉路を持たない。値順に処理し、各セルで終わる数を1セル経路と全ての小さい隣接セルからの経路数の和とする。終点で排他的に分けられるので全セルについて足せばよい。

## 計算量・制約

$S=HW$、時間 $O(S\log S)$、領域 $O(S)$。
