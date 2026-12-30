---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/assignment_sensitivity.cpp
    title: tests/assignment_sensitivity.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-assignment.test.cpp
    title: verify/verify-yosupo-graph/yosupo-assignment.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/AssignmentSensitivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/AssignmentSensitivity.hpp
  bundledCode: "#line 2 \"fast/optimization/AssignmentSensitivity.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/AssignmentSensitivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// A rectangular assignment covers every row with distinct columns.\n// Sensitivity\
    \ queries change just one entry of the original feasible instance.\nclass AssignmentSensitivity\
    \ {\npublic:\n    using Cost = __int128_t;\n    using Entry = std::optional<long\
    \ long>;\n    using Matrix = std::vector<std::vector<Entry>>;\n    using Matching\
    \ = std::vector<int>;\n\nprivate:\n    static constexpr Cost inf = Cost(1) <<\
    \ 120;\n    int rows, n;\n    Matrix cost;\n    Matching match, owner;\n    std::optional<Cost>\
    \ total;\n    struct Plan { Cost value; int next; };\n    std::vector<Plan> alternate;\n\
    \    std::vector<std::vector<Cost>> dist;\n    std::vector<Matching> hop;\n\n\
    \    // Zero-weight dummy rows form a square problem. Use Hungarian search\n \
    \   // over allowed edges only; a failed augmentation implies infeasibility.\n\
    \    Entry at(int i, int j) const { return i < rows ? cost[i][j] : Entry{0}; }\n\
    \    bool assign() {\n        std::vector<Cost> u(n+1), v(n+1), slack(n+1);\n\
    \        Matching mate(n+1), prev(n+1);\n        std::vector<unsigned char> seen(n+1);\n\
    \        for (int i = 1; i <= n; ++i) {\n            std::fill(slack.begin(),slack.end(),inf);\n\
    \            std::fill(seen.begin(),seen.end(),0);\n            mate[0] = i;\n\
    \            int j = 0;\n            do {\n                seen[j] = 1;\n    \
    \            const int a = mate[j];\n                Cost delta = inf;\n     \
    \           int b = 0;\n                for (int y = 1; y <= n; ++y) if (!seen[y])\
    \ {\n                    if (const auto edge = at(a-1,y-1)) {\n              \
    \          const Cost gap = Cost(*edge)-u[a]-v[y];\n                        if\
    \ (gap < slack[y]) {\n                            slack[y] = gap;\n          \
    \                  prev[y] = j;\n                        }\n                 \
    \   }\n                    if (slack[y] < delta) {\n                        delta\
    \ = slack[y];\n                        b = y;\n                    }\n       \
    \         }\n                if (!b) return false;\n                for (int y\
    \ = 0; y <= n; ++y) {\n                    if (seen[y]) { u[mate[y]] += delta;\
    \ v[y] -= delta; }\n                    else if (slack[y] != inf) slack[y] -=\
    \ delta;\n                }\n                j = b;\n            } while (mate[j]);\n\
    \            do {\n                const int h = prev[j];\n                mate[j]\
    \ = mate[h];\n                j = h;\n            } while (j);\n        }\n  \
    \      match.resize(n);\n        owner.resize(n);\n        total = 0;\n      \
    \  for (int j = 0; j < n; ++j) {\n            const int i = owner[j] = mate[j+1]-1;\n\
    \            match[i] = j;\n            *total += *at(i,j);\n        }\n     \
    \   return true;\n    }\n\n    void prepare() {\n        dist.assign(n,std::vector<Cost>(n,inf));\n\
    \        hop.assign(n,Matching(n,-1));\n        std::vector<Matching> count(n,Matching(n));\n\
    \        // Arc i->j means that i takes j's original column. Its length\n    \
    \    // is the change from i's original cost.\n        for (int i = 0; i < n;\
    \ ++i) for (int j = 0; j < n; ++j) {\n            if (auto x = at(i,match[j]))\
    \ {\n                dist[i][j] = Cost(*x) - *at(i,match[i]);\n              \
    \  hop[i][j] = j;\n                count[i][j] = i != j;\n            }\n    \
    \    }\n        // No negative exchange cycle exists. Minimizing the number of\
    \ arcs\n        // second makes a shortest path simple even with zero-cost cycles.\n\
    \        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) {\n         \
    \   if (dist[i][k] == inf || i == k) continue;\n            for (int j = 0; j\
    \ < n; ++j) if (dist[k][j] != inf) {\n                const Cost x = dist[i][k]+dist[k][j];\n\
    \                const auto c = std::int64_t(count[i][k])+count[k][j];\n     \
    \           if (x < dist[i][j] || (x == dist[i][j] && c < count[i][j])) {\n  \
    \                  dist[i][j] = x;\n                    // An improving (cost,\
    \ arc count) path has no detour\n                    // cycle and at most n-1\
    \ arcs.\n                    count[i][j] = static_cast<int>(c);\n            \
    \        hop[i][j] = hop[i][k];\n                }\n            }\n        }\n\
    \        alternate.assign(rows,{inf,-1});\n        for (int i = 0; i < rows; ++i)\
    \ for (int j = 0; j < n; ++j) if (i != j) {\n            auto x = include(i,match[j],cost[i][match[j]]);\n\
    \            if (x.value < alternate[i].value) alternate[i] = x;\n        }\n\
    \    }\n\n    void check(int i, int j) const {\n        if (i < 0 || i >= rows\
    \ || j < 0 || j >= n)\n            throw std::out_of_range(\"invalid assignment\
    \ edge\");\n    }\n    Plan include(int i, int j, Entry w) const {\n        if\
    \ (!total || !w) return {inf,-1};\n        const int h = owner[j];\n        if\
    \ (dist[h][i] == inf) return {inf,-1};\n        return {*total+Cost(*w)-*cost[i][match[i]]+dist[h][i],\
    \ h == i ? -1 : h};\n    }\n    Plan exclude(int i, int j) const {\n        if\
    \ (!total) return {inf,-1};\n        return j == match[i] ? alternate[i] : Plan{*total,-1};\n\
    \    }\n    Plan change(int i, int j, long long w) const {\n        const auto\
    \ yes = include(i,j,w);\n        const auto no = exclude(i,j);\n        return\
    \ yes.value < no.value ? yes : no;\n    }\n    static std::optional<Cost> value(Plan\
    \ p) {\n        if (p.value == inf) return std::nullopt;\n        return p.value;\n\
    \    }\n    std::optional<Matching> reconstruct(int i, Plan p) const {\n     \
    \   if (p.value == inf) return std::nullopt;\n        Matching result(match.begin(),match.begin()+rows);\n\
    \        if (p.next < 0) return result;\n        result[i] = match[p.next];\n\
    \        for (int j = p.next; j != i; j = hop[j][i])\n            if (j < rows)\
    \ result[j] = match[hop[j][i]];\n        return result;\n    }\n\npublic:\n  \
    \  explicit AssignmentSensitivity(const Matrix& costs) {\n        const auto limit\
    \ = std::size_t(std::numeric_limits<int>::max());\n        if (costs.size() >=\
    \ limit || (!costs.empty() && costs.front().size() >= limit))\n            throw\
    \ std::length_error(\"assignment dimensions too large\");\n        rows = static_cast<int>(costs.size());\n\
    \        n = rows ? static_cast<int>(costs.front().size()) : 0;\n        if (rows\
    \ > n) throw std::invalid_argument(\"more rows than columns\");\n        for (const\
    \ auto& row : costs)\n            if (row.size() != std::size_t(n)) throw std::invalid_argument(\"\
    ragged cost matrix\");\n        cost = costs;\n        if (assign()) prepare();\n\
    \    }\n\n    std::optional<Cost> optimum() const { return total; }\n    std::optional<Matching>\
    \ assignment() const {\n        if (!total) return std::nullopt;\n        return\
    \ Matching(match.begin(),match.begin()+rows);\n    }\n    std::optional<Cost>\
    \ force(int i, int j) const {\n        check(i,j);\n        return value(include(i,j,cost[i][j]));\n\
    \    }\n    std::optional<Cost> forbid(int i, int j) const {\n        check(i,j);\n\
    \        return value(exclude(i,j));\n    }\n    std::optional<Cost> replace(int\
    \ i, int j, long long w) const {\n        check(i,j);\n        return value(change(i,j,w));\n\
    \    }\n    std::optional<Matching> force_assignment(int i, int j) const {\n \
    \       check(i,j);\n        return reconstruct(i,include(i,j,cost[i][j]));\n\
    \    }\n    std::optional<Matching> forbid_assignment(int i, int j) const {\n\
    \        check(i,j);\n        return reconstruct(i,exclude(i,j));\n    }\n   \
    \ std::optional<Matching> replace_assignment(int i, int j, long long w) const\
    \ {\n        check(i,j);\n        return reconstruct(i,change(i,j,w));\n    }\n\
    };\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/AssignmentSensitivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/AssignmentSensitivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// A rectangular assignment covers every row with distinct columns.\n// Sensitivity\
    \ queries change just one entry of the original feasible instance.\nclass AssignmentSensitivity\
    \ {\npublic:\n    using Cost = __int128_t;\n    using Entry = std::optional<long\
    \ long>;\n    using Matrix = std::vector<std::vector<Entry>>;\n    using Matching\
    \ = std::vector<int>;\n\nprivate:\n    static constexpr Cost inf = Cost(1) <<\
    \ 120;\n    int rows, n;\n    Matrix cost;\n    Matching match, owner;\n    std::optional<Cost>\
    \ total;\n    struct Plan { Cost value; int next; };\n    std::vector<Plan> alternate;\n\
    \    std::vector<std::vector<Cost>> dist;\n    std::vector<Matching> hop;\n\n\
    \    // Zero-weight dummy rows form a square problem. Use Hungarian search\n \
    \   // over allowed edges only; a failed augmentation implies infeasibility.\n\
    \    Entry at(int i, int j) const { return i < rows ? cost[i][j] : Entry{0}; }\n\
    \    bool assign() {\n        std::vector<Cost> u(n+1), v(n+1), slack(n+1);\n\
    \        Matching mate(n+1), prev(n+1);\n        std::vector<unsigned char> seen(n+1);\n\
    \        for (int i = 1; i <= n; ++i) {\n            std::fill(slack.begin(),slack.end(),inf);\n\
    \            std::fill(seen.begin(),seen.end(),0);\n            mate[0] = i;\n\
    \            int j = 0;\n            do {\n                seen[j] = 1;\n    \
    \            const int a = mate[j];\n                Cost delta = inf;\n     \
    \           int b = 0;\n                for (int y = 1; y <= n; ++y) if (!seen[y])\
    \ {\n                    if (const auto edge = at(a-1,y-1)) {\n              \
    \          const Cost gap = Cost(*edge)-u[a]-v[y];\n                        if\
    \ (gap < slack[y]) {\n                            slack[y] = gap;\n          \
    \                  prev[y] = j;\n                        }\n                 \
    \   }\n                    if (slack[y] < delta) {\n                        delta\
    \ = slack[y];\n                        b = y;\n                    }\n       \
    \         }\n                if (!b) return false;\n                for (int y\
    \ = 0; y <= n; ++y) {\n                    if (seen[y]) { u[mate[y]] += delta;\
    \ v[y] -= delta; }\n                    else if (slack[y] != inf) slack[y] -=\
    \ delta;\n                }\n                j = b;\n            } while (mate[j]);\n\
    \            do {\n                const int h = prev[j];\n                mate[j]\
    \ = mate[h];\n                j = h;\n            } while (j);\n        }\n  \
    \      match.resize(n);\n        owner.resize(n);\n        total = 0;\n      \
    \  for (int j = 0; j < n; ++j) {\n            const int i = owner[j] = mate[j+1]-1;\n\
    \            match[i] = j;\n            *total += *at(i,j);\n        }\n     \
    \   return true;\n    }\n\n    void prepare() {\n        dist.assign(n,std::vector<Cost>(n,inf));\n\
    \        hop.assign(n,Matching(n,-1));\n        std::vector<Matching> count(n,Matching(n));\n\
    \        // Arc i->j means that i takes j's original column. Its length\n    \
    \    // is the change from i's original cost.\n        for (int i = 0; i < n;\
    \ ++i) for (int j = 0; j < n; ++j) {\n            if (auto x = at(i,match[j]))\
    \ {\n                dist[i][j] = Cost(*x) - *at(i,match[i]);\n              \
    \  hop[i][j] = j;\n                count[i][j] = i != j;\n            }\n    \
    \    }\n        // No negative exchange cycle exists. Minimizing the number of\
    \ arcs\n        // second makes a shortest path simple even with zero-cost cycles.\n\
    \        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) {\n         \
    \   if (dist[i][k] == inf || i == k) continue;\n            for (int j = 0; j\
    \ < n; ++j) if (dist[k][j] != inf) {\n                const Cost x = dist[i][k]+dist[k][j];\n\
    \                const auto c = std::int64_t(count[i][k])+count[k][j];\n     \
    \           if (x < dist[i][j] || (x == dist[i][j] && c < count[i][j])) {\n  \
    \                  dist[i][j] = x;\n                    // An improving (cost,\
    \ arc count) path has no detour\n                    // cycle and at most n-1\
    \ arcs.\n                    count[i][j] = static_cast<int>(c);\n            \
    \        hop[i][j] = hop[i][k];\n                }\n            }\n        }\n\
    \        alternate.assign(rows,{inf,-1});\n        for (int i = 0; i < rows; ++i)\
    \ for (int j = 0; j < n; ++j) if (i != j) {\n            auto x = include(i,match[j],cost[i][match[j]]);\n\
    \            if (x.value < alternate[i].value) alternate[i] = x;\n        }\n\
    \    }\n\n    void check(int i, int j) const {\n        if (i < 0 || i >= rows\
    \ || j < 0 || j >= n)\n            throw std::out_of_range(\"invalid assignment\
    \ edge\");\n    }\n    Plan include(int i, int j, Entry w) const {\n        if\
    \ (!total || !w) return {inf,-1};\n        const int h = owner[j];\n        if\
    \ (dist[h][i] == inf) return {inf,-1};\n        return {*total+Cost(*w)-*cost[i][match[i]]+dist[h][i],\
    \ h == i ? -1 : h};\n    }\n    Plan exclude(int i, int j) const {\n        if\
    \ (!total) return {inf,-1};\n        return j == match[i] ? alternate[i] : Plan{*total,-1};\n\
    \    }\n    Plan change(int i, int j, long long w) const {\n        const auto\
    \ yes = include(i,j,w);\n        const auto no = exclude(i,j);\n        return\
    \ yes.value < no.value ? yes : no;\n    }\n    static std::optional<Cost> value(Plan\
    \ p) {\n        if (p.value == inf) return std::nullopt;\n        return p.value;\n\
    \    }\n    std::optional<Matching> reconstruct(int i, Plan p) const {\n     \
    \   if (p.value == inf) return std::nullopt;\n        Matching result(match.begin(),match.begin()+rows);\n\
    \        if (p.next < 0) return result;\n        result[i] = match[p.next];\n\
    \        for (int j = p.next; j != i; j = hop[j][i])\n            if (j < rows)\
    \ result[j] = match[hop[j][i]];\n        return result;\n    }\n\npublic:\n  \
    \  explicit AssignmentSensitivity(const Matrix& costs) {\n        const auto limit\
    \ = std::size_t(std::numeric_limits<int>::max());\n        if (costs.size() >=\
    \ limit || (!costs.empty() && costs.front().size() >= limit))\n            throw\
    \ std::length_error(\"assignment dimensions too large\");\n        rows = static_cast<int>(costs.size());\n\
    \        n = rows ? static_cast<int>(costs.front().size()) : 0;\n        if (rows\
    \ > n) throw std::invalid_argument(\"more rows than columns\");\n        for (const\
    \ auto& row : costs)\n            if (row.size() != std::size_t(n)) throw std::invalid_argument(\"\
    ragged cost matrix\");\n        cost = costs;\n        if (assign()) prepare();\n\
    \    }\n\n    std::optional<Cost> optimum() const { return total; }\n    std::optional<Matching>\
    \ assignment() const {\n        if (!total) return std::nullopt;\n        return\
    \ Matching(match.begin(),match.begin()+rows);\n    }\n    std::optional<Cost>\
    \ force(int i, int j) const {\n        check(i,j);\n        return value(include(i,j,cost[i][j]));\n\
    \    }\n    std::optional<Cost> forbid(int i, int j) const {\n        check(i,j);\n\
    \        return value(exclude(i,j));\n    }\n    std::optional<Cost> replace(int\
    \ i, int j, long long w) const {\n        check(i,j);\n        return value(change(i,j,w));\n\
    \    }\n    std::optional<Matching> force_assignment(int i, int j) const {\n \
    \       check(i,j);\n        return reconstruct(i,include(i,j,cost[i][j]));\n\
    \    }\n    std::optional<Matching> forbid_assignment(int i, int j) const {\n\
    \        check(i,j);\n        return reconstruct(i,exclude(i,j));\n    }\n   \
    \ std::optional<Matching> replace_assignment(int i, int j, long long w) const\
    \ {\n        check(i,j);\n        return reconstruct(i,change(i,j,w));\n    }\n\
    };\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/AssignmentSensitivity.hpp
  requiredBy:
  - tests/assignment_sensitivity.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-assignment.test.cpp
