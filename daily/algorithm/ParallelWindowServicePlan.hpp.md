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
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelWindowServicePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelWindowServicePlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelWindowServicePlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelWindowServicePlan.hpp.html\n\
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
    };\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/ParallelWindowServicePlan.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct ParallelWindowServicePlan\
    \ {\n    struct Job {int release,deadline,amount;};\n    using Spans=std::vector<std::vector<std::pair<int,int>>>;\n\
    \    static std::optional<Spans> assign(const std::vector<Job>& jobs,int machines)\
    \ {\n        using transport_detail::check;\n        int n=transport_detail::size(jobs.size());check(machines>=0);\n\
    \        std::vector<int> x; long long need=0;\n        bool impossible=false;\n\
    \        for(auto [a,b,d]:jobs){check(a>=0 && b>=a && d>=0);x.push_back(a);x.push_back(b);need+=d;if(d>b-a)impossible=true;}\n\
    \        if(impossible)return std::nullopt;\n        Spans spans(n);if(!need)return\
    \ spans;\n        std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        int k=transport_detail::size(x.size())-1;\n        check(static_cast<long\
    \ long>(n)+k+2<=std::numeric_limits<int>::max());\n        int s=n+k,t=s+1;MaxFlow\
    \ flow(t+1);\n        std::vector<std::vector<std::pair<int,std::size_t>>> links(k);\n\
    \        for(int i=0;i<n;++i){\n            flow.add_edge(s,i,jobs[i].amount);\n\
    \            for(int j=0;j<k;++j)if(jobs[i].release<=x[j] && x[j+1]<=jobs[i].deadline)\n\
    \                links[j].emplace_back(i,flow.add_edge(i,n+j,x[j+1]-x[j]));\n\
    \        }\n        for(int j=0;j<k;++j) flow.add_edge(n+j,t,1LL*(x[j+1]-x[j])*std::min(machines,n));\n\
    \        if(flow.flow(s,t,need)!=need)return std::nullopt;\n        for(int j=0;j<k;++j){\n\
    \            int a=x[j],b=x[j+1],w=b-a,p=0;\n            for(auto [i,id]:links[j])\
    \ {\n                int d=static_cast<int>(flow.edge(id).flow);if(!d)continue;\n\
    \                int left=std::min(d,w-p);\n                if(d>left) spans[i].emplace_back(a,a+(d-left));\n\
    \                spans[i].emplace_back(a+p,(a+p)+left);\n                p=(d>left)?d-left:(p+left==w?0:p+left);\n\
    \            }\n        }\n        for(auto& out:spans){\n            std::size_t\
    \ m=0;\n            for(auto e:out){if(m && out[m-1].second==e.first)out[m-1].second=e.second;else\
    \ out[m++]=e;}\n            out.resize(m);\n        }\n        return spans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelWindowServicePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelWindowServicePlan.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/MaxFlow.hpp\"\n#include\
    \ <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct ParallelWindowServicePlan\
    \ {\n    struct Job {int release,deadline,amount;};\n    using Spans=std::vector<std::vector<std::pair<int,int>>>;\n\
    \    static std::optional<Spans> assign(const std::vector<Job>& jobs,int machines)\
    \ {\n        using transport_detail::check;\n        int n=transport_detail::size(jobs.size());check(machines>=0);\n\
    \        std::vector<int> x; long long need=0;\n        bool impossible=false;\n\
    \        for(auto [a,b,d]:jobs){check(a>=0 && b>=a && d>=0);x.push_back(a);x.push_back(b);need+=d;if(d>b-a)impossible=true;}\n\
    \        if(impossible)return std::nullopt;\n        Spans spans(n);if(!need)return\
    \ spans;\n        std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        int k=transport_detail::size(x.size())-1;\n        check(static_cast<long\
    \ long>(n)+k+2<=std::numeric_limits<int>::max());\n        int s=n+k,t=s+1;MaxFlow\
    \ flow(t+1);\n        std::vector<std::vector<std::pair<int,std::size_t>>> links(k);\n\
    \        for(int i=0;i<n;++i){\n            flow.add_edge(s,i,jobs[i].amount);\n\
    \            for(int j=0;j<k;++j)if(jobs[i].release<=x[j] && x[j+1]<=jobs[i].deadline)\n\
    \                links[j].emplace_back(i,flow.add_edge(i,n+j,x[j+1]-x[j]));\n\
    \        }\n        for(int j=0;j<k;++j) flow.add_edge(n+j,t,1LL*(x[j+1]-x[j])*std::min(machines,n));\n\
    \        if(flow.flow(s,t,need)!=need)return std::nullopt;\n        for(int j=0;j<k;++j){\n\
    \            int a=x[j],b=x[j+1],w=b-a,p=0;\n            for(auto [i,id]:links[j])\
    \ {\n                int d=static_cast<int>(flow.edge(id).flow);if(!d)continue;\n\
    \                int left=std::min(d,w-p);\n                if(d>left) spans[i].emplace_back(a,a+(d-left));\n\
    \                spans[i].emplace_back(a+p,(a+p)+left);\n                p=(d>left)?d-left:(p+left==w?0:p+left);\n\
    \            }\n        }\n        for(auto& out:spans){\n            std::size_t\
    \ m=0;\n            for(auto e:out){if(m && out[m-1].second==e.first)out[m-1].second=e.second;else\
    \ out[m++]=e;}\n            out.resize(m);\n        }\n        return spans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/ParallelWindowServicePlan.hpp
  requiredBy:
  - tests/sequence_transport/official2_40.cpp
  - tests/sequence_transport/batch2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelWindowServicePlan.hpp
layout: document
title: "\u6642\u9593\u7A93\u30FB\u51E6\u7406\u91CF\u4ED8\u304D\u306E\u5272\u8FBC\u53EF\
  \u80FD\u4E26\u5217\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\u306E\u53EF\u5426\
  \u30FB\u69CB\u6210"
---

## 問題

利用者ごとに開始・終了時刻と必要なサービス量がある。時間ごとに全体で指定枠数、各利用者は同時に高々一枠を使用できる。中断可能な割当を構成する。

## API

`assign(jobs, machines)`。`Job{release,deadline,amount}` は非負の整数時刻と必要量。`nullopt` は不可能。可能なら各仕事の重ならない担当半開区間（時刻順）を返す。枠の区別は不要。

## 計算量

仕事数 $N$、異なる端点数 $K$、フロー網の頂点数 $V=O(N+K)$、辺数 $E=O(NK+N+K)$。時間 $O(V^2 E)$、空間 $O(E+V)$。

## なぜ正しいか

端点の間では利用可能な仕事が変わらない。各仕事から各区間への流量を区間幅で制限し、区間の総量を幅×枠数で制限する。整数フローを各区間で幅を周期とする時刻列に続けて詰めると、一仕事が一周を超えず、同時使用も枠数以下になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelWindowServicePlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P = ParallelWindowServicePlan;
    auto plan=P::assign({{0,2,2},{0,2,2}},2);
    assert(plan && plan->size()==2);
    assert(!P::assign({{0,2,2},{0,2,1}},1));
}
~~~
{% endraw %}
