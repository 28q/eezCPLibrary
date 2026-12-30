---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct TwoStrideAncestorPaintingExpectation\
    \ {\n    static std::vector<int> visits(const std::vector<int>& p,int step) {\n\
    \        using namespace transport_detail;Tree t(p);check(step>0);std::vector<int>ancestor(t.n,-1),path,counts(t.n,1);\n\
    \        std::vector<std::pair<int,bool>>stack{{t.root,false}};while(!stack.empty()){auto[v,end]=stack.back();stack.pop_back();if(end){path.pop_back();continue;}\n\
    \            if(t.depth[v]>=step)ancestor[v]=path[t.depth[v]-step];\n        \
    \    path.push_back(v);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(ancestor[*it]>=0)counts[ancestor[*it]]+=counts[*it];\n\
    \        return counts;\n    }\n    static long double expected(const std::vector<int>&\
    \ p,int a,int b) {\n        auto x=visits(p,a),y=visits(p,b);long double n=p.size(),ans=0;\n\
    \        for(std::size_t i=0;i<x.size();++i){long double px=x[i]/n,py=y[i]/n;ans+=px+py*(1-px);}return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct TwoStrideAncestorPaintingExpectation {\n    static std::vector<int>\
    \ visits(const std::vector<int>& p,int step) {\n        using namespace transport_detail;Tree\
    \ t(p);check(step>0);std::vector<int>ancestor(t.n,-1),path,counts(t.n,1);\n  \
    \      std::vector<std::pair<int,bool>>stack{{t.root,false}};while(!stack.empty()){auto[v,end]=stack.back();stack.pop_back();if(end){path.pop_back();continue;}\n\
    \            if(t.depth[v]>=step)ancestor[v]=path[t.depth[v]-step];\n        \
    \    path.push_back(v);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(ancestor[*it]>=0)counts[ancestor[*it]]+=counts[*it];\n\
    \        return counts;\n    }\n    static long double expected(const std::vector<int>&\
    \ p,int a,int b) {\n        auto x=visits(p,a),y=visits(p,b);long double n=p.size(),ans=0;\n\
    \        for(std::size_t i=0;i<x.size();++i){long double px=x[i]/n,py=y[i]/n;ans+=px+py*(1-px);}return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
layout: document
title: "\u72EC\u7ACB\u4E00\u69D8\u306A\u59CB\u70B9\u304B\u3089\u4E8C\u7A2E\u985E\u306E\
  \u56FA\u5B9A\u8DDD\u96E2\u7956\u5148\u30B8\u30E3\u30F3\u30D7\u3067\u8A2A\u554F\u3059\
  \u308B\u9802\u70B9\u6570\u306E\u671F\u5F85\u5024"
---

## 問題

根付き木で二人が独立一様に出発駅を選ぶ。各自が出発駅と、指定歩幅ずつ根へ戻るたびに到達する駅を塗る。少なくとも一度塗られる駅数の期待値を求める。

## API

`TwoStrideAncestorPaintingExpectation::visits(parent,step)` は各駅を塗る出発駅数。`expected(parent,a,b)` は独立一様な二人の和集合の大きさの期待値。根だけ親を `-1`、歩幅は正とする。

## 計算量

構築を含め各 API とも時間・空間 $O(N)$。

## なぜ正しいか

探索スタック上の根道から、各駅のちょうど指定歩幅上の祖先を記録する。下からその祖先に通過元数を足せば、その駅に至る全出発駅数になる。二人は独立なので各駅で少なくとも片方が塗る確率を加算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};
    auto counts=TwoStrideAncestorPaintingExpectation::visits(p,1);
    assert(counts==std::vector<int>({3,1,1}));
}
~~~
{% endraw %}
