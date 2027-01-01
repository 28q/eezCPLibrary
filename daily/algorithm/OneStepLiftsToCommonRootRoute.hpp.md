---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneStepLiftsToCommonRootRoute.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/OneStepLiftsToCommonRootRoute.hpp\"\n#include\
    \ <optional>\n\nnamespace eez::daily {\nclass OneStepLiftsToCommonRootRoute{\n\
    \    std::vector<int> parent_;transport_detail::Tree tree_;transport_detail::Preorder\
    \ preorder_;\npublic:\n    explicit OneStepLiftsToCommonRootRoute(std::vector<int>\
    \ p):parent_(std::move(p)),tree_(parent_),preorder_(tree_){}\n    std::optional<int>\
    \ endpoint(const std::vector<int>& stations) const{\n        int last=tree_.root;for(int\
    \ v:stations){transport_detail::check(v>=0 && v<tree_.n);int u=parent_[v]>=0?parent_[v]:v;if(tree_.depth[u]>tree_.depth[last])last=u;}\n\
    \        for(int v:stations)if(!preorder_.contains(parent_[v]>=0?parent_[v]:v,last))return\
    \ std::nullopt;\n        return last;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepLiftsToCommonRootRoute.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nclass OneStepLiftsToCommonRootRoute{\n    std::vector<int> parent_;transport_detail::Tree\
    \ tree_;transport_detail::Preorder preorder_;\npublic:\n    explicit OneStepLiftsToCommonRootRoute(std::vector<int>\
    \ p):parent_(std::move(p)),tree_(parent_),preorder_(tree_){}\n    std::optional<int>\
    \ endpoint(const std::vector<int>& stations) const{\n        int last=tree_.root;for(int\
    \ v:stations){transport_detail::check(v>=0 && v<tree_.n);int u=parent_[v]>=0?parent_[v]:v;if(tree_.depth[u]>tree_.depth[last])last=u;}\n\
    \        for(int v:stations)if(!preorder_.contains(parent_[v]>=0?parent_[v]:v,last))return\
    \ std::nullopt;\n        return last;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_22.cpp
  - tests/sequence_transport/official2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
layout: document
title: "\u5404\u9802\u70B9\u3092\u89AA\u3078\u9AD8\u3005\u4E00\u56DE\u79FB\u3057\u3059\
  \u3079\u3066\u3092\u6839\u304B\u3089\u306E\u4E00\u30D1\u30B9\u306B\u8F09\u305B\u308B\
  \u5224\u5B9A"
---

## 問題

根付き木の駅リストを受け取り、各駅をその場または親に移して全駅を一本の根からの単純路に載せられるか判定する。

## API

`OneStepLiftsToCommonRootRoute(parent).endpoint(stations)`。戻り値は `optional<int>`。経路は根から返された終点まで、空リストには根を返す。

## 計算量

構築は時間・空間 $O(N)$。リスト長 $S$ ごとの照会は時間 $O(S+1)$、追加空間 $O(1)$。

## なぜ正しいか

全ての駅を、それぞれ親（根なら根）へ最大限一段上げて考えてよい。ある解で駅を動かさなかったとしても、その経路には親も載るからである。得られた駅が最深の一駅の祖先かを全件確かめれば、一本の経路に載るかの必要十分条件になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneStepLiftsToCommonRootRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    OneStepLiftsToCommonRootRoute idx({-1,0,0,1,2});
    assert(!idx.endpoint({3,4}) && idx.endpoint({1,3}));
}
~~~
{% endraw %}
