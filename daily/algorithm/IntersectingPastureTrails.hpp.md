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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntersectingPastureTrails.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntersectingPastureTrails.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntersectingPastureTrails.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntersectingPastureTrails.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IntersectingPastureTrails.hpp\"\
    \n#include <optional>\n#include <numeric>\n#include <tuple>\n#include <set>\n\n\
    namespace eez::daily {\nstruct PastureWalker{std::int32_t x,y;char direction;};\n\
    struct TrailStops{std::vector<std::optional<std::int64_t>>time;std::vector<int>\
    \ parent,affected;};\ninline TrailStops intersecting_pasture_trails(std::span<const\
    \ PastureWalker>w){\n    using namespace transport_detail;using I=std::int64_t;int\
    \ n=size(w.size());std::set<std::int32_t>xs,ys;\n    for(auto p:w)check((p.direction=='E'||p.direction=='N')&&xs.insert(p.x).second&&ys.insert(p.y).second);\n\
    \    using Ev=std::tuple<I,int,int,I>;std::vector<Ev> events;\n    for(int i=0;i<n;++i)if(w[i].direction=='E')for(int\
    \ j=0;j<n;++j)if(w[j].direction=='N'){\n        I e=I(w[j].x)-w[i].x,b=I(w[i].y)-w[j].y;if(e<0||b<0||e==b)continue;\n\
    \        if(e<b)events.emplace_back(b,j,i,e);else events.emplace_back(e,i,j,b);}\n\
    \    std::sort(events.begin(),events.end());TrailStops ans{std::vector<std::optional<I>>(n),std::vector<int>(n,-1),std::vector<int>(n)};\n\
    \    for(auto [late,who,first,early]:events)if(!ans.time[who]&&(!ans.time[first]||*ans.time[first]>early)){ans.time[who]=late;ans.parent[who]=first;}\n\
    \    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);\n    std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return I(w[a].x)+w[a].y<I(w[b].x)+w[b].y;});\n    for(int i:order)if(ans.parent[i]>=0)ans.affected[ans.parent[i]]+=1+ans.affected[i];\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntersectingPastureTrails.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntersectingPastureTrails.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <numeric>\n\
    #include <tuple>\n#include <set>\n\nnamespace eez::daily {\nstruct PastureWalker{std::int32_t\
    \ x,y;char direction;};\nstruct TrailStops{std::vector<std::optional<std::int64_t>>time;std::vector<int>\
    \ parent,affected;};\ninline TrailStops intersecting_pasture_trails(std::span<const\
    \ PastureWalker>w){\n    using namespace transport_detail;using I=std::int64_t;int\
    \ n=size(w.size());std::set<std::int32_t>xs,ys;\n    for(auto p:w)check((p.direction=='E'||p.direction=='N')&&xs.insert(p.x).second&&ys.insert(p.y).second);\n\
    \    using Ev=std::tuple<I,int,int,I>;std::vector<Ev> events;\n    for(int i=0;i<n;++i)if(w[i].direction=='E')for(int\
    \ j=0;j<n;++j)if(w[j].direction=='N'){\n        I e=I(w[j].x)-w[i].x,b=I(w[i].y)-w[j].y;if(e<0||b<0||e==b)continue;\n\
    \        if(e<b)events.emplace_back(b,j,i,e);else events.emplace_back(e,i,j,b);}\n\
    \    std::sort(events.begin(),events.end());TrailStops ans{std::vector<std::optional<I>>(n),std::vector<int>(n,-1),std::vector<int>(n)};\n\
    \    for(auto [late,who,first,early]:events)if(!ans.time[who]&&(!ans.time[first]||*ans.time[first]>early)){ans.time[who]=late;ans.parent[who]=first;}\n\
    \    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);\n    std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return I(w[a].x)+w[a].y<I(w[b].x)+w[b].y;});\n    for(int i:order)if(ans.parent[i]>=0)ans.affected[ans.parent[i]]+=1+ans.affected[i];\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IntersectingPastureTrails.hpp
  requiredBy:
  - tests/sequence_transport/batch2_07.cpp
  - tests/sequence_transport/official2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntersectingPastureTrails.hpp
layout: document
title: "\u6771\u9032\u3068\u5317\u9032\u306E\u8349\u539F\u6B69\u884C\u8005\u304C\u3044\
  \u3064\u6B62\u307E\u308A\u8AB0\u3092\u9593\u63A5\u7684\u306B\u6B62\u3081\u308B\u304B"
---

## 問題

各歩行者が東または北に直進し、別の人が早く通った地点で停止する。停止時刻・きっかけの歩行者と連鎖人数を求める。

## API

`intersecting_pasture_trails(walkers)`。`PastureWalker{x,y,direction}` は `int32_t` の座標と `'N'/'E'`。全員の $x$ は相異なり、$y$ も相異なる必要がある。`TrailStops{time,parent,affected}` の停止時刻は無限なら `nullopt`、直接の原因がなければ `parent=-1`。

## 計算量

東・北の交差候補数を $C$ として時間 $O(N^2+C\log C)$、空間 $O(N+C)$。

## なぜ正しいか

直交する二人の交点を、遅い側が到着する予定時刻で処理する。早い側が交点まで走り、遅い側がまだ停止していなければ足跡が残っているため遅い側が止まる。同時到着では止まらない。原因側の出発座標和 $x+y$ は相手より必ず大きいので、小さい順に停止連鎖の人数を足せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntersectingPastureTrails.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<PastureWalker> w{{0,2,'E'},{4,0,'N'}};auto a=intersecting_pasture_trails(w);
    assert(a.time[0]==4 && a.parent[0]==1 && a.affected[1]==1);
}
~~~
{% endraw %}
