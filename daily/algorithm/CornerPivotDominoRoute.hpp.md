---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_04.cpp
    title: tests/sequence_grid_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CornerPivotDominoRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerPivotDominoRoute.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerPivotDominoRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CornerPivotDominoRoute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \nnamespace eez::daily::board {\nstruct DominoPose {\n    Cell anchor;\n    bool\
    \ vertical;\n};\n// Translate right/down only; pivot in a free 2x2 square about\
    \ the upper/left cell.\ninline std::optional<std::string> corner_pivot_domino_route(const\
    \ Bits &field, DominoPose from,\n                                            \
    \                DominoPose target) {\n    detail::MazeCells m(field);\n    auto\
    \ ok = [&](int r, int c) { return r >= 0 && c >= 0 && r < m.h && c < m.w && field[r][c]\
    \ == '.'; };\n    auto valid = [&](DominoPose a) {\n        auto [r, c] = a.anchor;\n\
    \        return ok(r, c) && ok(r + int(a.vertical), c + int(!a.vertical));\n \
    \   };\n    if (!valid(from) || !valid(target))\n        throw std::invalid_argument(\"\
    domino pose outside open cells\");\n    auto id = [&](DominoPose a) {\n      \
    \  return 2 * static_cast<std::size_t>(a.anchor.r * m.w + a.anchor.c) + a.vertical;\n\
    \    };\n    std::vector<char> par(2 * static_cast<std::size_t>(m.h * m.w));\n\
    \    std::vector<DominoPose> q{from};\n    par[id(from)] = 'S';\n    for (std::size_t\
    \ k = 0; k < q.size(); ++k) {\n        auto a = q[k];\n        auto [r, c] = a.anchor;\n\
    \        if (id(a) == id(target)) {\n            std::string out;\n          \
    \  for (char ch = par[id(a)]; ch != 'S'; ch = par[id(a)]) {\n                out\
    \ += ch;\n                if (ch == 'R')\n                    --a.anchor.c;\n\
    \                else if (ch == 'D')\n                    --a.anchor.r;\n    \
    \            else\n                    a.vertical = !a.vertical;\n           \
    \ }\n            std::reverse(out.begin(), out.end());\n            return out;\n\
    \        }\n        auto offer = [&](DominoPose n, char ch) {\n            if\
    \ (valid(n) && !par[id(n)]) {\n                par[id(n)] = ch;\n            \
    \    q.push_back(n);\n            }\n        };\n        offer({{r, c + 1}, a.vertical},\
    \ 'R');\n        offer({{r + 1, c}, a.vertical}, 'D');\n        if (ok(r + 1,\
    \ c + 1) && ok(r + 1, c) && ok(r, c + 1))\n            offer({{r, c}, !a.vertical},\
    \ 'T');\n    }\n    return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CornerPivotDominoRoute.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CornerPivotDominoRoute.hpp
layout: document
title: "\u4E8C\u30DE\u30B9\u306E\u68D2\u3092\u53F3\u30FB\u4E0B\u79FB\u52D5\u3068\u652F\
  \u70B9\u56DE\u8EE2\u3067\u904B\u3076"
---

壁付き盤面で水平または垂直のドミノを、右・下への一マス平行移動と、左上セルを支点とする九十度の回転だけで目標姿勢へ運ぶ最短手順を求める。

## API

`corner_pivot_domino_route(field,from,target)`（名前空間 `eez::daily::board`）

`DominoPose{anchor,vertical}` の支点は上または左のセル。`optional<string>` の `R,D,T` は右・下・回転。支点の右下を含む $2\times2$ 全体が空いたときのみ回転できる。開始・終了姿勢が盤外・壁なら `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerPivotDominoRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=corner_pivot_domino_route({"..",".."},{{0,0},false},{{0,0},true});
    assert(v && *v=="T");
}
~~~
{% endraw %}

## 判定の根拠

支点と向きで占有セルが決まる。専用の三種類の合法手をすべて辺として幅優先探索する。短い距離から探索するため、最初に届くときの親ポインタ列が最短。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
