---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRoadProfitTripStatus.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedRoadProfitTripStatus.hpp
  bundledCode: "#line 2 \"daily/algorithm/SignedRoadProfitTripStatus.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRoadProfitTripStatus.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SignedRoadProfitTripStatus.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nenum class SignedTripState{unreachable,finite,unbounded};\n\
    struct SignedTripProfit{SignedTripState state;std::int64_t profit;};\nstruct SignedProfitRoad{int\
    \ from,to;std::int32_t amount;};\nclass SignedRoadProfitTrips{\n    std::vector<int>\
    \ group_;std::vector<std::int64_t> value_;std::vector<unsigned char> unbounded_;\n\
    public:\n    SignedRoadProfitTrips(int n,const std::vector<SignedProfitRoad>&\
    \ roads){\n        using namespace transport_detail;check(n>=0);group_.assign(n,-1);value_.assign(n,0);unbounded_.assign(n,0);\n\
    \        std::vector<std::vector<std::pair<int,std::int64_t>>> adj(n);\n     \
    \   for(auto [a,b,c]:roads){check(a>=0 && a<n && b>=0 && b<n);adj[a].emplace_back(b,c);adj[b].emplace_back(a,-static_cast<std::int64_t>(c));}\n\
    \        for(int s=0;s<n;++s)if(group_[s]<0){group_[s]=s;std::vector<int> stack{s};\n\
    \            while(!stack.empty()){int v=stack.back();stack.pop_back();for(auto\
    \ [u,c]:adj[v]){\n                auto next=value_[v]+c;if(group_[u]<0){group_[u]=s;value_[u]=next;stack.push_back(u);}\n\
    \                else if(value_[u]!=next)unbounded_[s]=1;}}}\n    }\n    SignedTripProfit\
    \ query(int s,int t) const{\n        int n=static_cast<int>(group_.size());transport_detail::check(s>=0\
    \ && s<n && t>=0 && t<n);\n        if(group_[s]!=group_[t])return {SignedTripState::unreachable,0};\n\
    \        if(unbounded_[group_[s]])return {SignedTripState::unbounded,0};\n   \
    \     return {SignedTripState::finite,value_[t]-value_[s]};\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedRoadProfitTripStatus.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SignedRoadProfitTripStatus.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nenum class SignedTripState{unreachable,finite,unbounded};\nstruct SignedTripProfit{SignedTripState\
    \ state;std::int64_t profit;};\nstruct SignedProfitRoad{int from,to;std::int32_t\
    \ amount;};\nclass SignedRoadProfitTrips{\n    std::vector<int> group_;std::vector<std::int64_t>\
    \ value_;std::vector<unsigned char> unbounded_;\npublic:\n    SignedRoadProfitTrips(int\
    \ n,const std::vector<SignedProfitRoad>& roads){\n        using namespace transport_detail;check(n>=0);group_.assign(n,-1);value_.assign(n,0);unbounded_.assign(n,0);\n\
    \        std::vector<std::vector<std::pair<int,std::int64_t>>> adj(n);\n     \
    \   for(auto [a,b,c]:roads){check(a>=0 && a<n && b>=0 && b<n);adj[a].emplace_back(b,c);adj[b].emplace_back(a,-static_cast<std::int64_t>(c));}\n\
    \        for(int s=0;s<n;++s)if(group_[s]<0){group_[s]=s;std::vector<int> stack{s};\n\
    \            while(!stack.empty()){int v=stack.back();stack.pop_back();for(auto\
    \ [u,c]:adj[v]){\n                auto next=value_[v]+c;if(group_[u]<0){group_[u]=s;value_[u]=next;stack.push_back(u);}\n\
    \                else if(value_[u]!=next)unbounded_[s]=1;}}}\n    }\n    SignedTripProfit\
    \ query(int s,int t) const{\n        int n=static_cast<int>(group_.size());transport_detail::check(s>=0\
    \ && s<n && t>=0 && t<n);\n        if(group_[s]!=group_[t])return {SignedTripState::unreachable,0};\n\
    \        if(unbounded_[group_[s]])return {SignedTripState::unbounded,0};\n   \
    \     return {SignedTripState::finite,value_[t]-value_[s]};\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SignedRoadProfitTripStatus.hpp
  requiredBy:
  - tests/sequence_transport/batch2_20.cpp
  - tests/sequence_transport/official2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedRoadProfitTripStatus.hpp
layout: document
title: "\u9006\u65B9\u5411\u306E\u91CD\u307F\u304C\u7B26\u53F7\u53CD\u8EE2\u3059\u308B\
  \u30B0\u30E9\u30D5\u306E\u6700\u5927\u6B69\u9053\u548C\u3068\u7121\u9650\u5224\u5B9A"
---

## 問題

方向により金額の符号が反転する道路網で、辺を何度も使えるときの二駅間最大収益を、到達不能・有限値・上限なしに区別して求める。

## API

`SignedRoadProfitTrips(n, roads)` は `(from,to,amount)` の道路を受け取る。`query(s,t)` の `state` が `finite` の場合に限り `profit` が答え。自己ループや並行辺も扱う。

## 計算量

構築時間・空間 $O(N+M)$、1 問い合わせ $O(1)$。

## なぜ正しいか

成分の基準駅から各駅までの累積金額を割り当てる。全道路が割り当てと一致すれば、旅程の金額は始終点の差に望遠和で等しい。一致しない道路があれば非零の閉路があり、往復の向きを選んで正の利益を何度でも得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SignedRoadProfitTripStatus.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    SignedRoadProfitTrips t(4,{{0,1,3},{1,2,-1}});
    assert(t.query(0,2).profit==2 && t.query(0,3).state==SignedTripState::unreachable);
}
~~~
{% endraw %}
