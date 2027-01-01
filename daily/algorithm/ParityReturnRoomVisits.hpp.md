---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParityReturnRoomVisits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityReturnRoomVisits.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParityReturnRoomVisits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityReturnRoomVisits.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ParityReturnRoomVisits.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t> parity_room_first_days(std::span<const\
    \ int>next,std::uint32_t mod){\n    using namespace transport_detail;int n=size(next.size());check(mod>0);std::vector<std::uint32_t>d(n);\n\
    \    for(int i=0;i<n;++i){check(next[i]>=0&&next[i]<=i);if(i+1<n)d[i+1]=(2*U(d[i])+2+mod-d[next[i]])%mod;}return\
    \ d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityReturnRoomVisits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParityReturnRoomVisits.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ parity_room_first_days(std::span<const int>next,std::uint32_t mod){\n    using\
    \ namespace transport_detail;int n=size(next.size());check(mod>0);std::vector<std::uint32_t>d(n);\n\
    \    for(int i=0;i<n;++i){check(next[i]>=0&&next[i]<=i);if(i+1<n)d[i+1]=(2*U(d[i])+2+mod-d[next[i]])%mod;}return\
    \ d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ParityReturnRoomVisits.hpp
  requiredBy:
  - tests/sequence_transport/official2_07.cpp
  - tests/sequence_transport/batch2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParityReturnRoomVisits.hpp
layout: document
title: "\u8A2A\u554F\u56DE\u6570\u306E\u5076\u5947\u3067\u9077\u79FB\u5148\u304C\u5909\
  \u308F\u308B\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u521D\u56DE\u5230\u9054\u6642\u523B"
---

## 問題

部屋iは奇数回目の訪問後に以前の部屋next[i]へ戻り、偶数回目はi+1へ。最初の部屋から各部屋を初めて訪れる日を剰余で算出する。

## API

`parity_room_first_days(next,mod)` は長さ $N$ の各部屋の初訪問日。$0\le next_i\le i$、最初の部屋が 0 日目。`mod` は正の `uint32_t`（合成数も可）。

## 計算量

時間 $O(N)$、出力以外の空間 $O(1)$。

## なぜ正しいか

初めて部屋 $i$ に来た時点では、より前の部屋の訪問回数はすべて偶数。$next_i$ に戻ってから $i$ に再到達するまでの所要日数は、初訪問日差 $d_i-d_{next_i}$ と等しい。戻る一日・次室への一日も足して $d_{i+1}=2d_i-d_{next_i}+2$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParityReturnRoomVisits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>a{0,0,2};assert((parity_room_first_days(a,100)==std::vector<std::uint32_t>{0,2,6}));
}
~~~
{% endraw %}
