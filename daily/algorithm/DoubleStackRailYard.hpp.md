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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleStackRailYard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleStackRailYard.hpp
  bundledCode: "#line 2 \"daily/algorithm/DoubleStackRailYard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleStackRailYard.hpp.html\n\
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
    \   return a;\n}\n}\n#line 4 \"daily/algorithm/DoubleStackRailYard.hpp\"\nnamespace\
    \ eez::daily {\nstruct DoubleStackRailAction {int source,stack;bool push;};\n\
    inline std::optional<std::vector<DoubleStackRailAction>> double_stack_rail_yard(\n\
    \        std::span<const int> arrival,std::span<const int> departure) {\n    auto\
    \ r=transport_detail::ranks(arrival,departure);if(!r)return std::nullopt;\n  \
    \  const auto& a=*r;const int n=static_cast<int>(a.size());std::vector<int> suffix(std::size_t(n)+1,n),color(n,-1);\n\
    \    std::vector<std::vector<int>> g(n);\n    for(int i=n;i--;)suffix[i]=std::min(a[i],suffix[i+1]);\n\
    \    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)\n        if(suffix[j+1]<a[i] &&\
    \ a[i]<a[j]){g[i].push_back(j);g[j].push_back(i);}\n    for(int i=0;i<n;++i)if(color[i]==-1){\n\
    \        color[i]=0;std::vector<int> q{i};for(std::size_t k=0;k<q.size();++k)for(int\
    \ v:g[q[k]]){\n            if(color[v]<0){color[v]=1-color[q[k]];q.push_back(v);}\n\
    \            else if(color[v]==color[q[k]])return std::nullopt;\n        }\n \
    \   }\n    std::vector<int> st[2];std::vector<DoubleStackRailAction> ans;int need=0;\n\
    \    for(int i=0;i<n;++i){\n        int c=color[i];st[c].push_back(i);ans.push_back({i,c,true});\n\
    \        for(;;){\n            int h=-1;for(int s=0;s<2;++s)if(!st[s].empty()\
    \ && a[st[s].back()]==need){h=s;break;}\n            if(h<0)break;\n         \
    \   ans.push_back({st[h].back(),h,false});st[h].pop_back();++need;\n        }\n\
    \    }\n    if(need<n)return std::nullopt;\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleStackRailYard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleStackRailYard.hpp.html\n\
    #include \"detail/YardRanks.hpp\"\nnamespace eez::daily {\nstruct DoubleStackRailAction\
    \ {int source,stack;bool push;};\ninline std::optional<std::vector<DoubleStackRailAction>>\
    \ double_stack_rail_yard(\n        std::span<const int> arrival,std::span<const\
    \ int> departure) {\n    auto r=transport_detail::ranks(arrival,departure);if(!r)return\
    \ std::nullopt;\n    const auto& a=*r;const int n=static_cast<int>(a.size());std::vector<int>\
    \ suffix(std::size_t(n)+1,n),color(n,-1);\n    std::vector<std::vector<int>> g(n);\n\
    \    for(int i=n;i--;)suffix[i]=std::min(a[i],suffix[i+1]);\n    for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)\n        if(suffix[j+1]<a[i] && a[i]<a[j]){g[i].push_back(j);g[j].push_back(i);}\n\
    \    for(int i=0;i<n;++i)if(color[i]==-1){\n        color[i]=0;std::vector<int>\
    \ q{i};for(std::size_t k=0;k<q.size();++k)for(int v:g[q[k]]){\n            if(color[v]<0){color[v]=1-color[q[k]];q.push_back(v);}\n\
    \            else if(color[v]==color[q[k]])return std::nullopt;\n        }\n \
    \   }\n    std::vector<int> st[2];std::vector<DoubleStackRailAction> ans;int need=0;\n\
    \    for(int i=0;i<n;++i){\n        int c=color[i];st[c].push_back(i);ans.push_back({i,c,true});\n\
    \        for(;;){\n            int h=-1;for(int s=0;s<2;++s)if(!st[s].empty()\
    \ && a[st[s].back()]==need){h=s;break;}\n            if(h<0)break;\n         \
    \   ans.push_back({st[h].back(),h,false});st[h].pop_back();++need;\n        }\n\
    \    }\n    if(need<n)return std::nullopt;\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/YardRanks.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DoubleStackRailYard.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoubleStackRailYard.hpp
layout: document
title: "2\u672C\u306E\u4E26\u5217\u30B9\u30BF\u30C3\u30AF\u3067\u5217\u8ECA\u3092\u4E26\
  \u3079\u66FF\u3048\u308B"
---

## 問題

相異なる車両の入庫順 $P$ と出庫順 $Q$ が与えられる。2本のLIFO線への入庫と出庫を交互に行って $Q$ を作れるか求める。

## API

`double_stack_rail_yard(p,q)` は可否・入出庫するスタックと車両の手順を返す。

push=true の操作では source 番目の到着車両を stack（0/1）に入れ、false ではその線の先頭車両を出庫する。本数2は固定で、有効手順の個数は数えない。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は車両数、$E$ は構成した競合辺の数。 時間 $O(N^2)$、領域 $O(N+E)$。

## なぜ正しいか

出庫順位を a とし、i<j<k で a[k]<a[i]<a[j] のとき i と j を別の線に置く条件を課す。必要性は k が来るまで i を出せないことによる。十分性は各目標を出せる瞬間に出す構成で分かる。まず読み込み、必要車がまだ未到着なら、既読で未出庫の車は全てそれより後の順位である。このとき同じ線で大小が逆になる2台を作ったなら、その未到着の必要車が第3要素になる。従って二部彩色は常に実行できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DoubleStackRailYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,2}, q{2,0,1};
    auto s=double_stack_rail_yard(p,q); assert(s && s->size()==6);
}
~~~
{% endraw %}
