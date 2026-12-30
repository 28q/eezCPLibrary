---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DeadlineChickOvertakeAssists.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeadlineChickOvertakeAssists.hpp
  bundledCode: "#line 2 \"daily/algorithm/DeadlineChickOvertakeAssists.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DeadlineChickOvertakeAssists.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DeadlineChickOvertakeAssists.hpp\"\
    \n#include <optional>\n#line 6 \"daily/algorithm/DeadlineChickOvertakeAssists.hpp\"\
    \n\nnamespace eez::daily {\nstruct ChickOvertakePlan{std::uint64_t assists=0;std::vector<int>\
    \ selected;};\ninline std::optional<ChickOvertakePlan> deadline_chick_overtake_assists(const\
    \ std::vector<std::uint64_t>& x,const std::vector<std::uint64_t>& speed,std::uint64_t\
    \ barn,std::uint64_t time,int k){\n    using namespace transport_detail;int n=size(x.size());check(x.size()==speed.size()\
    \ && k>=0 && k<=n);\n    for(int i=0;i<n;++i)check(x[i]<=barn && (i==0 || x[i-1]<x[i]));\n\
    \    U blockers=0;ChickOvertakePlan ans;\n    for(int i=n-1;i>=0 && static_cast<int>(ans.selected.size())<k;--i){U\
    \ dist=barn-x[i];\n        bool ok=time?speed[i]>=dist/time+(dist%time!=0):dist==0;\n\
    \        if(ok){ans.assists+=blockers;ans.selected.push_back(i);}else ++blockers;\n\
    \    }\n    if(static_cast<int>(ans.selected.size())!=k)return std::nullopt;\n\
    \    std::reverse(ans.selected.begin(),ans.selected.end());return ans;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeadlineChickOvertakeAssists.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeadlineChickOvertakeAssists.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <algorithm>\n\
    \nnamespace eez::daily {\nstruct ChickOvertakePlan{std::uint64_t assists=0;std::vector<int>\
    \ selected;};\ninline std::optional<ChickOvertakePlan> deadline_chick_overtake_assists(const\
    \ std::vector<std::uint64_t>& x,const std::vector<std::uint64_t>& speed,std::uint64_t\
    \ barn,std::uint64_t time,int k){\n    using namespace transport_detail;int n=size(x.size());check(x.size()==speed.size()\
    \ && k>=0 && k<=n);\n    for(int i=0;i<n;++i)check(x[i]<=barn && (i==0 || x[i-1]<x[i]));\n\
    \    U blockers=0;ChickOvertakePlan ans;\n    for(int i=n-1;i>=0 && static_cast<int>(ans.selected.size())<k;--i){U\
    \ dist=barn-x[i];\n        bool ok=time?speed[i]>=dist/time+(dist%time!=0):dist==0;\n\
    \        if(ok){ans.assists+=blockers;ans.selected.push_back(i);}else ++blockers;\n\
    \    }\n    if(static_cast<int>(ans.selected.size())!=k)return std::nullopt;\n\
    \    std::reverse(ans.selected.begin(),ans.selected.end());return ans;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DeadlineChickOvertakeAssists.hpp
  requiredBy:
  - tests/sequence_transport/batch2_20.cpp
  - tests/sequence_transport/official2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DeadlineChickOvertakeAssists.hpp
layout: document
title: "\u4E00\u5B9A\u901F\u5EA6\u306E\u70B9\u5217\u3067\u671F\u9650\u5185\u306B K\
  \ \u70B9\u3092\u5230\u9054\u3055\u305B\u308B\u6700\u5C11\u96A3\u63A5\u8FFD\u8D8A\
  \u6570"
---

## 問題

一直線に並んだ一定速度の動物が、放っておくと前の遅い動物を追い越せない。期限内にゴールへ K 匹到着させるのに必要な最少の隣接追い越し補助回数を求める。

## API

`deadline_chick_overtake_assists(x,speed,barn,time,k)`。位置は非負・狭義昇順・ゴール以下、速度と時刻は非負。すべて `uint64_t`。後ろの個体が前の個体を追い越すには隣接する 2 匹を 1 回補助する。

## 計算量

時間 $O(N)$、結果の個体番号を除く追加空間 $O(1)$。

## なぜ正しいか

妨害なしでも間に合わない個体は、自分の後ろから到着する全個体の障害になる。必要な補助回数は到着させる個体それぞれの前方の障害数の和。前にいる候補ほど障害数は少ないので、前から到着可能な $K$ 匹を選ぶのが最適で、この回数で順に追い越せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DeadlineChickOvertakeAssists.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=deadline_chick_overtake_assists({0,2,5},{4,0,2},8,2,2);
    assert(r && r->assists==1);
}
~~~
{% endraw %}