documentation_of: fast/optimization/AssignmentSensitivity.hpp
layout: document
title: "\u5272\u5F53\u554F\u984C\u306E\u8FBA\u306E\u5FC5\u9808\u30FB\u7981\u6B62\u30FB\
  \u8CBB\u7528\u5909\u66F4\u5F8C\u306E\u6700\u9069\u5024"
---

固定の最小費用割当に対し、1 本の辺を強制・禁止・費用変更した場合の最適費用を
繰り返し問い合わせます。各行を相異なる列 1 個に割り当てる長方形の問題です。
変更は毎回元の行列に対して行い、他の問い合わせに累積しません。

## API

ヘッダー: `fast/optimization/AssignmentSensitivity.hpp`
型: `eez::fast::AssignmentSensitivity`

- `AssignmentSensitivity(costs)`:
  `Matrix = std::vector<std::vector<Entry>>`、`Entry = std::optional<long long>` です。
  行数は列数以下で、各行は同じ列数です。
  `std::nullopt` は存在しない辺です。空行列は割当 0 件、費用 0 を返します。
- `optimum() -> std::optional<Cost>`: 元の最適費用です。
  `Cost` は `__int128_t` です。元の行列に全行の割当がなければ `nullopt` です。
- `assignment() -> std::optional<Matching>`: 元の最適割当です。
  `Matching = std::vector<int>` の i 番目が、行 i に割り当てた列番号です。
