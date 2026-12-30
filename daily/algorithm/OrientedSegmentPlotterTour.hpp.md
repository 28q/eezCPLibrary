---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrientedSegmentPlotterTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrientedSegmentPlotterTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrientedSegmentPlotterTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrientedSegmentPlotterTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrientedSegmentPlotterTour.hpp\"\
    \n#include <cmath>\n#include <array>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct OrientedSegmentPlotterTour {\n    using Point=std::pair<int,int>;struct\
    \ Segment{Point a,b;};\n    static long double minimum(Point start,const std::vector<Segment>&\
    \ seg,long double travel,long double draw){\n        using transport_detail::check;check(travel>0&&draw>0&&std::isfinite(travel)&&std::isfinite(draw)&&seg.size()<=16);\n\
    \        int n=int(seg.size());if(!n)return 0;\n        using F=long double;auto\
    \ dist=[](Point p,Point q){return std::hypot(F(p.first)-q.first,F(p.second)-q.second);};\n\
    \        std::vector<Point> end;F fixed=0;for(auto x:seg){end.push_back(x.a);end.push_back(x.b);fixed+=dist(x.a,x.b)/draw;}\n\
    \        int lanes=2*n,m=1<<n;std::vector<std::vector<F>> link(lanes,std::vector<F>(lanes));\n\
    \        for(int i=0;i<lanes;++i)for(int j=0;j<lanes;++j)link[i][j]=dist(end[i],end[j^1]);\n\
    \        std::vector<F>d(std::size_t(m)*lanes,std::numeric_limits<F>::infinity());\n\
    \        auto at=[&](int mask,int j)->F&{return d[std::size_t(mask)*lanes+j];};\n\
    \        for(int i=0;i<lanes;++i)at(1<<(i/2),i)=dist(start,end[i^1]);\n      \
    \  for(int mask=1;mask<m;++mask)for(int i=0;i<lanes;++i)if(mask>>(i/2)&1)\n  \
    \          for(int j=0;j<lanes;++j)if(!(mask>>(j/2)&1)){auto& to=at(mask|(1<<(j/2)),j);to=std::min(to,at(mask,i)+link[i][j]);}\n\
    \        return fixed+*std::min_element(d.end()-lanes,d.end())/travel;\n    }\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrientedSegmentPlotterTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrientedSegmentPlotterTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <cmath>\n#include <array>\n#include\
    \ <utility>\n\nnamespace eez::daily {\nstruct OrientedSegmentPlotterTour {\n \
    \   using Point=std::pair<int,int>;struct Segment{Point a,b;};\n    static long\
    \ double minimum(Point start,const std::vector<Segment>& seg,long double travel,long\
    \ double draw){\n        using transport_detail::check;check(travel>0&&draw>0&&std::isfinite(travel)&&std::isfinite(draw)&&seg.size()<=16);\n\
    \        int n=int(seg.size());if(!n)return 0;\n        using F=long double;auto\
    \ dist=[](Point p,Point q){return std::hypot(F(p.first)-q.first,F(p.second)-q.second);};\n\
    \        std::vector<Point> end;F fixed=0;for(auto x:seg){end.push_back(x.a);end.push_back(x.b);fixed+=dist(x.a,x.b)/draw;}\n\
    \        int lanes=2*n,m=1<<n;std::vector<std::vector<F>> link(lanes,std::vector<F>(lanes));\n\
    \        for(int i=0;i<lanes;++i)for(int j=0;j<lanes;++j)link[i][j]=dist(end[i],end[j^1]);\n\
    \        std::vector<F>d(std::size_t(m)*lanes,std::numeric_limits<F>::infinity());\n\
    \        auto at=[&](int mask,int j)->F&{return d[std::size_t(mask)*lanes+j];};\n\
    \        for(int i=0;i<lanes;++i)at(1<<(i/2),i)=dist(start,end[i^1]);\n      \
    \  for(int mask=1;mask<m;++mask)for(int i=0;i<lanes;++i)if(mask>>(i/2)&1)\n  \
    \          for(int j=0;j<lanes;++j)if(!(mask>>(j/2)&1)){auto& to=at(mask|(1<<(j/2)),j);to=std::min(to,at(mask,i)+link[i][j]);}\n\
    \        return fixed+*std::min_element(d.end()-lanes,d.end())/travel;\n    }\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OrientedSegmentPlotterTour.hpp
  requiredBy:
  - tests/sequence_transport/batch2_43.cpp
  - tests/sequence_transport/official2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrientedSegmentPlotterTour.hpp
layout: document
title: "\u5411\u304D\u3092\u9078\u3079\u308B\u5168\u7DDA\u5206\u306E\u8A2A\u554F\u9806\
  \u6700\u77ED\u7DCF\u79FB\u52D5\u6642\u9593"
---

## 問題

平面に線分群とペンの始点がある。各線分はどちらの端からでもよいが最後まで一度に描く。空走と描画の速度が異なるときの最短時間を求める。

## API

`minimum(start,segments,travel,draw)`。整数座標、正の有限速度。重複・長さ 0 の線分も個別の印刷物として扱う。線分数は 16 以下。

## 計算量

時間 $O(2^N N^2)$、空間 $O(2^N N)$。

## なぜ正しいか

描画時間の合計は線分の順・向きに依らない。描いた集合と最後に到着した線分端を状態とし、次の線分のどちらの端まで空走するかで遷移する。空走距離の最小値を速度で割って固定の描画時間を足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrientedSegmentPlotterTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=OrientedSegmentPlotterTour;
    assert(A::minimum({0,0},{{{1,0},{3,0}}},1,2)==2);
}
~~~
{% endraw %}
