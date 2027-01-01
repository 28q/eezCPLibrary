---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportRootIndex.hpp
    title: daily/algorithm/detail/TransportRootIndex.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RootShortcutEccentricityProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootShortcutEccentricityProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/RootShortcutEccentricityProfile.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RootShortcutEccentricityProfile.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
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
    };\n}\n#line 4 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily::transport_detail {\n// Rooted order, subtree intervals,\
    \ LCA and upward jumps in a single index.\nstruct RootIndex {\n    Tree tree;Preorder\
    \ po;std::vector<std::vector<int>> up;\n    explicit RootIndex(std::span<const\
    \ int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/RootShortcutEccentricityProfile.hpp\"\
    \n\nnamespace eez::daily {\nstruct RootShortcutEccentricityProfile {\n    static\
    \ std::vector<int> profile(const std::vector<int>& p){\n        transport_detail::RootIndex\
    \ q(p);auto& t=q.tree;int n=t.n;\n        std::vector<int> radius(n,-1),ans(n);int\
    \ a=-1,b=-1,d=0,at=n;\n        for(int h=n;h-->0;){\n            while(at&&t.depth[t.order[at-1]]>h){int\
    \ v=t.order[--at];if(a<0){a=b=v;continue;}\n                int x=q.distance(a,v),y=q.distance(b,v);if(x>=y&&x>d){b=v;d=x;}else\
    \ if(y>d){a=v;d=y;}}\n            if(a>=0)radius[h]=d/2+d%2;\n        }\n    \
    \    for(int j=0;j<n;++j){int lo=-1,hi=n-1;while(hi-lo>1){int h=lo+(hi-lo)/2;\n\
    \            if(radius[h]<0||radius[h]<=h-(j+1))hi=h;else lo=h;}ans[j]=hi;}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootShortcutEccentricityProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RootShortcutEccentricityProfile.hpp.html\n\
    #include \"detail/TransportRootIndex.hpp\"\n\nnamespace eez::daily {\nstruct RootShortcutEccentricityProfile\
    \ {\n    static std::vector<int> profile(const std::vector<int>& p){\n       \
    \ transport_detail::RootIndex q(p);auto& t=q.tree;int n=t.n;\n        std::vector<int>\
    \ radius(n,-1),ans(n);int a=-1,b=-1,d=0,at=n;\n        for(int h=n;h-->0;){\n\
    \            while(at&&t.depth[t.order[at-1]]>h){int v=t.order[--at];if(a<0){a=b=v;continue;}\n\
    \                int x=q.distance(a,v),y=q.distance(b,v);if(x>=y&&x>d){b=v;d=x;}else\
    \ if(y>d){a=v;d=y;}}\n            if(a>=0)radius[h]=d/2+d%2;\n        }\n    \
    \    for(int j=0;j<n;++j){int lo=-1,hi=n-1;while(hi-lo>1){int h=lo+(hi-lo)/2;\n\
    \            if(radius[h]<0||radius[h]<=h-(j+1))hi=h;else lo=h;}ans[j]=hi;}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RootShortcutEccentricityProfile.hpp
  requiredBy:
  - tests/sequence_transport/batch2_41.cpp
  - tests/sequence_transport/official2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RootShortcutEccentricityProfile.hpp
layout: document
title: "\u8FFD\u52A0\u8FBA\u9577\u3054\u3068\u306B\u6839\u306E\u96E2\u5FC3\u5EA6\u3092\
  \u6700\u5C0F\u5316\u3059\u308B\u6728\u3078\u306E\u4E00\u8FBA\u8FFD\u52A0"
---

## 問題

各辺の長さが1の木に新しい辺を一本追加する。追加辺長ごとに、根から全駅への最大最短距離を最小にした値を求める。

## API

`profile(parent)`。根だけ親が −1。返す配列の `x-1` 番目が辺長 $x$ に対する答え。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

短縮に使えるのは根に近い端から遠い端への向きだけで、近い端を根に変えても悪化しない。偏心度を $h$ 以下にするには、元の深さが $h$ を超える頂点を追加先から半径 $h-x$ で覆えばよい。必要半径はそれらの点の木上の直径の半分の切上げ。深さ降順に直径端点を更新し、可能な $h$ の最小値を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootShortcutEccentricityProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((RootShortcutEccentricityProfile::profile({-1,0,1,2})==std::vector<int>{2,2,3,3}));
}
~~~
{% endraw %}
