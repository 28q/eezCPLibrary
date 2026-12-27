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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DescendantUpwardBudgetCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendantUpwardBudgetCoverage.hpp
  bundledCode: "#line 2 \"daily/algorithm/DescendantUpwardBudgetCoverage.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DescendantUpwardBudgetCoverage.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DescendantUpwardBudgetCoverage.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> descendant_upward_budget_coverage(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<std::uint64_t>&\
    \ budget){\n    using namespace transport_detail;Tree t(p);check(p.size()==length.size()\
    \ && p.size()==budget.size());\n    std::vector<int> path,ans(t.n);std::vector<U>\
    \ dist(t.n),on_path;for(int v:t.order)if(v!=t.root)dist[v]=dist[p[v]]+length[v];\n\
    \    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();if(out){on_path.pop_back();path.pop_back();continue;}\n\
    \        if(!path.empty()){U threshold=dist[v]>budget[v]?dist[v]-budget[v]:0;auto\
    \ it=std::lower_bound(on_path.begin(),on_path.end(),threshold);\n            if(it!=on_path.end()){int\
    \ top=path[static_cast<std::size_t>(it-on_path.begin())];++ans[p[v]];if(p[top]>=0)--ans[p[top]];}}\n\
    \        path.push_back(v);on_path.push_back(dist[v]);st.emplace_back(v,true);for(int\
    \ u:t.child[v])st.emplace_back(u,false);}\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)ans[p[*it]]+=ans[*it];\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendantUpwardBudgetCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DescendantUpwardBudgetCoverage.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> descendant_upward_budget_coverage(const std::vector<int>&\
    \ p,const std::vector<std::uint32_t>& length,const std::vector<std::uint64_t>&\
    \ budget){\n    using namespace transport_detail;Tree t(p);check(p.size()==length.size()\
    \ && p.size()==budget.size());\n    std::vector<int> path,ans(t.n);std::vector<U>\
    \ dist(t.n),on_path;for(int v:t.order)if(v!=t.root)dist[v]=dist[p[v]]+length[v];\n\
    \    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();if(out){on_path.pop_back();path.pop_back();continue;}\n\
    \        if(!path.empty()){U threshold=dist[v]>budget[v]?dist[v]-budget[v]:0;auto\
    \ it=std::lower_bound(on_path.begin(),on_path.end(),threshold);\n            if(it!=on_path.end()){int\
    \ top=path[static_cast<std::size_t>(it-on_path.begin())];++ans[p[v]];if(p[top]>=0)--ans[p[top]];}}\n\
    \        path.push_back(v);on_path.push_back(dist[v]);st.emplace_back(v,true);for(int\
    \ u:t.child[v])st.emplace_back(u,false);}\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)ans[p[*it]]+=ans[*it];\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DescendantUpwardBudgetCoverage.hpp
  requiredBy:
  - tests/sequence_transport/official2_21.cpp
  - tests/sequence_transport/batch2_21.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DescendantUpwardBudgetCoverage.hpp
layout: document
title: "\u5B50\u5B6B\u305D\u308C\u305E\u308C\u306E\u4E0A\u308A\u4E88\u7B97\u5185\u306B\
  \u3042\u308B\u7956\u5148\u306E\u62C5\u5F53\u4EF6\u6570"
---

## 問題

距離付き根付き木の各駅から、予算の限り上り道をたどる。各駅を厳密な祖先として通れる出発駅の数を求める。

## API

`descendant_upward_budget_coverage(parent, length, budget)`。`length[v]` は親への非負辺長（根は無視）、`budget[v]` はその駅固有の上り距離上限。距離上限 0、辺長 0 にも対応。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

巡回中の根から現在駅までの距離列は非減少。二分探索すれば、届く最上段が分かる。寄与する区間は親からその最上段までなので、親に +1、その最上段の親に -1 を置き、子から親に累積する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DescendantUpwardBudgetCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((descendant_upward_budget_coverage({-1,0,1},{0,2,3},{0,1,5})==std::vector<int>{1,1,0}));
}
~~~
{% endraw %}
