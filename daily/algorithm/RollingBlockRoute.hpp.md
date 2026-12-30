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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RollingBlockRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingBlockRoute.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingBlockRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RollingBlockRoute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \nnamespace eez::daily::board {\n// Roll a 1x1x2 cuboid one face at a time. Start\
    \ and end upright; no bridges or fragile tiles.\ninline std::optional<std::string>\
    \ rolling_block_route(const Bits &field, Cell start, Cell goal) {\n    detail::MazeCells\
    \ m(field);\n    m.open(start);\n    m.open(goal);\n    struct Pose {\n      \
    \  int r, c, o;\n    };\n    auto roll = [](Pose a, int d) {\n        auto &[r,\
    \ c, o] = a;\n        if (o == 0) {\n            if (d == 0) {\n             \
    \   r -= 2;\n                o = 2;\n            }\n            if (d == 1) {\n\
    \                ++c;\n                o = 1;\n            }\n            if (d\
    \ == 2) {\n                ++r;\n                o = 2;\n            }\n     \
    \       if (d == 3) {\n                c -= 2;\n                o = 1;\n     \
    \       }\n        } else if (o == 1) {\n            if (d == 0)\n           \
    \     --r;\n            if (d == 2)\n                ++r;\n            if (d ==\
    \ 1) {\n                c += 2;\n                o = 0;\n            }\n     \
    \       if (d == 3) {\n                --c;\n                o = 0;\n        \
    \    }\n        } else {\n            if (d == 1)\n                ++c;\n    \
    \        if (d == 3)\n                --c;\n            if (d == 0) {\n      \
    \          --r;\n                o = 0;\n            }\n            if (d == 2)\
    \ {\n                r += 2;\n                o = 0;\n            }\n        }\n\
    \        return a;\n    };\n    auto floor = [&](int r, int c) { return r >= 0\
    \ && c >= 0 && r < m.h && c < m.w && field[r][c] == '.'; };\n    auto key = [&](Pose\
    \ a) { return 3 * static_cast<std::size_t>(a.r * m.w + a.c) + a.o; };\n    std::vector<signed\
    \ char> par(3 * static_cast<std::size_t>(m.h * m.w), -1);\n    Pose a{start.r,\
    \ start.c, 0};\n    std::vector<Pose> q{a};\n    par[key(a)] = 4;\n    for (std::size_t\
    \ k = 0; k < q.size(); ++k) {\n        a = q[k];\n        if (!a.o && Cell{a.r,\
    \ a.c} == goal) {\n            std::string s;\n            for (int d = par[key(a)];\
    \ d != 4; d = par[key(a)]) {\n                s.push_back(\"URDL\"[d]);\n    \
    \            a = roll(a, d ^ 2);\n            }\n            std::reverse(s.begin(),\
    \ s.end());\n            return s;\n        }\n        for (int d = 0; d < 4;\
    \ ++d) {\n            Pose n = roll(a, d);\n            if (!floor(n.r, n.c) ||\
    \ (n.o == 1 && !floor(n.r, n.c + 1)) ||\n                (n.o == 2 && !floor(n.r\
    \ + 1, n.c)) || par[key(n)] >= 0)\n                continue;\n            par[key(n)]\
    \ = static_cast<signed char>(d);\n            q.push_back(n);\n        }\n   \
    \ }\n    return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RollingBlockRoute.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RollingBlockRoute.hpp
layout: document
title: "1\xD71\xD72 \u76F4\u65B9\u4F53\u306E\u8EE2\u304C\u308A\u306B\u3088\u308B\u59FF\
  \u52E2\u4ED8\u304D\u683C\u5B50\u6700\u77ED\u8DEF"
---

穴のある盤面で $1\times1\times2$ の直方体を一面ずつ上下左右に転がす。始点で立った状態から、終点で立つまでの最短手順を求める。

## API

`rolling_block_route(field,start,goal)`（名前空間 `eez::daily::board`）

`optional<string>` に最短の `URDL`。`#` は穴、`.` は床。横たわるときは両セルが床である必要がある。橋・スイッチ・脆い床は対象外。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RollingBlockRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=rolling_block_route({"...."},{0,0},{0,3});
    assert(v && *v=="RR");
}
~~~
{% endraw %}

## 判定の根拠

姿勢は直立・水平方向に寝る・垂直方向に寝るの三つ。占有領域の左上と姿勢で状態が決まり、転がしは四方向それぞれで一意。占有セルが床である遷移だけ幅優先探索する。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
