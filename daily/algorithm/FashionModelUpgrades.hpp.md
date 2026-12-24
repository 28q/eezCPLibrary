---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_10.cpp
    title: tests/sequence_grid_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FashionModelUpgrades.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FashionModelUpgrades.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FashionModelUpgrades.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FashionModelUpgrades.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/BipartiteMatching.hpp\"\
    \nnamespace eez::daily::board {\nstruct FashionEdit {\n    Cell cell;\n    char\
    \ model;\n};\nstruct FashionPlan {\n    int score;\n    std::vector<FashionEdit>\
    \ edits;\n    Bits board;\n};\ninline std::optional<FashionPlan> fashion_model_upgrades(const\
    \ Bits &g) {\n    auto [n, w] = detail::shape(g);\n    if (n != w)\n        throw\
    \ std::invalid_argument(\"square board required\");\n    if (!n)\n        return\
    \ FashionPlan{0, {}, g};\n    std::vector<bool> row(n), col(n), rise(2 * n - 1),\
    \ fall(2 * n - 1);\n    Bits out = g;\n    auto add = [](char &x, char piece)\
    \ {\n        if (x == '.')\n            x = piece;\n        else if (x != piece)\n\
    \            x = 'o';\n    };\n    for (int i = 0; i < n; ++i)\n        for (int\
    \ j = 0; j < n; ++j) {\n            char c = g[i][j];\n            if (c != '.'\
    \ && c != 'x' && c != '+' && c != 'o')\n                throw std::invalid_argument(\"\
    invalid model\");\n            if (c == 'x' || c == 'o') {\n                if\
    \ (row[i] || col[j])\n                    return std::nullopt;\n             \
    \   row[i] = col[j] = true;\n            }\n            if (c == '+' || c == 'o')\
    \ {\n                if (rise[i + j] || fall[i - j + n - 1])\n               \
    \     return std::nullopt;\n                rise[i + j] = fall[i - j + n - 1]\
    \ = true;\n            }\n        }\n    int c = 0;\n    std::vector<Cell> cells;\n\
    \    std::vector<std::pair<int, int>> edges;\n    for (int i = 0; i < n; ++i)\
    \ {\n        if (!row[i]) {\n            while (col[c])\n                ++c;\n\
    \            add(out[i][c++], 'x');\n        }\n        for (int j = 0; j < n;\
    \ ++j)\n            if (!rise[i + j] && !fall[i - j + n - 1]) {\n            \
    \    edges.emplace_back(i + j, i - j + n - 1);\n                cells.push_back({i,\
    \ j});\n            }\n    }\n    auto matching = eez::daily::bipartite_matching(2\
    \ * n - 1, 2 * n - 1, edges);\n    for (int id : matching.edge_ids) {\n      \
    \  auto [i, j] = cells[id];\n        add(out[i][j], '+');\n    }\n    FashionPlan\
    \ p{0, {}, out};\n    for (int i = 0; i < n; ++i)\n        for (int j = 0; j <\
    \ n; ++j) {\n            p.score += (out[i][j] == 'o' ? 2 : out[i][j] != '.');\n\
    \            if (g[i][j] != out[i][j])\n                p.edits.push_back({{i,\
    \ j}, out[i][j]});\n        }\n    return p;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/FashionModelUpgrades.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FashionModelUpgrades.hpp
layout: document
title: "\u521D\u671F\u30E2\u30C7\u30EB\u3092\u4FDD\u3063\u305F\u307E\u307E\u884C\u30FB\
  \u5217\u30FB\u5BFE\u89D2\u7DDA\u306E\u5F97\u70B9\u3092\u6700\u5927\u5316"
---

正方形の各マスにルーク型 `x`、ビショップ型 `+`、両用型 `o` を置く。初期能力を消さず攻撃範囲が衝突しないように追加・昇格し、能力の総数を最大化する。

## API

`fashion_model_upgrades(P)`（名前空間 `eez::daily::board`）

`.` は空き。`o` は2点、他の二種は1点。`board` は完成盤、`edits` は変更マスと最終種、`score` は最大得点。初期盤が既に衝突するなら `nullopt`。変更マス数の最小化はしない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FashionModelUpgrades.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=fashion_model_upgrades({"..",".."}); assert(p && p->score==4);
}
~~~
{% endraw %}

## 判定の根拠

ルーク能力とビショップ能力は同じマスに重ねられるため独立に最大化できる。未使用の行・列は任意に組み、未使用の二種類の対角線は実在する交点を辺とする最大二部マッチングで組む。

## 計算量と契約

辺長 $N$ として時間 $O(N^2\sqrt N)$、領域 $O(N^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
