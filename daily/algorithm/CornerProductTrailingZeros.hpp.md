---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CornerProductTrailingZeros.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerProductTrailingZeros.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CornerProductTrailingZeros.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerProductTrailingZeros.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerProductTrailingZeros.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct CornerZeroRoute {\n  std::int64_t zeros;\n\
    \  Cell start, corner, finish;\n};\ninline CornerZeroRoute corner_product_trailing_zeros(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w) {\n    throw\
    \ std::invalid_argument(\"empty\");\n  }\n  using Count = std::array<std::int64_t,\
    \ 2>;\n  int n = h * w;\n  std::vector<Count> hc(n), vc(n), ex(n);\n  for (int\
    \ r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int v = r * w\
    \ + c;\n      auto x = a[r][c];\n      if (x <= 0) {\n        throw std::invalid_argument(\"\
    nonpositive\");\n      }\n      for (int k = 0; k < 2; ++k) {\n        int p =\
    \ k ? 5 : 2;\n        while (x % p == 0) {\n          x /= p;\n          ++ex[v][k];\n\
    \        }\n        hc[v][k] = ex[v][k] + (c ? hc[v - 1][k] : 0);\n        vc[v][k]\
    \ = ex[v][k] + (r ? vc[v - w][k] : 0);\n      }\n    }\n  }\n  CornerZeroRoute\
    \ best{-1, {}, {}, {}};\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0;\
    \ c < w; ++c) {\n      for (int side = 0; side < 2; ++side) {\n        for (int\
    \ down = 0; down < 2; ++down) {\n          Count count{};\n          int v = r\
    \ * w + c;\n          for (int k = 0; k < 2; ++k) {\n            auto hor = side\
    \ ? hc[r * w + w - 1][k] - hc[v][k] + ex[v][k] : hc[v][k];\n            auto vert\
    \ = down ? vc[(h - 1) * w + c][k] - vc[v][k] + ex[v][k] : vc[v][k];\n        \
    \    count[k] = hor + vert - ex[v][k];\n          }\n          auto z = std::min(count[0],\
    \ count[1]);\n          if (z > best.zeros) {\n            best = {z, {r, side\
    \ ? w - 1 : 0}, {r, c}, {down ? h - 1 : 0, c}};\n          }\n        }\n    \
    \  }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CornerProductTrailingZeros.hpp
  requiredBy:
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CornerProductTrailingZeros.hpp
layout: document
title: "\u9AD8\u3005\u4E00\u5EA6\u6298\u308C\u308B\u7D4C\u8DEF\u306E\u7A4D\u306E\u672B\
  \u5C3E\u30BC\u30ED\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

正整数盤上で、行または列に沿って進み、高々一度だけ直角に曲がる経路を選ぶ。通過セルの積の末尾に並ぶ十進の0の数を最大にする経路を一つ求める。

## API

`corner_product_trailing_zeros(a)`。正の32ビット整数。開始は水平な腕の端、終了は垂直な腕の端で、長さ0の腕も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerProductTrailingZeros.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=corner_product_trailing_zeros({{10,2},{25,1}});
    assert(p.zeros==2);
}
~~~
{% endraw %}

## 正当性

積の末尾0の数は、全セルの2の指数和と5の指数和の小さい方。指数は非負なので、各腕を盤端まで延ばしても損しない。各行・列に沿う指数の累積和から、各角と4向きの組を定数時間ずつ評価する。

## 計算量・制約

セル数 $N=HW$、値の上限 $U$ として時間 $O(N\log U)$（32ビット固定なら $O(N)$）、領域 $O(N)$。
