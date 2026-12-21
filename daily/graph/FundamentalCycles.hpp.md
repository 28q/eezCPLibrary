---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_constructive_graph.cpp
    title: tests/daily_constructive_graph.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/FundamentalCycles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FundamentalCycles.hpp
  bundledCode: "#line 2 \"daily/graph/FundamentalCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FundamentalCycles.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass FundamentalCycles\
    \ {\n    using Id=std::size_t;\n    std::vector<std::pair<int,int>> edges_;\n\
    \    std::vector<int> parent_,depth_;\n    std::vector<Id> incoming_,basis_;\n\
    \    std::vector<bool> tree_;\n    void check(int v) const {\n        if (v<0\
    \ || Id(v)>=parent_.size()) throw std::out_of_range(\"cycle-space vertex\");\n\
    \    }\n\npublic:\n    struct Cycle {\n        // The closing vertex is not repeated.\n\
    \        std::vector<int> vertices;\n        std::vector<Id> edges;\n    };\n\n\
    \    FundamentalCycles(int n,std::span<const std::pair<int,int>> edges)\n    \
    \    :edges_(edges.begin(),edges.end()) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        parent_.assign(n,-2); depth_.resize(n); incoming_.resize(n);\n\
    \        tree_.resize(edges.size());\n        std::vector<std::vector<Id>> adjacency(n);\n\
    \        for (Id i=0;i<edges.size();++i) {\n            auto [u,v]=edges[i]; check(u);\
    \ check(v);\n            adjacency[u].push_back(i); adjacency[v].push_back(i);\n\
    \        }\n        std::vector<int> queue;\n        for (int s=0;s<n;++s) if\
    \ (parent_[s]==-2) {\n            parent_[s]=-1; queue.clear(); queue.push_back(s);\n\
    \            for (Id j=0;j<queue.size();++j) {\n                int u=queue[j];\n\
    \                for (Id i:adjacency[u]) {\n                    auto [a,b]=edges[i];\n\
    \                    int v=u==a ? b:a;\n                    if (parent_[v]!=-2)\
    \ continue;\n                    parent_[v]=u; depth_[v]=depth_[u]+1; incoming_[v]=i;\n\
    \                    tree_[i]=true; queue.push_back(v);\n                }\n \
    \           }\n        }\n        for (Id i=0;i<edges.size();++i) if (!tree_[i])\
    \ basis_.push_back(i);\n    }\n\n    const std::vector<Id>& basis_edges() const\
    \ { return basis_; }\n    bool is_tree_edge(Id e) const { return tree_.at(e);\
    \ }\n\n    std::optional<Cycle> cycle(Id e) const {\n        if (is_tree_edge(e))\
    \ return std::nullopt;\n        auto [a,b]=edges_[e];\n        Cycle c{{a},{e}};\n\
    \        if (a==b) return c;\n        std::vector<int> right;\n        std::vector<Id>\
    \ edges_right;\n        int u=b,v=a;\n        while (u!=v) {\n            if (depth_[u]>=depth_[v])\
    \ {\n                c.vertices.push_back(u); c.edges.push_back(incoming_[u]);\n\
    \                u=parent_[u];\n            } else {\n                right.push_back(v);\
    \ edges_right.push_back(incoming_[v]);\n                v=parent_[v];\n      \
    \      }\n        }\n        c.vertices.push_back(u);\n        c.vertices.insert(c.vertices.end(),right.rbegin(),right.rend());\n\
    \        c.vertices.pop_back(); // do not repeat a when the path closes\n    \
    \    c.edges.insert(c.edges.end(),edges_right.rbegin(),edges_right.rend());\n\
    \        return c;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FundamentalCycles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/FundamentalCycles.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass FundamentalCycles\
    \ {\n    using Id=std::size_t;\n    std::vector<std::pair<int,int>> edges_;\n\
    \    std::vector<int> parent_,depth_;\n    std::vector<Id> incoming_,basis_;\n\
    \    std::vector<bool> tree_;\n    void check(int v) const {\n        if (v<0\
    \ || Id(v)>=parent_.size()) throw std::out_of_range(\"cycle-space vertex\");\n\
    \    }\n\npublic:\n    struct Cycle {\n        // The closing vertex is not repeated.\n\
    \        std::vector<int> vertices;\n        std::vector<Id> edges;\n    };\n\n\
    \    FundamentalCycles(int n,std::span<const std::pair<int,int>> edges)\n    \
    \    :edges_(edges.begin(),edges.end()) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        parent_.assign(n,-2); depth_.resize(n); incoming_.resize(n);\n\
    \        tree_.resize(edges.size());\n        std::vector<std::vector<Id>> adjacency(n);\n\
    \        for (Id i=0;i<edges.size();++i) {\n            auto [u,v]=edges[i]; check(u);\
    \ check(v);\n            adjacency[u].push_back(i); adjacency[v].push_back(i);\n\
    \        }\n        std::vector<int> queue;\n        for (int s=0;s<n;++s) if\
    \ (parent_[s]==-2) {\n            parent_[s]=-1; queue.clear(); queue.push_back(s);\n\
    \            for (Id j=0;j<queue.size();++j) {\n                int u=queue[j];\n\
    \                for (Id i:adjacency[u]) {\n                    auto [a,b]=edges[i];\n\
    \                    int v=u==a ? b:a;\n                    if (parent_[v]!=-2)\
    \ continue;\n                    parent_[v]=u; depth_[v]=depth_[u]+1; incoming_[v]=i;\n\
    \                    tree_[i]=true; queue.push_back(v);\n                }\n \
    \           }\n        }\n        for (Id i=0;i<edges.size();++i) if (!tree_[i])\
    \ basis_.push_back(i);\n    }\n\n    const std::vector<Id>& basis_edges() const\
    \ { return basis_; }\n    bool is_tree_edge(Id e) const { return tree_.at(e);\
    \ }\n\n    std::optional<Cycle> cycle(Id e) const {\n        if (is_tree_edge(e))\
    \ return std::nullopt;\n        auto [a,b]=edges_[e];\n        Cycle c{{a},{e}};\n\
    \        if (a==b) return c;\n        std::vector<int> right;\n        std::vector<Id>\
    \ edges_right;\n        int u=b,v=a;\n        while (u!=v) {\n            if (depth_[u]>=depth_[v])\
    \ {\n                c.vertices.push_back(u); c.edges.push_back(incoming_[u]);\n\
    \                u=parent_[u];\n            } else {\n                right.push_back(v);\
    \ edges_right.push_back(incoming_[v]);\n                v=parent_[v];\n      \
    \      }\n        }\n        c.vertices.push_back(u);\n        c.vertices.insert(c.vertices.end(),right.rbegin(),right.rend());\n\
    \        c.vertices.pop_back(); // do not repeat a when the path closes\n    \
    \    c.edges.insert(c.edges.end(),edges_right.rbegin(),edges_right.rend());\n\
    \        return c;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/FundamentalCycles.hpp
  requiredBy:
  - tests/daily_constructive_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/FundamentalCycles.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u57FA\u672C\u9589\u8DEF\u57FA\u5E95"
