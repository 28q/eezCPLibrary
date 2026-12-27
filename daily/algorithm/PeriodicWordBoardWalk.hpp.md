---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicWordBoardWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicWordBoardWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicWordBoardWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicWordBoardWalk.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicWordBoardWalk.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline int periodic_word_board_walk(const Bits\
    \ &a, const std::string &word, Cell start, Cell goal) {\n  auto [h, w] = detail::shape(a);\n\
    \  auto ok = [&](Cell v) { return v.r >= 0 && v.r < h && v.c >= 0 && v.c < w;\
    \ };\n  if (!ok(start) || !ok(goal) || word.empty() ||\n      word.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ - 1)) {\n    throw std::invalid_argument(\"start, goal, word\");\n  }\n  if\
    \ (a[start.r][start.c] != word[0]) {\n    return -1;\n  }\n  int n = h * w, L\
    \ = word.size();\n  std::array<int, 256> where;\n  where.fill(-1);\n  bool unique\
    \ = true;\n  for (int i = 0; i < L; ++i) {\n    auto x = static_cast<unsigned\
    \ char>(word[i]);\n    if (where[x] >= 0) {\n      unique = false;\n    }\n  \
    \  where[x] = i;\n  }\n  int z = unique ? 1 : L;\n  if (std::int64_t(n) * z >=\
    \ std::numeric_limits<int>::max()) {\n    throw std::length_error(\"states\");\n\
    \  }\n  std::vector<int> d(n * z, -1);\n  std::queue<int> q;\n  int s = (start.r\
    \ * w + start.c) * z;\n  d[s] = 0;\n  q.push(s);\n  while (!q.empty()) {\n   \
    \ int i = q.front();\n    q.pop();\n    int v = i / z, r = v / w, c = v % w;\n\
    \    if (Cell{r, c} == goal) {\n      return d[i];\n    }\n    int f = unique\
    \ ? where[static_cast<unsigned char>(a[r][c])] : i % z;\n    int t = (f + 1) %\
    \ L;\n    for (int k = 0; k < 4; ++k) {\n      int y = r + detail::dr[k], x =\
    \ c + detail::dc[k];\n      if (y >= 0 && y < h && x >= 0 && x < w && a[y][x]\
    \ == word[t]) {\n        int j = (y * w + x) * z + (unique ? 0 : t);\n       \
    \ if (d[j] < 0) {\n          d[j] = d[i] + 1;\n          q.push(j);\n        }\n\
    \      }\n    }\n  }\n  return -1;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicWordBoardWalk.hpp
  requiredBy:
  - tests/sequence_grid2_21_samples.cpp
  - tests/sequence_grid2_21.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicWordBoardWalk.hpp
layout: document
title: "\u6307\u5B9A\u8A9E\u3092\u7E70\u308A\u8FD4\u3057\u8AAD\u3080\u7D4C\u8DEF\u3067\
  \u7D42\u70B9\u306B\u7740\u304F"
---

文字盤の四近傍を歩き、始点から読む文字が指定語を繰り返した無限列の接頭辞になるようにする。終点までの最少歩数を求める。

## API

`periodic_word_board_walk(board, word, start, goal)`。語は空でない。セルの再訪可。終点で語の途中でもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicWordBoardWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(periodic_word_board_walk({"abab"},"ab",{0,0},{0,3})==3);
}
~~~
{% endraw %}

## 正当性

語の各文字が相異なるなら盤の文字だけで現在の位相が一意に定まる。同じ文字が語に複数回出る場合は位置と位相を組にする。どちらも次に読むべき文字の隣マスだけをBFSで探索する。

## 計算量・制約

$S=HW$、語長 $L$。時間・空間は文字が相異なれば $O(S+L)$、一般には $O(SL)$。
