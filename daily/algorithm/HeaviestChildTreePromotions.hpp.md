---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_12.cpp
    title: tests/sequence_transport/batch2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_12.cpp
    title: tests/sequence_transport/official2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestChildTreePromotions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestChildTreePromotions.hpp
  bundledCode: "#line 2 \"daily/algorithm/HeaviestChildTreePromotions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestChildTreePromotions.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/HeaviestChildTreePromotions.hpp\"\
    \n#include <set>\n#include <utility>\n\nnamespace eez::daily {\nclass HeaviestChildTreePromotions{\n\
    \    int root_;std::vector<int>p,sz;std::vector<std::int64_t>sum;std::vector<std::set<std::pair<int,int>>>children;\n\
    \    void valid(int v)const{transport_detail::check(v>=0&&static_cast<std::size_t>(v)<p.size());}\n\
    public:\n    HeaviestChildTreePromotions(const std::vector<int>&parent,const std::vector<std::int32_t>&weight)\n\
    \        :root_(-1),p(parent),sz(parent.size(),1),sum(weight.begin(),weight.end()),children(parent.size()){\n\
    \        using namespace transport_detail;check(parent.size()==weight.size());if(parent.empty())return;Tree\
    \ t(parent);root_=t.root;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]>=0){sz[p[v]]+=sz[v];sum[p[v]]+=sum[v];children[p[v]].emplace(-sz[v],v);}}}\n\
    \    int root()const{return root_;}\n    int parent_of(int v)const{valid(v);return\
    \ p[v];}\n    int subtree_size(int v)const{valid(v);return sz[v];}\n    std::int64_t\
    \ subtree_weight(int v)const{valid(v);return sum[v];}\n    int promote(int v){valid(v);if(children[v].empty())return\
    \ -1;int u=children[v].begin()->second,par=p[v];\n        children[v].erase(children[v].begin());if(par>=0)children[par].erase({-sz[v],v});\n\
    \        int whole=sz[v];auto mass=sum[v];sz[v]-=sz[u];sum[v]-=sum[u];sz[u]=whole;sum[u]=mass;\n\
    \        p[u]=par;p[v]=u;children[u].emplace(-sz[v],v);if(par<0)root_=u;else children[par].emplace(-sz[u],u);return\
    \ u;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestChildTreePromotions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestChildTreePromotions.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <set>\n#include <utility>\n\n\
    namespace eez::daily {\nclass HeaviestChildTreePromotions{\n    int root_;std::vector<int>p,sz;std::vector<std::int64_t>sum;std::vector<std::set<std::pair<int,int>>>children;\n\
    \    void valid(int v)const{transport_detail::check(v>=0&&static_cast<std::size_t>(v)<p.size());}\n\
    public:\n    HeaviestChildTreePromotions(const std::vector<int>&parent,const std::vector<std::int32_t>&weight)\n\
    \        :root_(-1),p(parent),sz(parent.size(),1),sum(weight.begin(),weight.end()),children(parent.size()){\n\
    \        using namespace transport_detail;check(parent.size()==weight.size());if(parent.empty())return;Tree\
    \ t(parent);root_=t.root;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(p[v]>=0){sz[p[v]]+=sz[v];sum[p[v]]+=sum[v];children[p[v]].emplace(-sz[v],v);}}}\n\
    \    int root()const{return root_;}\n    int parent_of(int v)const{valid(v);return\
    \ p[v];}\n    int subtree_size(int v)const{valid(v);return sz[v];}\n    std::int64_t\
    \ subtree_weight(int v)const{valid(v);return sum[v];}\n    int promote(int v){valid(v);if(children[v].empty())return\
    \ -1;int u=children[v].begin()->second,par=p[v];\n        children[v].erase(children[v].begin());if(par>=0)children[par].erase({-sz[v],v});\n\
    \        int whole=sz[v];auto mass=sum[v];sz[v]-=sz[u];sum[v]-=sum[u];sz[u]=whole;sum[u]=mass;\n\
    \        p[u]=par;p[v]=u;children[u].emplace(-sz[v],v);if(par<0)root_=u;else children[par].emplace(-sz[u],u);return\
    \ u;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/HeaviestChildTreePromotions.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HeaviestChildTreePromotions.hpp
layout: document
title: "\u6700\u5927\u30B5\u30A4\u30BA\u5B50\u3078\u306E\u6728\u306E\u5C40\u6240\u56DE\
  \u8EE2\u3068\u90E8\u5206\u6728\u30B5\u30A4\u30BA\u30FB\u91CD\u307F\u548C"
---

## 問題

頂点重み付きの根付き木で、指定頂点の最大サイズの子を一段昇格させ、更新後に頂点の部分木和と大きさを得る。

## API

`HeaviestChildTreePromotions(parent, weight)`。`promote(v)` は最大の子（同点は小さい番号）を親にし、昇格した子の番号を返す。葉なら −1。根も更新できる。`subtree_weight(v)`, `subtree_size(v)`, `parent_of(v)`, `root()`。重みは符号付き 32 bit。

## 計算量

構築時間 $O(N\log N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。

## なぜ正しいか

昇格される子 $u$ の新部分木は古い親 $v$ の部分木そのもの。$v$ の新部分木はそこから古い $u$ の部分木を除いたもの。従って変わるサイズ・和はこの二頂点だけで、祖先の集計は不変。各親に「サイズの負値、番号」の順序集合を置けば最大の子の選択、親と子の入替え、祖父の子一覧の更新だけで済む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HeaviestChildTreePromotions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    HeaviestChildTreePromotions t({-1,0,0,1},{1,2,4,8});
    assert(t.promote(0)==1 && t.root()==1 && t.subtree_weight(0)==5 && t.subtree_size(1)==4);
}
~~~
{% endraw %}
