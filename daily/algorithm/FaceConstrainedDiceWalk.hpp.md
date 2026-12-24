---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_07.cpp
    title: tests/sequence_grid_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FaceConstrainedDiceWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceConstrainedDiceWalk.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceConstrainedDiceWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FaceConstrainedDiceWalk.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\n// Cells: '#' wall, '.' unrestricted, '1'..'6' required upward face upon\
    \ arrival.\ninline std::optional<std::string> face_constrained_dice_walk(const\
    \ Bits &p, Cell s, Cell t,\n                                                 \
    \            int target_top = 0) {\n    auto [h, w] = detail::shape(p);\n    if\
    \ (target_top < 0 || target_top > 6)\n        throw std::invalid_argument(\"target\
    \ face\");\n    for (auto const &row : p)\n        for (char c : row)\n      \
    \      if (c != '#' && c != '.' && (c < '1' || c > '6'))\n                throw\
    \ std::invalid_argument(\"invalid dice tile\");\n    auto in = [&](Cell x) { return\
    \ x.r >= 0 && x.c >= 0 && x.r < h && x.c < w; };\n    if (!in(s) || !in(t) ||\
    \ p[s.r][s.c] == '#' || p[t.r][t.c] == '#')\n        throw std::invalid_argument(\"\
    die endpoints\");\n    using Face = std::array<int, 6>; // top bottom north south\
    \ west east; initial 1,6,2,5,3,4.\n    auto turn = [](Face f, int d) -> Face {\n\
    \        auto [a, b, n, s, w, e] = f;\n        if (d == 0)\n            return\
    \ {s, n, a, b, w, e};\n        if (d == 1)\n            return {w, e, n, s, b,\
    \ a};\n        if (d == 2)\n            return {n, s, b, a, w, e};\n        return\
    \ {e, w, n, s, a, b};\n    };\n    std::vector<Face> orientation{{1, 6, 2, 5,\
    \ 3, 4}};\n    std::vector<std::array<int, 4>> move;\n    for (std::size_t i =\
    \ 0; i < orientation.size(); ++i) {\n        std::array<int, 4> x;\n        for\
    \ (int d = 0; d < 4; ++d) {\n            auto o = turn(orientation[i], d);\n \
    \           auto it = std::find(orientation.begin(), orientation.end(), o);\n\
    \            int id = static_cast<int>(it - orientation.begin());\n          \
    \  if (it == orientation.end())\n                orientation.push_back(o);\n \
    \           x[d] = id;\n        }\n        move.push_back(x);\n    }\n    auto\
    \ allow = [&](Cell c, int top) { return p[c.r][c.c] == '.' || p[c.r][c.c] == '0'\
    \ + top; };\n    if (!allow(s, 1))\n        return {};\n    auto key = [&](Cell\
    \ x, int o) { return std::size_t(x.r * w + x.c) * 24 + o; };\n    struct Node\
    \ {\n        Cell x;\n        int o;\n        std::size_t par;\n        int d;\n\
    \    };\n    std::vector<Node> q{{s, 0, 0, -1}};\n    std::vector<bool> seen(std::size_t(h\
    \ * w) * 24);\n    seen[key(s, 0)] = true;\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) {\n        auto u = q[i];\n        if (u.x == t && (!target_top || orientation[u.o][0]\
    \ == target_top)) {\n            std::string seq;\n            for (auto k = i;\
    \ q[k].d >= 0; k = q[k].par)\n                seq += \"URDL\"[q[k].d];\n     \
    \       std::reverse(seq.begin(), seq.end());\n            return seq;\n     \
    \   }\n        for (int d = 0; d < 4; ++d) {\n            Cell v{u.x.r + detail::dr[d],\
    \ u.x.c + detail::dc[d]};\n            int o = move[u.o][d];\n            if (in(v)\
    \ && allow(v, orientation[o][0]) && !seen[key(v, o)]) {\n                seen[key(v,\
    \ o)] = true;\n                q.push_back({v, o, i, d});\n            }\n   \
    \     }\n    }\n    return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FaceConstrainedDiceWalk.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FaceConstrainedDiceWalk.hpp
layout: document
title: "\u4E0A\u9762\u6307\u5B9A\u3092\u5B88\u3063\u3066\u30B5\u30A4\u30B3\u30ED\u3092\
  \u8EE2\u304C\u3059"
---

格子上でサイコロを一マスずつ転がす。数字セルでは着地時の上面がその数字である必要がある。開始・終了位置と任意の終了上面に対し最短方向列を求める。

## API

`face_constrained_dice_walk(p,s,t,target_top=0)`（名前空間 `eez::daily::board`）

初期面は上・下・北・南・西・東の順に `1,6,2,5,3,4`。`.` は制約なし、`#` は壁、`1..6` は上面指定。終了上面 `0` は任意。始点の数字条件も適用する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FaceConstrainedDiceWalk.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=face_constrained_dice_walk({".3"},{0,0},{0,1},3);
    assert(p && *p=="R");
}
~~~
{% endraw %}

## 判定の根拠

回転により可能なサイコロの姿勢は 24 通り。現在位置と姿勢を状態にし、転がした先の上面条件を満たす遷移だけ幅優先探索する。同じ位置に異なる姿勢で戻る経路も正しく区別する。

## 計算量と契約

姿勢数は定数なので時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
