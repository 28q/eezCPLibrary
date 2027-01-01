---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_18.cpp
    title: tests/sequence_transport/batch2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_18.cpp
    title: tests/sequence_transport/official2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BannedPositionReversalToken.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BannedPositionReversalToken.hpp
  bundledCode: "#line 2 \"daily/algorithm/BannedPositionReversalToken.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BannedPositionReversalToken.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BannedPositionReversalToken.hpp\"\
    \n#include <array>\n#include <set>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ banned_position_reversal_token(int n,int start,int k,const std::vector<int>&\
    \ banned){\n    using namespace transport_detail;check(start>=0 && start<n &&\
    \ k>=1 && k<=n);std::vector<char> blocked(n);for(int x:banned){check(x>=0 && x<n\
    \ && x!=start);blocked[x]=1;}\n    std::array<std::set<int>,2> unseen;\n    for(int\
    \ i=0;i<n;++i)if(i!=start && !blocked[i])unseen[i%2].insert(unseen[i%2].end(),i);\n\
    \    std::vector<int> d(n,-1),q{start};d[start]=0;\n    for(std::size_t i=0;i<q.size();++i){int\
    \ x=q[i];auto pos=[&](int l){return l+(k-1-(x-l));};\n        int low=pos(std::max(0,x-(k-1))),high=pos(std::min(x,n-k));auto&\
    \ pool=unseen[low%2];\n        for(auto it=pool.lower_bound(low);it!=pool.end()\
    \ && *it<=high;){int y=*it;it=pool.erase(it);d[y]=d[x]+1;q.push_back(y);}\n  \
    \  }\n    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BannedPositionReversalToken.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BannedPositionReversalToken.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <set>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> banned_position_reversal_token(int n,int\
    \ start,int k,const std::vector<int>& banned){\n    using namespace transport_detail;check(start>=0\
    \ && start<n && k>=1 && k<=n);std::vector<char> blocked(n);for(int x:banned){check(x>=0\
    \ && x<n && x!=start);blocked[x]=1;}\n    std::array<std::set<int>,2> unseen;\n\
    \    for(int i=0;i<n;++i)if(i!=start && !blocked[i])unseen[i%2].insert(unseen[i%2].end(),i);\n\
    \    std::vector<int> d(n,-1),q{start};d[start]=0;\n    for(std::size_t i=0;i<q.size();++i){int\
    \ x=q[i];auto pos=[&](int l){return l+(k-1-(x-l));};\n        int low=pos(std::max(0,x-(k-1))),high=pos(std::min(x,n-k));auto&\
    \ pool=unseen[low%2];\n        for(auto it=pool.lower_bound(low);it!=pool.end()\
    \ && *it<=high;){int y=*it;it=pool.erase(it);d[y]=d[x]+1;q.push_back(y);}\n  \
    \  }\n    return d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BannedPositionReversalToken.hpp
  requiredBy:
  - tests/sequence_transport/batch2_18.cpp
  - tests/sequence_transport/official2_18.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BannedPositionReversalToken.hpp
layout: document
title: "\u9577\u3055\u56FA\u5B9A\u306E\u533A\u9593\u53CD\u8EE2\u306B\u3088\u308B\u4E00\
  \u70B9\u306E\u7981\u6B62\u4F4D\u7F6E\u56DE\u907F\u6700\u77ED\u9077\u79FB"
---

## 問題

直線上の駒を含む長さ K の区間を反転できる。禁止位置への着地を避けたときの、全位置への最少手数を求める。

## API

`banned_position_reversal_token(n, start, k, banned)`。$1\le K\le N$、始点を禁止できない。

## 計算量

時間 $O(N\log N+B)$、空間 $O(N)$。

## なぜ正しいか

駒が $x$ にあり反転の左端が $l$ なら新位置は $2l+K-1-x$。許される左端は連続区間なので、新位置は同じ偶奇の区間に尽きる。未訪問位置を偶奇別の順序集合で管理し、BFS の最初の到達時に除く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BannedPositionReversalToken.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((banned_position_reversal_token(4,0,4,{1,2})==std::vector<int>{0,-1,-1,1}));
}
~~~
{% endraw %}
