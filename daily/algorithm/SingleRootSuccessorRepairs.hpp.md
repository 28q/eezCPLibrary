---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRootSuccessorRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRootSuccessorRepairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleRootSuccessorRepairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRootSuccessorRepairs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SingleRootSuccessorRepairs.hpp\"\
    \n\nnamespace eez::daily {\nstruct SingleRootSuccessorRepairs {\n    struct Plan{int\
    \ root;std::vector<int> next,changed;};\n    static Plan repair(std::span<const\
    \ int> next){\n        using namespace transport_detail;int n=size(next.size());check(n>0);Plan\
    \ a{-1,{next.begin(),next.end()},{}};for(int v:next)check(0<=v&&v<n);\n      \
    \  std::vector<int> owner(n,-1),rep;for(int i=0;i<n;++i)if(owner[i]<0){int v=i;while(owner[v]<0){owner[v]=i;v=next[v];}\n\
    \            if(owner[v]==i){rep.push_back(v);if(next[v]==v&&a.root<0)a.root=v;}}\n\
    \        if(a.root<0)a.root=rep.front();\n        for(int v:rep)if(a.next[v]!=a.root){a.next[v]=a.root;a.changed.push_back(v);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRootSuccessorRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRootSuccessorRepairs.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct SingleRootSuccessorRepairs\
    \ {\n    struct Plan{int root;std::vector<int> next,changed;};\n    static Plan\
    \ repair(std::span<const int> next){\n        using namespace transport_detail;int\
    \ n=size(next.size());check(n>0);Plan a{-1,{next.begin(),next.end()},{}};for(int\
    \ v:next)check(0<=v&&v<n);\n        std::vector<int> owner(n,-1),rep;for(int i=0;i<n;++i)if(owner[i]<0){int\
    \ v=i;while(owner[v]<0){owner[v]=i;v=next[v];}\n            if(owner[v]==i){rep.push_back(v);if(next[v]==v&&a.root<0)a.root=v;}}\n\
    \        if(a.root<0)a.root=rep.front();\n        for(int v:rep)if(a.next[v]!=a.root){a.next[v]=a.root;a.changed.push_back(v);}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleRootSuccessorRepairs.hpp
  requiredBy:
  - tests/sequence_transport/official2_34.cpp
  - tests/sequence_transport/batch2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleRootSuccessorRepairs.hpp
layout: document
title: "\u5404\u99C5\u306E\u5F8C\u7D9A\u3092\u6700\u5C11\u500B\u5909\u66F4\u3057\u3066\
  \u540C\u3058\u81EA\u30EB\u30FC\u30D7\u6839\u306B\u96C6\u3081\u308B"
---

## 問題

各駅に後続駅が一つある。後続を変更する駅数を最小にして、全駅が最終的に同じ自ループ根へ到達する後続列を一つ求める。

## API

`repair(next)` は非空の 0 始まり後続列から `{root, next, changed}` を作る。木への正規化で返る根だけは自身を指す。元の列は変更しない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

後続をたどるグラフの各弱連結成分には一閉路がある。最終根以外の閉路は最低一辺ずつ変更する必要がある。既に自ループがあればその一つを保って残りをそこへつなぐ。なければ一閉路の代表を新たな自ループとし、ほかの閉路代表を全てそこへ向ける。どちらも必要最少の辺数に一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRootSuccessorRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,3,2};auto a=SingleRootSuccessorRepairs::repair(p);
    assert(a.changed.size()==2 && a.next[a.root]==a.root);
}
~~~
{% endraw %}
