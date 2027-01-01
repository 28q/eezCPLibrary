---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_18.cpp
    title: tests/sequence_transport/batch2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_18.cpp
    title: tests/sequence_transport/official2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatableRoadBitAndFares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatableRoadBitAndFares.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatableRoadBitAndFares.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatableRoadBitAndFares.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RepeatableRoadBitAndFares.hpp\"\
    \n#include <numeric>\n#include <optional>\n\nnamespace eez::daily {\nstruct BitAndFareRoad{int\
    \ u,v;std::uint32_t fare;};\nclass RepeatableRoadBitAndFares{\n    std::vector<int>\
    \ root_;std::vector<std::uint32_t> fare_;\npublic:\n    RepeatableRoadBitAndFares(int\
    \ n,const std::vector<BitAndFareRoad>& roads){\n        using namespace transport_detail;check(n>=0);root_.resize(n);std::iota(root_.begin(),root_.end(),0);std::vector<int>\
    \ sz(n,1);\n        auto find=[&](int u){while(root_[u]!=u){root_[u]=root_[root_[u]];u=root_[u];}return\
    \ u;};\n        for(auto [x,y,w]:roads){(void)w;check(x>=0 && x<n && y>=0 && y<n);int\
    \ a=find(x),b=find(y);\n            if(a!=b){if(sz[a]<sz[b])std::swap(a,b);root_[b]=a;sz[a]+=sz[b];}}\n\
    \        for(int i=0;i<n;++i)root_[i]=find(i);\n        fare_.assign(n,std::numeric_limits<std::uint32_t>::max());for(auto\
    \ e:roads)fare_[root_[e.u]]&=e.fare;\n    }\n    std::optional<std::uint32_t>\
    \ query(int a,int b)const{\n        int n=transport_detail::size(root_.size());transport_detail::check(a>=0\
    \ && a<n && b>=0 && b<n);\n        if(a==b)return 0;\n        if(root_[a]!=root_[b])return\
    \ std::nullopt;\n        return fare_[root_[a]];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatableRoadBitAndFares.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatableRoadBitAndFares.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <optional>\n\
    \nnamespace eez::daily {\nstruct BitAndFareRoad{int u,v;std::uint32_t fare;};\n\
    class RepeatableRoadBitAndFares{\n    std::vector<int> root_;std::vector<std::uint32_t>\
    \ fare_;\npublic:\n    RepeatableRoadBitAndFares(int n,const std::vector<BitAndFareRoad>&\
    \ roads){\n        using namespace transport_detail;check(n>=0);root_.resize(n);std::iota(root_.begin(),root_.end(),0);std::vector<int>\
    \ sz(n,1);\n        auto find=[&](int u){while(root_[u]!=u){root_[u]=root_[root_[u]];u=root_[u];}return\
    \ u;};\n        for(auto [x,y,w]:roads){(void)w;check(x>=0 && x<n && y>=0 && y<n);int\
    \ a=find(x),b=find(y);\n            if(a!=b){if(sz[a]<sz[b])std::swap(a,b);root_[b]=a;sz[a]+=sz[b];}}\n\
    \        for(int i=0;i<n;++i)root_[i]=find(i);\n        fare_.assign(n,std::numeric_limits<std::uint32_t>::max());for(auto\
    \ e:roads)fare_[root_[e.u]]&=e.fare;\n    }\n    std::optional<std::uint32_t>\
    \ query(int a,int b)const{\n        int n=transport_detail::size(root_.size());transport_detail::check(a>=0\
    \ && a<n && b>=0 && b<n);\n        if(a==b)return 0;\n        if(root_[a]!=root_[b])return\
    \ std::nullopt;\n        return fare_[root_[a]];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RepeatableRoadBitAndFares.hpp
  requiredBy:
  - tests/sequence_transport/batch2_18.cpp
  - tests/sequence_transport/official2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatableRoadBitAndFares.hpp
layout: document
title: "\u4EFB\u610F\u56DE\u306E\u8FBA\u901A\u904E\u3092\u8A31\u3059\u6B69\u9053\u8FBA\
  \u91CD\u307F\u306E\u30D3\u30C3\u30C8AND\u6700\u5C0F\u5316"
---

## 問題

非負のビット運賃を持つ無向道路網で、何度でも辺を辿れる。移動で使った全運賃の AND を最小化する全端点対問い合わせに答える。

## API

`RepeatableRoadBitAndFares(n, roads)`。`BitAndFareRoad{u,v,uint32_t fare}` を渡し `query(a,b)`。同じ駅なら空の移動の費用 0 を返す規約。

## 計算量

構築時間 $O((N+M)\alpha(N))$、空間 $O(N)$。クエリ $O(1)$。

## なぜ正しいか

異なる二頂点が同じ成分なら、成分の全道路を寄り道で通ってから目的地に着ける。使用辺を増やすほど AND は増えないので、成分全体の AND が達成可能な下限である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatableRoadBitAndFares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    RepeatableRoadBitAndFares a(3,{{0,1,7},{0,2,4}});
    assert(a.query(0,1)==4);
}
~~~
{% endraw %}
