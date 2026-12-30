---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_36.cpp
    title: tests/sequence_transport/batch2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_36.cpp
    title: tests/sequence_transport/official2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPassTreePaintingTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPassTreePaintingTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoPassTreePaintingTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPassTreePaintingTour.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\
    \n\nnamespace eez::daily::transport_detail {\nstruct TreeHops {std::vector<int>\
    \ distance,order;};\ninline TreeHops tree_hops(const Tree& t,const std::vector<int>&\
    \ parent,int start) {\n    check(start>=0 && start<t.n);\n    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/TwoPassTreePaintingTour.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct TwoPassTreePaintingTour {\n    static std::int64_t minimum(const std::vector<int>&\
    \ parent,int a,int b) {\n        using namespace transport_detail;Tree t(parent);check(b>=0&&b<t.n);auto\
    \ d=tree_hops(t,parent,a).distance;\n        int h=d[b]/2+d[b]%2,c=b;for(int j=0;j<h;++j){int\
    \ next=parent[c];\n            if(next<0||d[next]>=d[c]){next=-1;for(int u:t.child[c])if(d[u]<d[c]){next=u;break;}}\n\
    \            c=next;}\n        auto e=tree_hops(t,parent,c).distance;return 2LL*(t.n-1)+h-*std::max_element(e.begin(),e.end());\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPassTreePaintingTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPassTreePaintingTour.hpp.html\n\
    #include \"detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily {\nstruct TwoPassTreePaintingTour\
    \ {\n    static std::int64_t minimum(const std::vector<int>& parent,int a,int\
    \ b) {\n        using namespace transport_detail;Tree t(parent);check(b>=0&&b<t.n);auto\
    \ d=tree_hops(t,parent,a).distance;\n        int h=d[b]/2+d[b]%2,c=b;for(int j=0;j<h;++j){int\
    \ next=parent[c];\n            if(next<0||d[next]>=d[c]){next=-1;for(int u:t.child[c])if(d[u]<d[c]){next=u;break;}}\n\
    \            c=next;}\n        auto e=tree_hops(t,parent,c).distance;return 2LL*(t.n-1)+h-*std::max_element(e.begin(),e.end());\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoPassTreePaintingTour.hpp
  requiredBy:
  - tests/sequence_transport/official2_36.cpp
  - tests/sequence_transport/batch2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoPassTreePaintingTour.hpp
layout: document
title: "\u4E8C\u70B9\u306E\u540C\u6642\u79FB\u52D5\u306B\u3088\u308B\u5148\u884C\u8A2A\
  \u554F\u5236\u7D04\u4ED8\u304D\u6728\u5168\u9802\u70B9\u5DE1\u56DE"
---

## 問題

木の二駒が各手に隣へ移る。第一駒は未処理の駅を下塗りし、第二駒は下塗り済みの駅を仕上げる。全駅の仕上げに必要な最少手数を求める。

## API

`TwoPassTreePaintingTour::minimum(parent,a,b)` は手数を返す。各手に第一駒、第二駒の順で隣へ一歩動く。初期駅 `a` は下塗り済み、`a==b` なら上塗り済み。親と頂点は 0 始まり、根の親は `-1`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

二駒間の距離を $d$、$h=\lceil d/2\rceil$、第二駒から第一駒への道を $h$ 進んだ駅を $c$ とする。最初の仕上げ駅 $v$ では両駒が訪問済みである。木の中点で距離を分け、奇数距離のときは第二駒の到着時刻の偶奇も考えると、その時刻は少なくとも $h+\operatorname{dist}(c,v)$。そこから全駅を仕上げるには $2(N-1)-\operatorname{ecc}(v)$ 歩以上かかり、遠心距離は一辺で高々 1 変わる。一方 $h$ 手で第二駒を $c$ へ寄せ、第一駒を同所または巡回の一手先に置ける。以後は同期して巡り、最遠の葉で終えると下界と一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoPassTreePaintingTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1};
    assert(TwoPassTreePaintingTour::minimum(p,0,2)==4);
}
~~~
{% endraw %}
