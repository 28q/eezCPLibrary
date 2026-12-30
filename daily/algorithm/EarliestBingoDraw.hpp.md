---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestBingoDraw.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestBingoDraw.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EarliestBingoDraw.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestBingoDraw.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestBingoDraw.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct BingoDraw {\n  std::size_t turn;\n  std::vector<std::pair<char, int>>\
    \ lines;\n};\ninline std::optional<BingoDraw> earliest_bingo_draw(int n, const\
    \ std::vector<Cell> &draws) {\n  if (n < 1 || std::int64_t(n) * n > std::numeric_limits<int>::max()\
    \ - 1) {\n    throw std::invalid_argument(\"board size\");\n  }\n  for (auto p\
    \ : draws) {\n    if (p.r < 0 || p.r >= n || p.c < 0 || p.c >= n) {\n      throw\
    \ std::invalid_argument(\"draw\");\n    }\n  }\n  std::vector<bool> marked(n *\
    \ n);\n  std::vector<int> row(n), col(n);\n  int diag = 0, anti = 0;\n  for (std::size_t\
    \ i = 0; i < draws.size(); ++i) {\n    auto [r, c] = draws[i];\n    if (marked[r\
    \ * n + c]) {\n      continue;\n    }\n    marked[r * n + c] = true;\n    BingoDraw\
    \ out{i + 1, {}};\n    if (++row[r] == n) {\n      out.lines.emplace_back('R',\
    \ r);\n    }\n    if (++col[c] == n) {\n      out.lines.emplace_back('C', c);\n\
    \    }\n    if (r == c && ++diag == n) {\n      out.lines.emplace_back('D', 0);\n\
    \    }\n    if (r + c == n - 1 && ++anti == n) {\n      out.lines.emplace_back('A',\
    \ 0);\n    }\n    if (!out.lines.empty()) {\n      return out;\n    }\n  }\n \
    \ return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EarliestBingoDraw.hpp
  requiredBy:
  - tests/sequence_grid2_12_samples.cpp
  - tests/sequence_grid2_12.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EarliestBingoDraw.hpp
layout: document
title: "\u30BB\u30EB\u306E\u9010\u6B21\u30DE\u30FC\u30AF\u3067\u884C\u30FB\u5217\u30FB\
  \u5BFE\u89D2\u7DDA\u304C\u521D\u3081\u3066\u5168\u9078\u629E\u3068\u306A\u308B\u6642\
  \u523B"
---

空の正方形盤に指定されたセルを順にマークする。横一列、縦一列または盤を貫く2本の対角線のいずれかが初めて全マークとなる時刻と、その時点で完成した線を求める。

## API

`earliest_bingo_draw(n,draws)`。同じセルを再度引いた場合は無変更。線の種類は R,C,D,A（行、列、主、副対角）。行列の番号は0始まり。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EarliestBingoDraw.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=earliest_bingo_draw(2,{{0,1},{0,1},{1,0}});
    assert(x&&x->turn==3&&x->lines[0].first=='A');
}
~~~
{% endraw %}

## 正当性

行・列と2対角のマーク数を維持し、各手で新しく埋まったセルの属す線だけを増やす。初めて数が辺長になった手以前に完成線はない。

## 計算量・制約

$D$ 手の時間 $O(N^2+D)$、領域 $O(N^2)$。
