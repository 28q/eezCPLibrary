---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_15.cpp
    title: tests/sequence_transport/batch2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_15.cpp
    title: tests/sequence_transport/official2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPeakProfitTerritories.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPeakProfitTerritories.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointPeakProfitTerritories.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPeakProfitTerritories.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DisjointPeakProfitTerritories.hpp\"\
    \n\nnamespace eez::daily {\nstruct PeakProfitTerritories {std::int64_t average;int\
    \ count;std::int64_t total;};\ninline PeakProfitTerritories disjoint_peak_profit_territories(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& w){\n    using namespace\
    \ transport_detail;\n    Tree t(p);check(p.size()==w.size());\n    std::vector<std::int64_t>\
    \ dp(t.n);\n    std::int64_t best=std::numeric_limits<std::int64_t>::min();int\
    \ count=0;\n    for(int pass=0;pass<2;++pass)for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;std::int64_t x=w[v];for(int u:t.child[v])if(dp[u]>0)x+=dp[u];\n\
    \        if(pass==0)best=std::max(best,x);\n        if(pass==1 && x==best){++count;x=0;}\n\
    \        dp[v]=x;\n    }\n    return {best,count,best*count};\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPeakProfitTerritories.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPeakProfitTerritories.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct PeakProfitTerritories\
    \ {std::int64_t average;int count;std::int64_t total;};\ninline PeakProfitTerritories\
    \ disjoint_peak_profit_territories(const std::vector<int>& p,const std::vector<std::int32_t>&\
    \ w){\n    using namespace transport_detail;\n    Tree t(p);check(p.size()==w.size());\n\
    \    std::vector<std::int64_t> dp(t.n);\n    std::int64_t best=std::numeric_limits<std::int64_t>::min();int\
    \ count=0;\n    for(int pass=0;pass<2;++pass)for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n\
    \        int v=*it;std::int64_t x=w[v];for(int u:t.child[v])if(dp[u]>0)x+=dp[u];\n\
    \        if(pass==0)best=std::max(best,x);\n        if(pass==1 && x==best){++count;x=0;}\n\
    \        dp[v]=x;\n    }\n    return {best,count,best*count};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DisjointPeakProfitTerritories.hpp
  requiredBy:
  - tests/sequence_transport/official2_15.cpp
  - tests/sequence_transport/batch2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointPeakProfitTerritories.hpp
layout: document
title: "\u4E92\u3044\u306B\u7D20\u306A\u975E\u7A7A\u9023\u7D50\u90E8\u5206\u96C6\u5408\
  \u306E\u4E00\u533A\u753B\u5E73\u5747\u5229\u76CA\u6700\u5927\u5316"
---

## 問題

重み付き木から互いに素な非空連結区域を選ぶ。一区域当たり利益を最大化し、同率なら区域数を最大にする。

## API

`disjoint_peak_profit_territories(parent, weight)` は `{average, count, total}` を返す。頂点重みは符号付き 32 ビット。隣接する別区域も許す。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

各区域の利益は単独連結区域の最大利益 $B$ 以下なので、最高平均は $B$ で、選ぶ区域は全て利益 $B$ でなければならない。第 1 パスで下向き連結区域の最大を求める。第 2 パスでは $B$ を得た最下位の区域を確定して親に渡さない。これを跨ぐ最適解の区域は根側に通じる高々一つで、利益 $B$ の今回の区域に交換できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointPeakProfitTerritories.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=disjoint_peak_profit_territories({-1,0,1},{3,-8,3});
    assert(p.average==3 && p.count==2 && p.total==6);
}
~~~
{% endraw %}
