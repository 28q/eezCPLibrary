---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_29.cpp
    title: tests/sequence_grid2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_29_samples.cpp
    title: tests/sequence_grid2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedLineSplitGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedLineSplitGame.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BlockedLineSplitGame.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedLineSplitGame.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedLineSplitGame.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct LineSplitValue {\n  int grundy, winning;\n\
    };\ninline LineSplitValue blocked_line_split_game(const Bits &a) {\n  auto [h,\
    \ w] = detail::shape(a);\n  if (h > 15 || w > 15) {\n    throw std::length_error(\"\
    line-split board\");\n  }\n  if (!h || !w) {\n    return {0, 0};\n  }\n  std::vector<std::vector<int>>\
    \ R(h, std::vector<int>(w + 1)), C(w, std::vector<int>(h + 1));\n  for (int r\
    \ = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] !=\
    \ '.' && a[r][c] != '#') {\n        throw std::invalid_argument(\"line-split tile\"\
    );\n      }\n      int b = a[r][c] == '#';\n      R[r][c + 1] = R[r][c] + b;\n\
    \      C[c][r + 1] = C[c][r] + b;\n    }\n  }\n  std::vector<int> memo(h * w *\
    \ h * w, -1);\n  int winning = 0;\n  auto solve = [&](auto &&self, int r, int\
    \ c, int y, int x) -> int {\n    if (r > y || c > x) {\n      return 0;\n    }\n\
    \    int &z = memo[((r * w + c) * h + y) * w + x];\n    if (z >= 0) {\n      return\
    \ z;\n    }\n    std::array<bool, 32> seen{};\n    int ways = 0;\n    auto put\
    \ = [&](int v, int count) {\n      if (v < 32) {\n        seen[v] = true;\n  \
    \    }\n      if (!v) {\n        ways += count;\n      }\n    };\n    for (int\
    \ i = r; i <= y; ++i) {\n      if (R[i][c] == R[i][x + 1]) {\n        put(self(self,\
    \ r, c, i - 1, x) ^ self(self, i + 1, c, y, x), x - c + 1);\n      }\n    }\n\
    \    for (int j = c; j <= x; ++j) {\n      if (C[j][r] == C[j][y + 1]) {\n   \
    \     put(self(self, r, c, y, j - 1) ^ self(self, r, j + 1, y, x), y - r + 1);\n\
    \      }\n    }\n    z = 0;\n    while (seen[z]) {\n      ++z;\n    }\n    if\
    \ (r == 0 && c == 0 && y == h - 1 && x == w - 1) {\n      winning = ways;\n  \
    \  }\n    return z;\n  };\n  int g = solve(solve, 0, 0, h - 1, w - 1);\n  return\
    \ {g, winning};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BlockedLineSplitGame.hpp
  requiredBy:
  - tests/sequence_grid2_29.cpp
  - tests/sequence_grid2_29_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BlockedLineSplitGame.hpp
layout: document
title: "\u969C\u5BB3\u7269\u306B\u89E6\u308C\u306A\u3044\u76F4\u7DDA\u3092\u5857\u308B\
  \u5206\u5272\u30B2\u30FC\u30E0\u306E\u52DD\u3061\u521D\u624B\u6570"
---

空マスと障害物の長方形に対し、空マスと縦横いずれかを選び、両方向に境界か既に塗ったマスまで塗る。途中で障害物に触れる手は敗着。安全な手を打てなくなった側が負けるとき、先手が勝てる初手の数を求める。

## API

`blocked_line_split_game(board)`。空きは .、障害は #。同じ結果でも置いたセルまたは方向が異なる初手は区別する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BlockedLineSplitGame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=blocked_line_split_game({"."}); assert(v.grundy==1 && v.winning==2);
}
~~~
{% endraw %}

## 正当性

安全な手を打つと現在の自由な長方形の1行または1列がすべて塗られ、両側は干渉しない。その後の値は二つの部分矩形の Grundy 数の XOR。全ての安全な行列から得る値の mex を取る。初手で XOR が0になる行・列にはその長さだけ開始セルがある。

## 計算量・制約

時間 $O(H^2W^2(H+W))$、空間 $O(H^2W^2)$。各辺15以下。
