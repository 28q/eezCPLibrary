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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastCircularStationVisitors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastCircularStationVisitors.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastCircularStationVisitors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastCircularStationVisitors.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LastCircularStationVisitors.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct LastCircularStationVisitors\
    \ {\n    struct Guest{int start;bool clockwise;};\n    static std::vector<int>\
    \ count(int n,std::span<const Guest> guests,std::uint64_t steps){\n        using\
    \ namespace transport_detail;check(n>0);using I=std::int64_t;I offset=I(steps%std::uint64_t(n));\n\
    \        std::array<std::vector<int>,2> points{std::vector<int>(n,-1),std::vector<int>(n,-1)},credit{std::vector<int>(n),std::vector<int>(n)};\n\
    \        std::vector<int> end;end.reserve(guests.size());for(auto [s,c]:guests){check(s>=0&&s<n);int\
    \ e=int((s+(c?offset:-offset)+n)%n);\n            points[c][e]=e;end.push_back(e);}\n\
    \        for(int dir=0;dir<2;++dir){int seen=-1;auto&p=points[dir];for(int pass=0;pass<2;++pass)\n\
    \            for(int j=0;j<n;++j){int i=dir?n-1-j:j;if(p[i]==i)seen=i;if(pass)p[i]=seen;}}\n\
    \        for(int x=0;x<n;++x){std::array<I,2> dist{n,n};for(int dir=0;dir<2;++dir){int\
    \ e=points[dir][x];\n                if(e>=0)dist[dir]=(I(n)+(dir?I(e)-x:I(x)-e))%n;}\n\
    \            for(int d=0;d<2;++d)if(dist[d]<n&&U(dist[d])<=steps&&dist[d]<=dist[1-d])++credit[d][points[d][x]];}\n\
    \        std::vector<int> ans;ans.reserve(end.size());for(std::size_t i=0;i<end.size();++i)ans.push_back(credit[guests[i].clockwise][end[i]]);return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastCircularStationVisitors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastCircularStationVisitors.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\nstruct LastCircularStationVisitors {\n    struct Guest{int start;bool clockwise;};\n\
    \    static std::vector<int> count(int n,std::span<const Guest> guests,std::uint64_t\
    \ steps){\n        using namespace transport_detail;check(n>0);using I=std::int64_t;I\
    \ offset=I(steps%std::uint64_t(n));\n        std::array<std::vector<int>,2> points{std::vector<int>(n,-1),std::vector<int>(n,-1)},credit{std::vector<int>(n),std::vector<int>(n)};\n\
    \        std::vector<int> end;end.reserve(guests.size());for(auto [s,c]:guests){check(s>=0&&s<n);int\
    \ e=int((s+(c?offset:-offset)+n)%n);\n            points[c][e]=e;end.push_back(e);}\n\
    \        for(int dir=0;dir<2;++dir){int seen=-1;auto&p=points[dir];for(int pass=0;pass<2;++pass)\n\
    \            for(int j=0;j<n;++j){int i=dir?n-1-j:j;if(p[i]==i)seen=i;if(pass)p[i]=seen;}}\n\
    \        for(int x=0;x<n;++x){std::array<I,2> dist{n,n};for(int dir=0;dir<2;++dir){int\
    \ e=points[dir][x];\n                if(e>=0)dist[dir]=(I(n)+(dir?I(e)-x:I(x)-e))%n;}\n\
    \            for(int d=0;d<2;++d)if(dist[d]<n&&U(dist[d])<=steps&&dist[d]<=dist[1-d])++credit[d][points[d][x]];}\n\
    \        std::vector<int> ans;ans.reserve(end.size());for(std::size_t i=0;i<end.size();++i)ans.push_back(credit[guests[i].clockwise][end[i]]);return\
    \ ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LastCircularStationVisitors.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastCircularStationVisitors.hpp
layout: document
title: "\u5186\u74B0\u4E0A\u306E\u7B49\u901F\u79FB\u52D5\u3067\u5404\u70B9\u306E\u6700\
  \u7D42\u8A2A\u554F\u8005\u3068\u306A\u308B\u4F4D\u7F6E\u306E\u500B\u6570"
---

## 問題

円環駅列に巡回者の初期駅と向きが与えられる。全員が毎分一駅進み、時刻 $M$ までに最後に各駅を訪れた巡回者すべてを数に含め、各人に該当する駅数を求める。

## API

`count(n, guests, steps)` は入力順に各人の駅数を返す。`Guest{start,clockwise}` の駅は 0 始まり。時刻 0 の訪問も含める。同時に最後なら全員に加算し、誰も訪れない駅は除く。

## 計算量

駅数 $N$、人数 $G$ に対し時間・空間 $O(N+G)$。

## なぜ正しいか

時計回りの人の終了駅が $e$ なら、駅 $x$ の最終訪問からの経過時間は $x$ から $e$ までの時計回り距離である。逆向きも同様。各駅からそれぞれの向きに最も近い終了駅を二周走査で求め、その距離が時刻上限以下のうち最小なら加点する。同じ向き・終了駅の人は全経路が一致するため、最後に全員へ同じ点を配る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastCircularStationVisitors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LastCircularStationVisitors;std::vector<P::Guest> g{{0,true},{0,false}};
    auto a=P::count(4,g,2);assert(a[0]==3 && a[1]==3);
}
~~~
{% endraw %}
