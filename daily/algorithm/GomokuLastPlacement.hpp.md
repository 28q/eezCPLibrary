---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_09.cpp
    title: tests/sequence_grid_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GomokuLastPlacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GomokuLastPlacement.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GomokuLastPlacement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GomokuLastPlacement.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nstruct GomokuHistory {\n    std::vector<Cell> moves;\n\
    };\ninline std::optional<GomokuHistory> gomoku_last_placement(const Bits &g, int\
    \ run = 5) {\n    auto [h, w] = detail::shape(g);\n    if (run <= 0)\n       \
    \ throw std::invalid_argument(\"positive run required\");\n    std::vector<Cell>\
    \ stones[2];\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w;\
    \ ++j) {\n            char c = g[i][j];\n            if (c == 'o' || c == 'x')\n\
    \                stones[c == 'x'].push_back({i, j});\n            else if (c !=\
    \ '.')\n                throw std::invalid_argument(\"invalid stone\");\n    \
    \    }\n    int a = stones[0].size(), b = stones[1].size();\n    if (a != b &&\
    \ a != b + 1)\n        return std::nullopt;\n    if (a + b == 0)\n        return\
    \ GomokuHistory{};\n    int who = a == b;\n    char ch = who ? 'x' : 'o';\n  \
    \  std::vector<int> hits(h * w);\n    int wins = 0;\n    for (int i = 0; i < h;\
    \ ++i)\n        for (int j = 0; j < w; ++j)\n            if (g[i][j] != '.')\n\
    \                for (auto [dr, dc] : std::array<Cell, 4>{{{0, 1}, {1, 0}, {1,\
    \ -1}, {1, 1}}}) {\n                    int r = i - dr, c = j - dc;\n        \
    \            if (r >= 0 && c >= 0 && r < h && c < w && g[r][c] == g[i][j])\n \
    \                       continue;\n                    int len = 0;\n        \
    \            for (r = i, c = j; r >= 0 && c >= 0 && r < h && c < w && g[r][c]\
    \ == g[i][j];\n                         r += dr, c += dc)\n                  \
    \      ++len;\n                    if (len < run)\n                        continue;\n\
    \                    if (g[i][j] != ch || len - run >= run)\n                \
    \        return std::nullopt;\n                    ++wins;\n                 \
    \   for (int t = len - run; t < run; ++t)\n                        ++hits[(i +\
    \ t * dr) * w + (j + t * dc)];\n                }\n    int last = -1;\n    for\
    \ (int i = 0; i < int(stones[who].size()); ++i) {\n        auto p = stones[who][i];\n\
    \        if (hits[p.r * w + p.c] == wins) {\n            last = i;\n         \
    \   break;\n        }\n    }\n    if (last < 0)\n        return std::nullopt;\n\
    \    std::swap(stones[who][last], stones[who].back());\n    GomokuHistory out;\n\
    \    for (int i = 0; i < a + b; ++i)\n        out.moves.push_back(stones[i % 2][i\
    \ / 2]);\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GomokuLastPlacement.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GomokuLastPlacement.hpp
layout: document
title: "\u4E94\u76EE\u4E26\u3079\u306E\u76E4\u9762\u304C\u5408\u6CD5\u306A\u7740\u624B\
  \u5217\u304B\u3089\u5230\u9054\u53EF\u80FD\u304B"
---

空の盤から交互に一石ずつ置き、先に縦横斜めに $K$ 個以上連ねた時点で終了する。与えられた盤に至る合法な履歴を求める。

## API

`gomoku_last_placement(board,run=5)`（名前空間 `eez::daily::board`）

黒 `o` が先手、白 `x` が後手、空きは `.`。`nullopt` は不可能。自由な着手で、重力や禁手はない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GomokuLastPlacement.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=gomoku_last_placement({"ooo","xx."},3); assert(r && r->moves.size()==5);
}
~~~
{% endraw %}

## 判定の根拠

個数から最終手の色が定まる。相手に勝ち筋があれば不可能。勝ち筋の各極大な連に含まれる全長 $K$ 窓を同時に壊せる一石を探す。この石を除いた盤は勝ち筋なしなので、残りはどんな交互順でも途中勝利はない。

## 計算量と契約

時間・領域 $O(HW)$。四方向の各極大連と、その中央の候補を一度ずつ走査する。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
