---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LegalHexPosition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LegalHexPosition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LegalHexPosition.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LegalHexPosition.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LegalHexPosition.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nenum class HexPosition { invalid, ongoing, x_wins, o_wins };\ninline HexPosition\
    \ legal_hex_position(const Bits &g) {\n  auto [h, w] = detail::shape(g);\n  if\
    \ (!h || h != w) {\n    throw std::invalid_argument(\"square board\");\n  }\n\
    \  int nx = 0, no = 0;\n  for (auto &row : g) {\n    for (char s : row) {\n  \
    \    if (s == 'X') {\n        ++nx;\n      } else if (s == 'O') {\n        ++no;\n\
    \      } else if (s != '.') {\n        throw std::invalid_argument(\"stone\");\n\
    \      }\n    }\n  }\n  if (nx != no && nx != no + 1) {\n    return HexPosition::invalid;\n\
    \  }\n  auto win = [&](char ch, int ignore) {\n    std::vector<char> seen(h *\
    \ w, 0);\n    std::queue<int> q;\n    auto visit = [&](int r, int c) {\n     \
    \ if (r < 0 || r >= h || c < 0 || c >= w) {\n        return;\n      }\n      int\
    \ x = r * w + c;\n      if (x == ignore || seen[x] || g[r][c] != ch) {\n     \
    \   return;\n      }\n      seen[x] = 1;\n      q.push(x);\n    };\n    for (int\
    \ k = 0; k < h; ++k) {\n      visit(ch == 'X' ? 0 : k, ch == 'X' ? k : 0);\n \
    \   }\n    while (!q.empty()) {\n      int x = q.front();\n      q.pop();\n  \
    \    int r = x / w, c = x % w;\n      if (ch == 'X' ? r == h - 1 : c == w - 1)\
    \ {\n        return true;\n      }\n      for (int d = 0; d < 4; ++d) {\n    \
    \    visit(r + detail::dr[d], c + detail::dc[d]);\n      }\n      visit(r - 1,\
    \ c + 1);\n      visit(r + 1, c - 1);\n    }\n    return false;\n  };\n  bool\
    \ x = win('X', -1), o = win('O', -1);\n  if (!x && !o) {\n    return HexPosition::ongoing;\n\
    \  }\n  if ((x && o) || (x && nx != no + 1) || (o && nx != no)) {\n    return\
    \ HexPosition::invalid;\n  }\n  char c = x ? 'X' : 'O';\n  for (int i = 0; i <\
    \ h * w; ++i) {\n    if (g[i / w][i % w] == c && !win(c, i)) {\n      return x\
    \ ? HexPosition::x_wins : HexPosition::o_wins;\n    }\n  }\n  return HexPosition::invalid;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LegalHexPosition.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LegalHexPosition.hpp
layout: document
title: "\u52DD\u5229\u3067\u7D42\u5C40\u3059\u308B\u516D\u89D2\u683C\u5B50\u306E\u77F3\
  \u914D\u7F6E\u304C\u5408\u6CD5\u304B\u3092\u5224\u5B9A"
---

ひし形の六角格子に X と O が交互に1石ずつ置く。Xが先手で上下、Oが左右をつないだ瞬間に終局する。与えた盤面が対局の途中または終局直後として到達可能かを求める。

## API

`legal_hex_position(g)`。正方形の文字列配列、空きは `.`。斜めの隣接は右上と左下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LegalHexPosition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(legal_hex_position({"XO","X."})==HexPosition::x_wins);
}
~~~
{% endraw %}

## 正当性

勝者がいるなら石数がその手番と合い、勝者の最後の1石を消すと勝利経路がすべて消えなければならない。逆に消して双方が未勝利なら、そこへ至る任意の交互配置は単調性により途中でも未勝利である。勝者なしなら石数だけで十分。

## 計算量・制約

$N$ を辺長として時間 $O(N^4)$、領域 $O(N^2)$。
