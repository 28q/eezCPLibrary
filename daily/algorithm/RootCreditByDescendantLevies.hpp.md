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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RootCreditByDescendantLevies.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootCreditByDescendantLevies.hpp
  bundledCode: "#line 2 \"daily/algorithm/RootCreditByDescendantLevies.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RootCreditByDescendantLevies.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RootCreditByDescendantLevies.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t root_credit_by_descendant_levies(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& balance){\n    using namespace\
    \ transport_detail;Tree t(p);check(p.size()==balance.size());std::vector<U> cap(t.n);\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty()){cap[v]=balance[v];continue;}\n\
    \        U child=std::numeric_limits<U>::max();for(int u:t.child[v])child=std::min(child,cap[u]);\n\
    \        if(v==t.root)cap[v]=U(balance[v])+child;\n        else cap[v]=balance[v]>=child?child:(child+balance[v])/2;}\n\
    \    return cap[t.root];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootCreditByDescendantLevies.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RootCreditByDescendantLevies.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ root_credit_by_descendant_levies(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ balance){\n    using namespace transport_detail;Tree t(p);check(p.size()==balance.size());std::vector<U>\
    \ cap(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty()){cap[v]=balance[v];continue;}\n\
    \        U child=std::numeric_limits<U>::max();for(int u:t.child[v])child=std::min(child,cap[u]);\n\
    \        if(v==t.root)cap[v]=U(balance[v])+child;\n        else cap[v]=balance[v]>=child?child:(child+balance[v])/2;}\n\
    \    return cap[t.root];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RootCreditByDescendantLevies.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RootCreditByDescendantLevies.hpp
layout: document
title: "\u53B3\u5BC6\u5B50\u5B6B\u5168\u4F53\u306E\u5358\u4F4D\u6E1B\u7B97\u3068\u89AA\
  \u5074\u4E00\u70B9\u52A0\u7B97\u306B\u3088\u308B\u6839\u5024\u6700\u5927\u5316"
---

## 問題

非負残高のある木で、非葉駅に 1 加算し、その厳密な全子孫から各 1 を引く。途中も非負に保つときの根の最大残高を求める。

## API

`root_credit_by_descendant_levies(parent,balance)`。残高は非負 32 bit、結果は 64 bit。根しかない木では操作できない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

部分木全体から一様に引ける上限を考える。葉ではその残高。内部駅の残高が子から引ける最小上限以上ならその上限をそのまま使う。低ければこの駅を一回補うたび子孫の余力を一回消費するため、両者の平均の床が上限。子から先に補い、最後に根で徴収すれば途中も負にならない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootCreditByDescendantLevies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(root_credit_by_descendant_levies({-1,0,1},{2,1,7})==6);
}
~~~
{% endraw %}
