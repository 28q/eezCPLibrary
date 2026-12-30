---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp
  bundledCode: "#line 2 \"daily/algorithm/LexicographicallyStrongConnectedRetention.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LexicographicallyStrongConnectedRetention.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\ninline std::vector<int> lexicographically_strong_connected_retention(const\
    \ std::vector<int>& p,int close){\n    using namespace transport_detail;Tree t(p);check(close>=0\
    \ && close<t.n);int root=t.n-1;std::vector<int> par(t.n,-1),depth(t.n),q{root};par[root]=root;\n\
    \    for(std::size_t i=0;i<q.size();++i){int v=q[i];auto visit=[&](int u){if(u>=0\
    \ && par[u]<0){par[u]=v;depth[u]=depth[v]+1;q.push_back(u);}};\n        visit(p[v]);for(int\
    \ u:t.child[v])visit(u);}\n    std::vector<std::vector<int>> up{par};for(std::size_t\
    \ span=1;span<p.size();span*=2){auto row=up.back();for(int& u:row)u=up.back()[u];up.push_back(std::move(row));}\n\
    \    std::vector<char> keep(t.n);keep[root]=1;int room=t.n-close-1;\n    for(int\
    \ v=root-1;v>=0 && room;--v)if(!keep[v]){int u=v;for(auto it=up.rbegin();it!=up.rend();++it)if(!keep[(*it)[u]])u=(*it)[u];\n\
    \        int need=depth[v]-depth[u]+1;if(need<=room){room-=need;for(int w=v;!keep[w];w=par[w])keep[w]=1;}}\n\
    \    std::vector<int> removed;for(int v=0;v<t.n;++v)if(!keep[v])removed.push_back(v);\n\
    \    return removed;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> lexicographically_strong_connected_retention(const\
    \ std::vector<int>& p,int close){\n    using namespace transport_detail;Tree t(p);check(close>=0\
    \ && close<t.n);int root=t.n-1;std::vector<int> par(t.n,-1),depth(t.n),q{root};par[root]=root;\n\
    \    for(std::size_t i=0;i<q.size();++i){int v=q[i];auto visit=[&](int u){if(u>=0\
    \ && par[u]<0){par[u]=v;depth[u]=depth[v]+1;q.push_back(u);}};\n        visit(p[v]);for(int\
    \ u:t.child[v])visit(u);}\n    std::vector<std::vector<int>> up{par};for(std::size_t\
    \ span=1;span<p.size();span*=2){auto row=up.back();for(int& u:row)u=up.back()[u];up.push_back(std::move(row));}\n\
    \    std::vector<char> keep(t.n);keep[root]=1;int room=t.n-close-1;\n    for(int\
    \ v=root-1;v>=0 && room;--v)if(!keep[v]){int u=v;for(auto it=up.rbegin();it!=up.rend();++it)if(!keep[(*it)[u]])u=(*it)[u];\n\
    \        int need=depth[v]-depth[u]+1;if(need<=room){room-=need;for(int w=v;!keep[w];w=par[w])keep[w]=1;}}\n\
    \    std::vector<int> removed;for(int v=0;v<t.n;++v)if(!keep[v])removed.push_back(v);\n\
    \    return removed;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LexicographicallyStrongConnectedRetention.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LexicographicallyStrongConnectedRetention.hpp
layout: document
title: "\u6307\u5B9A\u30B5\u30A4\u30BA\u3067\u9023\u7D50\u306A\u6728\u9802\u70B9\u90E8\
  \u5206\u96C6\u5408\u306E\u9006\u6DFB\u5B57\u8F9E\u66F8\u9806\u6700\u5927\u5316"
---

## 問題

木で指定数の駅を閉鎖し、残る駅を連結に保つ。大きい駅番号から見た存続指標が辞書順最大となる閉鎖駅集合を求める。

## API

`lexicographically_strong_connected_retention(parent,close)`。$0\le close<N$。駅番号は $0,\dots,N-1$ で大きい順を優先する。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

最大番号駅は含めてよいので、これを根に取り直す。未確保の駅を残すには、既に残した根側領域へつなぐ一本道も残さなければならない。この長さを二分リフトで求め、残枠に入る最高番号駅は直ちに経路ごと採用する。連結集合はいずれの指定サイズにも一駅ずつ拡張できるので、後で完成できなくなることはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LexicographicallyStrongConnectedRetention.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto closed=lexicographically_strong_connected_retention({-1,0,1,2,1},2);
    assert((closed==std::vector<int>{0,3}));
}
~~~
{% endraw %}
