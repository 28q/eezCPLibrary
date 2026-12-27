---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRingJumpRoadCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumRingJumpRoadCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumRingJumpRoadCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRingJumpRoadCost.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MinimumRingJumpRoadCost.hpp\"\
    \n#include <numeric>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RingRoadPlan{std::uint64_t cost;std::vector<std::uint32_t> counts;};\n\
    inline std::optional<RingRoadPlan> minimum_ring_jump_road_cost(std::uint32_t n,const\
    \ std::vector<std::pair<std::uint32_t,std::uint32_t>>& options){\n    using namespace\
    \ transport_detail;check(n>0);std::vector<std::size_t> order(options.size());std::iota(order.begin(),order.end(),std::size_t(0));\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return options[i].second!=options[j].second?options[i].second<options[j].second:i<j;});\n\
    \    RingRoadPlan plan{0,std::vector<std::uint32_t>(options.size())};std::uint32_t\
    \ g=n;\n    for(auto i:order){auto [a,c]=options[i];auto next=std::gcd(g,a);plan.counts[i]=g-next;plan.cost+=U(g-next)*c;g=next;}\n\
    \    if(g!=1)return std::nullopt;\n    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumRingJumpRoadCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRingJumpRoadCost.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct RingRoadPlan{std::uint64_t\
    \ cost;std::vector<std::uint32_t> counts;};\ninline std::optional<RingRoadPlan>\
    \ minimum_ring_jump_road_cost(std::uint32_t n,const std::vector<std::pair<std::uint32_t,std::uint32_t>>&\
    \ options){\n    using namespace transport_detail;check(n>0);std::vector<std::size_t>\
    \ order(options.size());std::iota(order.begin(),order.end(),std::size_t(0));\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return options[i].second!=options[j].second?options[i].second<options[j].second:i<j;});\n\
    \    RingRoadPlan plan{0,std::vector<std::uint32_t>(options.size())};std::uint32_t\
    \ g=n;\n    for(auto i:order){auto [a,c]=options[i];auto next=std::gcd(g,a);plan.counts[i]=g-next;plan.cost+=U(g-next)*c;g=next;}\n\
    \    if(g!=1)return std::nullopt;\n    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumRingJumpRoadCost.hpp
  requiredBy:
  - tests/sequence_transport/official2_19.cpp
  - tests/sequence_transport/batch2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumRingJumpRoadCost.hpp
layout: document
title: "\u74B0\u72B6\u8DEF\u7DDA\u306E\u56FA\u5B9A\u5E45\u63A5\u7D9A\u3067\u5168\u99C5\
  \u3092\u7D50\u3076\u6700\u5C0F\u8CBB\u7528"
---

## 問題

N 駅の環で、指定された歩幅の二駅間に指定単価で線路を敷ける。全駅を結ぶ最小費用と歩幅別の購入本数を求める。

## API

`minimum_ring_jump_road_cost(n, options)`。`options` は `(歩幅, 単価)` の符号なし 32 ビット整数対。駅数は正、歩幅は環上で折り返す。

## 計算量

種類数 $M$ に対し、時間 $O(M\log M+M\log N)$、空間 $O(M)$。

## なぜ正しいか

使用済み歩幅で移動できる差は、環長とそれらの歩幅の最大公約数 $g$ の倍数。成分数は $g$ で、次の歩幅 $a$ により $\gcd(g,a)$ まで減る。この差だけの辺を安い単価順に取り込むのは展開後の Kruskal と同じである。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumRingJumpRoadCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=minimum_ring_jump_road_cost(6,{{2,1},{3,4}});
    assert(z && z->cost==8 && z->counts[0]==4);
}
~~~
{% endraw %}
