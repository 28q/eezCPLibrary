---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoIsolatedRowFlipPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoIsolatedRowFlipPlan.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoIsolatedRowFlipPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoIsolatedRowFlipPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\nstruct IsolateRowPlan {\n    std::uint64_t cost;\n    std::vector<int> rows;\n\
    };\n// Every original cell needs at least one orthogonal neighbour of the same\
    \ final bit.\ninline std::optional<IsolateRowPlan> no_isolated_row_flip_plan(const\
    \ Bits &p,\n                                                               const\
    \ std::vector<std::uint32_t> &price = {}) {\n    auto [h, w] = detail::bits(p);\n\
    \    if (!price.empty() && price.size() != static_cast<std::size_t>(h))\n    \
    \    throw std::invalid_argument(\"row prices shape\");\n    if (!h || !w)\n \
    \       return IsolateRowPlan{0, {}};\n    auto val = [&](int i) -> std::uint64_t\
    \ { return price.empty() ? 1 : price[i]; };\n    auto ok = [&](int i, int prev,\
    \ int cur, int next) {\n        for (int j = 0; j < w; ++j) {\n            if\
    \ ((j && p[i][j] == p[i][j - 1]) || (j + 1 < w && p[i][j] == p[i][j + 1]))\n \
    \               continue;\n            if (i && int(p[i][j] != p[i - 1][j]) ==\
    \ (cur ^ prev))\n                continue;\n            if (i + 1 < h && int(p[i][j]\
    \ != p[i + 1][j]) == (cur ^ next))\n                continue;\n            return\
    \ false;\n        }\n        return true;\n    };\n    using U = std::uint64_t;\n\
    \    constexpr U inf = UINT64_MAX;\n    std::array<U, 4> d = {0, val(0), inf,\
    \ inf};\n    std::vector<std::array<int, 4>> par(h);\n    for (int i = 0; i +\
    \ 1 < h; ++i) {\n        std::array<U, 4> e = {inf, inf, inf, inf};\n        for\
    \ (int s = 0; s < 4; ++s)\n            if (d[s] != inf)\n                for (int\
    \ b : {0, 1})\n                    if (ok(i, s / 2, s % 2, b)) {\n           \
    \             int t = 2 * (s % 2) + b;\n                        auto cost = d[s]\
    \ + (b ? val(i + 1) : 0);\n                        if (cost < e[t]) {\n      \
    \                      e[t] = cost;\n                            par[i + 1][t]\
    \ = s;\n                        }\n                    }\n        d = e;\n   \
    \ }\n    int s = -1;\n    U best = inf;\n    for (int a = 0; a < 4; ++a)\n   \
    \     if (d[a] < best && ok(h - 1, a / 2, a % 2, 0)) {\n            s = a;\n \
    \           best = d[a];\n        }\n    if (s < 0)\n        return {};\n    IsolateRowPlan\
    \ out{best, {}};\n    for (int i = h - 1; i >= 0; --i) {\n        if (s % 2)\n\
    \            out.rows.push_back(i);\n        if (i)\n            s = par[i][s];\n\
    \    }\n    std::reverse(out.rows.begin(), out.rows.end());\n    return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoIsolatedRowFlipPlan.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoIsolatedRowFlipPlan.hpp
layout: document
title: "\u5B64\u7ACB\u30BB\u30EB\u304C\u306A\u3044\u3088\u3046\u306B\u884C\u3092\u53CD\
  \u8EE2\u3059\u308B"
---

二値盤面と行別の反転費用に対し、どのセルにも上下左右のどこかに同じ値のセルが隣接するように、行全体を反転する最小費用を求める。

## API

`no_isolated_row_flip_plan(p,price={})`（名前空間 `eez::daily::board`）

`optional<IsolateRowPlan>`。`rows` に選ぶ行、`cost` に費用。費用省略時は各行一手として最小回数を返す。正方形でなくてもよい。空盤面は零、隣がない単一セルは不能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoIsolatedRowFlipPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=no_isolated_row_flip_plan({"0","1"},{9,2});
    assert(p && p->cost==2 && p->rows[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

行 $i$ の条件は元盤面と $i-1,i,i+1$ の反転有無だけで定まる。上から反転を決め、次の行を追加する瞬間に現在行の全セルを検査する。直前二行の反転有無を状態にした四状態の DP で、すべての合法な選択の最小を取る。

## 計算量と契約

時間 $O(HW)$、追加空間 $O(H)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
