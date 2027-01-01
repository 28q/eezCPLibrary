---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FullyBookedDailyFlights.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullyBookedDailyFlights.hpp
  bundledCode: "#line 2 \"daily/algorithm/FullyBookedDailyFlights.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FullyBookedDailyFlights.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FullyBookedDailyFlights.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct FullyBookedDailyFlights\
    \ {\n    struct Flight{int day,from,to;std::uint32_t seats;};struct Shortage{int\
    \ day,airport;std::uint64_t missing;};\n    static std::optional<Shortage> shortage(const\
    \ std::vector<std::vector<std::uint32_t>>& customers,const std::vector<Flight>&\
    \ flights){\n        using transport_detail::check;using U=std::uint64_t;int d=transport_detail::size(customers.size());int\
    \ n=d?transport_detail::size(customers[0].size()):0;\n        for(auto& row:customers)check(row.size()==std::size_t(n));\n\
    \        std::vector<std::vector<Flight>> days(d);for(auto f:flights){check(f.day>=0&&f.day<d&&f.from>=0&&f.from<n&&f.to>=0&&f.to<n&&f.from!=f.to);days[f.day].push_back(f);}\n\
    \        std::vector<U> stock(n),out(n),in(n);\n        for(int a=0;a<d;++a){std::fill(out.begin(),out.end(),0);std::fill(in.begin(),in.end(),0);\n\
    \            for(auto f:days[a]){out[f.from]=transport_detail::add(out[f.from],f.seats);in[f.to]=transport_detail::add(in[f.to],f.seats);}\n\
    \            for(int v=0;v<n;++v){stock[v]=transport_detail::add(stock[v],customers[a][v]);if(stock[v]<out[v])return\
    \ Shortage{a,v,out[v]-stock[v]};\n                stock[v]=transport_detail::add(stock[v]-out[v],in[v]);}}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullyBookedDailyFlights.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FullyBookedDailyFlights.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct FullyBookedDailyFlights {\n    struct Flight{int day,from,to;std::uint32_t\
    \ seats;};struct Shortage{int day,airport;std::uint64_t missing;};\n    static\
    \ std::optional<Shortage> shortage(const std::vector<std::vector<std::uint32_t>>&\
    \ customers,const std::vector<Flight>& flights){\n        using transport_detail::check;using\
    \ U=std::uint64_t;int d=transport_detail::size(customers.size());int n=d?transport_detail::size(customers[0].size()):0;\n\
    \        for(auto& row:customers)check(row.size()==std::size_t(n));\n        std::vector<std::vector<Flight>>\
    \ days(d);for(auto f:flights){check(f.day>=0&&f.day<d&&f.from>=0&&f.from<n&&f.to>=0&&f.to<n&&f.from!=f.to);days[f.day].push_back(f);}\n\
    \        std::vector<U> stock(n),out(n),in(n);\n        for(int a=0;a<d;++a){std::fill(out.begin(),out.end(),0);std::fill(in.begin(),in.end(),0);\n\
    \            for(auto f:days[a]){out[f.from]=transport_detail::add(out[f.from],f.seats);in[f.to]=transport_detail::add(in[f.to],f.seats);}\n\
    \            for(int v=0;v<n;++v){stock[v]=transport_detail::add(stock[v],customers[a][v]);if(stock[v]<out[v])return\
    \ Shortage{a,v,out[v]-stock[v]};\n                stock[v]=transport_detail::add(stock[v]-out[v],in[v]);}}\n\
    \        return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FullyBookedDailyFlights.hpp
  requiredBy:
  - tests/sequence_transport/batch2_42.cpp
  - tests/sequence_transport/official2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FullyBookedDailyFlights.hpp
layout: document
title: "\u6642\u523B\u5225\u9802\u70B9\u6D41\u5165\u91CF\u3068\u5BB9\u91CF\u4ED8\u304D\
  \u8FBA\u306E\u4E00\u65E5\u4E00\u9077\u79FB\u306B\u3088\u308B\u5168\u8FBA\u98FD\u548C\
  \u5224\u5B9A"
---

## 問題

日・空港別に新しい乗客と定期便の容量が与えられる。各人は一日高々一便、翌日以降は再搭乗可能。全便を満席にする可否と最初の不足を求める。

## API

`shortage(newcomers,flights)`。新規人数は日×空港の矩形。`Flight{day,from,to,seats}` の日・空港は 0 始まり。`nullopt` は全便を満席にできる。不足が複数なら日→空港の順。人数は非負。

## 計算量

日数 $D$、空港数 $N$、便数 $M$ として時間 $O(DN+M)$、空間 $O(D+N+M)$。

## なぜ正しいか

一日を始めた時点で使える人数は、前日からの在庫・前日の着便・当日の新規客の和で確定する。出発便の総容量がその数以下なら好きに振り分けられる。その日の着便を全出発処理後にだけ戻すので、一人が同日二便に乗ることはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FullyBookedDailyFlights.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=FullyBookedDailyFlights;
    assert(!F::shortage({{1,0},{0,0}},{{0,0,1,1},{1,1,0,1}}));
    assert(F::shortage({{1,0}},{{0,0,1,1},{0,1,0,1}})->airport==1);
}
~~~
{% endraw %}
