---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EvenBoundaryStationMarkings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenBoundaryStationMarkings.hpp
  bundledCode: "#line 2 \"daily/algorithm/EvenBoundaryStationMarkings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenBoundaryStationMarkings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EvenBoundaryStationMarkings.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::uint32_t even_boundary_station_markings(int\
    \ n,const std::vector<std::pair<int,int>>& roads,int k){\n    using namespace\
    \ transport_detail;constexpr U mod=998244353;check(n>=0 && U(n)<mod && k>=0 &&\
    \ k<=n);std::vector<int> parity(n);\n    for(auto [a,b]:roads){check(a>=0 && a<n\
    \ && b>=0 && b<n);parity[a]^=1;parity[b]^=1;}\n    int odd=0;for(int x:parity)odd+=x;\n\
    \    std::vector<U> f(n+1,1),inv(n+1,1);for(int i=1;i<=n;++i)f[i]=f[i-1]*i%mod;\n\
    \    U x=f[n];for(U e=mod-2;e;e/=2){if(e%2)inv[n]=inv[n]*x%mod;x=x*x%mod;}\n \
    \   for(int i=n;i>0;--i)inv[i-1]=inv[i]*i%mod;\n    auto choose=[&](int a,int\
    \ b)->U{if(b<0 || b>a)return 0;return f[a]*inv[b]%mod*inv[a-b]%mod;};U ans=0;\n\
    \    for(int i=0;i<=std::min(k,odd);i+=2)ans=(ans+choose(odd,i)*choose(n-odd,k-i))%mod;\n\
    \    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenBoundaryStationMarkings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EvenBoundaryStationMarkings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t even_boundary_station_markings(int n,const std::vector<std::pair<int,int>>&\
    \ roads,int k){\n    using namespace transport_detail;constexpr U mod=998244353;check(n>=0\
    \ && U(n)<mod && k>=0 && k<=n);std::vector<int> parity(n);\n    for(auto [a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);parity[a]^=1;parity[b]^=1;}\n    int odd=0;for(int x:parity)odd+=x;\n\
    \    std::vector<U> f(n+1,1),inv(n+1,1);for(int i=1;i<=n;++i)f[i]=f[i-1]*i%mod;\n\
    \    U x=f[n];for(U e=mod-2;e;e/=2){if(e%2)inv[n]=inv[n]*x%mod;x=x*x%mod;}\n \
    \   for(int i=n;i>0;--i)inv[i-1]=inv[i]*i%mod;\n    auto choose=[&](int a,int\
    \ b)->U{if(b<0 || b>a)return 0;return f[a]*inv[b]%mod*inv[a-b]%mod;};U ans=0;\n\
    \    for(int i=0;i<=std::min(k,odd);i+=2)ans=(ans+choose(odd,i)*choose(n-odd,k-i))%mod;\n\
    \    return static_cast<std::uint32_t>(ans);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EvenBoundaryStationMarkings.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EvenBoundaryStationMarkings.hpp
layout: document
title: "\u7570\u8272\u3092\u7D50\u3076\u9053\u8DEF\u304C\u5076\u6570\u306B\u306A\u308B\
  \u99C5\u306E\u8272\u5206\u3051\u6570"
---

## 問題

無向道路網で赤駅をちょうど K 個選ぶ。異なる色の駅を結ぶ道路が偶数本になる色分けを数える。

## API

`even_boundary_station_markings(n, roads, k)`。$0\le K\le N<998244353$。平行辺は区別し、自己ループは境界に寄与しない。

## 計算量

時間・空間ともに $O(N+M)$（法を固定）。

## なぜ正しいか

赤頂点の次数和は赤同士の辺を二回、赤青の辺を一回数える。したがって境界本数が偶数なのは、赤く選んだ奇次数頂点が偶数個のとき。奇次数群・偶次数群から選ぶ組合せ数を足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EvenBoundaryStationMarkings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(even_boundary_station_markings(3,{{0,1},{1,2}},1)==1);
}
~~~
{% endraw %}
