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
    path: tests/sequence_transport/batch2_16.cpp
    title: tests/sequence_transport/batch2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_16.cpp
    title: tests/sequence_transport/official2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLeafRemovalMileage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumLeafRemovalMileage.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumLeafRemovalMileage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLeafRemovalMileage.hpp.html\n\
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
    }\n}\n#line 4 \"daily/algorithm/MaximumLeafRemovalMileage.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct LeafMileagePlan{std::uint64_t mileage;std::vector<std::pair<int,int>>\
    \ moves;};\ninline LeafMileagePlan maximum_leaf_removal_mileage(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back();\n\
    \    auto da=tree_hops(t,p,a);int b=da.order.back();auto db=tree_hops(t,p,b);int\
    \ d=da.distance[b];\n    LeafMileagePlan plan{0,{}};\n    for(auto it=da.order.rbegin();it!=da.order.rend();++it){int\
    \ v=*it;\n        if(da.distance[v]!=d-db.distance[v]){bool to_a=da.distance[v]>=db.distance[v];plan.moves.emplace_back(v,to_a?a:b);plan.mileage+=to_a?da.distance[v]:db.distance[v];}\n\
    \    }\n    for(int v:da.order)if(v!=b && da.distance[v]==d-db.distance[v]){plan.moves.emplace_back(v,b);plan.mileage+=db.distance[v];}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumLeafRemovalMileage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLeafRemovalMileage.hpp.html\n\
    #include \"detail/TransportTreeHops.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct LeafMileagePlan{std::uint64_t mileage;std::vector<std::pair<int,int>>\
    \ moves;};\ninline LeafMileagePlan maximum_leaf_removal_mileage(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back();\n\
    \    auto da=tree_hops(t,p,a);int b=da.order.back();auto db=tree_hops(t,p,b);int\
    \ d=da.distance[b];\n    LeafMileagePlan plan{0,{}};\n    for(auto it=da.order.rbegin();it!=da.order.rend();++it){int\
    \ v=*it;\n        if(da.distance[v]!=d-db.distance[v]){bool to_a=da.distance[v]>=db.distance[v];plan.moves.emplace_back(v,to_a?a:b);plan.mileage+=to_a?da.distance[v]:db.distance[v];}\n\
    \    }\n    for(int v:da.order)if(v!=b && da.distance[v]==d-db.distance[v]){plan.moves.emplace_back(v,b);plan.mileage+=db.distance[v];}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumLeafRemovalMileage.hpp
  requiredBy:
  - tests/sequence_transport/batch2_16.cpp
  - tests/sequence_transport/official2_16.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumLeafRemovalMileage.hpp
layout: document
title: "\u4E8C\u8449\u9593\u8DDD\u96E2\u3092\u52A0\u70B9\u3057\u3066\u4E00\u8449\u3092\
  \u524A\u9664\u3059\u308B\u6700\u5927\u5F97\u70B9\u624B\u9806"
---

## 問題

木で二つの葉を選んで両者間の距離を加算し、片方の葉を撤去する。最後の 1 頂点までの最大総距離と最適手順を求める。

## API

`maximum_leaf_removal_mileage(parent)` は `{mileage, moves}`。各 `moves[i]` は `(取り除く葉, 残す葉)` の順。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

直径の両端を温存し、直径外の葉は常に遠い方の端と組ませて撤去する。最後に直径路を端から削る。最適性の上界として、離心率の総和から、長さ $D$ の道での離心率総和と $D(D+1)/2$ の差を引いた量を使う。直径が変わらない削除では離心率は増えず、この量は得点以上に減る。直径が 1 縮むとき、削除葉を含む旧直径路の反対側の $\lceil D/2\rceil$ 頂点は離心率が 1 減り、補正項が減る量と相殺する。よって全手の得点は初期上界以下。示した手順は直径外の離心率と残りの道の $D(D+1)/2$ をちょうど獲得する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumLeafRemovalMileage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=maximum_leaf_removal_mileage({-1,0,1,2});
    assert(r.mileage==6 && r.moves.size()==3);
}
~~~
{% endraw %}
