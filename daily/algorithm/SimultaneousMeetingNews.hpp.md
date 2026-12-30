---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousMeetingNews.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousMeetingNews.hpp
  bundledCode: "#line 2 \"daily/algorithm/SimultaneousMeetingNews.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousMeetingNews.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SimultaneousMeetingNews.hpp\"\
    \n#include <optional>\n#include <queue>\n\nnamespace eez::daily {\nstruct NewsMeeting{int\
    \ a,b;std::uint64_t time;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ meeting_news(int n,std::span<const NewsMeeting>events,std::span<const int>initial){\n\
    \    using namespace transport_detail;check(n>=0);std::vector<NewsMeeting> e(events.begin(),events.end());size(e.size());\n\
    \    for(auto w:e)check(w.a>=0&&w.a<n&&w.b>=0&&w.b<n);\n    std::sort(e.begin(),e.end(),[](auto\
    \ a,auto b){return a.time<b.time;});\n    std::vector<std::optional<U>>d(n);for(int\
    \ u:initial){check(u>=0&&u<n);d[u]=0;}\n    std::vector<std::vector<int>>g(n);std::vector<int>stamp(n,-1);\n\
    \    for(int l=0,r=0;l<int(e.size());l=r){while(r<int(e.size())&&e[r].time==e[l].time)++r;\n\
    \        std::vector<int>touched;for(int i=l;i<r;++i){auto [u,v,time]=e[i];(void)time;\n\
    \            for(int x:{u,v})if(stamp[x]!=l){stamp[x]=l;touched.push_back(x);}\n\
    \            g[u].push_back(v);g[v].push_back(u);}\n        std::queue<int>q;for(int\
    \ u:touched)if(d[u])q.push(u);\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v:g[u])if(!d[v]){d[v]=e[l].time;q.push(v);}}\n        for(int u:touched)g[u].clear();}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousMeetingNews.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousMeetingNews.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    \nnamespace eez::daily {\nstruct NewsMeeting{int a,b;std::uint64_t time;};\ninline\
    \ std::vector<std::optional<std::uint64_t>> meeting_news(int n,std::span<const\
    \ NewsMeeting>events,std::span<const int>initial){\n    using namespace transport_detail;check(n>=0);std::vector<NewsMeeting>\
    \ e(events.begin(),events.end());size(e.size());\n    for(auto w:e)check(w.a>=0&&w.a<n&&w.b>=0&&w.b<n);\n\
    \    std::sort(e.begin(),e.end(),[](auto a,auto b){return a.time<b.time;});\n\
    \    std::vector<std::optional<U>>d(n);for(int u:initial){check(u>=0&&u<n);d[u]=0;}\n\
    \    std::vector<std::vector<int>>g(n);std::vector<int>stamp(n,-1);\n    for(int\
    \ l=0,r=0;l<int(e.size());l=r){while(r<int(e.size())&&e[r].time==e[l].time)++r;\n\
    \        std::vector<int>touched;for(int i=l;i<r;++i){auto [u,v,time]=e[i];(void)time;\n\
    \            for(int x:{u,v})if(stamp[x]!=l){stamp[x]=l;touched.push_back(x);}\n\
    \            g[u].push_back(v);g[v].push_back(u);}\n        std::queue<int>q;for(int\
    \ u:touched)if(d[u])q.push(u);\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v:g[u])if(!d[v]){d[v]=e[l].time;q.push(v);}}\n        for(int u:touched)g[u].clear();}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SimultaneousMeetingNews.hpp
  requiredBy:
  - tests/sequence_transport/batch2_04.cpp
  - tests/sequence_transport/official2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SimultaneousMeetingNews.hpp
layout: document
title: "\u6642\u523B\u4ED8\u304D\u7121\u5411\u8FBA\u306B\u3088\u308B\u540C\u6642\u523B\
  \u9023\u9396\u3092\u8A31\u3057\u305F\u60C5\u5831\u4F1D\u64AD\u306E\u6700\u65E9\u6642\
  \u523B"
---

## 問題

時刻付きの二者面会で既知の知らせは即時に伝わり、同じ時刻の別の面会にも引き継げる。各人の初受領時刻を求める。

## API

`meeting_news(n,events,initial)`。非負時刻の `NewsMeeting{a,b,time}` と、時刻 0 に既知の人を渡す。各人の初受領時刻を返し、届かなければ `nullopt`。同時刻で面会を連鎖してよい。

## 計算量

面会数を $M$ として時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

時刻ごとに参加者だけの一時グラフを作る。ある人に知らせが新たに届く必要十分条件は、その連結成分がその時点の既知者を含むこと。次の時刻へは既知かどうかだけを残し、面会辺を持ち越さない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousMeetingNews.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<NewsMeeting> e{{2,3,5},{1,2,5},{3,4,4}};std::vector<int>s{1};
    auto d=meeting_news(5,e,s);assert(d[3]==5 && !d[4]);
}
~~~
{% endraw %}
