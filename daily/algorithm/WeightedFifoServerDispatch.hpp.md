---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFifoServerDispatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedFifoServerDispatch.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedFifoServerDispatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFifoServerDispatch.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WeightedFifoServerDispatch.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct FifoServerAssignment {int server;std::uint64_t start;};\ninline std::vector<FifoServerAssignment>\
    \ weighted_fifo_dispatch(std::span<const int> weights,\n                     \
    \   std::span<const std::pair<std::uint32_t,std::uint32_t>> jobs) {\n    using\
    \ namespace transport_detail;\n    check(!weights.empty());int n=size(weights.size());size(jobs.size());\n\
    \    using Ready=std::pair<int,int>;using Busy=std::pair<U,int>;\n    std::priority_queue<Ready,std::vector<Ready>,std::greater<>>\
    \ ready;\n    std::priority_queue<Busy,std::vector<Busy>,std::greater<>> busy;\n\
    \    for(int i=0;i<n;++i)ready.emplace(weights[i],i);\n    U now=0;std::uint32_t\
    \ prior=0;\n    std::vector<FifoServerAssignment> ans;ans.reserve(jobs.size());\n\
    \    for(auto [arrival,duration]:jobs) {\n        check(arrival>=prior);prior=arrival;\n\
    \        now=std::max<U>(now,arrival);\n        if(ready.empty())now=std::max(now,busy.top().first);\n\
    \        while(!busy.empty()&&busy.top().first<=now){int v=busy.top().second;busy.pop();ready.emplace(weights[v],v);}\n\
    \        int v=ready.top().second;ready.pop();ans.push_back({v,now});busy.emplace(now+duration,v);\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedFifoServerDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFifoServerDispatch.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct FifoServerAssignment {int\
    \ server;std::uint64_t start;};\ninline std::vector<FifoServerAssignment> weighted_fifo_dispatch(std::span<const\
    \ int> weights,\n                        std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ jobs) {\n    using namespace transport_detail;\n    check(!weights.empty());int\
    \ n=size(weights.size());size(jobs.size());\n    using Ready=std::pair<int,int>;using\
    \ Busy=std::pair<U,int>;\n    std::priority_queue<Ready,std::vector<Ready>,std::greater<>>\
    \ ready;\n    std::priority_queue<Busy,std::vector<Busy>,std::greater<>> busy;\n\
    \    for(int i=0;i<n;++i)ready.emplace(weights[i],i);\n    U now=0;std::uint32_t\
    \ prior=0;\n    std::vector<FifoServerAssignment> ans;ans.reserve(jobs.size());\n\
    \    for(auto [arrival,duration]:jobs) {\n        check(arrival>=prior);prior=arrival;\n\
    \        now=std::max<U>(now,arrival);\n        if(ready.empty())now=std::max(now,busy.top().first);\n\
    \        while(!busy.empty()&&busy.top().first<=now){int v=busy.top().second;busy.pop();ready.emplace(weights[v],v);}\n\
    \        int v=ready.top().second;ready.pop();ans.push_back({v,now});busy.emplace(now+duration,v);\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WeightedFifoServerDispatch.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedFifoServerDispatch.hpp
layout: document
title: "\u512A\u5148\u5EA6\u4ED8\u304D\u30B5\u30FC\u30D0\u30FC\u306B\u5F85\u6A5F\u30BF\
  \u30B9\u30AF\u3092\u5230\u7740\u9806\u3067\u5272\u308A\u632F\u308B"
---

## 問題

到着時刻と処理時間を持つタスク列およびサーバーの重みが与えられる。タスクを捨てずに到着順で処理し、空きサーバーのうち重み・番号が最小のものを選んだ担当と開始時刻を求める。

## API

`weighted_fifo_dispatch(weights,jobs)` で `jobs` は非負32ビットの `(arrival,duration)` の時刻非降順列。重みが同じなら小さい番号、同時到着は入力順。処理時間0は同時刻に完了する。各件に `{server,start}` を返す。サーバーは1台以上。

## 計算量

サーバー数 $S$、タスク数 $N$ について $O((N+S)\log(S+1))$ 時間、$O(N+S)$ 領域。

## なぜ正しいか

使用中集合を完了時刻順、空き集合を指定優先度順で保持する。先頭タスクは到着時刻と先行タスクの開始時刻の両方より前には開始できない。この時刻で全台使用中なら、最初の完了時刻にだけ時計を進めればよい。同時刻に空く全台を戻してから選ぶ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedFifoServerDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> w{3,1};
    std::vector<std::pair<std::uint32_t,std::uint32_t>> jobs{{0,5},{0,4},{1,2}};
    auto a=weighted_fifo_dispatch(w,jobs);
    assert(a[0].server==1 && a[2].server==0 && a[2].start==4);
}
~~~
{% endraw %}