- `force(i, j)`: 元の辺 (i,j) を必ず採用したときの最小費用です。
  元からその辺がなければ `nullopt` です。
- `forbid(i, j)`: 辺 (i,j) を使わない最小費用です。
- `replace(i, j, w)`: 辺 (i,j) の費用を `w` に置換した場合の最小費用です。
  辺がなかった場合は費用 `w` で挿入します。新しい辺の採用は強制しません。
- `force_assignment(i,j)` / `forbid_assignment(i,j)` /
  `replace_assignment(i,j,w)`: 各変更後の最適割当も復元できます。

変更後に全行の割当が不可能なら `nullopt` です。
**元の行列に全行の割当がない場合は、辺の挿入で修復できる場合も含め、
すべての変更問い合わせが `nullopt`** です。そうした復旧には新たに構築してください。
同じ費用の最適割当が複数ある場合、どれを返すかは指定しません。

費用は負値・`LLONG_MIN`・`LLONG_MAX` も使えます。
元の辺や差分を符号付き 128 bit に拡張してから演算し、
列数が `INT_MAX` 未満なので、割当や交換経路の `O(列数)` 項の和はその範囲に収まります。
未到達の内部番兵との加減算はしません。GCC/Clang の 128 bit 整数拡張が必要です。

不正な行・列番号は `std::out_of_range`、行長の不一致や行数が列数より多い場合は
`std::invalid_argument`、表現できない次元は `std::length_error` です。

