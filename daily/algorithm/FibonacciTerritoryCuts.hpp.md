---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciTerritoryCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciTerritoryCuts.hpp
  bundledCode: "#line 2 \"daily/algorithm/FibonacciTerritoryCuts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciTerritoryCuts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FibonacciTerritoryCuts.hpp\"\
    \n#include <optional>\n#include <array>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct FibonacciTerritoryCuts {\n    static std::optional<std::vector<int>>\
    \ solve(std::span<const int> p){\n        using namespace transport_detail;Tree\
    \ t(p);std::vector<long long> fib{1,2};\n        while(fib.back()<t.n)fib.push_back(fib.back()+fib[fib.size()-2]);\n\
    \        auto it=std::find(fib.begin(),fib.end(),t.n);if(it==fib.end())return\
    \ {};\n        std::vector<std::vector<std::pair<int,int>>> g(t.n);\n        for(int\
    \ u=0;u<t.n;++u)if(p[u]>=0){g[u].emplace_back(p[u],u);g[p[u]].emplace_back(u,u);}\n\
    \        std::vector<char> cut(t.n);std::vector<int> par(t.n),incoming(t.n),sub(t.n),ans;\n\
    \        std::vector<std::pair<int,int>> work{{0,static_cast<int>(it-fib.begin())}};\n\
    \        while(!work.empty()){auto [s,k]=work.back();work.pop_back();if(k==0)continue;\n\
    \            std::vector<int> q{s};par[s]=-1;for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];sub[u]=1;\n                for(auto [v,id]:g[u])if(v!=par[u]&&!cut[id]){par[v]=u;incoming[v]=id;q.push_back(v);}\n\
    \            }\n            int x=-1;long long a=fib[k-1],b=fib[k]-a;\n      \
    \      for(auto j=q.rbegin();j!=q.rend();++j){int u=*j;if(par[u]>=0){sub[par[u]]+=sub[u];if(sub[u]==a||sub[u]==b)x=u;}}\n\
    \            if(x<0)return {};\n            int id=incoming[x];cut[id]=1;ans.push_back(id);\n\
    \            int l=k-1,r=std::max(0,k-2);if(sub[x]!=a)std::swap(l,r);\n      \
    \      work.emplace_back(x,l);work.emplace_back(par[x],r);\n        }\n      \
    \  return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciTerritoryCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciTerritoryCuts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <array>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct FibonacciTerritoryCuts {\n\
    \    static std::optional<std::vector<int>> solve(std::span<const int> p){\n \
    \       using namespace transport_detail;Tree t(p);std::vector<long long> fib{1,2};\n\
    \        while(fib.back()<t.n)fib.push_back(fib.back()+fib[fib.size()-2]);\n \
    \       auto it=std::find(fib.begin(),fib.end(),t.n);if(it==fib.end())return {};\n\
    \        std::vector<std::vector<std::pair<int,int>>> g(t.n);\n        for(int\
    \ u=0;u<t.n;++u)if(p[u]>=0){g[u].emplace_back(p[u],u);g[p[u]].emplace_back(u,u);}\n\
    \        std::vector<char> cut(t.n);std::vector<int> par(t.n),incoming(t.n),sub(t.n),ans;\n\
    \        std::vector<std::pair<int,int>> work{{0,static_cast<int>(it-fib.begin())}};\n\
    \        while(!work.empty()){auto [s,k]=work.back();work.pop_back();if(k==0)continue;\n\
    \            std::vector<int> q{s};par[s]=-1;for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];sub[u]=1;\n                for(auto [v,id]:g[u])if(v!=par[u]&&!cut[id]){par[v]=u;incoming[v]=id;q.push_back(v);}\n\
    \            }\n            int x=-1;long long a=fib[k-1],b=fib[k]-a;\n      \
    \      for(auto j=q.rbegin();j!=q.rend();++j){int u=*j;if(par[u]>=0){sub[par[u]]+=sub[u];if(sub[u]==a||sub[u]==b)x=u;}}\n\
    \            if(x<0)return {};\n            int id=incoming[x];cut[id]=1;ans.push_back(id);\n\
    \            int l=k-1,r=std::max(0,k-2);if(sub[x]!=a)std::swap(l,r);\n      \
    \      work.emplace_back(x,l);work.emplace_back(par[x],r);\n        }\n      \
    \  return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FibonacciTerritoryCuts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FibonacciTerritoryCuts.hpp
layout: document
title: "\u30D5\u30A3\u30DC\u30CA\u30C3\u30C1\u9802\u70B9\u6570\u306E\u4E8C\u90E8\u5206\
  \u6728\u3078\u306E\u518D\u5E30\u5206\u5272"
---

## 問題

木を一本ずつ切り、切るたびにできる各区域の駅数をフィボナッチ数に保ちながら、一駅ずつに分割できるかと切断順を求める。

## API

`FibonacciTerritoryCuts::solve(parent)` は `optional<vector<int>>`。根を `-1` とする親列に対し、返す各駅番号はその駅から親へ伸びる辺の切断を表す。空でない木専用。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

サイズ $F_k$ を分けるには $F_{k-1},F_{k-2}$ の二部が必要。候補の辺を任意に選べることをサイズの帰納法で示す。異なる候補二辺の小さい側は等サイズで交差せず、両辺を切ると二端と中央のサイズは $F_{k-2},F_{k-3},F_{k-2}$ になる。どちらを先にしても大きい側には他方の合法な切断が残り、帰納法でその切断を選べる。従って成功条件は三部分全ての分割可能性で共通。二駅以下は直接処理できる。各分割レベルで全体を線形走査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FibonacciTerritoryCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,1,2,3};
    auto r=FibonacciTerritoryCuts::solve(p);
    assert(r && r->size()==4);
}
~~~
{% endraw %}
