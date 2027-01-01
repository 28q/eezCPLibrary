---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/DiagonalPaletteAssignment.hpp
    title: "(i+j) mod K \u3054\u3068\u306B\u7570\u306A\u308B\u30E9\u30D9\u30EB\u3092\
      \u5272\u308A\u5F53\u3066\u308B\u6700\u5C0F\u5909\u66F4\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/GridStoneRedistribution.hpp
    title: "\u96A3\u63A5\u30BB\u30EB\u9593\u306E\u5358\u4F4D\u79FB\u9001\u306B\u3088\
      \u308B\u4E8C\u975E\u8CA0\u6574\u6570\u884C\u5217\u4E00\u81F4\u306E\u6700\u5C0F\
      \u8CBB\u7528"
  - icon: ':warning:'
    path: daily/optimization/KBestAssignments.hpp
    title: "\u8CBB\u7528\u306E\u5C0F\u3055\u3044\u9806\u306B\u5217\u6319\u3059\u308B\
      \u9577\u65B9\u5F62\u5272\u5F53"
  - icon: ':warning:'
    path: tests/daily_assignment_and_schedules.cpp
    title: tests/daily_assignment_and_schedules.cpp
  - icon: ':warning:'
    path: tests/daily_cluster_and_ranked_assignment.cpp
    title: tests/daily_cluster_and_ranked_assignment.cpp
  - icon: ':warning:'
    path: tests/sequence_grid_03.cpp
    title: tests/sequence_grid_03.cpp
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp
    title: verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/RectangularAssignment.hpp
  bundledCode: "#line 2 \"daily/optimization/RectangularAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RectangularAssignmentResult\
    \ {\n    std::int64_t cost = 0;\n    std::vector<std::size_t> column;\n    std::vector<std::int64_t>\
    \ row_dual, column_dual;\n};\n\n// Complete N\xD7M cost matrix (N<=M): choose\
    \ distinct columns, one per row.\ninline RectangularAssignmentResult rectangular_assignment(\n\
    \    const std::vector<std::vector<std::int64_t>>& cost) {\n    using I = std::int64_t;\n\
    \    const auto n=cost.size();\n    if (!n) return {};\n    const auto m=cost.front().size();\n\
    \    if (n>m) throw std::invalid_argument(\"assignment has more rows than columns\"\
    );\n    constexpr auto inf = std::numeric_limits<I>::max();\n    const auto lim\
    \ = n <= static_cast<std::uint64_t>(inf/8)-1 ? inf/8/(I(n)+1) : 0;\n    std::vector<I>\
    \ u(n+1),v(m+1);\n    for (std::size_t i=0;i<n;++i) {\n        if (cost[i].size()!=m)\
    \ throw std::invalid_argument(\"ragged cost matrix\");\n        for (auto x:cost[i])\
    \ if (x < -lim || x > lim)\n            throw std::overflow_error(\"assignment\
    \ cost bound\");\n        u[i+1]=*std::min_element(cost[i].begin(),cost[i].end());\n\
    \    }\n    std::vector<std::size_t> owner(m+1),from(m+1);\n    for (std::size_t\
    \ i=1;i<=n;++i) {\n        owner[0]=i;\n        std::size_t j=0;\n        std::vector<I>\
    \ slack(m+1,inf);\n        std::vector<bool> seen(m+1);\n        do {\n      \
    \      seen[j]=true;\n            const auto row=owner[j];\n            auto delta=inf;\n\
    \            std::size_t k=0;\n            for (std::size_t b=1;b<=m;++b) if (!seen[b])\
    \ {\n                const I d=cost[row-1][b-1]-u[row]-v[b];\n               \
    \ if (d<slack[b]) {slack[b]=d;from[b]=j;}\n                if (slack[b]<delta)\
    \ {delta=slack[b];k=b;}\n            }\n            for (std::size_t b=0;b<=m;++b)\
    \ {\n                if (seen[b]) {\n                    u[owner[b]]+=delta;\n\
    \                    if (b) v[b]-=delta;\n                } else slack[b]-=delta;\n\
    \            }\n            j=k;\n        } while (owner[j]);\n        while (j)\
    \ {\n            const auto k=from[j];\n            owner[j]=owner[k];\n     \
    \       j=k;\n        }\n    }\n    RectangularAssignmentResult result;\n    result.column.resize(n);\n\
    \    for (std::size_t j=1;j<=m;++j) if (owner[j]) {\n        const auto i=owner[j]-1;\n\
    \        result.column[i]=j-1;\n        result.cost+=cost[i][j-1];\n    }\n  \
    \  result.row_dual.assign(u.begin()+1,u.end());\n    result.column_dual.assign(v.begin()+1,v.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/RectangularAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RectangularAssignmentResult\
    \ {\n    std::int64_t cost = 0;\n    std::vector<std::size_t> column;\n    std::vector<std::int64_t>\
    \ row_dual, column_dual;\n};\n\n// Complete N\xD7M cost matrix (N<=M): choose\
    \ distinct columns, one per row.\ninline RectangularAssignmentResult rectangular_assignment(\n\
    \    const std::vector<std::vector<std::int64_t>>& cost) {\n    using I = std::int64_t;\n\
    \    const auto n=cost.size();\n    if (!n) return {};\n    const auto m=cost.front().size();\n\
    \    if (n>m) throw std::invalid_argument(\"assignment has more rows than columns\"\
    );\n    constexpr auto inf = std::numeric_limits<I>::max();\n    const auto lim\
    \ = n <= static_cast<std::uint64_t>(inf/8)-1 ? inf/8/(I(n)+1) : 0;\n    std::vector<I>\
    \ u(n+1),v(m+1);\n    for (std::size_t i=0;i<n;++i) {\n        if (cost[i].size()!=m)\
    \ throw std::invalid_argument(\"ragged cost matrix\");\n        for (auto x:cost[i])\
    \ if (x < -lim || x > lim)\n            throw std::overflow_error(\"assignment\
    \ cost bound\");\n        u[i+1]=*std::min_element(cost[i].begin(),cost[i].end());\n\
    \    }\n    std::vector<std::size_t> owner(m+1),from(m+1);\n    for (std::size_t\
    \ i=1;i<=n;++i) {\n        owner[0]=i;\n        std::size_t j=0;\n        std::vector<I>\
    \ slack(m+1,inf);\n        std::vector<bool> seen(m+1);\n        do {\n      \
    \      seen[j]=true;\n            const auto row=owner[j];\n            auto delta=inf;\n\
    \            std::size_t k=0;\n            for (std::size_t b=1;b<=m;++b) if (!seen[b])\
    \ {\n                const I d=cost[row-1][b-1]-u[row]-v[b];\n               \
    \ if (d<slack[b]) {slack[b]=d;from[b]=j;}\n                if (slack[b]<delta)\
    \ {delta=slack[b];k=b;}\n            }\n            for (std::size_t b=0;b<=m;++b)\
    \ {\n                if (seen[b]) {\n                    u[owner[b]]+=delta;\n\
    \                    if (b) v[b]-=delta;\n                } else slack[b]-=delta;\n\
    \            }\n            j=k;\n        } while (owner[j]);\n        while (j)\
    \ {\n            const auto k=from[j];\n            owner[j]=owner[k];\n     \
    \       j=k;\n        }\n    }\n    RectangularAssignmentResult result;\n    result.column.resize(n);\n\
    \    for (std::size_t j=1;j<=m;++j) if (owner[j]) {\n        const auto i=owner[j]-1;\n\
    \        result.column[i]=j-1;\n        result.cost+=cost[i][j-1];\n    }\n  \
    \  result.row_dual.assign(u.begin()+1,u.end());\n    result.column_dual.assign(v.begin()+1,v.end());\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/RectangularAssignment.hpp
  requiredBy:
  - tests/daily_assignment_and_schedules.cpp
  - tests/sequence_grid_03.cpp
  - tests/sequence_grid_05.cpp
  - tests/daily_cluster_and_ranked_assignment.cpp
  - daily/optimization/KBestAssignments.hpp
  - daily/algorithm/DiagonalPaletteAssignment.hpp
  - daily/algorithm/GridStoneRedistribution.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-assignment-daily.test.cpp
