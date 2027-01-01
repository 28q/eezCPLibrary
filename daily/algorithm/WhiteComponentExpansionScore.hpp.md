---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_21.cpp
    title: tests/sequence_transport/batch2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_21.cpp
    title: tests/sequence_transport/official2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteComponentExpansionScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteComponentExpansionScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/WhiteComponentExpansionScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteComponentExpansionScore.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WhiteComponentExpansionScore.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::int64_t,int>\
    \ white_component_expansion_score(const std::vector<int>& p){\n    using namespace\
    \ transport_detail;Tree t(p);using I=std::int64_t;std::vector<int> part(t.n,1);std::vector<I>\
    \ score(t.n);\n    score[t.root]=t.n;for(int d:t.depth)score[t.root]+=d;\n   \
    \ for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)part[p[*it]]+=part[*it];\n\
    \    int best=t.root;for(int v:t.order){if(p[v]>=0)score[v]=score[p[v]]+t.n-2*I(part[v]);if(score[v]>score[best])best=v;}\n\
    \    return {score[best],best};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteComponentExpansionScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteComponentExpansionScore.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,int> white_component_expansion_score(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);using\
    \ I=std::int64_t;std::vector<int> part(t.n,1);std::vector<I> score(t.n);\n   \
    \ score[t.root]=t.n;for(int d:t.depth)score[t.root]+=d;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)part[p[*it]]+=part[*it];\n\
    \    int best=t.root;for(int v:t.order){if(p[v]>=0)score[v]=score[p[v]]+t.n-2*I(part[v]);if(score[v]>score[best])best=v;}\n\
    \    return {score[best],best};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WhiteComponentExpansionScore.hpp
  requiredBy:
  - tests/sequence_transport/official2_21.cpp
  - tests/sequence_transport/batch2_21.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WhiteComponentExpansionScore.hpp
layout: document
title: "\u6728\u306E\u96A3\u63A5\u9802\u70B9\u8FFD\u52A0\u6642\u306E\u672A\u9078\u629E\
  \u9023\u7D50\u6210\u5206\u30B5\u30A4\u30BA\u548C\u6700\u5927\u5316"
---

## 問題

木で最初の駅を選び、その後は開通済み駅に隣接する未開通駅を順に開く。直前の未開通区域の大きさを毎回得点として、合計最大値と開始駅を求める。

## API

`white_component_expansion_score(parent)`。入力の根は木の表現用で、ゲームの開始駅とは独立。開始駅を決めれば、どの合法手順でも同じ得点になる。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

開始駅を根とみなす。駅を初めて開く時点では、その子孫はどれも未開通で、親は既に開通している。得点はその部分木の大きさであり、合計は $N+\sum_v d(s,v)$。根を一辺動かすと、その子部分木の頂点までの距離は 1 減り、それ以外では 1 増える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WhiteComponentExpansionScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [score,start]=white_component_expansion_score({-1,0,1,2});
    assert(score==10 && (start==0 || start==3));
}
~~~
{% endraw %}
