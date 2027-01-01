---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleModeSwitchTrip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleModeSwitchTrip.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleModeSwitchTrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleModeSwitchTrip.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SingleModeSwitchTrip.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,int>\
    \ single_switch_trip(const std::vector<std::vector<std::uint32_t>>&d,std::uint32_t\
    \ a,std::uint32_t b,std::uint32_t c,int s,int t){\n    using namespace transport_detail;int\
    \ n=size(d.size());check(s>=0&&s<n&&t>=0&&t<n);for(auto& row:d)check(row.size()==d.size());\n\
    \    constexpr U hi=std::numeric_limits<U>::max();auto shortest=[&](int start,bool\
    \ rev){\n        std::vector<std::optional<U>>p(n);std::vector<bool>done(n);p[start]=0;\n\
    \        for(int it=0;it<n;++it){int u=-1;for(int j=0;j<n;++j)if(p[j]&&!done[j]&&(u<0||*p[j]<*p[u]))u=j;\n\
    \            if(u<0)break;\n            done[u]=true;\n            for(int v=0;v<n;++v){U\
    \ w=rev?U(d[v][u])*b+c:U(d[u][v])*a;\n                if(*p[u]<=hi-w){U x=*p[u]+w;if(!p[v]||x<*p[v])p[v]=x;}}}return\
    \ p;};\n    auto p=shortest(s,false),q=shortest(t,true);int at=-1;U val=0;for(int\
    \ i=0;i<n;++i)if(p[i]&&q[i]&&*p[i]<=hi-*q[i]){\n        U x=*p[i]+*q[i];if(at<0||x<val){at=i;val=x;}}\n\
    \    if(at<0)throw std::overflow_error(\"switch trip total fare\");\n    return\
    \ {val,at};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleModeSwitchTrip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleModeSwitchTrip.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t,int> single_switch_trip(const\
    \ std::vector<std::vector<std::uint32_t>>&d,std::uint32_t a,std::uint32_t b,std::uint32_t\
    \ c,int s,int t){\n    using namespace transport_detail;int n=size(d.size());check(s>=0&&s<n&&t>=0&&t<n);for(auto&\
    \ row:d)check(row.size()==d.size());\n    constexpr U hi=std::numeric_limits<U>::max();auto\
    \ shortest=[&](int start,bool rev){\n        std::vector<std::optional<U>>p(n);std::vector<bool>done(n);p[start]=0;\n\
    \        for(int it=0;it<n;++it){int u=-1;for(int j=0;j<n;++j)if(p[j]&&!done[j]&&(u<0||*p[j]<*p[u]))u=j;\n\
    \            if(u<0)break;\n            done[u]=true;\n            for(int v=0;v<n;++v){U\
    \ w=rev?U(d[v][u])*b+c:U(d[u][v])*a;\n                if(*p[u]<=hi-w){U x=*p[u]+w;if(!p[v]||x<*p[v])p[v]=x;}}}return\
    \ p;};\n    auto p=shortest(s,false),q=shortest(t,true);int at=-1;U val=0;for(int\
    \ i=0;i<n;++i)if(p[i]&&q[i]&&*p[i]<=hi-*q[i]){\n        U x=*p[i]+*q[i];if(at<0||x<val){at=i;val=x;}}\n\
    \    if(at<0)throw std::overflow_error(\"switch trip total fare\");\n    return\
    \ {val,at};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleModeSwitchTrip.hpp
  requiredBy:
  - tests/sequence_transport/official2_04.cpp
  - tests/sequence_transport/batch2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleModeSwitchTrip.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u8FBA\u8CBB\u7528\u4F53\u7CFB\u3092\u9014\u4E2D\u3067\
  \u4E00\u5EA6\u5909\u66F4\u3059\u308B\u6700\u77ED\u8DEF"
---

## 問題

非対称も許す都市間距離表に対し、前半と後半で料金規則が異なる移動の最少料金と乗換地点。

## API

`single_switch_trip(dist,a,b,c,s,t)`。`uint32_t` 距離の正方行列。車は距離×`a`、列車は距離×`b`+`c`、車→列車だけが許される。`(uint64_t最少料金,最小番号の最適切替点)` を返す。最適値が範囲外なら `overflow_error`。

## 計算量

時間 $O(N^2)$、入力以外の空間 $O(N)$。

## なぜ正しいか

切替点を $v$ とすると、前半の順向き車最短路と後半の逆向き列車最短路は独立に選べる。密な二つのグラフで各一度 Dijkstra 法を行い、和の最小を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleModeSwitchTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>d{{0,1,8},{4,0,1},{4,5,0}};
    assert(single_switch_trip(d,5,2,1,0,2).first==6);
}
~~~
{% endraw %}
