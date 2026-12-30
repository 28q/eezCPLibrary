---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_39.cpp
    title: tests/sequence_transport/batch2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_39.cpp
    title: tests/sequence_transport/official2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrictlyPositiveEnergyItinerary.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/StrictlyPositiveEnergyItinerary.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct StrictlyPositiveEnergyItinerary\
    \ {\n    static bool can(const std::vector<std::int32_t>& gain,const std::vector<std::pair<int,int>>&\
    \ arcs,int s,int t,std::uint32_t initial) {\n        using namespace transport_detail;int\
    \ n=size(gain.size());check(s>=0&&s<n&&t>=0&&t<n&&initial>0);std::vector<std::vector<int>>rev(n);for(auto[u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);rev[v].push_back(u);}\n\
    \        std::vector<bool>to(n);std::vector<int>q{t};to[t]=true;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:rev[q[i]])if(!to[u]){to[u]=true;q.push_back(u);}\n\
    \        std::vector<std::int64_t>d(n);d[s]=initial;for(int k=0;k<n;++k){if(d[t])return\
    \ true;auto nxt=d;bool changed=false;\n            for(auto [u,v]:arcs)if(to[v]&&d[u]>0){auto\
    \ w=d[u]+gain[v];if(w>nxt[v]){nxt[v]=w;changed=true;}}\n            if(!changed)return\
    \ false;\n            if(k==n-1)return true;\n            d.swap(nxt);}\n    \
    \    return false;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlyPositiveEnergyItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct StrictlyPositiveEnergyItinerary {\n    static bool can(const std::vector<std::int32_t>&\
    \ gain,const std::vector<std::pair<int,int>>& arcs,int s,int t,std::uint32_t initial)\
    \ {\n        using namespace transport_detail;int n=size(gain.size());check(s>=0&&s<n&&t>=0&&t<n&&initial>0);std::vector<std::vector<int>>rev(n);for(auto[u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);rev[v].push_back(u);}\n\
    \        std::vector<bool>to(n);std::vector<int>q{t};to[t]=true;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:rev[q[i]])if(!to[u]){to[u]=true;q.push_back(u);}\n\
    \        std::vector<std::int64_t>d(n);d[s]=initial;for(int k=0;k<n;++k){if(d[t])return\
    \ true;auto nxt=d;bool changed=false;\n            for(auto [u,v]:arcs)if(to[v]&&d[u]>0){auto\
    \ w=d[u]+gain[v];if(w>nxt[v]){nxt[v]=w;changed=true;}}\n            if(!changed)return\
    \ false;\n            if(k==n-1)return true;\n            d.swap(nxt);}\n    \
    \    return false;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/StrictlyPositiveEnergyItinerary.hpp
  requiredBy:
  - tests/sequence_transport/batch2_39.cpp
  - tests/sequence_transport/official2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictlyPositiveEnergyItinerary.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u3067\u7D2F\u7A4D\u9802\u70B9\u91CD\u307F\u3092\
  \u5E38\u306B\u6B63\u306B\u4FDD\u3064\u5230\u9054\u6027"
---

## 問題

有向網に駅到着時のエネルギー増減がある。所定の初期エネルギーから出発し、途中で一度も 0 以下にならず終点に至れるかを判定する。

## API

`StrictlyPositiveEnergyItinerary::can(gain,arcs,s,t,initial)`。`gain` は駅到着時に加える `int32_t`。開始時は `gain[s]` を適用せず、再訪時には適用する。初期量は正の `uint32_t`。

## 計算量

時間 $O(N(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

通過辺数ごとに各駅の正の最大残量を求め、0 以下になる遷移は捨てる。$N-1$ 辺までに終点へ届かなければ、さらに一段で改善できた駅は実行可能な増益閉路の下流である。その駅から終点へ道があれば、閉路で十分に貯めてから向かえる。逆に増益閉路がなければ不要な繰返しを外せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StrictlyPositiveEnergyItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> w{0,2,-100};
    std::vector<std::pair<int,int>> e{{0,1},{1,1},{1,2}};
    assert(StrictlyPositiveEnergyItinerary::can(w,e,0,2,1));
}
~~~
{% endraw %}
