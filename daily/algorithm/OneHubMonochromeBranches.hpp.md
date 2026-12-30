---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneHubMonochromeBranches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneHubMonochromeBranches.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneHubMonochromeBranches.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneHubMonochromeBranches.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneHubMonochromeBranches.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> one_hub_monochrome_branches(const\
    \ std::vector<int>& p,const std::vector<int>& color){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==color.size());std::vector<int> count(t.n),good;int bad=0;\n\
    \    for(int v:t.order)if(v!=t.root && color[v]!=color[p[v]]){++bad;++count[v];++count[p[v]];}\n\
    \    for(int v=0;v<t.n;++v)if(count[v]==bad)good.push_back(v);\n    return good;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneHubMonochromeBranches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneHubMonochromeBranches.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ one_hub_monochrome_branches(const std::vector<int>& p,const std::vector<int>&\
    \ color){\n    using namespace transport_detail;Tree t(p);check(p.size()==color.size());std::vector<int>\
    \ count(t.n),good;int bad=0;\n    for(int v:t.order)if(v!=t.root && color[v]!=color[p[v]]){++bad;++count[v];++count[p[v]];}\n\
    \    for(int v=0;v<t.n;++v)if(count[v]==bad)good.push_back(v);\n    return good;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneHubMonochromeBranches.hpp
  requiredBy:
  - tests/sequence_transport/batch2_16.cpp
  - tests/sequence_transport/official2_16.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneHubMonochromeBranches.hpp
layout: document
title: "\u5404\u6B8B\u5B58\u9023\u7D50\u6210\u5206\u304C\u5358\u8272\u3068\u306A\u308B\
  \u5358\u4E00\u9802\u70B9\u524A\u9664\u306E\u5168\u5019\u88DC"
---

## 問題

色付き木から一駅を取り除く。残る各連結成分内で色が一定となるような全ての駅を求める。

## API

`one_hub_monochrome_branches(parent, color)`。色ラベルは任意の `int`。1 頂点や単色の木では全頂点が候補。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

残された各連結成分が単色であることと、異色の両端を持つ辺が一本も残らないことは同値。除去で消えるのはその頂点に接する辺だけなので、接続する異色辺数が全異色辺数に一致すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneHubMonochromeBranches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((one_hub_monochrome_branches({-1,0,1},{0,1,0})==std::vector<int>{1}));
}
~~~
{% endraw %}
