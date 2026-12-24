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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastDryCrossing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDryCrossing.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDryCrossing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastDryCrossing.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <numeric>\nnamespace eez::daily::board\
    \ {\nstruct DryCrossing {\n    std::size_t prefix;\n    std::vector<Cell> path;\n\
    };\n// Initially dry. Flood (possibly repeated) cells; last prefix allowing top-to-bottom\
    \ travel.\ninline DryCrossing last_dry_crossing(int h, int w, const std::vector<Cell>\
    \ &flood) {\n    if (h <= 0 || w <= 0 || std::int64_t(h) * w > INT32_MAX - 2)\n\
    \        throw std::invalid_argument(\"invalid crossing bounds\");\n    int n\
    \ = h * w, s = n, t = n + 1;\n    std::vector<bool> dry(n, true), first(flood.size());\n\
    \    for (std::size_t k = 0; k < flood.size(); ++k) {\n        auto c = flood[k];\n\
    \        if (c.r < 0 || c.c < 0 || c.r >= h || c.c >= w)\n            throw std::out_of_range(\"\
    flood coordinate\");\n        int u = c.r * w + c.c;\n        first[k] = dry[u];\n\
    \        dry[u] = false;\n    }\n    std::vector<int> par(n + 2), sz(n + 2, 1);\n\
    \    std::iota(par.begin(), par.end(), 0);\n    auto root = [&](int i) {\n   \
    \     while (par[i] != i) {\n            par[i] = par[par[i]];\n            i\
    \ = par[i];\n        }\n        return i;\n    };\n    auto join = [&](int a,\
    \ int b) {\n        a = root(a);\n        b = root(b);\n        if (a == b)\n\
    \            return;\n        if (sz[a] < sz[b])\n            std::swap(a, b);\n\
    \        sz[a] += sz[b];\n        par[b] = a;\n    };\n    auto nbr = [&](int\
    \ u, auto f) {\n        int i = u / w, j = u % w;\n        for (int d = 0; d <\
    \ 4; ++d) {\n            int r = i + detail::dr[d], c = j + detail::dc[d];\n \
    \           if (r >= 0 && c >= 0 && r < h && c < w && dry[r * w + c])\n      \
    \          f(r * w + c);\n        }\n    };\n    auto add = [&](int u) {\n   \
    \     if (u < w)\n            join(u, s);\n        if (u >= n - w)\n         \
    \   join(u, t);\n        nbr(u, [&](int v) { join(u, v); });\n    };\n    for\
    \ (int i = 0; i < n; ++i)\n        if (dry[i])\n            add(i);\n    std::size_t\
    \ day = flood.size();\n    while (root(s) != root(t)) {\n        if (!day)\n \
    \           throw std::logic_error(\"empty flood should be passable\");\n    \
    \    --day;\n        if (first[day]) {\n            auto c = flood[day];\n   \
    \         int u = c.r * w + c.c;\n            dry[u] = true;\n            add(u);\n\
    \        }\n    }\n    std::vector<int> prev(n, -1), q;\n    for (int j = 0; j\
    \ < w; ++j)\n        if (dry[j]) {\n            prev[j] = j;\n            q.push_back(j);\n\
    \        }\n    int last = -1;\n    for (std::size_t k = 0; k < q.size(); ++k)\
    \ {\n        auto u = q[k];\n        if (u >= n - w) {\n            last = u;\n\
    \            break;\n        }\n        nbr(u, [&](int v) {\n            if (prev[v]\
    \ < 0) {\n                prev[v] = u;\n                q.push_back(v);\n    \
    \        }\n        });\n    }\n    DryCrossing out{day, {}};\n    for (int x\
    \ = last;; x = prev[x]) {\n        out.path.push_back({x / w, x % w});\n     \
    \   if (x == prev[x])\n            break;\n    }\n    std::reverse(out.path.begin(),\
    \ out.path.end());\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LastDryCrossing.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastDryCrossing.hpp
layout: document
title: "\u6D78\u6C34\u5F8C\u3082\u4E0A\u4E0B\u3092\u6E21\u308C\u308B\u6700\u5F8C\u306E\
  \u6642\u70B9\u3092\u6C42\u3081\u308B"
---

最初はすべて陸の長方形と、順番に浸水するセルが与えられる。上から下へ四近傍で渡れる最後の操作接頭辞と、その時点での渡り方を求める。

## API

`last_dry_crossing(h,w,flood)`（名前空間 `eez::daily::board`）

`DryCrossing{prefix,path}`。`prefix` は適用した操作の個数。重複して同じ座標に浸水が指定されてもよい。双方の辺は正、盤外操作は不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LastDryCrossing.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=last_dry_crossing(2,2,{{0,0},{0,1}});
    assert(v.prefix==1 && v.path.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

全操作後の乾いたセルを用意し、逆順に浸水を取り消す。各座標の最初の浸水を取り消したときだけ乾かせばよい。上端・下端の仮想頂点を結べる最初の逆向き状態が求める最後の前向き時点。そこから乾いたセルで BFS を行い、実際の道を復元する。

## 計算量と契約

$N=HW$、操作数 $K$。時間 $O((N+K)\alpha(N))$、空間 $O(N+K)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
