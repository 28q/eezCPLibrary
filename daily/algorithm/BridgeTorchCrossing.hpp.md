---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BridgeTorchCrossing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BridgeTorchCrossing.hpp
  bundledCode: "#line 2 \"daily/algorithm/BridgeTorchCrossing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BridgeTorchCrossing.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BridgeTorchCrossing.hpp\"\
    \n#include <utility>\nnamespace eez::daily {\nstruct BridgeTorchPlan {std::uint64_t\
    \ time=0;std::vector<std::pair<int,int>> crossings;};\n// At most two cross with\
    \ the torch; the crossing takes the slower person's time.\ninline BridgeTorchPlan\
    \ bridge_torch_crossing(std::span<const std::uint32_t> times){\n    using U=std::uint64_t;int\
    \ n=transport_detail::size(times.size());\n    std::vector<std::pair<U,int>> a;for(int\
    \ i=0;i<n;++i)a.emplace_back(times[i],i);std::sort(a.begin(),a.end());\n    BridgeTorchPlan\
    \ ans;auto cross=[&](int x,int y){ans.time+=std::max(a[x].first,a[y].first);ans.crossings.emplace_back(a[x].second,a[y].second);};\n\
    \    while(n>=4){\n        int c=n-2,d=n-1;\n        if(2*a[1].first<=a[0].first+a[c].first){cross(0,1);cross(0,0);cross(c,d);cross(1,1);}\n\
    \        else {cross(0,d);cross(0,0);cross(0,c);cross(0,0);}\n        n-=2;\n\
    \    }\n    if(n==3){cross(0,2);cross(0,0);cross(0,1);}\n    if(n==2)cross(0,1);\n\
    \    if(n==1)cross(0,0);\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BridgeTorchCrossing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BridgeTorchCrossing.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\nnamespace eez::daily\
    \ {\nstruct BridgeTorchPlan {std::uint64_t time=0;std::vector<std::pair<int,int>>\
    \ crossings;};\n// At most two cross with the torch; the crossing takes the slower\
    \ person's time.\ninline BridgeTorchPlan bridge_torch_crossing(std::span<const\
    \ std::uint32_t> times){\n    using U=std::uint64_t;int n=transport_detail::size(times.size());\n\
    \    std::vector<std::pair<U,int>> a;for(int i=0;i<n;++i)a.emplace_back(times[i],i);std::sort(a.begin(),a.end());\n\
    \    BridgeTorchPlan ans;auto cross=[&](int x,int y){ans.time+=std::max(a[x].first,a[y].first);ans.crossings.emplace_back(a[x].second,a[y].second);};\n\
    \    while(n>=4){\n        int c=n-2,d=n-1;\n        if(2*a[1].first<=a[0].first+a[c].first){cross(0,1);cross(0,0);cross(c,d);cross(1,1);}\n\
    \        else {cross(0,d);cross(0,0);cross(0,c);cross(0,0);}\n        n-=2;\n\
    \    }\n    if(n==3){cross(0,2);cross(0,0);cross(0,1);}\n    if(n==2)cross(0,1);\n\
    \    if(n==1)cross(0,0);\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BridgeTorchCrossing.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BridgeTorchCrossing.hpp
layout: document
title: "\u6700\u5927\u4E8C\u8981\u7D20\u306E\u540C\u6642\u79FB\u9001\u3068\u5171\u901A\
  \u5E30\u9084\u8CC7\u6E90\u306B\u3088\u308B\u6700\u77ED\u5168\u79FB\u9001\u6642\u9593"
---

## 問題

全員が左岸におり、各人の通行時間が与えられる。灯りを持つ1人または2人しか渡れず、遅い人の時間がかかるとき、全員が右岸に着く最短時間を求める。

## API

`bridge_torch_crossing(times)` は最短時間・渡る人と戻る人の実行順を返す。

times は uint32_t。crossings は入力番号の組で、同じ番号2つは1人を表す。左から右、右から左の順を交互に実行する。空なら0。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

所要時間順に最速2人を a,b、最遅2人を y,z とする。Rote の橋渡り定理によれば、後ろ2人を同時に渡す費用 a+2b+z と、最速の1人が別々に往復する費用 2a+y+z の小さい方に正規化できる。残る人数を2減らして再帰する。帰りの人を含む手順をこの正規形から直接復元する。[原論文: G. Rote, Crossing the Bridge at Night](https://page.mi.fu-berlin.de/rote/Papers/abstract/Crossing%2Bthe%2Bbridge%2Bat%2Bnight.html)。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BridgeTorchCrossing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{1,2,5,10};
    auto s=bridge_torch_crossing(t);assert(s.time==17 && s.crossings.size()==5);
}
~~~
{% endraw %}
