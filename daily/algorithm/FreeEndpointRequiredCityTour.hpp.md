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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FreeEndpointRequiredCityTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeEndpointRequiredCityTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/FreeEndpointRequiredCityTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FreeEndpointRequiredCityTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FreeEndpointRequiredCityTour.hpp\"\
    \n#include <bit>\n#include <queue>\n#include <optional>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::optional<std::pair<std::int64_t,std::vector<int>>>\
    \ required_city_tour(int n,std::span<const std::pair<int,int>>roads,std::span<const\
    \ int>required){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    std::vector<int>r;std::vector<bool>seen(n);for(int u:required){check(u>=0&&u<n);if(!seen[u]){seen[u]=true;r.push_back(u);}}\n\
    \    using A=std::pair<std::int64_t,std::vector<int>>;int k=size(r.size());if(!k)return\
    \ A{};if(k>20)throw std::length_error(\"required-city tour supports 20 terminals\"\
    );\n    std::vector<std::vector<int>>ds(k,std::vector<int>(k));for(int i=0;i<k;++i){std::vector<int>d(n,-1);std::queue<int>q;q.push(r[i]);d[r[i]]=0;\n\
    \        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}\n\
    \        for(int j=0;j<k;++j){if(d[r[j]]<0)return {};ds[i][j]=d[r[j]];}}\n   \
    \ unsigned all=(1u<<k)-1;constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>dp((std::size_t(all)+1)*k,hi);\n\
    \    auto at=[&](unsigned m,int i)->std::int64_t&{return dp[std::size_t(m)*k+i];};\n\
    \    for(int i=0;i<k;++i)at(1u<<i,i)=0;\n    for(unsigned m=1;m<=all;++m)for(unsigned\
    \ p=m;p;p&=p-1){int i=std::countr_zero(p);if(at(m,i)==hi)continue;\n        for(unsigned\
    \ v=all^m;v;v&=v-1){int j=std::countr_zero(v);auto&x=at(m|(1u<<j),j);x=std::min(x,at(m,i)+ds[i][j]);}}\n\
    \    int last=0;for(int i=1;i<k;++i)if(at(all,i)<at(all,last))last=i;\n    A ans{at(all,last),{}};unsigned\
    \ m=all;while(m){ans.second.push_back(r[last]);auto cost=at(m,last);m^=1u<<last;\n\
    \        for(unsigned b=m;b;b&=b-1){int j=std::countr_zero(b);if(at(m,j)+ds[j][last]==cost){last=j;break;}}}\n\
    \    std::reverse(ans.second.begin(),ans.second.end());return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeEndpointRequiredCityTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FreeEndpointRequiredCityTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <queue>\n#include\
    \ <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::int64_t,std::vector<int>>>\
    \ required_city_tour(int n,std::span<const std::pair<int,int>>roads,std::span<const\
    \ int>required){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);for(auto\
    \ [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    std::vector<int>r;std::vector<bool>seen(n);for(int u:required){check(u>=0&&u<n);if(!seen[u]){seen[u]=true;r.push_back(u);}}\n\
    \    using A=std::pair<std::int64_t,std::vector<int>>;int k=size(r.size());if(!k)return\
    \ A{};if(k>20)throw std::length_error(\"required-city tour supports 20 terminals\"\
    );\n    std::vector<std::vector<int>>ds(k,std::vector<int>(k));for(int i=0;i<k;++i){std::vector<int>d(n,-1);std::queue<int>q;q.push(r[i]);d[r[i]]=0;\n\
    \        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}\n\
    \        for(int j=0;j<k;++j){if(d[r[j]]<0)return {};ds[i][j]=d[r[j]];}}\n   \
    \ unsigned all=(1u<<k)-1;constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>dp((std::size_t(all)+1)*k,hi);\n\
    \    auto at=[&](unsigned m,int i)->std::int64_t&{return dp[std::size_t(m)*k+i];};\n\
    \    for(int i=0;i<k;++i)at(1u<<i,i)=0;\n    for(unsigned m=1;m<=all;++m)for(unsigned\
    \ p=m;p;p&=p-1){int i=std::countr_zero(p);if(at(m,i)==hi)continue;\n        for(unsigned\
    \ v=all^m;v;v&=v-1){int j=std::countr_zero(v);auto&x=at(m|(1u<<j),j);x=std::min(x,at(m,i)+ds[i][j]);}}\n\
    \    int last=0;for(int i=1;i<k;++i)if(at(all,i)<at(all,last))last=i;\n    A ans{at(all,last),{}};unsigned\
    \ m=all;while(m){ans.second.push_back(r[last]);auto cost=at(m,last);m^=1u<<last;\n\
    \        for(unsigned b=m;b;b&=b-1){int j=std::countr_zero(b);if(at(m,j)+ds[j][last]==cost){last=j;break;}}}\n\
    \    std::reverse(ans.second.begin(),ans.second.end());return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FreeEndpointRequiredCityTour.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FreeEndpointRequiredCityTour.hpp
layout: document
title: "\u59CB\u7D42\u70B9\u3092\u81EA\u7531\u306B\u9078\u3073\u6307\u5B9A\u90FD\u5E02\
  \u3092\u3059\u3079\u3066\u901A\u308B\u6700\u77ED\u306E\u8A2A\u554F\u5217"
---

## 問題

無向網で必須都市をすべて一度以上通過する最短歩道の長さと必須都市の訪問順を返す。

## API

`required_city_tour(n,roads,required)` は `(距離,指定都市の訪問を組み立てる順)`。順の連続要素は最短路でつなぐ。途中で後の指定都市を先に通ることもある。空集合なら距離 0、到達不能は `nullopt`。重複除去後の必須数は最大 20。

## 計算量

指定数 $K$ に対し時間 $O(K(N+M)+2^K K^2)$、空間 $O(N+M+2^K K)$。

## なぜ正しいか

必須都市間の最短距離を BFS で算出する。どんな訪問歩道も必須都市を初めて訪れた順序の区間を最短路に短縮でき、逆に任意順序を最短路で結べば条件を満たす。訪問済み集合・最後の指定都市の DP を全始点 0 で開始する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FreeEndpointRequiredCityTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>e{{0,1},{1,2},{1,3}};std::vector<int>k{0,2,3};
    assert(required_city_tour(4,e,k)->first==4);
}
~~~
{% endraw %}
