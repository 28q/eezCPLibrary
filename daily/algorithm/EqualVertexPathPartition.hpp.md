---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_32.cpp
    title: tests/sequence_transport/batch2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_32.cpp
    title: tests/sequence_transport/official2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualVertexPathPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualVertexPathPartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualVertexPathPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualVertexPathPartition.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EqualVertexPathPartition.hpp\"\
    \n#include <optional>\n#include <array>\n\nnamespace eez::daily {\nstruct EqualVertexPathPartition\
    \ {\n    using Paths=std::vector<std::vector<int>>;\n    static std::optional<Paths>\
    \ partition(std::span<const int> p,int k){\n        transport_detail::Tree t(p);transport_detail::check(k>0);if(t.n%k)return\
    \ {};\n        std::vector<int>s(t.n,1),degree(t.n);std::vector<std::array<int,2>>\
    \ g(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it,v=p[u];if(v<0)continue;s[v]+=s[u];\n\
    \            if(s[u]%k){if(degree[u]>=2||degree[v]>=2)return {};g[u][degree[u]++]=v;g[v][degree[v]++]=u;}}\n\
    \        Paths ans;std::vector<bool> seen(t.n);for(int i=0;i<t.n;++i)if(!seen[i]&&degree[i]<2){std::vector<int>\
    \ path;int last=-1,u=i;\n            while(u>=0){seen[u]=true;path.push_back(u);int\
    \ next=-1;for(int j=0;j<degree[u];++j)if(g[u][j]!=last)next=g[u][j];last=u;u=next;}\n\
    \            if(int(path.size())!=k)return {};\n            ans.push_back(std::move(path));}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualVertexPathPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualVertexPathPartition.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <array>\n\
    \nnamespace eez::daily {\nstruct EqualVertexPathPartition {\n    using Paths=std::vector<std::vector<int>>;\n\
    \    static std::optional<Paths> partition(std::span<const int> p,int k){\n  \
    \      transport_detail::Tree t(p);transport_detail::check(k>0);if(t.n%k)return\
    \ {};\n        std::vector<int>s(t.n,1),degree(t.n);std::vector<std::array<int,2>>\
    \ g(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it,v=p[u];if(v<0)continue;s[v]+=s[u];\n\
    \            if(s[u]%k){if(degree[u]>=2||degree[v]>=2)return {};g[u][degree[u]++]=v;g[v][degree[v]++]=u;}}\n\
    \        Paths ans;std::vector<bool> seen(t.n);for(int i=0;i<t.n;++i)if(!seen[i]&&degree[i]<2){std::vector<int>\
    \ path;int last=-1,u=i;\n            while(u>=0){seen[u]=true;path.push_back(u);int\
    \ next=-1;for(int j=0;j<degree[u];++j)if(g[u][j]!=last)next=g[u][j];last=u;u=next;}\n\
    \            if(int(path.size())!=k)return {};\n            ans.push_back(std::move(path));}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EqualVertexPathPartition.hpp
  requiredBy:
  - tests/sequence_transport/official2_32.cpp
  - tests/sequence_transport/batch2_32.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualVertexPathPartition.hpp
layout: document
title: "\u6728\u306E\u5168\u9802\u70B9\u3092 K \u9802\u70B9\u306E\u9802\u70B9\u7D20\
  \u30D1\u30B9\u3078\u5206\u89E3"
---

## 問題

木と正の $K$ が与えられる。全駅を、それぞれちょうど $K$ 個の駅を通る互いに頂点素な単純路に分割できるか判定し、可能なら分割を一つ求める。

## API

`partition(parent,k)` は各路線を端から並べた `optional<vector<vector<int>>>` として返す。$K=1$ なら一駅ずつ。頂点を分割するので路線間で頂点を共有しない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

頂点 $v$ の下の駅がちょうど $K$ の倍数なら、その部分木から親側へ路線を伸ばすことはできない。辺を横切る唯一の路線があるとすれば、その片側は $1$ 以上 $K-1$ 以下の駅を使うからである。逆も同様で、どの親辺を使うかは部分木サイズの余りだけで強制される。この強制森の各成分に対して次数が二以下で、ちょうど $K$ 駅かを検査し端から復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualVertexPathPartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2,3,4};auto a=EqualVertexPathPartition::partition(p,3);
    assert(a && a->size()==2 && (*a)[0].size()==3);
}
~~~
{% endraw %}
