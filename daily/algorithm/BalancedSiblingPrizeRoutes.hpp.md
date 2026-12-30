---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedSiblingPrizeRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedSiblingPrizeRoutes.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedSiblingPrizeRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedSiblingPrizeRoutes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BalancedSiblingPrizeRoutes.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\ninline std::uint64_t balanced_sibling_prize_routes(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& score,std::uint32_t k){\n\
    \    using namespace transport_detail;Tree t(p);check(score.size()==p.size());std::vector<U>\
    \ q(t.n),base(t.n),gain(t.n);q[t.root]=k;\n    for(int v:t.order)if(!t.child[v].empty())for(int\
    \ u:t.child[v])q[u]=q[v]/t.child[v].size();\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;U z=q[v]*score[v];std::vector<U> extra;\n        for(int u:t.child[v]){z=add(z,base[u]);extra.push_back(gain[u]);}gain[v]=score[v];if(!extra.empty()){\n\
    \            std::sort(extra.begin(),extra.end(),std::greater<U>{});auto r=static_cast<std::size_t>(q[v]%extra.size());\n\
    \            for(std::size_t i=0;i<r;++i)z=add(z,extra[i]);\n            gain[v]=add(gain[v],extra[r]);}base[v]=z;}\n\
    \    return base[t.root];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedSiblingPrizeRoutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedSiblingPrizeRoutes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t balanced_sibling_prize_routes(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& score,std::uint32_t k){\n    using namespace\
    \ transport_detail;Tree t(p);check(score.size()==p.size());std::vector<U> q(t.n),base(t.n),gain(t.n);q[t.root]=k;\n\
    \    for(int v:t.order)if(!t.child[v].empty())for(int u:t.child[v])q[u]=q[v]/t.child[v].size();\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;U z=q[v]*score[v];std::vector<U>\
    \ extra;\n        for(int u:t.child[v]){z=add(z,base[u]);extra.push_back(gain[u]);}gain[v]=score[v];if(!extra.empty()){\n\
    \            std::sort(extra.begin(),extra.end(),std::greater<U>{});auto r=static_cast<std::size_t>(q[v]%extra.size());\n\
    \            for(std::size_t i=0;i<r;++i)z=add(z,extra[i]);\n            gain[v]=add(gain[v],extra[r]);}base[v]=z;}\n\
    \    return base[t.root];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BalancedSiblingPrizeRoutes.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedSiblingPrizeRoutes.hpp
layout: document
title: "\u5144\u5F1F\u3078\u306E\u901A\u904E\u672C\u6570\u5DEE\u304C1\u4EE5\u4E0B\u306E\
  \ K \u6839\u30D1\u30B9\u306E\u6700\u5927\u91CD\u307F\u548C"
---

## 問題

根から出る K 本の旅程を選び、兄弟駅の通行本数差を 1 以下に保つ。各駅の非負得点と通行本数との積の総和の最大値を求める。

## API

`balanced_sibling_prize_routes(parent,score,k)`。`score` と本数 $k$ は非負 32 bit。総得点が 64 bit を超える場合は `overflow_error`。途中終了も可だが非負得点なので葉まで伸ばしてよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

ある駅に $q$ 本来れば各子に床または天井本数を渡す。床本数の最適値に、余りの本数だけ「もう一本増やしたときの利得」が大きい子から加える。$q+1$ 本なら次に大きい利得を追加する。この二値を葉側から計算すれば、$K$ 本の経路を展開しなくてよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BalancedSiblingPrizeRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(balanced_sibling_prize_routes({-1,0,0},{2,7,4},3)==24);
}
~~~
{% endraw %}
