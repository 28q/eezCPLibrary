---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SimpleTripViaOneRequiredStation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimpleTripViaOneRequiredStation.hpp
  bundledCode: "#line 2 \"daily/algorithm/SimpleTripViaOneRequiredStation.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SimpleTripViaOneRequiredStation.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/MaxFlow.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n#line 4\
    \ \"daily/graph/MaxFlow.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/MaxFlow.hpp\"\
    \n#include <queue>\n#line 9 \"daily/graph/MaxFlow.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Dinic's algorithm with an explicit DFS stack.\nclass MaxFlow {\n   \
    \ struct Arc { int to; long long cap; };\n    std::vector<std::vector<std::size_t>>\
    \ adj_;\n    std::vector<Arc> arcs_;\n\n    void check(int v) const {\n      \
    \  if (v < 0 || static_cast<std::size_t>(v) >= adj_.size())\n            throw\
    \ std::out_of_range(\"max-flow vertex\");\n    }\n\npublic:\n    struct Edge {\
    \ int from, to; long long capacity, flow; };\n\n    explicit MaxFlow(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n  \
    \      adj_.resize(n);\n    }\n\n    std::size_t add_edge(int u, int v, long long\
    \ cap) {\n        check(u); check(v);\n        if (cap < 0) throw std::invalid_argument(\"\
    negative capacity\");\n        const auto i = arcs_.size();\n        adj_[u].push_back(i);\
    \ adj_[v].push_back(i + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u,\
    \ 0});\n        return i / 2;\n    }\n\n    std::size_t edge_count() const { return\
    \ arcs_.size() / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >=\
    \ edge_count()) throw std::out_of_range(\"max-flow edge\");\n        const auto\
    \ &a = arcs_[2 * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap\
    \ + b.cap, b.cap};\n    }\n\n    // Returns the additional flow, up to limit,\
    \ in the current residual network.\n    long long flow(int s, int t, long long\
    \ limit = std::numeric_limits<long long>::max()) {\n        check(s); check(t);\n\
    \        if (s == t || limit < 0) throw std::invalid_argument(\"invalid max-flow\
    \ terminals or limit\");\n        std::vector<int> level(adj_.size());\n     \
    \   std::vector<std::size_t> next(adj_.size()), path;\n        std::vector<long\
    \ long> cap;\n        long long sent = 0;\n        while (sent < limit) {\n  \
    \          std::fill(level.begin(), level.end(), -1);\n            std::queue<int>\
    \ q;\n            q.push(s); level[s] = 0;\n            while (!q.empty()) {\n\
    \                const int u = q.front(); q.pop();\n                for (auto\
    \ i : adj_[u]) {\n                    auto [v, c] = arcs_[i];\n              \
    \      if (c > 0 && level[v] == -1) {\n                        level[v] = level[u]\
    \ + 1;\n                        q.push(v);\n                    }\n          \
    \      }\n            }\n            if (level[t] == -1) break;\n            std::fill(next.begin(),\
    \ next.end(), 0);\n            while (sent < limit) {\n                path.clear();\
    \ cap.clear(); cap.push_back(limit - sent);\n                int u = s;\n    \
    \            while (u != t) {\n                    auto& p = next[u];\n      \
    \              while (p < adj_[u].size()) {\n                        auto [v,\
    \ c] = arcs_[adj_[u][p]];\n                        if (c > 0 && level[v] == level[u]\
    \ + 1) break;\n                        ++p;\n                    }\n         \
    \           if (p == adj_[u].size()) {\n                        if (path.empty())\
    \ break;\n                        u = arcs_[path.back() ^ 1].to;\n           \
    \             path.pop_back(); cap.pop_back();\n                        ++next[u];\n\
    \                    } else {\n                        auto i = adj_[u][p];\n\
    \                        path.push_back(i);\n                        cap.push_back(std::min(cap.back(),\
    \ arcs_[i].cap));\n                        u = arcs_[i].to;\n                \
    \    }\n                }\n                if (u != t) break;\n              \
    \  const auto f = cap.back();\n                for (auto i : path) {\n       \
    \             arcs_[i].cap -= f;\n                    arcs_[i ^ 1].cap += f;\n\
    \                }\n                sent += f;\n            }\n        }\n   \
    \     return sent;\n    }\n\n    // Source-side reachability in the current residual\
    \ graph.\n    std::vector<bool> min_cut(int s) const {\n        check(s);\n  \
    \      std::vector<bool> reachable(adj_.size());\n        std::queue<int> q;\n\
    \        q.push(s); reachable[s] = true;\n        while (!q.empty()) {\n     \
    \       int u = q.front(); q.pop();\n            for (auto i : adj_[u]) {\n  \
    \              auto [v, c] = arcs_[i];\n                if (c > 0 && !reachable[v])\
    \ {\n                    reachable[v] = true;\n                    q.push(v);\n\
    \                }\n            }\n        }\n        return reachable;\n    }\n\
    };\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/SimpleTripViaOneRequiredStation.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct SimpleTripViaOneRequiredStation\
    \ {\n    static bool exists(int n,const std::vector<std::pair<int,int>>& edges,int\
    \ a,int b,int c){\n        using transport_detail::check;auto legal=[n](int x){return\
    \ x>=0&&x<n;};check(legal(a)&&legal(b)&&legal(c)&&a!=b&&a!=c&&b!=c&&n<(std::numeric_limits<int>::max()-1)/2);\n\
    \        int sink=2*n;MaxFlow flow(sink+1);\n        for(int i=0;i<n;++i)if(i!=b)flow.add_edge(2*i,2*i+1,1);\n\
    \        for(auto[u,v]:edges){check(legal(u)&&legal(v));flow.add_edge(2*u+1,2*v,1);flow.add_edge(2*v+1,2*u,1);}\n\
    \        flow.add_edge(2*a+1,sink,1);flow.add_edge(2*c+1,sink,1);return flow.flow(2*b+1,sink,2)==2;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimpleTripViaOneRequiredStation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SimpleTripViaOneRequiredStation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/MaxFlow.hpp\"\n#include\
    \ <utility>\n\nnamespace eez::daily {\nstruct SimpleTripViaOneRequiredStation\
    \ {\n    static bool exists(int n,const std::vector<std::pair<int,int>>& edges,int\
    \ a,int b,int c){\n        using transport_detail::check;auto legal=[n](int x){return\
    \ x>=0&&x<n;};check(legal(a)&&legal(b)&&legal(c)&&a!=b&&a!=c&&b!=c&&n<(std::numeric_limits<int>::max()-1)/2);\n\
    \        int sink=2*n;MaxFlow flow(sink+1);\n        for(int i=0;i<n;++i)if(i!=b)flow.add_edge(2*i,2*i+1,1);\n\
    \        for(auto[u,v]:edges){check(legal(u)&&legal(v));flow.add_edge(2*u+1,2*v,1);flow.add_edge(2*v+1,2*u,1);}\n\
    \        flow.add_edge(2*a+1,sink,1);flow.add_edge(2*c+1,sink,1);return flow.flow(2*b+1,sink,2)==2;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/SimpleTripViaOneRequiredStation.hpp
  requiredBy:
  - tests/sequence_transport/official2_43.cpp
  - tests/sequence_transport/batch2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SimpleTripViaOneRequiredStation.hpp
layout: document
title: "\u4E09\u6307\u5B9A\u9802\u70B9\u306B\u5BFE\u3059\u308B\u4E2D\u9593\u9802\u70B9\
  \u3092\u7D4C\u7531\u3059\u308B\u5358\u7D14\u8DEF\u306E\u5B58\u5728\u5224\u5B9A"
---

## 問題

無向網に異なる三駅が与えられる。第一駅から第三駅へ、途中で第二駅を通り、どの駅も二度通らない行程の存在を求める。

## API

`exists(n,edges,a,b,c)`。始点、中間点、終点は相異なる頂点。無向の 0 始まり辺を指定する。

## 計算量

時間・空間 $O(N+M)$。必要なフローは 2 のみ。

## なぜ正しいか

求める路は中間駅から始・終点への二本の、内部頂点を共有しない経路に分解できる。各頂点を容量1で分割し、中間駅の出口から流す。両端から終端へ各1の辺を張り、二単位を送れれば逆に二本を連結して単純路にできる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SimpleTripViaOneRequiredStation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(!SimpleTripViaOneRequiredStation::exists(4,{{0,1},{0,2},{0,3}},1,2,3));
}
~~~
{% endraw %}
