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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathStationMexProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathStationMexProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreePathStationMexProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathStationMexProfile.hpp.html\n\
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
    };\n}\n#line 5 \"daily/algorithm/TreePathStationMexProfile.hpp\"\n#include <array>\n\
    \nnamespace eez::daily {\nstruct TreePathStationMexProfile {\n    static std::vector<std::uint64_t>\
    \ solve(int n,std::span<const std::pair<int,int>> edges){\n        using namespace\
    \ transport_detail;check(n>0&&size(edges.size())==n-1);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [a,b]:edges){check(0<=a&&a<n&&0<=b&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \        std::vector<int> p(n,-2),q{0};p[0]=-1;for(std::size_t i=0;i<q.size();++i)\n\
    \            for(int v:g[q[i]])if(p[v]==-2){p[v]=q[i];q.push_back(v);}\n     \
    \   check(size(q.size())==n);Tree t(p);Preorder po(t);std::vector<int> branch(n);\n\
    \        auto sz=[&](int v){return po.past[v]-po.first[v];};auto choose=[](int\
    \ a)->U{return U(a)*(a-1)/2;};\n        std::vector<U> all(std::size_t(n)+1);all[0]=all[1]=choose(n);\n\
    \        for(int v:t.child[0])all[1]-=choose(sz(v));\n        for(int v:t.order)if(v)branch[v]=p[v]==0?v:branch[p[v]];\n\
    \        std::array<int,2> tip{-1,-1};\n        for(int v=1;v<n;++v){int i=0;while(i<2&&tip[i]>=0&&branch[tip[i]]!=branch[v])++i;\n\
    \            if(i==2)break;\n            if(tip[i]<0||po.contains(tip[i],v))tip[i]=v;else\
    \ if(!po.contains(v,tip[i]))break;\n            all[v+1]=U(sz(tip[0]))*(tip[1]<0?n-sz(branch[tip[0]]):sz(tip[1]));\n\
    \        }\n        for(int k=0;k<n;++k)all[k]-=all[k+1];\n        return all;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathStationMexProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathStationMexProfile.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include <utility>\n#include <array>\n\
    \nnamespace eez::daily {\nstruct TreePathStationMexProfile {\n    static std::vector<std::uint64_t>\
    \ solve(int n,std::span<const std::pair<int,int>> edges){\n        using namespace\
    \ transport_detail;check(n>0&&size(edges.size())==n-1);std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [a,b]:edges){check(0<=a&&a<n&&0<=b&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \        std::vector<int> p(n,-2),q{0};p[0]=-1;for(std::size_t i=0;i<q.size();++i)\n\
    \            for(int v:g[q[i]])if(p[v]==-2){p[v]=q[i];q.push_back(v);}\n     \
    \   check(size(q.size())==n);Tree t(p);Preorder po(t);std::vector<int> branch(n);\n\
    \        auto sz=[&](int v){return po.past[v]-po.first[v];};auto choose=[](int\
    \ a)->U{return U(a)*(a-1)/2;};\n        std::vector<U> all(std::size_t(n)+1);all[0]=all[1]=choose(n);\n\
    \        for(int v:t.child[0])all[1]-=choose(sz(v));\n        for(int v:t.order)if(v)branch[v]=p[v]==0?v:branch[p[v]];\n\
    \        std::array<int,2> tip{-1,-1};\n        for(int v=1;v<n;++v){int i=0;while(i<2&&tip[i]>=0&&branch[tip[i]]!=branch[v])++i;\n\
    \            if(i==2)break;\n            if(tip[i]<0||po.contains(tip[i],v))tip[i]=v;else\
    \ if(!po.contains(v,tip[i]))break;\n            all[v+1]=U(sz(tip[0]))*(tip[1]<0?n-sz(branch[tip[0]]):sz(tip[1]));\n\
    \        }\n        for(int k=0;k<n;++k)all[k]-=all[k+1];\n        return all;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreePathStationMexProfile.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreePathStationMexProfile.hpp
layout: document
title: "\u5358\u7D14\u8DEF\u4E0A\u306E\u99C5\u756A\u53F7 MEX \u5225\u306E\u65C5\u7A0B\
  \u6570"
---

## 問題

0 から連続した番号を持つ木の駅間で、旅程中に現れない最小の駅番号ごとに、相異なる二駅の順序なし対の個数を求める。

## API

`TreePathStationMexProfile::solve(n, edges)`。頂点番号は $0,\ldots,N-1$。長さ $N+1$ の配列で駅対を重複なく数える。一駅だけの木では全て 0。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

$0,\ldots,k-1$ を全部通る駅対数を $F_k$ とすると、答えは $F_k-F_{k+1}$。0 を根にすると、必須駅は高々二つの異なる根の枝に分かれ、その各枝で一つの祖先鎖に乗る必要がある。DFS 区間で鎖を延長できるかを判定する。二枝なら端点側の部分木サイズの積、一枝ならその最深点の部分木サイズとその根分岐の外の駅数の積になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePathStationMexProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    assert((TreePathStationMexProfile::solve(3,e)==std::vector<std::uint64_t>{1,0,1,1}));
}
~~~
{% endraw %}
