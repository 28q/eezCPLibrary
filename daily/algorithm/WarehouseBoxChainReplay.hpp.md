---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseBoxChainReplay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WarehouseBoxChainReplay.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WarehouseBoxChainReplay.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseBoxChainReplay.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WarehouseBoxChainReplay.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    namespace eez::daily::board {\nstruct WarehouseReplay {\n  std::vector<std::string>\
    \ board;\n  Cell actor;\n  std::size_t pushes;\n};\ninline WarehouseReplay warehouse_box_chain_replay(std::vector<std::string>\
    \ a,\n                                                  const std::string &cmd)\
    \ {\n  auto [h, w] = detail::shape(a);\n  Cell p{-1, -1};\n  for (int r = 0; r\
    \ < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] == '@') {\n\
    \        if (p.r >= 0) {\n          throw std::invalid_argument(\"multiple actors\"\
    );\n        }\n        p = {r, c};\n      } else if (a[r][c] != '#' && a[r][c]\
    \ != '.' && a[r][c] != 'O') {\n        throw std::invalid_argument(\"warehouse\
    \ tile\");\n      }\n    }\n  }\n  if (p.r < 0) {\n    throw std::invalid_argument(\"\
    actor missing\");\n  }\n  auto inside = [&](int y, int x) { return y >= 0 && x\
    \ >= 0 && y < h && x < w; };\n  std::size_t pushes = 0;\n  for (char ch : cmd)\
    \ {\n    auto d = std::string_view(\"^>v<\").find(ch);\n    if (d == std::string_view::npos)\
    \ {\n      throw std::invalid_argument(\"warehouse command\");\n    }\n    int\
    \ r = p.r + detail::dr[d], c = p.c + detail::dc[d];\n    if (!inside(r, c) ||\
    \ a[r][c] == '#') {\n      continue;\n    }\n    if (a[r][c] == 'O') {\n     \
    \ int y = r, x = c;\n      do {\n        y += detail::dr[d];\n        x += detail::dc[d];\n\
    \      } while (inside(y, x) && a[y][x] == 'O');\n      if (!inside(y, x) || a[y][x]\
    \ != '.') {\n        continue;\n      }\n      a[y][x] = 'O';\n      ++pushes;\n\
    \    }\n    a[p.r][p.c] = '.';\n    p = {r, c};\n    a[r][c] = '@';\n  }\n  return\
    \ {std::move(a), p, pushes};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WarehouseBoxChainReplay.hpp
  requiredBy:
  - tests/sequence_grid2_37.cpp
  - tests/sequence_grid2_37_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WarehouseBoxChainReplay.hpp
layout: document
title: "\u683C\u5B50\u4E0A\u306E\u96A3\u63A5\u7269\u4F53\u306E\u9023\u9396\u5E73\u884C\
  \u79FB\u52D5\u306E\u30B7\u30DF\u30E5\u30EC\u30FC\u30B7\u30E7\u30F3"
---

壁・床・1セル箱・作業駒の長方形を与える。駒は指示方向に進み、箱列はその直後が床の場合だけ全体を一マス押す。命令後の倉庫と押し操作数を求める。

## API

`warehouse_box_chain_replay(board,commands)`。# . O @ を使い、命令は ^ > v <。盤外は壁と同じ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WarehouseBoxChainReplay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=warehouse_box_chain_replay({"@OO.."},">>"); assert(v.board[0]=="..@OO" && v.pushes==2);
}
~~~
{% endraw %}

## 正当性

押せるのは同方向へ連続する箱の直後に床がある場合だけである。箱は同一なので、末尾の床を箱にし、先頭の箱の位置に駒を置くだけで全箱を一セル移した結果になる。

## 計算量・制約

命令数 $Q$ として時間 $O(HW+Q\max(H,W))$、空間 $O(HW)$。
