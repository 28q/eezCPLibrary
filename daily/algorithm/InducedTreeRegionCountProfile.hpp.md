---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InducedTreeRegionCountProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InducedTreeRegionCountProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/InducedTreeRegionCountProfile.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/InducedTreeRegionCountProfile.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/InducedTreeRegionCountProfile.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ induced_tree_region_count_profile(const std::vector<int>& p,std::uint32_t mod){\n\
    \    using namespace transport_detail;Tree t(p);check(mod>0);using Pair=std::array<U,2>;\n\
    \    std::vector<std::vector<Pair>> dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;dp[v]={{1%mod,0},{0,1%mod}};\n        for(int u:t.child[v]){auto& a=dp[v];auto&\
    \ b=dp[u];std::vector<Pair> nx(a.size()+b.size()-1);\n            for(std::size_t\
    \ i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)for(int left=0;left<2;++left)for(int\
    \ right=0;right<2;++right){\n                if(!a[i][left] || !b[j][right])continue;\n\
    \                auto& z=nx[i+j-(left&&right)][left];z=(z+a[i][left]*b[j][right])%mod;}\n\
    \            a.swap(nx);std::vector<Pair>().swap(b);\n        }\n    }\n    std::vector<std::uint32_t>\
    \ ans;\n    for(const auto& a:dp[t.root])ans.push_back(static_cast<std::uint32_t>((a[0]+a[1])%mod));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InducedTreeRegionCountProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/InducedTreeRegionCountProfile.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint32_t> induced_tree_region_count_profile(const\
    \ std::vector<int>& p,std::uint32_t mod){\n    using namespace transport_detail;Tree\
    \ t(p);check(mod>0);using Pair=std::array<U,2>;\n    std::vector<std::vector<Pair>>\
    \ dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;dp[v]={{1%mod,0},{0,1%mod}};\n\
    \        for(int u:t.child[v]){auto& a=dp[v];auto& b=dp[u];std::vector<Pair> nx(a.size()+b.size()-1);\n\
    \            for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)for(int\
    \ left=0;left<2;++left)for(int right=0;right<2;++right){\n                if(!a[i][left]\
    \ || !b[j][right])continue;\n                auto& z=nx[i+j-(left&&right)][left];z=(z+a[i][left]*b[j][right])%mod;}\n\
    \            a.swap(nx);std::vector<Pair>().swap(b);\n        }\n    }\n    std::vector<std::uint32_t>\
    \ ans;\n    for(const auto& a:dp[t.root])ans.push_back(static_cast<std::uint32_t>((a[0]+a[1])%mod));\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/InducedTreeRegionCountProfile.hpp
  requiredBy:
  - tests/sequence_transport/batch2_20.cpp
  - tests/sequence_transport/official2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InducedTreeRegionCountProfile.hpp
layout: document
title: "\u6728\u306E\u9802\u70B9\u90E8\u5206\u96C6\u5408\u306E\u8A98\u5C0E\u9023\u7D50\
  \u6210\u5206\u6570\u306E\u5206\u5E03"
---

## 問題

木から任意の駅を選ぶ。選んだ駅が誘導する連結成分数ごとに駅集合の個数を求める。

## API

`induced_tree_region_count_profile(parent, mod)`。法は正の `uint32_t`。空集合に対する `answer[0]` も含む。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

各部分木で「根頂点を選んだか」と成分数を持つ。親と子がどちらも選択済みなら両者の成分がその辺で一つになるので、合計成分数を 1 減らす。他は成分数の単純な和。併合した子の配列は解放するため、生きている配列の大きさは互いに素な部分木の合計程度。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InducedTreeRegionCountProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((induced_tree_region_count_profile({-1,0,1},100)==std::vector<std::uint32_t>{1,6,1,0}));
}
~~~
{% endraw %}
