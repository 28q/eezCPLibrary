---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_25.cpp
    title: tests/sequence_transport/batch2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_25.cpp
    title: tests/sequence_transport/official2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRootRankByLeafPermutation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestRootRankByLeafPermutation.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestRootRankByLeafPermutation.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRootRankByLeafPermutation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LargestRootRankByLeafPermutation.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<int,std::vector<int>>\
    \ largest_root_rank_by_leaf_permutation(const std::vector<int>& p,const std::vector<int>&\
    \ is_max){\n    using namespace transport_detail;Tree t(p);check(p.size()==is_max.size());bits(is_max);std::vector<int>\
    \ need(t.n),child(t.n,-1),rank(t.n);int leaves=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;if(t.child[v].empty()){need[v]=1;++leaves;continue;}\n        if(is_max[v]){int\
    \ c=t.child[v][0];for(int u:t.child[v])if(need[u]<need[c])c=u;child[v]=c;need[v]=need[c];}\n\
    \        else for(int u:t.child[v])need[v]+=need[u];}\n    int high=leaves,low=1;std::vector<int>\
    \ st{t.root};while(!st.empty()){int v=st.back();st.pop_back();if(t.child[v].empty())rank[v]=high--;\n\
    \        else if(is_max[v])st.push_back(child[v]);else for(int u:t.child[v])st.push_back(u);}\n\
    \    for(int v=0;v<t.n;++v)if(t.child[v].empty() && !rank[v])rank[v]=low++;\n\
    \    return {leaves-need[t.root]+1,std::move(rank)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestRootRankByLeafPermutation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRootRankByLeafPermutation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<int,std::vector<int>> largest_root_rank_by_leaf_permutation(const\
    \ std::vector<int>& p,const std::vector<int>& is_max){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==is_max.size());bits(is_max);std::vector<int> need(t.n),child(t.n,-1),rank(t.n);int\
    \ leaves=0;\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty()){need[v]=1;++leaves;continue;}\n\
    \        if(is_max[v]){int c=t.child[v][0];for(int u:t.child[v])if(need[u]<need[c])c=u;child[v]=c;need[v]=need[c];}\n\
    \        else for(int u:t.child[v])need[v]+=need[u];}\n    int high=leaves,low=1;std::vector<int>\
    \ st{t.root};while(!st.empty()){int v=st.back();st.pop_back();if(t.child[v].empty())rank[v]=high--;\n\
    \        else if(is_max[v])st.push_back(child[v]);else for(int u:t.child[v])st.push_back(u);}\n\
    \    for(int v=0;v<t.n;++v)if(t.child[v].empty() && !rank[v])rank[v]=low++;\n\
    \    return {leaves-need[t.root]+1,std::move(rank)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LargestRootRankByLeafPermutation.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestRootRankByLeafPermutation.hpp
layout: document
title: "\u5404\u5185\u90E8\u9802\u70B9\u306E min/max \u6F14\u7B97\u4ED8\u304D\u6728\
  \u306E\u8449\u3078\u306E\u9806\u5217\u5272\u5F53\u306B\u3088\u308B\u6839\u5024\u6700\
  \u5927\u5316"
---

## 問題

葉に相異なる連続順位を付ける。各内部駅で指示どおり子の値の最小か最大を取り、根の値を最大にする順位割当を求める。

## API

`largest_root_rank_by_leaf_permutation(parent,is_max)`。`is_max[v]` は 1 なら最大、0 なら最小を選ぶ。葉のフラグは無視する。葉に 1 から葉数までの順位を各一回与える。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

根値をある閾値以上にするため、上位順位を何枚の葉に置く必要があるかを計算する。葉は一枚、最大駅は最も安い子一つ、最小駅は全ての子分の合計。必要枚数を $b$、葉数を $L$ とすれば最大値は $L-b+1$。この選択に上位 $b$ 枚を割り当てることで実現する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LargestRootRankByLeafPermutation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=largest_root_rank_by_leaf_permutation({-1,0,0,1,1},{1,0,0,0,0});
    assert(z.first==3 && z.second[2]==3);
}
~~~
{% endraw %}
