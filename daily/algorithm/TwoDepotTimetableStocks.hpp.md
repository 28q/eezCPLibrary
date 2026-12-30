---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDepotTimetableStocks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDepotTimetableStocks.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoDepotTimetableStocks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDepotTimetableStocks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoDepotTimetableStocks.hpp\"\
    \n#include <array>\n#include <utility>\n\nnamespace eez::daily {\nstruct TwoDepotTimetableStocks\
    \ {\n    struct Trip{int from;std::uint32_t depart,arrive;};\n    static std::array<int,2>\
    \ minimum(std::span<const Trip> trips,std::uint32_t turnaround){\n        using\
    \ namespace transport_detail;(void)size(trips.size());std::array<std::vector<std::pair<U,int>>,2>\
    \ events;\n        for(auto[from,d,a]:trips){check((from==0||from==1)&&a>d);events[from].emplace_back(d,1);events[1-from].emplace_back(U(a)+turnaround,-1);}\n\
    \        std::array<int,2> ans{};for(int s=0;s<2;++s){auto&e=events[s];std::sort(e.begin(),e.end());int\
    \ need=0;\n            for(auto [tm,k]:e){(void)tm;need+=k;ans[s]=std::max(ans[s],need);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDepotTimetableStocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDepotTimetableStocks.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct TwoDepotTimetableStocks {\n    struct Trip{int\
    \ from;std::uint32_t depart,arrive;};\n    static std::array<int,2> minimum(std::span<const\
    \ Trip> trips,std::uint32_t turnaround){\n        using namespace transport_detail;(void)size(trips.size());std::array<std::vector<std::pair<U,int>>,2>\
    \ events;\n        for(auto[from,d,a]:trips){check((from==0||from==1)&&a>d);events[from].emplace_back(d,1);events[1-from].emplace_back(U(a)+turnaround,-1);}\n\
    \        std::array<int,2> ans{};for(int s=0;s<2;++s){auto&e=events[s];std::sort(e.begin(),e.end());int\
    \ need=0;\n            for(auto [tm,k]:e){(void)tm;need+=k;ans[s]=std::max(ans[s],need);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoDepotTimetableStocks.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoDepotTimetableStocks.hpp
layout: document
title: "\u4E8C\u9802\u70B9\u9593\u306E\u6642\u523B\u4ED8\u304D\u79FB\u52D5\u3068\u518D\
  \u4F7F\u7528\u53EF\u80FD\u6642\u523B\u4ED8\u304D\u6700\u5C11\u521D\u671F\u8CC7\u6E90\
  \u6570"
---

## 問題

二駅間の運行表と到着後の整備時間が与えられる。全ての便を定刻に運行するため、各駅に最初に置くべき最少の編成数を求める。

## API

`minimum(trips, turnaround)` は車庫 0, 1 の最少初期編成数を返す。各便は `(出発車庫, 出発時刻, 到着時刻)`。到着後ちょうど整備が済んだ時刻の便には再利用できる。時刻と整備時間は `uint32_t`、便数は `int` 内。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

各車庫の需要は出発で一つ増え、反対側から到着して整備が終わると一つ減る。同時刻の整備完了を出発より先に処理する。需要累積の最大値より初期編成を減らすと、最大値を記録した時刻に不足する。最大値だけ置けば常に不足せず、どの在庫編成を使ってものちの運行は変わらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoDepotTimetableStocks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=TwoDepotTimetableStocks; std::vector<T::Trip> trips{{0,5,9},{1,11,15}};
    auto a=T::minimum(trips,2); assert(a[0]==1 && a[1]==0);
}
~~~
{% endraw %}
