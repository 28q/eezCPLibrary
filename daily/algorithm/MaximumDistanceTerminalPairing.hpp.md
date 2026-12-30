---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDistanceTerminalPairing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumDistanceTerminalPairing.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumDistanceTerminalPairing.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDistanceTerminalPairing.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 5 \"daily/algorithm/MaximumDistanceTerminalPairing.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct MaximumDistanceTerminalPairing {\n    struct Result{std::uint64_t\
    \ total=0;std::vector<std::pair<int,int>> pairs;};\n    static Result solve(std::span<const\
    \ int> p,std::span<const int> marked,std::span<const std::uint32_t> length){\n\
    \        using namespace transport_detail;Tree t(p);Preorder po(t);check(length.size()==p.size()&&marked.size()%2==0);int\
    \ s=size(marked.size());std::vector<int> sub(t.n),a;\n        for(int u:marked){check(0<=u&&u<t.n&&!sub[u]);sub[u]=1;}\n\
    \        for(int v:po.at)if(sub[v])a.push_back(v);\n        Result r;for(int i=0;i<s/2;++i)r.pairs.emplace_back(a[i],a[i+s/2]);\n\
    \        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int v=*i;if(p[v]>=0){\n\
    \            r.total=add(r.total,U(std::min(sub[v],s-sub[v]))*length[v]);sub[p[v]]+=sub[v];}}\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumDistanceTerminalPairing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDistanceTerminalPairing.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MaximumDistanceTerminalPairing {\n    struct Result{std::uint64_t\
    \ total=0;std::vector<std::pair<int,int>> pairs;};\n    static Result solve(std::span<const\
    \ int> p,std::span<const int> marked,std::span<const std::uint32_t> length){\n\
    \        using namespace transport_detail;Tree t(p);Preorder po(t);check(length.size()==p.size()&&marked.size()%2==0);int\
    \ s=size(marked.size());std::vector<int> sub(t.n),a;\n        for(int u:marked){check(0<=u&&u<t.n&&!sub[u]);sub[u]=1;}\n\
    \        for(int v:po.at)if(sub[v])a.push_back(v);\n        Result r;for(int i=0;i<s/2;++i)r.pairs.emplace_back(a[i],a[i+s/2]);\n\
    \        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int v=*i;if(p[v]>=0){\n\
    \            r.total=add(r.total,U(std::min(sub[v],s-sub[v]))*length[v]);sub[p[v]]+=sub[v];}}\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumDistanceTerminalPairing.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumDistanceTerminalPairing.hpp
layout: document
title: "\u6728\u306E\u7AEF\u70B9\u96C6\u5408\u306E\u30DA\u30A2\u5206\u5272\u3067\u6728\
  \u8DDD\u96E2\u548C\u3092\u6700\u5927\u5316"
---

## 問題

木上の相異なる偶数個の指定駅を二駅ずつ組み、各対の距離の総和を最大にする組と値を求める。

## API

`MaximumDistanceTerminalPairing::solve(parent, marked, length)`。`length[v]` は親辺の非負 32 bit 長で根の値は無視。重複なし・偶数個の 0 始まり駅を指定する。`total` が 64 bit に収まらなければ `overflow_error`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

指定駅が全体で $2k$ 個、ある辺の片側に $s$ 個あれば、その辺を通せる組は高々 $\min(s,2k-s)$ 個。DFS 順で指定駅を円周に並べ、正反対の $k$ 番離れた駅同士を組む。部分木は連続区間なのでどの辺でも小さい側の全駅が反対側と組み、全ての上界を同時に満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumDistanceTerminalPairing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0,0}, mark{0,1,2,3};
    const std::vector<std::uint32_t> w{0,1,2,3};
    auto z=MaximumDistanceTerminalPairing::solve(p,mark,w);
    assert(z.total==6 && z.pairs.size()==2);
}
~~~
{% endraw %}