## 使用例

輸送先の変更費用などを、元の最適割当を保持したまま比較できます。

```cpp
#include "fast/optimization/AssignmentSensitivity.hpp"
#include <cassert>

int main() {
    using A = eez::fast::AssignmentSensitivity;
    const A::Matrix costs = { {4, 1, std::nullopt}, {2, 4, 3} };
    const A assignment(costs);
    assert(assignment.optimum() == 3);
    assert(assignment.force(0, 0) == 7);
    assert(assignment.forbid(0, 1) == 7);

    // 存在しなかった辺 (0,2) を費用 -5 で使えるようにする。
    assert(assignment.replace(0, 2, -5) == -3);
    assert(assignment.replace_assignment(0, 2, -5) == A::Matching({2, 0}));
    assert(assignment.optimum() == 3);
}
```

## 仕組みと計算量

列数を n とします。追加行に費用 0 のダミーを使って正方形にし、
Hungarian 法で元の最適割当を求めます。
交換グラフの辺 `i→h` は「行 i が、元は行 h の列を取る」という交換で、
辺長は行 i の費用差です。元の割当が最適なので、費用を減らす交換閉路はありません。

変更した辺を使う解は、その辺を含む交換閉路だけを考えれば十分です。
他の閉路は費用を減らさないため、戻しても解が悪くならないからです。
費用差が最小の閉路は、強制辺に対応する 1 辺と、残りの最短経路からなります。
辺を禁止する場合、元の割当がその辺を含まなければ元の費用のままです。
含むなら、その行が別の列を取る最良の閉路を事前に保存します。
費用変更は、新しい費用で使う場合と使わない場合の小さい方です。

