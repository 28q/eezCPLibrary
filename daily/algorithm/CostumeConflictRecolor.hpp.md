---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CostumeConflictRecolor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CostumeConflictRecolor.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CostumeConflictRecolor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CostumeConflictRecolor.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/BipartiteMatching.hpp\"\
    \nnamespace eez::daily::board {\nstruct CostumeEdit {\n    Cell cell;\n    std::int64_t\
    \ new_value;\n};\n// Change minimum cells to fresh arbitrary integer labels so\
    \ every row AND every column has distinct labels.\ninline std::vector<CostumeEdit>\
    \ costume_conflict_recolor(const Matrix &p) {\n    auto [h, w] = detail::shape(p);\n\
    \    std::map<std::int32_t, std::vector<Cell>> items;\n    for (int i = 0; i <\
    \ h; ++i)\n        for (int j = 0; j < w; ++j)\n            items[p[i][j]].push_back({i,\
    \ j});\n    std::vector<CostumeEdit> out;\n    for (auto const &[value, list]\
    \ : items) {\n        (void)value;\n        std::vector<int> row, col;\n     \
    \   for (auto c : list) {\n            row.push_back(c.r);\n            col.push_back(c.c);\n\
    \        }\n        auto unique = [](auto &v) {\n            std::sort(v.begin(),\
    \ v.end());\n            v.erase(std::unique(v.begin(), v.end()), v.end());\n\
    \        };\n        unique(row);\n        unique(col);\n        std::vector<std::pair<int,\
    \ int>> edge;\n        for (auto c : list)\n            edge.emplace_back(static_cast<int>(std::lower_bound(row.begin(),\
    \ row.end(), c.r) - row.begin()),\n                              static_cast<int>(std::lower_bound(col.begin(),\
    \ col.end(), c.c) - col.begin()));\n        auto m =\n            eez::daily::bipartite_matching(static_cast<int>(row.size()),\
    \ static_cast<int>(col.size()), edge);\n        std::vector<bool> keep(list.size());\n\
    \        for (int id : m.edge_ids)\n            keep[id] = true;\n        for\
    \ (std::size_t i = 0; i < list.size(); ++i)\n            if (!keep[i])\n     \
    \           out.push_back({list[i], std::int64_t(INT32_MAX) + 1 + static_cast<std::int64_t>(out.size())});\n\
    \    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/CostumeConflictRecolor.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CostumeConflictRecolor.hpp
layout: document
title: "\u5404\u884C\u30FB\u5404\u5217\u306B\u91CD\u8907\u5024\u3092\u542B\u307E\u306A\
  \u3044\u884C\u5217\u3078\u306E\u6700\u5C11\u5909\u66F4"
---

整数色の行列に対し、セルを任意の新色へ変更し、各行・各列が同色を二度含まないようにする最少変更数を求める。

## API

`costume_conflict_recolor(p)`（名前空間 `eez::daily::board`）

`vector<CostumeEdit>` の `{cell,new_value}` が最適変更。新色には元の 32 bit ラベルと衝突しない相異なる 64 bit 値を使用する。使用可能色数を制限する問題ではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CostumeConflictRecolor.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=costume_conflict_recolor({{5,5},{5,5}});
    assert(p.size()==2 && p[0].new_value>INT32_MAX);
}
~~~
{% endraw %}

## 判定の根拠

各元色について残してよい位置は、行と列を頂点とする二部グラフのマッチングになる。同じ色の最大マッチングを残した数が上限で、他のセルには全て別の新色を使えば各色の上限を同時に達成できる。

## 計算量と契約

$N=HW\ge2$ として、時間 $O(N\log N+N\sqrt{H+W})$、空間 $O(N)$。各色の未使用の行列番号は圧縮する。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
