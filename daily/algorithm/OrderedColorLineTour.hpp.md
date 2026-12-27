---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedColorLineTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedColorLineTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedColorLineTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedColorLineTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrderedColorLineTour.hpp\"\
    \n#include <map>\n#include <utility>\n\nnamespace eez::daily {\nstruct LineColorItem{std::int32_t\
    \ coordinate,color;};\ninline std::uint64_t ordered_color_line_tour(std::span<const\
    \ LineColorItem>items,std::int32_t start,std::int32_t finish){\n    using namespace\
    \ transport_detail;size(items.size());using I=std::int32_t;std::map<I,std::pair<I,I>>\
    \ ext;\n    for(auto [x,c]:items){auto [it,fresh]=ext.emplace(c,std::pair{x,x});if(!fresh){auto&\
    \ [l,r]=it->second;l=std::min(l,x);r=std::max(r,x);}}\n    auto gap=[](I a,I b)->U{return\
    \ a<b?std::int64_t(b)-a:std::int64_t(a)-b;};I from_l=start,from_r=start;U x=0,y=0;\n\
    \    for(auto [color,p]:ext){(void)color;auto [l,r]=p;U width=gap(l,r);\n    \
    \    U end_l=std::min(x+gap(from_l,r),y+gap(from_r,r))+width;\n        U end_r=std::min(x+gap(from_l,l),y+gap(from_r,l))+width;\n\
    \        x=end_l;y=end_r;from_l=l;from_r=r;}\n    return std::min(x+gap(from_l,finish),y+gap(from_r,finish));\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedColorLineTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedColorLineTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct LineColorItem{std::int32_t coordinate,color;};\n\
    inline std::uint64_t ordered_color_line_tour(std::span<const LineColorItem>items,std::int32_t\
    \ start,std::int32_t finish){\n    using namespace transport_detail;size(items.size());using\
    \ I=std::int32_t;std::map<I,std::pair<I,I>> ext;\n    for(auto [x,c]:items){auto\
    \ [it,fresh]=ext.emplace(c,std::pair{x,x});if(!fresh){auto& [l,r]=it->second;l=std::min(l,x);r=std::max(r,x);}}\n\
    \    auto gap=[](I a,I b)->U{return a<b?std::int64_t(b)-a:std::int64_t(a)-b;};I\
    \ from_l=start,from_r=start;U x=0,y=0;\n    for(auto [color,p]:ext){(void)color;auto\
    \ [l,r]=p;U width=gap(l,r);\n        U end_l=std::min(x+gap(from_l,r),y+gap(from_r,r))+width;\n\
    \        U end_r=std::min(x+gap(from_l,l),y+gap(from_r,l))+width;\n        x=end_l;y=end_r;from_l=l;from_r=r;}\n\
    \    return std::min(x+gap(from_l,finish),y+gap(from_r,finish));\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderedColorLineTour.hpp
  requiredBy:
  - tests/sequence_transport/batch2_05.cpp
  - tests/sequence_transport/official2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedColorLineTour.hpp
layout: document
title: "\u8272\u756A\u53F7\u9806\u306B\u76F4\u7DDA\u4E0A\u306E\u54C1\u3092\u3059\u3079\
  \u3066\u56DE\u53CE\u3057\u3066\u623B\u308B\u6700\u77ED\u8DDD\u96E2"
---

## 問題

始点、終点、色付きの地点が与えられる。色が昇順になる順に全品を回収し終点まで進む最短距離。

## API

`ordered_color_line_tour(items,start,finish)`。`LineColorItem{coordinate,color}` は 32 ビット符号付き、同じ座標・色を許す。色を昇順に回収し、途中で他の色を通り過ぎてよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

同色をすべて回収するには、その色の最左・最右地点を両方訪れる必要十分がある。その一群の訪問を一方の端で終える最小費用だけを保持し、前の色の二状態から両端を貫く移動を加える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedColorLineTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<LineColorItem>a{{-1,1},{4,1},{2,2}};assert(ordered_color_line_tour(a,0,0)==10);
}
~~~
{% endraw %}
