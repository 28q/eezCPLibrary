---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/optimization/RectangularAssignment.hpp
    title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cluster_and_ranked_assignment.cpp
    title: tests/daily_cluster_and_ranked_assignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/KBestAssignments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KBestAssignments.hpp
  bundledCode: "#line 2 \"daily/optimization/KBestAssignments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/KBestAssignments.hpp.html\n\
    #line 2 \"daily/optimization/RectangularAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/RectangularAssignment.hpp.html\n\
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
    \    return result;\n}\n\n} // namespace eez::daily\n#line 8 \"daily/optimization/KBestAssignments.hpp\"\
    \n#include <optional>\n#include <queue>\n#line 11 \"daily/optimization/KBestAssignments.hpp\"\
    \n#include <utility>\n#line 13 \"daily/optimization/KBestAssignments.hpp\"\n\n\
    namespace eez::daily {\n\nstruct RankedAssignment {\n    std::int64_t cost;\n\
    \    std::vector<std::size_t> column;\n};\n\n// Murty partitioning: the child\
    \ reuses the fixed prefix and excludes one\n// more column on its first free row.\n\
    inline std::vector<RankedAssignment> k_best_assignments(\n    const std::vector<std::vector<std::optional<std::int64_t>>>&\
    \ cost,std::size_t k) {\n    using I=std::int64_t;\n    const auto n=cost.size(),\
    \ m=n?cost.front().size():0;\n    constexpr I max=std::numeric_limits<I>::max();\n\
    \    if(n>std::size_t(max/8-1))throw std::length_error(\"ranked assignment row\
    \ count\");\n    const I limit=(max/8/(I(n)+1)-1)/(2*I(n)+1);\n    for(const auto&\
    \ row:cost){\n        if(row.size()!=m)throw std::invalid_argument(\"ragged ranked\
    \ assignment\");\n        for(auto x:row)if(x&&(*x<-limit||*x>limit))throw std::out_of_range(\"\
    ranked assignment cost\");\n    }\n    if(!k || n>m)return {};\n    if(!n)return\
    \ {{0,{}}};\n    const auto barrier=(2*I(n)+1)*limit+1;\n    struct Node { RankedAssignment\
    \ best;std::size_t prefix;std::vector<std::size_t> forbidden; };\n    const auto\
    \ solve=[&](const std::vector<std::size_t>& reference,\n                     \
    \    std::size_t p,std::vector<std::size_t> banned)->std::optional<Node>{\n  \
    \      std::vector<bool> used(m),blocked(m);\n        RankedAssignment out{0,{}};\n\
    \        for(std::size_t i=0;i<p;++i){\n            const auto j=reference[i];\n\
    \            out.column.push_back(j);out.cost+=*cost[i][j];used[j]=true;\n   \
    \     }\n        for(auto j:banned)blocked[j]=true;\n        std::vector<std::size_t>\
    \ columns;\n        for(std::size_t j=0;j<m;++j)if(!used[j])columns.push_back(j);\n\
    \        std::vector<std::vector<I>> a(n-p,std::vector<I>(columns.size(),barrier));\n\
    \        for(std::size_t i=p;i<n;++i)for(std::size_t j=0;j<columns.size();++j){\n\
    \            const auto c=columns[j];\n            if((i!=p||!blocked[c])&&cost[i][c])a[i-p][j]=*cost[i][c];\n\
    \        }\n        const auto sub=rectangular_assignment(a);\n        for(std::size_t\
    \ i=0;i<sub.column.size();++i){\n            const auto j=sub.column[i];\n   \
    \         if(a[i][j]==barrier)return std::nullopt;\n            out.cost+=a[i][j];out.column.push_back(columns[j]);\n\
    \        }\n        return Node{std::move(out),p,std::move(banned)};\n    };\n\
    \    auto root=solve({},0,{});\n    if(!root)return {};\n    const auto cmp=[](const\
    \ Node& a,const Node& b){return a.best.cost>b.best.cost;};\n    std::priority_queue<Node,std::vector<Node>,decltype(cmp)>\
    \ q(cmp);\n    q.push(std::move(*root));\n    std::vector<RankedAssignment> result;\n\
    \    while(!q.empty()){\n        auto node=q.top();q.pop();\n        if(result.size()+1<k){\n\
    \            for(auto p=node.prefix;p<n;++p){\n                auto banned=p==node.prefix?node.forbidden:std::vector<std::size_t>{};\n\
    \                banned.push_back(node.best.column[p]);\n                if(auto\
    \ child=solve(node.best.column,p,std::move(banned)))q.push(std::move(*child));\n\
    \            }\n        }\n        result.push_back(std::move(node.best));\n \
    \       if(result.size()==k)break;\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KBestAssignments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/KBestAssignments.hpp.html\n\
    #include \"RectangularAssignment.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct RankedAssignment {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ column;\n};\n\n// Murty partitioning: the child reuses the fixed prefix and\
    \ excludes one\n// more column on its first free row.\ninline std::vector<RankedAssignment>\
    \ k_best_assignments(\n    const std::vector<std::vector<std::optional<std::int64_t>>>&\
    \ cost,std::size_t k) {\n    using I=std::int64_t;\n    const auto n=cost.size(),\
    \ m=n?cost.front().size():0;\n    constexpr I max=std::numeric_limits<I>::max();\n\
    \    if(n>std::size_t(max/8-1))throw std::length_error(\"ranked assignment row\
    \ count\");\n    const I limit=(max/8/(I(n)+1)-1)/(2*I(n)+1);\n    for(const auto&\
    \ row:cost){\n        if(row.size()!=m)throw std::invalid_argument(\"ragged ranked\
    \ assignment\");\n        for(auto x:row)if(x&&(*x<-limit||*x>limit))throw std::out_of_range(\"\
    ranked assignment cost\");\n    }\n    if(!k || n>m)return {};\n    if(!n)return\
    \ {{0,{}}};\n    const auto barrier=(2*I(n)+1)*limit+1;\n    struct Node { RankedAssignment\
    \ best;std::size_t prefix;std::vector<std::size_t> forbidden; };\n    const auto\
    \ solve=[&](const std::vector<std::size_t>& reference,\n                     \
    \    std::size_t p,std::vector<std::size_t> banned)->std::optional<Node>{\n  \
    \      std::vector<bool> used(m),blocked(m);\n        RankedAssignment out{0,{}};\n\
    \        for(std::size_t i=0;i<p;++i){\n            const auto j=reference[i];\n\
    \            out.column.push_back(j);out.cost+=*cost[i][j];used[j]=true;\n   \
    \     }\n        for(auto j:banned)blocked[j]=true;\n        std::vector<std::size_t>\
    \ columns;\n        for(std::size_t j=0;j<m;++j)if(!used[j])columns.push_back(j);\n\
    \        std::vector<std::vector<I>> a(n-p,std::vector<I>(columns.size(),barrier));\n\
    \        for(std::size_t i=p;i<n;++i)for(std::size_t j=0;j<columns.size();++j){\n\
    \            const auto c=columns[j];\n            if((i!=p||!blocked[c])&&cost[i][c])a[i-p][j]=*cost[i][c];\n\
    \        }\n        const auto sub=rectangular_assignment(a);\n        for(std::size_t\
    \ i=0;i<sub.column.size();++i){\n            const auto j=sub.column[i];\n   \
    \         if(a[i][j]==barrier)return std::nullopt;\n            out.cost+=a[i][j];out.column.push_back(columns[j]);\n\
    \        }\n        return Node{std::move(out),p,std::move(banned)};\n    };\n\
    \    auto root=solve({},0,{});\n    if(!root)return {};\n    const auto cmp=[](const\
    \ Node& a,const Node& b){return a.best.cost>b.best.cost;};\n    std::priority_queue<Node,std::vector<Node>,decltype(cmp)>\
    \ q(cmp);\n    q.push(std::move(*root));\n    std::vector<RankedAssignment> result;\n\
    \    while(!q.empty()){\n        auto node=q.top();q.pop();\n        if(result.size()+1<k){\n\
    \            for(auto p=node.prefix;p<n;++p){\n                auto banned=p==node.prefix?node.forbidden:std::vector<std::size_t>{};\n\
    \                banned.push_back(node.best.column[p]);\n                if(auto\
    \ child=solve(node.best.column,p,std::move(banned)))q.push(std::move(*child));\n\
    \            }\n        }\n        result.push_back(std::move(node.best));\n \
    \       if(result.size()==k)break;\n    }\n    return result;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/optimization/RectangularAssignment.hpp
  isVerificationFile: false
  path: daily/optimization/KBestAssignments.hpp
  requiredBy:
  - tests/daily_cluster_and_ranked_assignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/KBestAssignments.hpp
layout: document
title: "\u8CBB\u7528\u306E\u5C0F\u3055\u3044\u9806\u306B\u5217\u6319\u3059\u308B\u9577\
  \u65B9\u5F62\u5272\u5F53"
---

行から列への割当費用に対して、全行に相異なる列を割り当てる方法を、費用総和の小さい順に最大 $K$ 通り求める。

## API

- `k_best_assignments(cost,k)`：行列の各要素は `optional<int64_t>`。値のない辺は使えない。
- 結果は重複のない割当の列で、各要素は費用 `cost` と行番号順の0始まりの列番号 `column` を持つ。同費用の順序は保証しない。割当不能・$K=0$・$N>M$ は空。$N=0$ かつ $K>0$ なら費用0の空の割当1通り。

## 使用例

禁止辺を `nullopt` で渡し、最小費用と次に小さい割当を得る。

~~~cpp
#include "daily/optimization/KBestAssignments.hpp"
#include <cassert>
#include <cstdint>
#include <optional>
#include <vector>

int main() {
    using namespace eez::daily;
    using C = std::optional<std::int64_t>;
    const std::vector<std::vector<C>> a{ {1,5,std::nullopt}, {2,8,4}};
    const auto r = k_best_assignments(a, 2);
    assert(r.size() == 2 && r[0].cost == 5 && r[1].cost == 7);
    assert(r[0].column[0] == 0 && r[0].column[1] == 2);
}
~~~

## 制約（適用条件）

- 行の長さが一致しなければ `std::invalid_argument`。有効な費用の絶対値は $\lfloor(\lfloor(2^{63}-1)/(8(N+1))\rfloor-1)/(2N+1)\rfloor$ 以下（超過は `std::out_of_range`）。$K=0$ でも形状と費用範囲を検査する。
- Murty 法で接頭辞固定と辺禁止に分割し、各部分問題を長方形のハンガリー法で解く。入力の検査に $O(NM)$（空行を除く場合）、探索は $1\le N\le M$、$K>0$ で $O(KN(N^2M+\log K))$。空間は $O(NM+KN(N+M))$。$K$ と行数が小さい場合に向く。

検索例：最適・次善の割当、割当候補上位K件、Murty k-best rectangular assignment with forbidden edges.