---

無向グラフに対し、各頂点の次数が偶数となる辺集合を排他的論理和で表す、閉路空間の基底を求める。指定した基底要素を元の辺番号列に復元する。

頂点番号と辺番号は 0 始まり。非連結グラフ、平行辺、自己ループを許す。

## API

- `FundamentalCycles(n,edges)`: 無向辺 `(u,v)` の列を渡す。
- `basis_edges()`: 基底要素を一意に指定する非木辺番号の昇順の列。内部配列への読み取り専用参照を返し、成分数を $C$ とすると要素数は $M-N+C$。
- `is_tree_edge(e)`: 辺 $e$ が全域森に選ばれたか。
- `cycle(e)`: 非木辺 $e$ から始まる閉路の `vertices,edges`。先頭頂点を末尾に繰り返さない。
  頂点列と辺列は同じ長さ $L$ で、第 $i$ 辺は第 $i$ 頂点と第 $(i+1)\bmod L$ 頂点を結ぶ。
  先頭辺は $e$、先頭頂点はその入力辺の第 1 端点。無効な辺番号は std::out_of_range。木辺なら空の `std::optional`。

全域森に非木辺を一本足すと閉路が一つできる。この閉路集合は $\mathbb F_2$ 上で独立で、各頂点の次数が偶数のすべての辺集合を表す。
自己ループの基本閉路は長さ 1。平行な二辺は長さ 2 の閉路を作るが、どちらも非木辺ならそれぞれの基本閉路は両端を結ぶ木の経路を使い、長さ 2 とは限らない。

## 計算量

頂点数 $N$、辺数 $M$ として構築・領域 $O(N+M)$。閉路の長さ $L$ に対して復元 $O(L)$。

```cpp
#include "daily/graph/FundamentalCycles.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2}, {2,0}, {2,2} };
    eez::daily::FundamentalCycles r(3,e);
    auto c=r.cycle(3);
    return !(r.basis_edges().size()==2 && c && c->edges.size()==1);
}
```
