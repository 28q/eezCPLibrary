---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FairFrontRequeueSurvival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FairFrontRequeueSurvival.hpp
  bundledCode: "#line 2 \"daily/algorithm/FairFrontRequeueSurvival.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FairFrontRequeueSurvival.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FairFrontRequeueSurvival.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t> fair_front_requeue_survival(int\
    \ n){\n    using namespace transport_detail;check(n>=1);constexpr U mod=998244353,half=(mod+1)/2;\n\
    \    auto inv=[](U z){U a=1;for(U e=mod-2;e;e/=2,z=z*z%mod)if(e%2)a=a*z%mod;return\
    \ a;};\n    std::vector<std::uint32_t> old{1};U pow=2;\n    for(int m=1;m<n;++m){pow=2*pow%mod;if(pow==1)throw\
    \ std::domain_error(\"singular queue probability\");U sum=0,coef=1;\n        for(auto\
    \ q:old){sum=(sum+coef*q)%mod;coef=2*coef%mod;}\n        std::vector<std::uint32_t>\
    \ cur(old.size()+1);cur[0]=static_cast<std::uint32_t>(sum*inv((pow+mod-1)%mod)%mod);\n\
    \        for(std::size_t i=1;i<cur.size();++i)cur[i]=static_cast<std::uint32_t>((U(cur[i-1])+old[i-1])*half%mod);\n\
    \        old.swap(cur);}\n    return old;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FairFrontRequeueSurvival.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FairFrontRequeueSurvival.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ fair_front_requeue_survival(int n){\n    using namespace transport_detail;check(n>=1);constexpr\
    \ U mod=998244353,half=(mod+1)/2;\n    auto inv=[](U z){U a=1;for(U e=mod-2;e;e/=2,z=z*z%mod)if(e%2)a=a*z%mod;return\
    \ a;};\n    std::vector<std::uint32_t> old{1};U pow=2;\n    for(int m=1;m<n;++m){pow=2*pow%mod;if(pow==1)throw\
    \ std::domain_error(\"singular queue probability\");U sum=0,coef=1;\n        for(auto\
    \ q:old){sum=(sum+coef*q)%mod;coef=2*coef%mod;}\n        std::vector<std::uint32_t>\
    \ cur(old.size()+1);cur[0]=static_cast<std::uint32_t>(sum*inv((pow+mod-1)%mod)%mod);\n\
    \        for(std::size_t i=1;i<cur.size();++i)cur[i]=static_cast<std::uint32_t>((U(cur[i-1])+old[i-1])*half%mod);\n\
    \        old.swap(cur);}\n    return old;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FairFrontRequeueSurvival.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FairFrontRequeueSurvival.hpp
layout: document
title: "\u5148\u982D\u306E\u4E00\u69D8\u78BA\u7387\u524A\u9664\u30FB\u672B\u5C3E\u79FB\
  \u52D5\u3067\u6700\u5F8C\u306B\u6B8B\u308B\u521D\u671F\u4F4D\u7F6E\u306E\u78BA\u7387"
---

## 問題

列の先頭だけが等確率で脱落または末尾へ戻る。最終的に一人になるまで繰り返すとき、初期位置ごとの生存確率を求める。

## API

`fair_front_requeue_survival(n)`。$N\ge1$。更新時に $2^m-1\equiv0$ となり割れない場合は `domain_error`。

## 計算量

法を固定して時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

人数 $m$ での位置 $i$ の確率を $p_i$、一人減った列での確率を $q_i$ とする。$p_0=p_{m-1}/2$、$i>0$ では $p_i=(q_{i-1}+p_{i-1})/2$。これを一周代入すると $(2^m-1)p_0=\sum_{j=0}^{m-2}2^j q_j$。先頭を解き、残りを順に得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FairFrontRequeueSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=fair_front_requeue_survival(2);
    assert(p[0]==332748118 && p[1]==665496236);
}
~~~
{% endraw %}
