---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DigitJumpBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitJumpBoard.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DigitJumpBoard.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DigitJumpBoard.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitJumpBoard.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<int> digit_jump_board(const Bits &g, Cell start) {\n\
    \  auto [h, w] = detail::shape(g);\n  for (auto const &row : g) {\n    for (char\
    \ x : row) {\n      if (x != 'H' && (x < '1' || x > '9')) {\n        throw std::invalid_argument(\"\
    digit/hole\");\n      }\n    }\n  }\n  if (start.r < 0 || start.r >= h || start.c\
    \ < 0 || start.c >= w) {\n    throw std::invalid_argument(\"start\");\n  }\n \
    \ if (g[start.r][start.c] == 'H') {\n    return 0;\n  }\n  int s = start.r * w\
    \ + start.c, n = h * w;\n  std::vector<bool> seen(n);\n  std::vector<int> deg(n),\
    \ best(n), reach{s};\n  seen[s] = true;\n  auto each = [&](int v, auto fn) {\n\
    \    int jump = g[v / w][v % w] - '0';\n    for (int d = 0; d < 4; ++d) {\n  \
    \    auto r = std::int64_t(v / w) + jump * detail::dr[d],\n           c = std::int64_t(v\
    \ % w) + jump * detail::dc[d];\n      if (r >= 0 && c >= 0 && r < h && c < w &&\
    \ g[r][c] != 'H') {\n        fn(static_cast<int>(r * w + c));\n      }\n    }\n\
    \  };\n  for (std::size_t i = 0; i < reach.size(); ++i) {\n    each(reach[i],\
    \ [&](int u) {\n      ++deg[u];\n      if (!seen[u]) {\n        seen[u] = true;\n\
    \        reach.push_back(u);\n      }\n    });\n  }\n  std::vector<int> order;\n\
    \  for (int v : reach) {\n    if (!deg[v]) {\n      order.push_back(v);\n    }\n\
    \  }\n  best[s] = 1;\n  int ans = 0;\n  for (std::size_t i = 0; i < order.size();\
    \ ++i) {\n    int v = order[i];\n    ans = std::max(ans, best[v]);\n    each(v,\
    \ [&](int u) {\n      best[u] = std::max(best[u], best[v] + 1);\n      if (!--deg[u])\
    \ {\n        order.push_back(u);\n      }\n    });\n  }\n  if (order.size() !=\
    \ reach.size()) {\n    return std::nullopt;\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DigitJumpBoard.hpp
  requiredBy:
  - tests/sequence_grid2_11.cpp
  - tests/sequence_grid2_11_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DigitJumpBoard.hpp
layout: document
title: "\u8868\u793A\u3055\u308C\u305F\u6841\u3060\u3051\u8DF3\u3076\u76E4\u3067\u505C\
  \u6B62\u307E\u3067\u306E\u6700\u5927\u624B\u6570\u30FB\u7121\u9650\u6027\u3092\u5224\
  \u5B9A\u3059\u308B"
---

穴と1..9の数字からなる盤の指定セルから、現在の数字の距離だけ上下左右の一方向に跳ぶ。着地が穴または盤外なら終了する。終了手を含めた最大手数、または無限に跳べるかを判定する。

## API

`digit_jump_board(g,start)`。穴は H。初期位置が穴なら0。`nullopt` は無限。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DigitJumpBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!digit_jump_board({"11"},{0,0}));
    assert(digit_jump_board({"2H"},{0,0})==1);
}
~~~
{% endraw %}

## 正当性

到達できる数字セルだけを列挙し、その遷移の入次数を使ってトポロジカル順に最長距離を伝播する。残った頂点があれば到達可能なサイクルがある。有限の場合、最長の訪問列の長さが停止手を含む手数と一致する。

## 計算量・制約

時間・領域 $O(HW)$。再帰呼び出しは使わない。
