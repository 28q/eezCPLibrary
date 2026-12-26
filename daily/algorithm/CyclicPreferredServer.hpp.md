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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPreferredServer.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPreferredServer.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicPreferredServer.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPreferredServer.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CyclicPreferredServer.hpp\"\
    \n#include <set>\n#include <queue>\n#include <functional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct CyclicDispatch{std::vector<int> assignment,counts;};\n\
    inline CyclicDispatch cyclic_preferred_servers(int k,std::span<const std::uint64_t>a,std::span<const\
    \ std::uint64_t>b){\n    using namespace transport_detail;check(k>0&&a.size()==b.size()&&std::is_sorted(a.begin(),a.end()));int\
    \ n=size(a.size());\n    std::set<int> idle;for(int i=0;i<k;++i)idle.insert(idle.end(),i);\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;CyclicDispatch\
    \ ans{std::vector<int>(n,-1),std::vector<int>(k)};\n    for(int i=0;i<n;++i){while(!q.empty()&&q.top().first<=a[i]){idle.insert(q.top().second);q.pop();}if(idle.empty())continue;\n\
    \        auto it=idle.lower_bound(i%k);if(it==idle.end())it=idle.begin();int v=*it;idle.erase(it);\n\
    \        ++ans.counts[v];ans.assignment[i]=v;q.emplace(add(a[i],b[i]),v);}\n \
    \   return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPreferredServer.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPreferredServer.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <set>\n#include <queue>\n#include\
    \ <functional>\n#include <utility>\n\nnamespace eez::daily {\nstruct CyclicDispatch{std::vector<int>\
    \ assignment,counts;};\ninline CyclicDispatch cyclic_preferred_servers(int k,std::span<const\
    \ std::uint64_t>a,std::span<const std::uint64_t>b){\n    using namespace transport_detail;check(k>0&&a.size()==b.size()&&std::is_sorted(a.begin(),a.end()));int\
    \ n=size(a.size());\n    std::set<int> idle;for(int i=0;i<k;++i)idle.insert(idle.end(),i);\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;CyclicDispatch\
    \ ans{std::vector<int>(n,-1),std::vector<int>(k)};\n    for(int i=0;i<n;++i){while(!q.empty()&&q.top().first<=a[i]){idle.insert(q.top().second);q.pop();}if(idle.empty())continue;\n\
    \        auto it=idle.lower_bound(i%k);if(it==idle.end())it=idle.begin();int v=*it;idle.erase(it);\n\
    \        ++ans.counts[v];ans.assignment[i]=v;q.emplace(add(a[i],b[i]),v);}\n \
    \   return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CyclicPreferredServer.hpp
  requiredBy:
  - tests/sequence_transport/batch2_04.cpp
  - tests/sequence_transport/official2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicPreferredServer.hpp
layout: document
title: "\u9806\u7E70\u308A\u306B\u6307\u540D\u3055\u308C\u308B\u30B5\u30FC\u30D0\u30FC\
  \u304C\u6E80\u54E1\u306A\u3089\u4F9D\u983C\u3092\u7834\u68C4\u3059\u308B"
---

## 問題

依頼ごとの指名番号から巡回順で最初の空きサーバーが処理、全員ビジーなら破棄。担当と処理回数を求める。

## API

`cyclic_preferred_servers(k,arrival,duration)` は `CyclicDispatch{assignment,counts}`。`uint64_t` の到着時刻は非減少で、同時刻は入力順。 $i$ 番目は $i\bmod k$ から探す。`-1` は満員。終了時刻が表現範囲外なら `overflow_error`。

## 計算量

依頼数 $N$ として時間 $O((N+K)\log(K+1))$、空間 $O(N+K)$。

## なぜ正しいか

処理中のサーバーは終了時刻順のヒープ、待機中は番号順の集合に保つ。先に終了時刻以下のサーバーをすべて戻すと、指名以上の最小番号、なければ集合の先頭がちょうど巡回順の候補。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicPreferredServer.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{0,0,0,1},d{3,1,1,2};
    auto x=cyclic_preferred_servers(2,a,d);assert((x.assignment==std::vector<int>{0,1,-1,1}));
}
~~~
{% endraw %}
