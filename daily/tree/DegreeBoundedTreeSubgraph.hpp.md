---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_degree_bounded_tree_subgraph.cpp
    title: tests/daily_degree_bounded_tree_subgraph.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/DegreeBoundedTreeSubgraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DegreeBoundedTreeSubgraph.hpp
  bundledCode: "#line 2 \"daily/tree/DegreeBoundedTreeSubgraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DegreeBoundedTreeSubgraph.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreeDegreeBounds\
    \ { int lower=0,upper=std::numeric_limits<int>::max(); };\nstruct TreeDegreeEdge\
    \ { int u,v; std::int64_t weight; };\nenum class TreeDegreeObjective { Maximize,\
    \ Minimize };\nstruct DegreeBoundedTreeSubgraph {\n    std::int64_t weight;\n\
    \    std::vector<std::size_t> edges;\n    std::vector<int> degree;\n};\n\ninline\
    \ std::optional<DegreeBoundedTreeSubgraph> degree_bounded_tree_subgraph(\n   \
    \ std::span<const TreeDegreeBounds> bounds,std::span<const TreeDegreeEdge> edges,\n\
    \    TreeDegreeObjective objective=TreeDegreeObjective::Maximize) {\n    using\
    \ I=std::int64_t;\n    using Id=std::size_t;\n    using Cost=std::optional<I>;\n\
    \    constexpr I max=std::numeric_limits<I>::max();\n    if(bounds.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"bounded degree forest size\");\n    const int\
    \ n=static_cast<int>(bounds.size());\n    for(auto [low,high]:bounds) if(low<0\
    \ || high<low)\n        throw std::invalid_argument(\"invalid forest degree bounds\"\
    );\n    struct Link {int vertex;Id edge;};\n    std::vector<std::vector<Link>>\
    \ g(n),children(n);\n    I magnitude=0;\n    for(Id i=0;i<edges.size();++i) {\n\
    \        const auto [u,v,w]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"bounded degree tree vertex\");\n        if(w< -max)\
    \ throw std::overflow_error(\"bounded degree weight magnitude\");\n        const\
    \ I a=w<0?-w:w;\n        if(a>max-magnitude) throw std::overflow_error(\"bounded\
    \ degree absolute weight sum\");\n        magnitude+=a;\n        g[u].push_back({v,i});g[v].push_back({u,i});\n\
    \    }\n    const Id nil=edges.size();\n    std::vector<Id> incoming(n,nil);\n\
    \    std::vector<int> order,roots;\n    std::vector<bool> seen(n);\n    for(int\
    \ s=0;s<n;++s) if(!seen[s]) {\n        Id at=order.size();\n        order.push_back(s);roots.push_back(s);seen[s]=true;\n\
    \        for(;at<order.size();++at) {\n            const int u=order[at];\n  \
    \          for(auto [v,e]:g[u]) if(e!=incoming[u]) {\n                if(seen[v])\
    \ throw std::invalid_argument(\"degree-bounded selection requires a forest\");\n\
    \                seen[v]=true;incoming[v]=e;children[u].push_back({v,e});order.push_back(v);\n\
    \            }\n        }\n    }\n\n    struct Option {Id edge;I gain;};\n   \
    \ std::vector<std::vector<Option>> options(n);\n    std::vector<std::array<int,2>>\
    \ take(n);\n    std::vector<std::array<Cost,2>> dp(n);\n    std::vector<bool>\
    \ selected(edges.size());\n    const bool maximize=objective==TreeDegreeObjective::Maximize;\n\
    \    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        I base=0;int forced=0;\n        auto& row=options[u];\n        for(const\
    \ auto [v,e]:children[u]) {\n            auto [no,yes]=dp[v];\n            if(yes)\
    \ *yes+=edges[e].weight;\n            if(!no && !yes) return std::nullopt;\n \
    \           if(!no) {selected[e]=true;++forced;base+=*yes;}\n            else\
    \ {\n                base+=*no;\n                if(yes) row.push_back({e,*yes-*no});\n\
    \            }\n        }\n        std::sort(row.begin(),row.end(),[&](const Option&\
    \ a,const Option& b) {\n            if(a.gain!=b.gain) return maximize?a.gain>b.gain:a.gain<b.gain;\n\
    \            return a.edge<b.edge;\n        });\n        int favorable=0;\n  \
    \      std::vector<I> prefix{0};\n        for(auto [e,gain]:row) {\n         \
    \   (void)e;\n            if(maximize?gain>0:gain<0) ++favorable;\n          \
    \  prefix.push_back(prefix.back()+gain);\n        }\n        for(int parent=0;parent<=1;++parent)\
    \ {\n            const int low=std::max(0,bounds[u].lower-forced-parent);\n  \
    \          const int high=std::min(static_cast<int>(row.size()),bounds[u].upper-forced-parent);\n\
    \            if(low>high) continue;\n            const int k=std::clamp(favorable,low,high);\n\
    \            take[u][parent]=k;dp[u][parent]=base+prefix[k];\n        }\n    }\n\
    \    DegreeBoundedTreeSubgraph out{0,{},std::vector<int>(n)};\n    for(int root:roots)\
    \ {\n        if(!dp[root][0]) return std::nullopt;\n        out.weight+=*dp[root][0];\n\
    \    }\n    for(int u:order) {\n        const int parent=incoming[u]!=nil && selected[incoming[u]];\n\
    \        for(int j=0;j<take[u][parent];++j) selected[options[u][j].edge]=true;\n\
    \    }\n    for(Id i=0;i<edges.size();++i) if(selected[i]) {\n        out.edges.push_back(i);++out.degree[edges[i].u];++out.degree[edges[i].v];\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DegreeBoundedTreeSubgraph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/DegreeBoundedTreeSubgraph.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreeDegreeBounds\
    \ { int lower=0,upper=std::numeric_limits<int>::max(); };\nstruct TreeDegreeEdge\
    \ { int u,v; std::int64_t weight; };\nenum class TreeDegreeObjective { Maximize,\
    \ Minimize };\nstruct DegreeBoundedTreeSubgraph {\n    std::int64_t weight;\n\
    \    std::vector<std::size_t> edges;\n    std::vector<int> degree;\n};\n\ninline\
    \ std::optional<DegreeBoundedTreeSubgraph> degree_bounded_tree_subgraph(\n   \
    \ std::span<const TreeDegreeBounds> bounds,std::span<const TreeDegreeEdge> edges,\n\
    \    TreeDegreeObjective objective=TreeDegreeObjective::Maximize) {\n    using\
    \ I=std::int64_t;\n    using Id=std::size_t;\n    using Cost=std::optional<I>;\n\
    \    constexpr I max=std::numeric_limits<I>::max();\n    if(bounds.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"bounded degree forest size\");\n    const int\
    \ n=static_cast<int>(bounds.size());\n    for(auto [low,high]:bounds) if(low<0\
    \ || high<low)\n        throw std::invalid_argument(\"invalid forest degree bounds\"\
    );\n    struct Link {int vertex;Id edge;};\n    std::vector<std::vector<Link>>\
    \ g(n),children(n);\n    I magnitude=0;\n    for(Id i=0;i<edges.size();++i) {\n\
    \        const auto [u,v,w]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"bounded degree tree vertex\");\n        if(w< -max)\
    \ throw std::overflow_error(\"bounded degree weight magnitude\");\n        const\
    \ I a=w<0?-w:w;\n        if(a>max-magnitude) throw std::overflow_error(\"bounded\
    \ degree absolute weight sum\");\n        magnitude+=a;\n        g[u].push_back({v,i});g[v].push_back({u,i});\n\
    \    }\n    const Id nil=edges.size();\n    std::vector<Id> incoming(n,nil);\n\
    \    std::vector<int> order,roots;\n    std::vector<bool> seen(n);\n    for(int\
    \ s=0;s<n;++s) if(!seen[s]) {\n        Id at=order.size();\n        order.push_back(s);roots.push_back(s);seen[s]=true;\n\
    \        for(;at<order.size();++at) {\n            const int u=order[at];\n  \
    \          for(auto [v,e]:g[u]) if(e!=incoming[u]) {\n                if(seen[v])\
    \ throw std::invalid_argument(\"degree-bounded selection requires a forest\");\n\
    \                seen[v]=true;incoming[v]=e;children[u].push_back({v,e});order.push_back(v);\n\
    \            }\n        }\n    }\n\n    struct Option {Id edge;I gain;};\n   \
    \ std::vector<std::vector<Option>> options(n);\n    std::vector<std::array<int,2>>\
    \ take(n);\n    std::vector<std::array<Cost,2>> dp(n);\n    std::vector<bool>\
    \ selected(edges.size());\n    const bool maximize=objective==TreeDegreeObjective::Maximize;\n\
    \    for(auto it=order.rbegin();it!=order.rend();++it) {\n        const int u=*it;\n\
    \        I base=0;int forced=0;\n        auto& row=options[u];\n        for(const\
    \ auto [v,e]:children[u]) {\n            auto [no,yes]=dp[v];\n            if(yes)\
    \ *yes+=edges[e].weight;\n            if(!no && !yes) return std::nullopt;\n \
    \           if(!no) {selected[e]=true;++forced;base+=*yes;}\n            else\
    \ {\n                base+=*no;\n                if(yes) row.push_back({e,*yes-*no});\n\
    \            }\n        }\n        std::sort(row.begin(),row.end(),[&](const Option&\
    \ a,const Option& b) {\n            if(a.gain!=b.gain) return maximize?a.gain>b.gain:a.gain<b.gain;\n\
    \            return a.edge<b.edge;\n        });\n        int favorable=0;\n  \
    \      std::vector<I> prefix{0};\n        for(auto [e,gain]:row) {\n         \
    \   (void)e;\n            if(maximize?gain>0:gain<0) ++favorable;\n          \
    \  prefix.push_back(prefix.back()+gain);\n        }\n        for(int parent=0;parent<=1;++parent)\
    \ {\n            const int low=std::max(0,bounds[u].lower-forced-parent);\n  \
    \          const int high=std::min(static_cast<int>(row.size()),bounds[u].upper-forced-parent);\n\
    \            if(low>high) continue;\n            const int k=std::clamp(favorable,low,high);\n\
    \            take[u][parent]=k;dp[u][parent]=base+prefix[k];\n        }\n    }\n\
    \    DegreeBoundedTreeSubgraph out{0,{},std::vector<int>(n)};\n    for(int root:roots)\
    \ {\n        if(!dp[root][0]) return std::nullopt;\n        out.weight+=*dp[root][0];\n\
    \    }\n    for(int u:order) {\n        const int parent=incoming[u]!=nil && selected[incoming[u]];\n\
    \        for(int j=0;j<take[u][parent];++j) selected[options[u][j].edge]=true;\n\
    \    }\n    for(Id i=0;i<edges.size();++i) if(selected[i]) {\n        out.edges.push_back(i);++out.degree[edges[i].u];++out.degree[edges[i].v];\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/DegreeBoundedTreeSubgraph.hpp
  requiredBy:
  - tests/daily_degree_bounded_tree_subgraph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/DegreeBoundedTreeSubgraph.hpp