documentation_of: daily/optimization/RectangularAssignment.hpp
layout: document
title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
---

行列の各行から互いに異なる列を一つずつ選び、選択要素の合計が最小となる割当を求める。

## API

- `eez::daily::rectangular_assignment(cost)`：入力は `std::vector<std::vector<std::int64_t>>`。`column[i]` が行 $i$ に選んだ0始まりの列、`cost` が符号付き64ビットの最小合計。同じ最小合計の割当があれば一例を返す。
- 双対証明として `row_dual`、`column_dual` を返す。$u_i+v_j\leq a_{ij}$、$v_j\leq0$ で、選択辺は等号、未使用の列は $v_j=0$。両双対配列の値を合計すると最小費用に一致する。

## 使用例

各行に異なる列を1つ割り当てる。この行列では対角成分を選ぶと合計9で最小になる。

~~~cpp
#include "daily/optimization/RectangularAssignment.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto r = rectangular_assignment({ {0,5}, {6,9}});
    assert(r.cost == 9 && r.column[0] == 0 && r.column[1] == 1);
    assert(r.row_dual[0] + r.row_dual[1] + r.column_dual[0] + r.column_dual[1] == r.cost);
}
~~~

## 制約（適用条件）

- 行列は密で全ての辺が使用可能。行が0個なら費用0、各結果配列は空。行ごとの列数が不一致、または $N>M$ なら `std::invalid_argument`。要素の絶対値は $\lfloor(2^{63}-1)/(8(N+1))\rfloor$ 以下。符号付き64ビットで途中計算を行えるように制限し、超過は `std::overflow_error`。禁止辺がある場合は `KBestAssignments` の $K=1$ などを利用できる。
- 時間 $O(N^2M)$、行列を除いた追加領域 $O(N+M)$。ハンガリー法を用いる。
