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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalMirrorRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalMirrorRepair.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalMirrorRepair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalMirrorRepair.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\n#include <deque>\n\
    namespace eez::daily::board {\nstruct MirrorRepair {\n    std::vector<Cell> changed,\
    \ vertices;\n};\ninline std::optional<MirrorRepair> diagonal_mirror_repair(const\
    \ Bits &g, Cell a, Cell b) {\n    auto [h, w] = detail::shape(g);\n    for (auto\
    \ &row : g)\n        for (char c : row)\n            if (c != '/' && c != '\\\\\
    ')\n                throw std::invalid_argument(\"bad mirror\");\n    if ((std::int64_t(h)\
    \ + 1) * (w + 1) > std::numeric_limits<int>::max() - 1)\n        throw std::length_error(\"\
    vertex grid\");\n    auto id = [&](Cell x) {\n        if (x.r < 0 || x.r > h ||\
    \ x.c < 0 || x.c > w)\n            throw std::invalid_argument(\"outside corner\"\
    );\n        return x.r * (w + 1) + x.c;\n    };\n    int st = id(a), dest = id(b),\
    \ n = (h + 1) * (w + 1);\n    std::vector<int> d(n, std::numeric_limits<int>::max()),\
    \ par(n, -1);\n    std::deque<std::pair<int, int>> q{{0, st}};\n    d[st] = 0;\n\
    \    while (!q.empty()) {\n        auto [cost, u] = q.front();\n        q.pop_front();\n\
    \        if (d[u] != cost)\n            continue;\n        int r = u / (w + 1),\
    \ c = u % (w + 1);\n        for (int i : {-1, 1})\n            for (int j : {-1,\
    \ 1}) {\n                int v = r + i, t = c + j;\n                if (v < 0\
    \ || t < 0 || v > h || t > w)\n                    continue;\n               \
    \ int to = v * (w + 1) + t;\n                int flip = g[std::min(r, v)][std::min(c,\
    \ t)] != (i == j ? '\\\\' : '/');\n                if (cost + flip < d[to]) {\n\
    \                    d[to] = cost + flip;\n                    par[to] = u;\n\
    \                    if (flip)\n                        q.push_back({d[to], to});\n\
    \                    else\n                        q.push_front({d[to], to});\n\
    \                }\n            }\n    }\n    if (d[dest] == std::numeric_limits<int>::max())\n\
    \        return std::nullopt;\n    MirrorRepair out;\n    for (int v = dest; v\
    \ >= 0; v = par[v]) {\n        out.vertices.push_back({v / (w + 1), v % (w + 1)});\n\
    \        if (par[v] >= 0 && d[v] > d[par[v]])\n            out.changed.push_back(\n\
    \                {std::min(v / (w + 1), par[v] / (w + 1)), std::min(v % (w + 1),\
    \ par[v] % (w + 1))});\n    }\n    std::reverse(out.vertices.begin(), out.vertices.end());\n\
    \    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiagonalMirrorRepair.hpp
  requiredBy:
  - tests/sequence_grid_09.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiagonalMirrorRepair.hpp
layout: document
title: "\u659C\u7DDA\u3092\u6700\u5C11\u679A\u6570\u3060\u3051\u5165\u308C\u66FF\u3048\
  \u3066\u683C\u5B50\u9802\u70B9\u3092\u63A5\u7D9A"
---

各セルに `/` または逆スラッシュの一本の斜線がある。指定した二つの格子頂点を斜線伝いにつなぐために、最少何枚を反転すべきか求める。

## API

`diagonal_mirror_repair(P,start,goal)`（名前空間 `eez::daily::board`）

座標はマスではなく $0\ldots H,0\ldots W$ の頂点。`changed` は変更するセル、`vertices` は変更後に通れる頂点列。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiagonalMirrorRepair.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=diagonal_mirror_repair({"/"},{0,0},{1,1}); assert(r && r->changed.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

四隅間の斜辺を、現状と同じなら0、変更が必要なら1とする。斜め移動は頂点の市松色を保ち、同じセルの二つの斜辺は違う色なので、復元路に矛盾する斜線はない。

## 計算量と契約

0–1 BFS の時間・領域は $O((H+1)(W+1))$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
