---
data:
  _extendedDependsOn:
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeParentCreditOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeParentCreditOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneTimeParentCreditOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeParentCreditOrder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneTimeParentCreditOrder.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::int64_t,std::vector<int>>\
    \ one_time_parent_credit_order(const std::vector<int>& p,const std::vector<std::int32_t>&\
    \ balance){\n    using namespace transport_detail;int n=size(p.size());check(p.size()==balance.size());std::vector<int>\
    \ leaves,count(n);\n    for(int v=0;v<n;++v)if(p[v]!=-1){check(p[v]>=0 && p[v]<n\
    \ && p[v]!=v);++count[p[v]];}\n    for(int v=0;v<n;++v)if(!count[v])leaves.push_back(v);\n\
    \    using I=std::int64_t;std::vector<I> value(balance.begin(),balance.end());I\
    \ score=0;std::vector<int> first,last;\n    for(std::size_t i=0;i<leaves.size();++i){int\
    \ v=leaves[i],u=p[v];I x=value[v];\n        if((x>0 && score>std::numeric_limits<I>::max()-x)\
    \ || (x<0 && score<std::numeric_limits<I>::min()-x))throw std::overflow_error(\"\
    total parent credits\");\n        score+=x;if(x>=0){first.push_back(v);if(u>=0)value[u]+=x;}else\
    \ last.push_back(v);\n        if(u>=0 && --count[u]==0)leaves.push_back(u);}\n\
    \    check(leaves.size()==p.size());first.insert(first.end(),last.rbegin(),last.rend());return\
    \ {score,std::move(first)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeParentCreditOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeParentCreditOrder.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,std::vector<int>> one_time_parent_credit_order(const\
    \ std::vector<int>& p,const std::vector<std::int32_t>& balance){\n    using namespace\
    \ transport_detail;int n=size(p.size());check(p.size()==balance.size());std::vector<int>\
    \ leaves,count(n);\n    for(int v=0;v<n;++v)if(p[v]!=-1){check(p[v]>=0 && p[v]<n\
    \ && p[v]!=v);++count[p[v]];}\n    for(int v=0;v<n;++v)if(!count[v])leaves.push_back(v);\n\
    \    using I=std::int64_t;std::vector<I> value(balance.begin(),balance.end());I\
    \ score=0;std::vector<int> first,last;\n    for(std::size_t i=0;i<leaves.size();++i){int\
    \ v=leaves[i],u=p[v];I x=value[v];\n        if((x>0 && score>std::numeric_limits<I>::max()-x)\
    \ || (x<0 && score<std::numeric_limits<I>::min()-x))throw std::overflow_error(\"\
    total parent credits\");\n        score+=x;if(x>=0){first.push_back(v);if(u>=0)value[u]+=x;}else\
    \ last.push_back(v);\n        if(u>=0 && --count[u]==0)leaves.push_back(u);}\n\
    \    check(leaves.size()==p.size());first.insert(first.end(),last.rbegin(),last.rend());return\
    \ {score,std::move(first)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneTimeParentCreditOrder.hpp
  requiredBy:
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/batch2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneTimeParentCreditOrder.hpp
layout: document
title: "\u6839\u4ED8\u304D\u68EE\u306E\u89AA\u3078\u306E\u52A0\u7B97\u3092\u4F34\u3046\
  \u4E00\u5EA6\u9650\u308A\u306E\u9802\u70B9\u51E6\u7406\u9806\u6700\u5927\u5316"
---

## 問題

根付き森で全駅を一度ずつ処理する。処理時の残高を得点にし、その額を親の残高に足す。最大得点と達成順を求める。

## API

`one_time_parent_credit_order(parent,balance)`。`parent[v] == -1` は根。それ以外の親は有効で森をなす。残高は符号付き 32 bit。途中・最終の得点合計が 64 bit に収まらない場合は `overflow_error`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

子から親への加算は、親より先に子を処理したときだけ親の得点に影響する。子で得られる余剰が非負なら先に処理して親に渡し、負なら親の後に回せば損しない。葉側からこの決定を行い、先行群の子から親への順と後行群の逆順を連結すれば全ての関係を満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneTimeParentCreditOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=one_time_parent_credit_order({-1,0,0},{2,3,-4});
    assert(z.first==4 && z.second.front()==1);
}
~~~
{% endraw %}
