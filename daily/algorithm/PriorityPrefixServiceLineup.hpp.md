---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_31.cpp
    title: tests/sequence_transport/batch2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_31.cpp
    title: tests/sequence_transport/official2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityPrefixServiceLineup.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityPrefixServiceLineup.hpp
  bundledCode: "#line 2 \"daily/algorithm/PriorityPrefixServiceLineup.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityPrefixServiceLineup.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/TopologicalSort.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 4 \"daily/graph/TopologicalSort.hpp\"\n#include <cstddef>\n#include <functional>\n\
    #include <queue>\n#line 8 \"daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TopologicalOrder {\n    std::vector<int> order, cycle; // cycle omits\
    \ the repeated closing vertex\n    bool unique; // false if the graph is cyclic\n\
    \    bool acyclic() const { return cycle.empty(); }\n};\n\ninline TopologicalOrder\
    \ topological_sort(const std::vector<std::vector<int>>& g,\n                 \
    \                        bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n\
    \    std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int\
    \ v : row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn\
    \ = [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v])\
    \ q.push(v);\n        while (!q.empty()) {\n            r.unique &= q.size() ==\
    \ 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n           \
    \ for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 5 \"daily/algorithm/PriorityPrefixServiceLineup.hpp\"\
    \n\nnamespace eez::daily {\nstruct PriorityPrefixServiceLineup {\n    struct Result{std::size_t\
    \ prefix;std::vector<int> order;};\n    static Result solve(int n,const std::vector<std::vector<int>>&a){\n\
    \        using transport_detail::check;check(n>=0);for(auto&r:a)for(int x:r)check(x>=0&&x<n);\n\
    \        auto order=[&](std::size_t k,bool lex){std::vector<std::vector<int>>g(n);for(std::size_t\
    \ i=0;i<k;++i)for(std::size_t j=1;j<a[i].size();++j)g[a[i][j-1]].push_back(a[i][j]);\n\
    \            return topological_sort(g,lex);};\n        std::size_t l=0,r=a.size();while(l<r){auto\
    \ m=l+(r-l)/2+(r-l)%2;if(order(m,false).acyclic())l=m;else r=m-1;}\n        return\
    \ {l,order(l,true).order};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityPrefixServiceLineup.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityPrefixServiceLineup.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/TopologicalSort.hpp\"\
    \n\nnamespace eez::daily {\nstruct PriorityPrefixServiceLineup {\n    struct Result{std::size_t\
    \ prefix;std::vector<int> order;};\n    static Result solve(int n,const std::vector<std::vector<int>>&a){\n\
    \        using transport_detail::check;check(n>=0);for(auto&r:a)for(int x:r)check(x>=0&&x<n);\n\
    \        auto order=[&](std::size_t k,bool lex){std::vector<std::vector<int>>g(n);for(std::size_t\
    \ i=0;i<k;++i)for(std::size_t j=1;j<a[i].size();++j)g[a[i][j-1]].push_back(a[i][j]);\n\
    \            return topological_sort(g,lex);};\n        std::size_t l=0,r=a.size();while(l<r){auto\
    \ m=l+(r-l)/2+(r-l)%2;if(order(m,false).acyclic())l=m;else r=m-1;}\n        return\
    \ {l,order(l,true).order};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/algorithm/PriorityPrefixServiceLineup.hpp
  requiredBy:
  - tests/sequence_transport/official2_31.cpp
  - tests/sequence_transport/batch2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PriorityPrefixServiceLineup.hpp
layout: document
title: "\u5217\u306E\u9806\u5E8F\u5236\u7D04\u306E\u6700\u5927\u63A5\u982D\u8F9E\u3092\
  \u6E80\u305F\u3059\u8F9E\u66F8\u9806\u6700\u5C0F\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\
  \u9806\u5E8F"
---

## 問題

駅番号列で与えられた複数の処理順条件が優先順に並ぶ。矛盾せず採用できる先頭条件の最大数と、その条件を守る辞書順最小の全駅処理順を求める。

## API

`solve(n, observations)` の各条件列 `[a,b,c,…]` はこの順に処理する条件一組を表す。重複駅を同一条件に指定すればその条件は矛盾。駅は 0 始まり。返り値 `{prefix,order}`。

## 計算量

条件数を $M$、全条件列の総長を $L$ とすると時間 $O((N+L+M)\log M+N\log N)$（$N,M\ge2$）、空間 $O(N+L)$。

## なぜ正しいか

各条件列は隣接駅間の有向辺だけで表せる。一度閉路が生じると、その後に条件を追加しても解消しない。閉路を生まない最大接頭辞を二分探索し、最後の一回だけ入次数ゼロの最小駅を取り続ければ辞書順も満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityPrefixServiceLineup.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<int>> a{{0,1,2},{3,1},{2,3,0}};
    auto r=PriorityPrefixServiceLineup::solve(4,a);assert(r.prefix==2 && r.order[1]==3);
}
~~~
{% endraw %}
