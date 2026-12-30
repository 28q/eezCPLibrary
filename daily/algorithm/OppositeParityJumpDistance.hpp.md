---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_08.cpp
    title: tests/sequence_transport/batch2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_08.cpp
    title: tests/sequence_transport/official2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeParityJumpDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeParityJumpDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/OppositeParityJumpDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeParityJumpDistance.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OppositeParityJumpDistance.hpp\"\
    \n#include <queue>\n\nnamespace eez::daily {\ninline std::vector<int> opposite_parity_jump_distance(const\
    \ std::vector<std::uint32_t>& a){\n    using namespace transport_detail;int n=size(a.size());std::vector<std::vector<int>>rev(n);\n\
    \    for(int i=0;i<n;++i){U dx=a[i];if(dx<=U(i))rev[i-static_cast<int>(dx)].push_back(i);\n\
    \        if(dx&&dx<U(n-i))rev[i+static_cast<int>(dx)].push_back(i);}\n    std::vector<int>\
    \ result(n,-1);\n    for(unsigned p:{0u,1u}){std::vector<int>d(n,-1);std::queue<int>q;\n\
    \        for(int i=0;i<n;++i)if((a[i]&1u)==p){d[i]=0;q.push(i);}\n        while(!q.empty()){int\
    \ v=q.front();q.pop();for(int w:rev[v])if(d[w]<0){d[w]=d[v]+1;q.push(w);}}\n \
    \       for(int i=0;i<n;++i)if((a[i]&1u)!=p)result[i]=d[i];}\n    return result;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeParityJumpDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeParityJumpDistance.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> opposite_parity_jump_distance(const std::vector<std::uint32_t>&\
    \ a){\n    using namespace transport_detail;int n=size(a.size());std::vector<std::vector<int>>rev(n);\n\
    \    for(int i=0;i<n;++i){U dx=a[i];if(dx<=U(i))rev[i-static_cast<int>(dx)].push_back(i);\n\
    \        if(dx&&dx<U(n-i))rev[i+static_cast<int>(dx)].push_back(i);}\n    std::vector<int>\
    \ result(n,-1);\n    for(unsigned p:{0u,1u}){std::vector<int>d(n,-1);std::queue<int>q;\n\
    \        for(int i=0;i<n;++i)if((a[i]&1u)==p){d[i]=0;q.push(i);}\n        while(!q.empty()){int\
    \ v=q.front();q.pop();for(int w:rev[v])if(d[w]<0){d[w]=d[v]+1;q.push(w);}}\n \
    \       for(int i=0;i<n;++i)if((a[i]&1u)!=p)result[i]=d[i];}\n    return result;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OppositeParityJumpDistance.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OppositeParityJumpDistance.hpp
layout: document
title: "\u4F4D\u7F6E\u5225\u8DF3\u8E8D\u5E45\u4ED8\u304D\u30B0\u30E9\u30D5\u3067\u7570\
  \u306A\u308B\u5024\u306E\u5076\u5947\u306E\u9802\u70B9\u307E\u3067\u306E\u6700\u77ED\
  \u8DEF"
---

## 問題

各地点iではi±a[i]へ進める。各始点について値の偶奇が逆の地点に初めて達する最少回数。

## API

`opposite_parity_jump_distance(a)`。非負の `uint32_t` 配列から開始位置ごとの最短手数を `vector<int>` で返す。範囲外に跳ぶことはできない。空列の結果は空。

## 計算量

$N$ 地点に対し時間・空間 $O(N)$。

## なぜ正しいか

法が偶数の地点をすべて終端にして辺を逆向きにたどる多始点 BFS は、偶数終端への最短距離を全頂点について求める。同じことを奇数で行い、自分と逆側の偶奇の結果だけを使う。各頂点の出辺は高々 2 本。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OppositeParityJumpDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((opposite_parity_jump_distance({1,2,1})==std::vector<int>{1,-1,1}));
}
~~~
{% endraw %}
