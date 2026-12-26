---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_08.cpp
    title: tests/sequence_transport/batch2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_08.cpp
    title: tests/sequence_transport/official2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCircularRelayTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstCircularRelayTimes.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstCircularRelayTimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCircularRelayTimes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FirstCircularRelayTimes.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint64_t> first_circular_relay_times(std::span<const\
    \ std::uint64_t>delivery,std::span<const std::uint64_t>forward){\n    using namespace\
    \ transport_detail;check(delivery.size()==forward.size());std::vector<U>d(delivery.begin(),delivery.end());\n\
    \    for(int pass=0;pass<2;++pass)for(std::size_t i=0;i<d.size();++i){auto j=i+1==d.size()?0:i+1;\n\
    \        if(d[i]<=std::numeric_limits<U>::max()-forward[i])d[j]=std::min(d[j],d[i]+forward[i]);}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstCircularRelayTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCircularRelayTimes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ first_circular_relay_times(std::span<const std::uint64_t>delivery,std::span<const\
    \ std::uint64_t>forward){\n    using namespace transport_detail;check(delivery.size()==forward.size());std::vector<U>d(delivery.begin(),delivery.end());\n\
    \    for(int pass=0;pass<2;++pass)for(std::size_t i=0;i<d.size();++i){auto j=i+1==d.size()?0:i+1;\n\
    \        if(d[i]<=std::numeric_limits<U>::max()-forward[i])d[j]=std::min(d[j],d[i]+forward[i]);}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FirstCircularRelayTimes.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstCircularRelayTimes.hpp
layout: document
title: "\u74B0\u72B6\u306B\u6E21\u3059\u54C1\u7269\u3092\u5404\u90FD\u5E02\u304C\u521D\
  \u3081\u3066\u53D7\u3051\u53D6\u308B\u6642\u523B"
---

## 問題

都市ごとの外部配達時刻と時計回りの転送時間から、各都市が最初の品を受け取る時刻を求める。

## API

`first_circular_relay_times(delivery,forward)`。`delivery[i]` は外部から初めて品が来る `uint64_t` 時刻、`forward[i]` は次都市へ届ける非負時間。空環なら空列。

## 計算量

時間 $O(N)$、出力以外の空間 $O(1)$。

## なぜ正しいか

初受領を生む品は、いずれかの都市で供給されてから時計回りに高々 $N-1$ 辺を進む。非負なので周回する理由はない。全辺の緩和を円周順に二度行えば、番号境界をまたぐ経路を含むすべての候補が伝わる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstCircularRelayTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> t{20,20,1},s{2,3,5};
    assert((first_circular_relay_times(t,s)==std::vector<std::uint64_t>{6,8,1}));
}
~~~
{% endraw %}
