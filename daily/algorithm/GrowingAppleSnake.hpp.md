---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_04_samples.cpp
    title: tests/sequence_grid2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingAppleSnake.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingAppleSnake.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GrowingAppleSnake.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingAppleSnake.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingAppleSnake.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t growing_apple_snake(Bits board,\n                   \
    \                     const std::vector<std::pair<std::int64_t, char>> &turns)\
    \ {\n  auto [h, w] = detail::shape(board);\n  if (!h || !w || board[0][0] != '.')\
    \ {\n    throw std::invalid_argument(\"starting cell\");\n  }\n  for (const auto\
    \ &row : board) {\n    for (char ch : row) {\n      if (ch != '.' && ch != 'a')\
    \ {\n        throw std::invalid_argument(\"apple board\");\n      }\n    }\n \
    \ }\n  std::int64_t last = 0;\n  for (auto [t, ch] : turns) {\n    if (t <= last\
    \ || (ch != 'L' && ch != 'R')) {\n      throw std::invalid_argument(\"turns\"\
    );\n    }\n    last = t;\n  }\n  std::queue<Cell> body;\n  body.push({0, 0});\n\
    \  board[0][0] = 's';\n  int dir = 1;\n  std::size_t k = 0;\n  for (std::int64_t\
    \ t = 1;; ++t) {\n    Cell p = body.back();\n    p.r += detail::dr[dir];\n   \
    \ p.c += detail::dc[dir];\n    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w\
    \ || board[p.r][p.c] == 's') {\n      return t;\n    }\n    if (board[p.r][p.c]\
    \ == '.') {\n      Cell tail = body.front();\n      body.pop();\n      board[tail.r][tail.c]\
    \ = '.';\n    }\n    body.push(p);\n    board[p.r][p.c] = 's';\n    if (k < turns.size()\
    \ && turns[k].first == t) {\n      dir = (dir + (turns[k++].second == 'L' ? 3\
    \ : 1)) % 4;\n    }\n    if (t == std::numeric_limits<std::int64_t>::max()) {\n\
    \      throw std::overflow_error(\"time\");\n    }\n  }\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GrowingAppleSnake.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GrowingAppleSnake.hpp
layout: document
title: "\u6210\u9577\u4ED8\u304D\u81EA\u5DF1\u56DE\u907F\u683C\u5B50\u7D4C\u8DEF\u306E\
  \u6700\u521D\u306E\u885D\u7A81\u6642\u523B"
---

長方形の左上から右向きに長さ1の蛇が動く。毎秒、次のセルへ頭を伸ばし、リンゴなら食べ、無ければ尾を縮める。指定した秒の終了時に左右へ曲がるとき、最初の衝突時刻を求める。

## API

`growing_apple_snake(board,turns)`。盤は `.` と `a`。1秒目以降の相異なる時刻と L/R の組を時刻順に渡す。衝突検査は尾を縮める前に行う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingAppleSnake.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(growing_apple_snake({"...","..."},{{2,'R'}})==4);
}
~~~
{% endraw %}

## 正当性

胴体を尾から頭へのキュー、占有セルを盤上に保持する。次の頭が現在の胴体と重なれば即衝突する。空きセルならリンゴの有無によって尾を取り除くか決めるので、占有セルとキューは常に一致する。

## 計算量・制約

時間 $O(HW+K+T)$、領域 $O(HW)$。$K$ は旋回指示数、$T$ は衝突時刻。最後の指示後は直進するため必ず停止する。
