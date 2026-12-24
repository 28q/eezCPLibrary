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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BreachBudgetGridRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreachBudgetGridRoute.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreachBudgetGridRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BreachBudgetGridRoute.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ BreachRoute {\n    std::vector<Cell> path, removed;\n};\n// Shortest four-neighbour\
    \ route after permanently removing up to k wall cells. Endpoints initially open.\n\
    inline std::optional<BreachRoute> breach_budget_grid_route(const Bits &p, Cell\
    \ s, Cell t, int k) {\n    auto [h, w] = detail::bits(p);\n    auto in = [&](Cell\
    \ c) { return c.r >= 0 && c.c >= 0 && c.r < h && c.c < w; };\n    if (k < 0 ||\
    \ !in(s) || !in(t) || p[s.r][s.c] != '0' || p[t.r][t.c] != '0')\n        throw\
    \ std::invalid_argument(\"wall budget or endpoints\");\n    k = std::min(k, h\
    \ * w);\n    struct Node {\n        Cell x;\n        int left;\n        std::size_t\
    \ par;\n    };\n    std::vector<Node> q{{s, k, 0}};\n    std::vector<int> best(h\
    \ * w, -1);\n    best[s.r * w + s.c] = k;\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) {\n        auto u = q[i];\n        if (u.x == t) {\n            BreachRoute\
    \ out;\n            for (std::size_t z = i;; z = q[z].par) {\n               \
    \ auto c = q[z].x;\n                out.path.push_back(c);\n                if\
    \ (p[c.r][c.c] == '1')\n                    out.removed.push_back(c);\n      \
    \          if (!z)\n                    break;\n            }\n            std::reverse(out.path.begin(),\
    \ out.path.end());\n            std::reverse(out.removed.begin(), out.removed.end());\n\
    \            return out;\n        }\n        for (int d = 0; d < 4; ++d) {\n \
    \           Cell v{u.x.r + detail::dr[d], u.x.c + detail::dc[d]};\n          \
    \  if (!in(v))\n                continue;\n            int r = u.left - (p[v.r][v.c]\
    \ - '0'), id = v.r * w + v.c;\n            if (r <= best[id])\n              \
    \  continue;\n            best[id] = r;\n            q.push_back({v, r, i});\n\
    \        }\n    }\n    return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BreachBudgetGridRoute.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BreachBudgetGridRoute.hpp
layout: document
title: "\u58C1\u306E\u64A4\u53BB\u4E0A\u9650\u4ED8\u304D\u3067\u6700\u77ED\u8DEF\u3092\
  \u6C42\u3081\u308B"
---

上下左右に進む二値盤面で、壁を高々 $K$ セル撤去してよい。二つの床セル間の最少歩数と撤去すべき壁を求める。

## API

`breach_budget_grid_route(p,s,t,k)`（名前空間 `eez::daily::board`）

`0` が床、`1` が壁。`optional<BreachRoute>` の `path,removed` は最短経路と撤去位置。始終点は床でなければならない。撤去回数ではなく歩数を最小化する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BreachBudgetGridRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=breach_budget_grid_route({"010"},{0,0},{0,2},1);
    assert(v && v->removed.size()==1 && v->path.size()==3);
}
~~~
{% endraw %}

## 判定の根拠

撤去後の最短経路は単純にできるので、壁セルへの進入ごとに予算を一減らすモデルで最短歩数は変わらない。幅優先探索で同じセルに同じか多くの残予算で、同じか短い距離で着いた状態は後着状態を支配する。

## 計算量と契約

$N=HW$。予算正なら最悪時間・空間 $O(N\min(K,N))$、予算零なら $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
