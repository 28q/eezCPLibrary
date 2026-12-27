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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointWholeDepotSubtrees.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointWholeDepotSubtrees.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointWholeDepotSubtrees.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointWholeDepotSubtrees.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DisjointWholeDepotSubtrees.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct DisjointWholeDepotSubtrees\
    \ {\n    using I=std::int64_t;struct Plan{I sum;int first,second;};\n    static\
    \ std::optional<Plan> maximum(std::span<const int> p,std::span<const std::int32_t>\
    \ weight){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==weight.size());std::vector<I>sum(weight.begin(),weight.end());std::vector<int>best(t.n);std::optional<Plan>ans;\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,left=-1;for(int\
    \ c:t.child[v]){sum[v]+=sum[c];int u=best[c];\n                if(left>=0){I w=sum[left]+sum[u];if(!ans||w>ans->sum)ans=Plan{w,left,u};}if(left<0||sum[u]>sum[left])left=u;}\n\
    \            best[v]=left>=0&&sum[left]>sum[v]?left:v;}\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointWholeDepotSubtrees.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointWholeDepotSubtrees.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct DisjointWholeDepotSubtrees {\n    using I=std::int64_t;struct Plan{I\
    \ sum;int first,second;};\n    static std::optional<Plan> maximum(std::span<const\
    \ int> p,std::span<const std::int32_t> weight){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(p.size()==weight.size());std::vector<I>sum(weight.begin(),weight.end());std::vector<int>best(t.n);std::optional<Plan>ans;\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,left=-1;for(int\
    \ c:t.child[v]){sum[v]+=sum[c];int u=best[c];\n                if(left>=0){I w=sum[left]+sum[u];if(!ans||w>ans->sum)ans=Plan{w,left,u};}if(left<0||sum[u]>sum[left])left=u;}\n\
    \            best[v]=left>=0&&sum[left]>sum[v]?left:v;}\n        return ans;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DisjointWholeDepotSubtrees.hpp
  requiredBy:
  - tests/sequence_transport/official2_34.cpp
  - tests/sequence_transport/batch2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointWholeDepotSubtrees.hpp
layout: document
title: "\u4E92\u3044\u306B\u7D20\u306A\u4E8C\u3064\u306E\u5B8C\u5168\u306A\u62C5\u5F53\
  \u90E8\u5206\u6728\u306E\u6700\u5927\u91CD\u307F\u548C"
---

## 問題

重み付き根付き木から二つの駅を選ぶ。それぞれの全子孫を含む担当区間が重ならないとき、担当駅重みの合計の最大値と二駅の例を求める。

## API

`maximum(parent, weight)` は `optional<Plan>`。重みは符号付き 32 ビット。二根を必ず選ぶので負の答えもあり、適切な二根がなければ `nullopt`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

二つの根が祖先・子孫でなければ、その最小共通祖先から見て異なる子枝にいる。部分木和と各子枝内で最大の完全部分木を後順で計算しておき、異なる二枝の最大候補を組み合わせる。各対は最小共通祖先で考慮される。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointWholeDepotSubtrees.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};std::vector<std::int32_t>w{15,-4,-1};
    auto r=DisjointWholeDepotSubtrees::maximum(p,w);assert(r && r->sum==-5);
}
~~~
{% endraw %}
