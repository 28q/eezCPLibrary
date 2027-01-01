---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_21.cpp
    title: tests/sequence_transport/batch2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_21.cpp
    title: tests/sequence_transport/official2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HomecomingFirstVisitPrizes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomecomingFirstVisitPrizes.hpp
  bundledCode: "#line 2 \"daily/algorithm/HomecomingFirstVisitPrizes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomecomingFirstVisitPrizes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/HomecomingFirstVisitPrizes.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <tuple>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct HomecomingRoad{int a,b;std::uint32_t time;};\n\
    struct HomecomingTour{std::uint64_t score;std::vector<int> walk;};\ninline HomecomingTour\
    \ homecoming_first_visit_prizes(const std::vector<std::uint32_t>& prize,const\
    \ std::vector<HomecomingRoad>& roads,int depot,std::uint32_t budget){\n    using\
    \ namespace transport_detail;int n=size(prize.size());check(depot>=0 && depot<n);using\
    \ P=std::pair<int,std::uint32_t>;\n    std::vector<std::vector<P>> g(n);for(auto[a,b,t]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n && t>0);g[a].emplace_back(b,t);g[b].emplace_back(a,t);}\n\
    \    std::vector<U> back(n,std::numeric_limits<U>::max());using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n    back[depot]=0;q.emplace(0,depot);while(!q.empty()){auto[d,v]=q.top();q.pop();if(d!=back[v])continue;\n\
    \        for(auto[u,t]:g[v])if(d+t<back[u]){back[u]=d+t;q.emplace(d+t,u);}}\n\
    \    struct Frame{int v;std::uint32_t rem;std::size_t next;};std::vector<Frame>\
    \ st{{depot,budget,0}};\n    std::vector<U> visits(n);visits[depot]=1;U score=prize[depot];HomecomingTour\
    \ ans{score,{depot}};\n    while(!st.empty()){auto& f=st.back();if(f.next==0 &&\
    \ f.v==depot && score>ans.score){ans.score=score;ans.walk.clear();for(const auto&\
    \ z:st)ans.walk.push_back(z.v);}\n        if(f.next==g[f.v].size()){int v=f.v;st.pop_back();if(--visits[v]==0)score-=prize[v];continue;}\n\
    \        auto[u,w]=g[f.v][f.next++];if(w>f.rem || back[u]>f.rem-w)continue;\n\
    \        auto rem=f.rem-w;if(visits[u]++==0)score+=prize[u];st.push_back({u,rem,0});\n\
    \    }return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomecomingFirstVisitPrizes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HomecomingFirstVisitPrizes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <tuple>\n#include <utility>\n\nnamespace eez::daily {\nstruct HomecomingRoad{int\
    \ a,b;std::uint32_t time;};\nstruct HomecomingTour{std::uint64_t score;std::vector<int>\
    \ walk;};\ninline HomecomingTour homecoming_first_visit_prizes(const std::vector<std::uint32_t>&\
    \ prize,const std::vector<HomecomingRoad>& roads,int depot,std::uint32_t budget){\n\
    \    using namespace transport_detail;int n=size(prize.size());check(depot>=0\
    \ && depot<n);using P=std::pair<int,std::uint32_t>;\n    std::vector<std::vector<P>>\
    \ g(n);for(auto[a,b,t]:roads){check(a>=0 && a<n && b>=0 && b<n && t>0);g[a].emplace_back(b,t);g[b].emplace_back(a,t);}\n\
    \    std::vector<U> back(n,std::numeric_limits<U>::max());using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;\n    back[depot]=0;q.emplace(0,depot);while(!q.empty()){auto[d,v]=q.top();q.pop();if(d!=back[v])continue;\n\
    \        for(auto[u,t]:g[v])if(d+t<back[u]){back[u]=d+t;q.emplace(d+t,u);}}\n\
    \    struct Frame{int v;std::uint32_t rem;std::size_t next;};std::vector<Frame>\
    \ st{{depot,budget,0}};\n    std::vector<U> visits(n);visits[depot]=1;U score=prize[depot];HomecomingTour\
    \ ans{score,{depot}};\n    while(!st.empty()){auto& f=st.back();if(f.next==0 &&\
    \ f.v==depot && score>ans.score){ans.score=score;ans.walk.clear();for(const auto&\
    \ z:st)ans.walk.push_back(z.v);}\n        if(f.next==g[f.v].size()){int v=f.v;st.pop_back();if(--visits[v]==0)score-=prize[v];continue;}\n\
    \        auto[u,w]=g[f.v][f.next++];if(w>f.rem || back[u]>f.rem-w)continue;\n\
    \        auto rem=f.rem-w;if(visits[u]++==0)score+=prize[u];st.push_back({u,rem,0});\n\
    \    }return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/HomecomingFirstVisitPrizes.hpp
  requiredBy:
  - tests/sequence_transport/official2_21.cpp
  - tests/sequence_transport/batch2_21.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HomecomingFirstVisitPrizes.hpp
layout: document
title: "\u5E30\u7740\u671F\u9650\u5185\u306E\u6B69\u9053\u3067\u521D\u8A2A\u554F\u9802\
  \u70B9\u3060\u3051\u306E\u5229\u5F97\u548C\u6700\u5927\u5316"
---

## 問題

正の所要時間を持つ道路網で、期限内に出発地点へ戻る。初めて立ち寄った駅でだけ得られる賞品の合計最大値と旅程を求める。

## API

`homecoming_first_visit_prizes(prize, roads, depot, budget)`。道路 `(a,b,time)` は無向、所要時間は正。自己ループ・並行路可。出発駅の賞品も得る。

## 計算量

最短所要時間 $w$、最大次数 $D$、期限 $T$ とし $H=\lfloor T/w\rfloor$。時間 $O((N+M)\log(N+M)+(H+1)\max(2,D)^H)$、空間 $O(N+M+H)$。短い期限向け。

## なぜ正しいか

現在地から帰れる最短所要時間をあらかじめ求め、それすら間に合わない分岐だけ捨てる。残りの歩行を列挙し、訪問回数が 0 から 1 になる駅のみ加算する。帰着した全状態を候補にするので、最適旅程を取りこぼさない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HomecomingFirstVisitPrizes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=homecoming_first_visit_prizes({4,6},{{0,1,3}},0,6);
    assert(a.score==10 && a.walk.front()==0 && a.walk.back()==0);
}
~~~
{% endraw %}