layout: document
title: "\u68EE\u306E\u6B21\u6570\u5236\u7D04\u4ED8\u304D\u6700\u9069\u8FBA\u9078\u629E\
  \ (DegreeBoundedTreeSubgraph)"
---

重み付き無向森と各頂点の選択次数の上下限が与えられる。すべての上下限を満たす辺部分集合の重みの総和を最大化または最小化する。

## 問題例

各拠点に最低・最高何本の回線を残すかが決まっている木状の回線候補から、費用の最も小さい構成を求める。

## API

- `degree_bounded_tree_subgraph(bounds,edges,objective)`: 各頂点の `TreeDegreeBounds{lower,upper}` と `TreeDegreeEdge{u,v,weight}` を渡す。
- `TreeDegreeObjective::Maximize` が既定。`Minimize` も指定できる。
- `DegreeBoundedTreeSubgraph{weight,edges,degree}` は最適値、選んだ入力辺 ID の昇順列、各頂点の選択次数。
- 妥当な森と次数上下限に解がなければ `nullopt`。例えば孤立頂点の下限が正なら実現不能。孤立頂点の上限は 0 を超えてもよい。
  負の下限、上限が下限未満、森でない入力は std::invalid_argument。範囲外の辺端点は `std::out_of_range`。選択しない辺も含め、全辺の重みの絶対値総和が `int64_t` に収まらなければ `std::overflow_error`。空の森なら費用 0、選択辺と次数列は空。
- 頂点ごとの上限だけで総重みを最大化する場合は [ABC259 F](https://atcoder.jp/contests/abc259/tasks/abc259_f) に対応。

## 計算量

時間 $O(N+M+\sum_v d_v\log(d_v+2))$、領域 $O(N+M)$。
$N,M$ は頂点数と辺数、$d_v$ は元の次数です。全域性・連結性は要求しません。 C++20、AVX2 不要です。

親への辺を選ぶかどうかを状態にする。子への辺を追加する場合と省く場合の最適値の差を並べ、必ず必要な辺を先に取り、残りを次数範囲内で最適に選ぶ。

```cpp
#include "daily/tree/DegreeBoundedTreeSubgraph.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TreeDegreeBounds> rules{ {0, 1}, {1, 1}, {0, 1} };
    const std::vector<TreeDegreeEdge> edges{ {0, 1, 4}, {1, 2, -2} };
    const auto selected = degree_bounded_tree_subgraph(rules, edges, TreeDegreeObjective::Minimize);
    assert(selected && selected->weight == -2 && selected->edges == std::vector<std::size_t>{1});
}
```
