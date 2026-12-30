---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonpreemptiveSeniority.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonpreemptiveSeniority.hpp
  bundledCode: "#line 2 \"daily/algorithm/NonpreemptiveSeniority.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonpreemptiveSeniority.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NonpreemptiveSeniority.hpp\"\
    \n#include <functional>\n#include <numeric>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct SeniorityServicePlan {std::vector<std::uint64_t>\
    \ start;std::uint64_t max_wait=0;};\ninline SeniorityServicePlan nonpreemptive_seniority(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> jobs){\n    int n=transport_detail::size(jobs.size());std::vector<int>\
    \ order(n);std::iota(order.begin(),order.end(),0);\n    std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){return jobs[i].first<jobs[j].first;});\n    std::priority_queue<int,std::vector<int>,std::greater<>>\
    \ waiting;int k=0;std::uint64_t t=0;\n    SeniorityServicePlan p{std::vector<std::uint64_t>(n),0};\n\
    \    while(k<n||!waiting.empty()){\n        if(waiting.empty())t=std::max<std::uint64_t>(t,jobs[order[k]].first);\n\
    \        while(k<n&&jobs[order[k]].first<=t)waiting.push(order[k++]);\n      \
    \  int i=waiting.top();waiting.pop();p.start[i]=t;\n        p.max_wait=std::max(p.max_wait,t-jobs[i].first);t+=jobs[i].second;\n\
    \    }return p;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonpreemptiveSeniority.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonpreemptiveSeniority.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <numeric>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct SeniorityServicePlan\
    \ {std::vector<std::uint64_t> start;std::uint64_t max_wait=0;};\ninline SeniorityServicePlan\
    \ nonpreemptive_seniority(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ jobs){\n    int n=transport_detail::size(jobs.size());std::vector<int> order(n);std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int i,int j){return jobs[i].first<jobs[j].first;});\n\
    \    std::priority_queue<int,std::vector<int>,std::greater<>> waiting;int k=0;std::uint64_t\
    \ t=0;\n    SeniorityServicePlan p{std::vector<std::uint64_t>(n),0};\n    while(k<n||!waiting.empty()){\n\
    \        if(waiting.empty())t=std::max<std::uint64_t>(t,jobs[order[k]].first);\n\
    \        while(k<n&&jobs[order[k]].first<=t)waiting.push(order[k++]);\n      \
    \  int i=waiting.top();waiting.pop();p.start[i]=t;\n        p.max_wait=std::max(p.max_wait,t-jobs[i].first);t+=jobs[i].second;\n\
    \    }return p;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NonpreemptiveSeniority.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonpreemptiveSeniority.hpp
layout: document
title: "\u5230\u7740\u6642\u523B\u4ED8\u304D\u975E\u5272\u8FBC\u512A\u5148\u9806\u30B9\
  \u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0\u306E\u958B\u59CB\u6642\u523B"
---

## 問題

到着時刻と所要時間をもつ客を、空いた窓口が到着済み客のうち最も先任の順に受け付ける。処理は中断できないとき、全員の開始時刻と最大待ち時間を求める。

## API

`nonpreemptive_seniority(jobs)` の入力順は先任順で、各入力は非負32ビットの `(到着,所要)`。`start[i]` は元の番号の開始時刻。空入力は最大待ち時間0。

## 計算量

$N$ 人を $O(N\log N)$ 時間、$O(N)$ 領域で処理する。

## なぜ正しいか

窓口が次の人を呼べる時刻までの到着をすべて先任ヒープへ追加する。空なら最も早い次の到着まで進める。次の担当はヒープ最小番号で一意になり、その終了まで他の処理を始められない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NonpreemptiveSeniority.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,unsigned>> jobs{{3,2},{0,7},{1,3}};
    auto p=nonpreemptive_seniority(jobs);assert(p.start[0]==7 && p.max_wait==8);
}
~~~
{% endraw %}
