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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedBarnExitMeetings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedBarnExitMeetings.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedBarnExitMeetings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedBarnExitMeetings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WeightedBarnExitMeetings.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct BarnWalker {std::uint32_t\
    \ position,weight;int direction;};\nstruct BarnMeetingResult {std::uint32_t time;std::uint64_t\
    \ meetings;};\ninline BarnMeetingResult weighted_barn_exit_meetings(std::uint32_t\
    \ length,std::vector<BarnWalker> cows) {\n    using namespace transport_detail;\n\
    \    std::sort(cows.begin(),cows.end(),[](auto a,auto b){return a.position<b.position;});\n\
    \    std::vector<std::pair<std::uint32_t,int>> event; U total=0;std::vector<std::uint32_t>\
    \ right;\n    for(std::size_t i=0;i<cows.size();++i){auto [x,w,d]=cows[i];check(w>0&&x>0&&x<length&&(d==1||d==-1)&&(!i||cows[i-1].position!=x));\n\
    \        event.emplace_back(d<0?x:length-x,d);total=add(total,w);if(d>0)right.push_back(x);}\n\
    \    std::sort(event.begin(),event.end());std::size_t a=0,b=cows.size();U gone=0;std::uint32_t\
    \ t=0;\n    for(auto [when,d]:event){gone=add(gone,d<0?cows[a++].weight:cows[--b].weight);\n\
    \        if(gone>=total/2+total%2){t=when;break;}}\n    U pairs=0;for(auto [x,w,d]:cows){(void)w;if(d>0)continue;\n\
    \        U radius=U(t)*2;auto lo=std::lower_bound(right.begin(),right.end(),x>radius?U(x)-radius:0);\n\
    \        pairs=add(pairs,static_cast<U>(std::lower_bound(right.begin(),right.end(),x)-lo));}\n\
    \    return {t,pairs};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedBarnExitMeetings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedBarnExitMeetings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct BarnWalker {std::uint32_t position,weight;int direction;};\nstruct\
    \ BarnMeetingResult {std::uint32_t time;std::uint64_t meetings;};\ninline BarnMeetingResult\
    \ weighted_barn_exit_meetings(std::uint32_t length,std::vector<BarnWalker> cows)\
    \ {\n    using namespace transport_detail;\n    std::sort(cows.begin(),cows.end(),[](auto\
    \ a,auto b){return a.position<b.position;});\n    std::vector<std::pair<std::uint32_t,int>>\
    \ event; U total=0;std::vector<std::uint32_t> right;\n    for(std::size_t i=0;i<cows.size();++i){auto\
    \ [x,w,d]=cows[i];check(w>0&&x>0&&x<length&&(d==1||d==-1)&&(!i||cows[i-1].position!=x));\n\
    \        event.emplace_back(d<0?x:length-x,d);total=add(total,w);if(d>0)right.push_back(x);}\n\
    \    std::sort(event.begin(),event.end());std::size_t a=0,b=cows.size();U gone=0;std::uint32_t\
    \ t=0;\n    for(auto [when,d]:event){gone=add(gone,d<0?cows[a++].weight:cows[--b].weight);\n\
    \        if(gone>=total/2+total%2){t=when;break;}}\n    U pairs=0;for(auto [x,w,d]:cows){(void)w;if(d>0)continue;\n\
    \        U radius=U(t)*2;auto lo=std::lower_bound(right.begin(),right.end(),x>radius?U(x)-radius:0);\n\
    \        pairs=add(pairs,static_cast<U>(std::lower_bound(right.begin(),right.end(),x)-lo));}\n\
    \    return {t,pairs};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WeightedBarnExitMeetings.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedBarnExitMeetings.hpp
layout: document
title: "\u534A\u5206\u306E\u91CD\u91CF\u304C\u51FA\u53E3\u306B\u7740\u304F\u307E\u3067\
  \u306B\u8D77\u304D\u308B\u884C\u304D\u9055\u3044\u3092\u6570\u3048\u308B"
---

## 問題

線上の等速移動で出会った二人は向きを交換する。両端に到着した人の重みが全体の半分以上になる時刻とその時点までの出会い数。

## API

`weighted_barn_exit_meetings(length, cows)`。`BarnWalker{position, weight, direction}` は正の重さと向き $-1,+1$ を持つ。位置は異なり両端の内側。戻り値 `.time`, `.meetings`。空列は両方 0。

## 計算量

$N$ 人に対して時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

衝突で速度を交換する二人は軌跡だけ見ればすれ違う。端への到達時刻はこの直進する軌跡から求まるが、実際の人は順序を保つため、左へ退出するイベントには残った人の左端、右退出には右端の重さを割り当てる。得た時刻 $T$ までに交差する軌跡は、右向きが左向きの左側にいて位置差が $2T$ 以下の組にちょうど一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedBarnExitMeetings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=weighted_barn_exit_meetings(10,{{2,3,1},{8,3,-1}});
    assert(r.time==8 && r.meetings==1);
}
~~~
{% endraw %}
