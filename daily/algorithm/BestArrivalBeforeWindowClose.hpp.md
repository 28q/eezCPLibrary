---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_25.cpp
    title: tests/sequence_transport/batch2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_25.cpp
    title: tests/sequence_transport/official2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestArrivalBeforeWindowClose.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestArrivalBeforeWindowClose.hpp
  bundledCode: "#line 2 \"daily/algorithm/BestArrivalBeforeWindowClose.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestArrivalBeforeWindowClose.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BestArrivalBeforeWindowClose.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct WindowArrivalChoice{std::uint64_t\
    \ wait,arrival,start;};\ninline std::optional<WindowArrivalChoice> best_arrival_before_window_close(std::uint64_t\
    \ open,std::uint64_t close,std::uint64_t service,const std::vector<std::uint64_t>&\
    \ arrivals){\n    using namespace transport_detail;check(open<=close && service>0\
    \ && std::is_sorted(arrivals.begin(),arrivals.end()));\n    if(service>close-open)return\
    \ std::nullopt;\n    U latest=close-service,free=open,lo=0;std::optional<WindowArrivalChoice>\
    \ best;\n    auto gap=[&](U left,U right){right=std::min(right,latest);if(left>right\
    \ || free>latest)return;\n        U x=std::clamp(free,left,right),start=std::max(free,x);WindowArrivalChoice\
    \ now{start-x,x,start};\n        if(!best || now.wait<best->wait || (now.wait==best->wait\
    \ && x<best->arrival))best=now;};\n    for(std::size_t i=0;i<arrivals.size();){U\
    \ t=arrivals[i];if(t>lo)gap(lo,t-1);if(t>latest)return best;\n        do{U start=std::max(free,t);if(start>latest)return\
    \ best;free=start+service;++i;}while(i<arrivals.size() && arrivals[i]==t);\n \
    \       lo=t;}\n    gap(lo,latest);return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestArrivalBeforeWindowClose.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestArrivalBeforeWindowClose.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct WindowArrivalChoice{std::uint64_t wait,arrival,start;};\ninline std::optional<WindowArrivalChoice>\
    \ best_arrival_before_window_close(std::uint64_t open,std::uint64_t close,std::uint64_t\
    \ service,const std::vector<std::uint64_t>& arrivals){\n    using namespace transport_detail;check(open<=close\
    \ && service>0 && std::is_sorted(arrivals.begin(),arrivals.end()));\n    if(service>close-open)return\
    \ std::nullopt;\n    U latest=close-service,free=open,lo=0;std::optional<WindowArrivalChoice>\
    \ best;\n    auto gap=[&](U left,U right){right=std::min(right,latest);if(left>right\
    \ || free>latest)return;\n        U x=std::clamp(free,left,right),start=std::max(free,x);WindowArrivalChoice\
    \ now{start-x,x,start};\n        if(!best || now.wait<best->wait || (now.wait==best->wait\
    \ && x<best->arrival))best=now;};\n    for(std::size_t i=0;i<arrivals.size();){U\
    \ t=arrivals[i];if(t>lo)gap(lo,t-1);if(t>latest)return best;\n        do{U start=std::max(free,t);if(start>latest)return\
    \ best;free=start+service;++i;}while(i<arrivals.size() && arrivals[i]==t);\n \
    \       lo=t;}\n    gap(lo,latest);return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BestArrivalBeforeWindowClose.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestArrivalBeforeWindowClose.hpp
layout: document
title: "\u9589\u5E97\u307E\u3067\u306B\u7A93\u53E3\u3092\u5229\u7528\u3067\u304D\u308B\
  \u6700\u5C11\u5F85\u3061\u306E\u5230\u7740\u6642\u523B"
---

## 問題

営業時間と一定の受付所要時間、他の客の到着時刻がある。同着では自分が後ろに並ぶとき、受付が閉店までに終わり待ち時間が最少となる到着時刻を求める。

## API

`best_arrival_before_window_close(open,close,service,arrivals)`。非負整数時刻にのみ到着可能。`arrivals` は昇順（同着可）、同着の既存客全員の後に入る。所要時間は正。

## 計算量

時間 $O(N)$、出力を除く空間 $O(1)$。

## なぜ正しいか

既存客の到着と次の到着直前の間では、自分の前にいる人数が変わらず、前の客の終了時刻も一定である。時刻 $x$ に来た待ちは $\max(0,f-x)$。この区間で最小となる最も早い時刻は $f$ を区間に収めた値なので、各区間一候補を調べればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BestArrivalBeforeWindowClose.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=best_arrival_before_window_close(5,13,3,{4,7});
    assert(z && z->wait==2 && z->arrival==3 && z->start==5);
}
~~~
{% endraw %}
