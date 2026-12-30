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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> consecutive_mark_limited_leaf_arrivals(const\
    \ std::vector<int>& p,const std::vector<int>& marked,std::uint32_t limit){\n \
    \   using namespace transport_detail;Tree t(p);check(marked.size()==p.size());bits(marked);std::vector<int>\
    \ result;\n    std::vector<std::pair<int,std::uint32_t>> st{{t.root,0}};while(!st.empty()){auto[v,last]=st.back();st.pop_back();auto\
    \ now=marked[v]?last+1:0;if(now>limit)continue;\n        if(t.child[v].empty())result.push_back(v);\n\
    \        for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)st.emplace_back(*it,now);}\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> consecutive_mark_limited_leaf_arrivals(const std::vector<int>&\
    \ p,const std::vector<int>& marked,std::uint32_t limit){\n    using namespace\
    \ transport_detail;Tree t(p);check(marked.size()==p.size());bits(marked);std::vector<int>\
    \ result;\n    std::vector<std::pair<int,std::uint32_t>> st{{t.root,0}};while(!st.empty()){auto[v,last]=st.back();st.pop_back();auto\
    \ now=marked[v]?last+1:0;if(now>limit)continue;\n        if(t.child[v].empty())result.push_back(v);\n\
    \        for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)st.emplace_back(*it,now);}\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp
layout: document
title: "\u6839\u304B\u3089\u306E\u30D1\u30B9\u4E0A\u306E\u9023\u7D9A\u6307\u5B9A\u30E9\
  \u30D9\u30EB\u6570\u4E0A\u9650\u3092\u6E80\u305F\u3059\u8449\u6570"
---

## 問題

根からどの葉へ向かうかを選ぶ。途中で指定された種類の駅が上限を超えて連続しない旅程の行先を求める。

## API

`consecutive_mark_limited_leaf_arrivals(parent,marked,limit)`。`marked` は 0/1。根と到着駅も連続長に含める。上限が 0 なら無印だけを通る。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

親から引き継ぐのは、そこまでに上限違反があったかと、最後に連続している指定駅数だけ。無印なら連続長を 0 にし、違反があった枝は子に進まない。これで道全体が条件を満たす葉だけが残る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((consecutive_mark_limited_leaf_arrivals({-1,0,0,1},{1,1,0,0},1)==std::vector<int>{2}));
}
~~~
{% endraw %}
