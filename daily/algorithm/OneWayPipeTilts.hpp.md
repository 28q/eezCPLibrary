---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayPipeTilts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayPipeTilts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneWayPipeTilts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayPipeTilts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayPipeTilts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::uint64_t one_way_pipe_tilts(const Bits\
    \ &wall) {\n  auto [h, w] = detail::bits(wall);\n  if (h == 0 || w < 2 || wall[0][0]\
    \ == '1' || wall[0][1] == '1') {\n    return 0;\n  }\n  using U = std::uint64_t;\n\
    \  std::vector<std::array<U, 3>> dp(h * w);\n  dp[1][0] = 1;\n  auto add = [](U\
    \ &x, U y) {\n    if (std::numeric_limits<U>::max() - x < y) {\n      throw std::overflow_error(\"\
    pipe count\");\n    }\n    x += y;\n  };\n  for (int r = 0; r < h; ++r) {\n  \
    \  for (int c = 1; c < w; ++c) {\n      int i = r * w + c;\n      bool right =\
    \ c + 1 < w && wall[r][c + 1] == '0', down = r + 1 < h && wall[r + 1][c] == '0';\n\
    \      for (int g = 0; g < 3; ++g) {\n        if (right && g != 1) {\n       \
    \   add(dp[i + 1][0], dp[i][g]);\n        }\n        if (down && g != 0) {\n \
    \         add(dp[i + w][1], dp[i][g]);\n        }\n        if (right && down &&\
    \ wall[r + 1][c + 1] == '0') {\n          add(dp[i + w + 1][2], dp[i][g]);\n \
    \       }\n      }\n    }\n  }\n  U ans = 0;\n  for (U v : dp.back()) {\n    add(ans,\
    \ v);\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneWayPipeTilts.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneWayPipeTilts.hpp
layout: document
title: "\u4E8C\u30BB\u30EB\u5E45\u306E\u5411\u304D\u4ED8\u304D\u5358\u8ABF\u79FB\u52D5\
  \u306B\u3088\u308B\u683C\u5B50\u7D4C\u8DEF\u6570"
---

横に並んだ左上2マスのパイプを、後戻りせず右・下・右下の許された向きに押す。四角の角をすり抜けずに右下へ先端を運ぶ手順の総数を求める。

## API

`one_way_pipe_tilts(wall)`。1 は壁。横向きから下、縦向きから右へは動けず、斜め移動には右・下・右下の3マスを空ける。uint64 の部分和を超えると overflow_error。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayPipeTilts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(one_way_pipe_tilts({"000","000","000"})==1);
}
~~~
{% endraw %}

## 正当性

先端位置と直前の向きだけが次の操作を制限する。先端の行列和は必ず増えるため左上からの DP で重複せず数えられる。

## 計算量・制約

時間・空間 $O(HW)$。
