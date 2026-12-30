---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/YardRanks.hpp
    title: daily/algorithm/detail/YardRanks.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingDequeDispatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StreamingDequeDispatch.hpp
  bundledCode: "#line 2 \"daily/algorithm/StreamingDequeDispatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingDequeDispatch.hpp.html\n\
    #line 2 \"daily/algorithm/detail/YardRanks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/YardRanks.hpp\"\
    \n#include <map>\n#include <optional>\nnamespace eez::daily::transport_detail\
    \ {\ninline std::optional<std::vector<int>> ranks(std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    int n=size(q.size());std::map<int,int>\
    \ pos;\n    for(int i=0;i<n;++i) check(pos.emplace(q[i],i).second);\n    std::vector<int>\
    \ a(n);std::vector<char> seen(n);\n    for(int i=0;i<n;++i){auto it=pos.find(p[i]);if(it==pos.end())return\
    \ std::nullopt;\n        a[i]=it->second;check(!seen[a[i]]);seen[a[i]]=1;}\n \
    \   return a;\n}\n}\n#line 4 \"daily/algorithm/StreamingDequeDispatch.hpp\"\n\
    #include <deque>\n#include <string>\nnamespace eez::daily {\n// Arrivals only\
    \ at the back; dispatch from either end (distinct labels).\ninline std::optional<std::string>\
    \ streaming_deque_dispatch(std::span<const int> p,std::span<const int> q){\n \
    \   auto r=transport_detail::ranks(p,q);if(!r)return std::nullopt;\n    std::deque<int>\
    \ line;std::size_t idx=0;std::string out;\n    std::vector<bool> present(q.size());for(int\
    \ k=0;k<static_cast<int>(q.size());++k){\n        while(!present[k]){int x=(*r)[idx++];present[x]=true;line.push_back(x);out+='P';}\n\
    \        if(line.front()==k){line.pop_front();out+='L';}\n        else if(line.back()==k){line.pop_back();out+='R';}\n\
    \        else return std::nullopt;\n    }\n    return out;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StreamingDequeDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingDequeDispatch.hpp.html\n\
    #include \"detail/YardRanks.hpp\"\n#include <deque>\n#include <string>\nnamespace\
    \ eez::daily {\n// Arrivals only at the back; dispatch from either end (distinct\
    \ labels).\ninline std::optional<std::string> streaming_deque_dispatch(std::span<const\
    \ int> p,std::span<const int> q){\n    auto r=transport_detail::ranks(p,q);if(!r)return\
    \ std::nullopt;\n    std::deque<int> line;std::size_t idx=0;std::string out;\n\
    \    std::vector<bool> present(q.size());for(int k=0;k<static_cast<int>(q.size());++k){\n\
    \        while(!present[k]){int x=(*r)[idx++];present[x]=true;line.push_back(x);out+='P';}\n\
    \        if(line.front()==k){line.pop_front();out+='L';}\n        else if(line.back()==k){line.pop_back();out+='R';}\n\
    \        else return std::nullopt;\n    }\n    return out;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/YardRanks.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/StreamingDequeDispatch.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StreamingDequeDispatch.hpp
layout: document
title: "Deque \u306E\u7247\u7AEF\u633F\u5165\u30FB\u4E21\u7AEF\u524A\u9664\u306B\u3088\
  \u308B\u6307\u5B9A\u5217\u5909\u63DB"
---

## 問題

番号が異なる車両の到着順 $P$ と出庫順 $Q$ が与えられる。右端からの入庫と両端からの出庫を交互に行って $Q$ を作れるか求める。

## API

`streaming_deque_dispatch(p,q)` は可否・入庫と左右出庫の手順を返す。

P は次車の右端への入庫、L/R は左端/右端からの出庫。最初から全車が入っている問題ではない。重複番号には対応しない。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

次の必要車が現れるまでの入庫は強制。必要車が既に端なら、他車を先に入れる利点はなく、必要車を先に出してよい。内部に埋まった必要車は右端に追加するだけでは露出しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StreamingDequeDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,2,3}, q{2,0,3,1};
    auto ops=streaming_deque_dispatch(p,q); assert(ops && ops->size()==8);
}
~~~
{% endraw %}
