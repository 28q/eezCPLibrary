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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMarbleTilt.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMarbleTilt.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMarbleTilt.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMarbleTilt.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \n#include <array>\n#include <deque>\nnamespace eez::daily::board {\nstruct MarbleTiltPlan\
    \ {\n    MazeVerdict verdict;\n    std::string commands;\n};\ninline MarbleTiltPlan\
    \ two_marble_tilt(const Bits &g, Cell red, Cell blue, Cell hole, int limit = 10,\n\
    \                                      std::size_t states = 2000000) {\n    detail::MazeCells\
    \ b(g);\n    if (limit < 0)\n        throw std::invalid_argument(\"move limit\"\
    );\n    int e = b.open(hole), r = b.open(red), s = b.open(blue), n = b.cells.size();\n\
    \    if (r == s || s == e || r == e)\n        throw std::invalid_argument(\"overlapping\
    \ starts\");\n    if (!states)\n        return {MazeVerdict::state_limit, {}};\n\
    \    struct Node {\n        int a, b, depth;\n        std::size_t parent;\n  \
    \      char ch;\n    };\n    std::vector<Node> q{{r, s, 0, 0, 0}};\n    auto key\
    \ = [&](int a, int v) { return std::uint64_t(a) * n + v; };\n    std::map<std::uint64_t,\
    \ int> seen{{key(r, s), 1}};\n    for (std::size_t k = 0; k < q.size(); ++k) {\n\
    \        auto u = q[k];\n        if (u.depth == limit)\n            continue;\n\
    \        for (int d = 0; d < 4; ++d) {\n            auto roll = [&](int v) {\n\
    \                int len = 0;\n                while (v != e && b.to[v][d] >=\
    \ 0) {\n                    v = b.to[v][d];\n                    ++len;\n    \
    \            }\n                return std::pair(v, len);\n            };\n  \
    \          auto [aa, da] = roll(u.a);\n            auto [bb, db] = roll(u.b);\n\
    \            if (bb == e)\n                continue;\n            if (aa == e)\
    \ {\n                std::string out(1, \"URDL\"[d]);\n                for (auto\
    \ x = k; x; x = q[x].parent)\n                    out += q[x].ch;\n          \
    \      std::reverse(out.begin(), out.end());\n                return {MazeVerdict::solved,\
    \ out};\n            }\n            if (aa == bb) {\n                if (da >\
    \ db)\n                    aa = b.to[aa][(d + 2) % 4];\n                else\n\
    \                    bb = b.to[bb][(d + 2) % 4];\n            }\n            auto\
    \ id = key(aa, bb);\n            if (seen.count(id))\n                continue;\n\
    \            if (q.size() >= states)\n                return {MazeVerdict::state_limit,\
    \ {}};\n            seen[id] = 1;\n            q.push_back({aa, bb, u.depth +\
    \ 1, k, \"URDL\"[d]});\n        }\n    }\n    return {MazeVerdict::impossible,\
    \ {}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoMarbleTilt.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoMarbleTilt.hpp
layout: document
title: "\u4E8C\u3064\u306E\u70B9\u306E\u540C\u6642\u76F4\u9032\u79FB\u52D5\u306B\u3088\
  \u308B\u6307\u5B9A\u70B9\u306E\u307F\u306E\u5438\u53CE\u5230\u9054"
---

壁、穴、赤玉、青玉の盤を一方向に傾けると両方の玉が止まるまで転がる。指定した手数以内で、青玉を落とさず赤玉を落とす最短列を求める。

## API

`two_marble_tilt(board,red,blue,hole,limit=10,states=2000000)`（名前空間 `eez::daily::board`）

`.` は床、`#` は壁。三つの初期位置は互いに異なる床。`solved` は最短列、`impossible` は指定手数以内に解なし、`state_limit` は記憶上限で未確定。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoMarbleTilt.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=two_marble_tilt({"...","..."},{0,0},{1,0},{0,2}); assert(r.verdict==MazeVerdict::solved && r.commands=="R");
}
~~~
{% endraw %}

## 判定の根拠

玉の位置対を幅優先探索する。一旦互いを無視して転がす。同じ床で止まったら、より長く進んだ後方の玉だけ一マス戻す。穴を通る場合は消えるので衝突しない。

## 計算量と契約

保存した状態数を $S$、長辺を $L$ とすると時間 $O(HW+S(L+\log(S+1)))$、領域 $O(HW+S)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
