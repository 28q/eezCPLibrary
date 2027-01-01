---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopRootShortcutCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHopRootShortcutCoverage.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoHopRootShortcutCoverage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopRootShortcutCoverage.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoHopRootShortcutCoverage.hpp\"\
    \n\nnamespace eez::daily {\nstruct TwoHopRootShortcutCoverage {\n    static std::vector<int>\
    \ endpoints(std::span<const int> p){\n        transport_detail::Tree t(p);std::vector<bool>\
    \ covered(t.n);std::vector<int>a;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(t.depth[v]<=2||covered[v])continue;int u=p[v];a.push_back(u);\n   \
    \         covered[u]=covered[p[u]]=true;for(int w:t.child[u])covered[w]=true;}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHopRootShortcutCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopRootShortcutCoverage.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct TwoHopRootShortcutCoverage\
    \ {\n    static std::vector<int> endpoints(std::span<const int> p){\n        transport_detail::Tree\
    \ t(p);std::vector<bool> covered(t.n);std::vector<int>a;\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(t.depth[v]<=2||covered[v])continue;int u=p[v];a.push_back(u);\n   \
    \         covered[u]=covered[p[u]]=true;for(int w:t.child[u])covered[w]=true;}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoHopRootShortcutCoverage.hpp
  requiredBy:
  - tests/sequence_transport/batch2_34.cpp
  - tests/sequence_transport/official2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoHopRootShortcutCoverage.hpp
layout: document
title: "\u6839\u304B\u3089\u306E\u5168\u9802\u70B9\u8DDD\u96E2\u30922\u4EE5\u4E0B\u306B\
  \u3059\u308B\u6700\u5C11\u8FBA\u8FFD\u52A0"
---

## 問題

木の本部から各駅への最短距離が全て二以下となるよう新しい無向路線を追加する。最少本数と新設する路線の例を求める。

## API

`endpoints(parent)`。木の根を本部とする。返り値の各頂点に本部から道路を一本ずつ追加すれば達成できる。任意の二駅間の道路を許しても必要本数は減らない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

任意の解を、本部に接する新辺は保ち、その他の新辺を使って二手目に到着した駅は本部への直接辺に置く形へ変換できる。非本部の新辺の両端とも一手目で届く場合、この新辺を使う必要はなく、それ以外では二手目の到着候補は高々一つなので新辺本数は増えない。深さ三以上でまだ覆われない最深駅 $v$ を選び、その親 $p$ を本部と結ぶと、$p$ と全隣接駅を覆う。$v$ を既存の最後の辺で覆う候補は $v,p$ と子である。このうち深さが $v$ 以下の未処理点について $p$ が少なくとも同じ範囲を覆う。直接の新辺で $v$ だけを覆う場合も置換できる。これを深い順に反復する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHopRootShortcutCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2,3};auto a=TwoHopRootShortcutCoverage::endpoints(p);
    assert(a.size()==1 && a[0]==3);
}
~~~
{% endraw %}
