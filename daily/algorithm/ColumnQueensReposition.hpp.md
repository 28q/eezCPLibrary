---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_06.cpp
    title: tests/sequence_grid_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnQueensReposition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnQueensReposition.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnQueensReposition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnQueensReposition.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ QueenReposition {\n    std::uint64_t cost;\n    std::vector<int> row;\n};\n\
    // One queen per column, can move vertically to any permitted cell, cost once\
    \ if row changes. N<=13.\ninline std::optional<QueenReposition> column_queens_reposition(const\
    \ std::vector<int> &initial,\n                                               \
    \                const Bits &allowed,\n                                      \
    \                         const std::vector<std::uint32_t> &costs = {}) {\n  \
    \  auto [h, n] = detail::bits(allowed);\n    if (n != h || n > 13 || initial.size()\
    \ != static_cast<std::size_t>(n) ||\n        (!costs.empty() && costs.size() !=\
    \ initial.size()))\n        throw std::invalid_argument(\"queens board contract\"\
    );\n    for (int v : initial)\n        if (v < 0 || v >= n)\n            throw\
    \ std::invalid_argument(\"original queen row\");\n    std::vector<int> path(n);\n\
    \    std::optional<QueenReposition> best;\n    auto dfs = [&](auto &&self, int\
    \ c, unsigned rows, unsigned d1, unsigned d2, std::uint64_t cost) -> void {\n\
    \        if (best && cost >= best->cost)\n            return;\n        if (c ==\
    \ n) {\n            best = QueenReposition{cost, path};\n            return;\n\
    \        }\n        for (int r = 0; r < n; ++r) {\n            if (allowed[r][c]\
    \ != '1')\n                continue;\n            unsigned u = 1U << r, a = 1U\
    \ << (c + r), b = 1U << (c + n - 1 - r);\n            if ((rows & u) || (d1 &\
    \ a) || (d2 & b))\n                continue;\n            path[c] = r;\n     \
    \       self(self, c + 1, rows | u, d1 | a, d2 | b,\n                 cost + (r\
    \ == initial[c] ? 0ULL : (costs.empty() ? 1ULL : costs[c])));\n        }\n   \
    \ };\n    dfs(dfs, 0, 0, 0, 0, 0);\n    return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColumnQueensReposition.hpp
  requiredBy:
  - tests/sequence_grid_06.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColumnQueensReposition.hpp
layout: document
title: "\u5217\u3092\u5909\u3048\u305A\u306B\u30AF\u30A4\u30FC\u30F3\u306E\u885D\u7A81\
  \u3092\u89E3\u6D88\u3059\u308B"
---

各列にクイーン一個の初期位置、配置可能セル、列ごとの変更費用に対し、同じ列内で移動して行・斜線に衝突のない配置にする最小費用を求める。

## API

`column_queens_reposition(initial,allowed,costs={})`（名前空間 `eez::daily::board`）

$N\le13$ の正方形専用。`1` は配置可能。`QueenReposition{cost,row}` の `row[c]` が列 `c` の所在。元の位置から変更するごとに列費用（省略時は一）を一度払う。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnQueensReposition.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=column_queens_reposition({1,3,0,2},{"1111","1111","1111","1111"});
    assert(p && p->cost==0);
}
~~~
{% endraw %}

## 判定の根拠

列順に駒の行を決め、使用済み行・二方向の斜線をビットマスクに記録する。衝突しない候補をすべて調べ、非負費用の途中値が既知の最適候補以上ならその枝を捨ててよい。

## 計算量と契約

最悪時間 $O(N\cdot N!)$、出力を除く空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
