---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InheritanceAndMemberRelations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InheritanceAndMemberRelations.hpp
  bundledCode: "#line 2 \"daily/algorithm/InheritanceAndMemberRelations.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/InheritanceAndMemberRelations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/InheritanceAndMemberRelations.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nclass InheritanceAndMemberRelations\
    \ {\n    std::vector<std::vector<unsigned char>> mask;\n    bool query(int a,int\
    \ b,int bit)const {return (mask.at(a).at(b)&bit)!=0;}\npublic:\n    struct Edge{int\
    \ from,to;bool member;};\n    InheritanceAndMemberRelations(int n,const std::vector<Edge>&\
    \ e){\n        using transport_detail::check;check(n>=0);mask.assign(n,std::vector<unsigned\
    \ char>(n));std::vector<std::vector<std::pair<int,int>>> g(n);\n        for(auto[u,v,h]:e){check(u>=0&&v>=0&&u<n&&v<n);g[u].emplace_back(v,h);}\n\
    \        for(int s=0;s<n;++s){std::vector<std::pair<int,int>> q{{s,0}};mask[s][s]=1;\n\
    \            for(std::size_t i=0;i<q.size();++i){auto[u,k]=q[i];for(auto[v,h]:g[u]){int\
    \ j=k|h,bit=1<<j;\n                if(!(mask[s][v]&bit)){mask[s][v]|=static_cast<unsigned\
    \ char>(bit);q.emplace_back(v,j);}}}}\n    }\n    bool is_a(int a,int b)const{return\
    \ query(a,b,1);}\n    bool has_a(int a,int b)const{return query(a,b,2);}\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InheritanceAndMemberRelations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/InheritanceAndMemberRelations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nclass InheritanceAndMemberRelations {\n    std::vector<std::vector<unsigned\
    \ char>> mask;\n    bool query(int a,int b,int bit)const {return (mask.at(a).at(b)&bit)!=0;}\n\
    public:\n    struct Edge{int from,to;bool member;};\n    InheritanceAndMemberRelations(int\
    \ n,const std::vector<Edge>& e){\n        using transport_detail::check;check(n>=0);mask.assign(n,std::vector<unsigned\
    \ char>(n));std::vector<std::vector<std::pair<int,int>>> g(n);\n        for(auto[u,v,h]:e){check(u>=0&&v>=0&&u<n&&v<n);g[u].emplace_back(v,h);}\n\
    \        for(int s=0;s<n;++s){std::vector<std::pair<int,int>> q{{s,0}};mask[s][s]=1;\n\
    \            for(std::size_t i=0;i<q.size();++i){auto[u,k]=q[i];for(auto[v,h]:g[u]){int\
    \ j=k|h,bit=1<<j;\n                if(!(mask[s][v]&bit)){mask[s][v]|=static_cast<unsigned\
    \ char>(bit);q.emplace_back(v,j);}}}}\n    }\n    bool is_a(int a,int b)const{return\
    \ query(a,b,1);}\n    bool has_a(int a,int b)const{return query(a,b,2);}\n};\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/InheritanceAndMemberRelations.hpp
  requiredBy:
  - tests/sequence_transport/official2_42.cpp
  - tests/sequence_transport/batch2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InheritanceAndMemberRelations.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u63A8\u79FB\u7684\u95A2\u4FC2\u306E\u7D14\u7C8B\u5230\
  \u9054\u3068\u7B2C\u4E8C\u7A2E\u3092\u542B\u3080\u5230\u9054\u5224\u5B9A"
---

## 問題

公開されたクラス間の継承とメンバ所有辺を与える。指定クラス間で純粋な継承、または所有を一段以上含む型関係が成り立つか求める。

## API

`InheritanceAndMemberRelations(n, edges)`。`Edge{from,to,member}` は真なら所有、偽なら継承。`is_a(a,b)` は空辺も可、`has_a(a,b)` は少なくとも一本の所有辺が必要。

## 計算量

構築時間 $O(N(N+M))$、空間 $O(N^2+M)$。照会 $O(1)$。

## なぜ正しいか

継承だけの経路か、途中に所有を含む経路かの二状態を使う。継承辺は状態を変えず、所有辺は到着時に必ず所有ありにする。各始点から有限な二状態の全てを探索すれば両関係を独立に得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InheritanceAndMemberRelations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    InheritanceAndMemberRelations r(3,{{0,1,true},{1,2,false}});
    assert(r.has_a(0,2) && !r.is_a(0,2) && r.is_a(1,1));
}
~~~
{% endraw %}
