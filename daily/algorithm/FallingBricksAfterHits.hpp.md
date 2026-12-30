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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBricksAfterHits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBricksAfterHits.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBricksAfterHits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBricksAfterHits.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <numeric>\nnamespace eez::daily::board\
    \ {\nstruct BrickHitResult {\n    std::vector<int> fell;\n    Bits final;\n};\n\
    // Only bricks attached to the top edge through 4-neighbours stay. Initial grid\
    \ must already be stable.\ninline BrickHitResult falling_bricks_after_hits(const\
    \ Bits &p, const std::vector<Cell> &hits) {\n    auto [h, w] = detail::bits(p);\n\
    \    int N = h * w, roof = N;\n    Bits v = p;\n    std::vector<bool> restore;\n\
    \    restore.reserve(hits.size());\n    for (auto c : hits) {\n        if (c.r\
    \ < 0 || c.c < 0 || c.r >= h || c.c >= w)\n            throw std::invalid_argument(\"\
    hit outside grid\");\n        restore.push_back(v[c.r][c.c] == '1');\n       \
    \ v[c.r][c.c] = '0';\n    }\n    std::vector<int> par(N + 1), sz(N + 1, 1);\n\
    \    std::iota(par.begin(), par.end(), 0);\n    auto root = [&](int x) {\n   \
    \     while (x != par[x]) {\n            par[x] = par[par[x]];\n            x\
    \ = par[x];\n        }\n        return x;\n    };\n    auto join = [&](int x,\
    \ int y) {\n        x = root(x);\n        y = root(y);\n        if (x == y)\n\
    \            return;\n        if (sz[x] < sz[y])\n            std::swap(x, y);\n\
    \        par[y] = x;\n        sz[x] += sz[y];\n    };\n    auto add = [&](int\
    \ i, int j) {\n        int k = i * w + j;\n        if (!i)\n            join(k,\
    \ roof);\n        for (int d = 0; d < 4; ++d) {\n            int y = i + detail::dr[d],\
    \ x = j + detail::dc[d];\n            if (y >= 0 && x >= 0 && y < h && x < w &&\
    \ v[y][x] == '1')\n                join(k, y * w + x);\n        }\n    };\n  \
    \  for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j)\n        \
    \    if (v[i][j] == '1')\n                add(i, j);\n    BrickHitResult out{std::vector<int>(hits.size()),\
    \ v};\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j)\n\
    \            if (v[i][j] == '1' && root(i * w + j) != root(roof))\n          \
    \      out.final[i][j] = '0';\n    for (std::size_t z = hits.size(); z-- > 0;)\n\
    \        if (restore[z]) {\n            auto c = hits[z];\n            int before\
    \ = sz[root(roof)];\n            v[c.r][c.c] = '1';\n            add(c.r, c.c);\n\
    \            int gain = sz[root(roof)] - before;\n            out.fell[z] = std::max(0,\
    \ gain - 1);\n        }\n    for (int i = 0; i < h; ++i)\n        for (int j =\
    \ 0; j < w; ++j)\n            if (v[i][j] == '1' && root(i * w + j) != root(roof))\n\
    \                throw std::invalid_argument(\"initial board has unsupported bricks\"\
    );\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FallingBricksAfterHits.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FallingBricksAfterHits.hpp
layout: document
title: "\u30BB\u30EB\u524A\u9664\u30AF\u30A8\u30EA\u306B\u3088\u308B\u4E0A\u8FBA\u304B\
  \u3089\u306E\u975E\u9023\u7D50\u5316\u30BB\u30EB\u6570"
---

天井（最上段）と上下左右でつながったレンガだけが保持される。安定な初期盤面と打撃位置の列に対し、各打撃で直接取り除いたレンガ以外に何個落ちるか、最後に何が残るかを求める。

## API

`falling_bricks_after_hits(p,hits)`（名前空間 `eez::daily::board`）

`BrickHitResult{fell,final}`。レンガは `1`。すでにないレンガを打っても零個。重複打撃はそのまま渡せる。初期盤面に浮いたレンガ、盤外座標は `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingBricksAfterHits.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=falling_bricks_after_hits({"10","11"},{{0,0}});
    assert(r.fell[0]==2);
}
~~~
{% endraw %}

## 判定の根拠

全指定セルを先に消し、打撃を逆順に正のセルの追加に直す。天井につながる成分の大きさが増えたとき、追加したセル以外の増分が前向きの落下数。逆順でまだ浮いているセルは、前向きには既に落ちたセルに対応し、天井成分に入るまで数えない。

## 計算量と契約

打撃数 $K$、セル数 $N=HW$ として時間 $O((N+K)\alpha(N))$、空間 $O(N+K)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