Floyd–Warshall では同じ費用なら経路の辺数が少ない方を採用し、
長さ 0 の閉路があっても復元経路が無駄に周回しないようにします。
構築は `O(n³)`、保持領域は `O(n²)` です。
費用問い合わせは `O(1)`、割当の復元は `O(n)` です。

[Library Checker: Assignment](https://judge.yosupo.jp/problem/assignment) 用の
アダプターは元の正方形割当のみを検証します。
強制・禁止・変更の結果と証明用割当は独立した全列挙テストで検証します。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値です。
問い合わせは独立な単一辺の費用変更後の目的値のみで、割当復元は含みません。

| 行列 | 構築 | 変更後の費用の問い合わせ | ピーク RSS |
| --- | ---: | ---: | ---: |
| 密な 160×160 | 約 0.016 秒 | 1,000 件で約 0.012 ms | 約 3 MiB |
| 密な 500×500 | 約 0.47 秒 | 10 万件で約 2.6 ms | 約 18 MiB |
| 疎な 250×500、対角＋約 10% の辺 | 約 0.68 秒 | 10 万件で約 1.7 ms | 約 14 MiB |

160×160 の 1,000 件は、各変更のたびに Hungarian 法をやり直した全結果と一致しました。
その再計算は約 1.67 秒でした。入力の形や計測環境により時間は変わります。
