---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingStopsWithTurnEnergy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingStopsWithTurnEnergy.hpp
  bundledCode: "#line 2 \"daily/algorithm/DescendingStopsWithTurnEnergy.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingStopsWithTurnEnergy.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DescendingStopsWithTurnEnergy.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct DescendingStopsWithTurnEnergy\
    \ {\n    struct Stop{std::uint32_t x,y,gain;};\n    static std::int64_t maximum(std::vector<Stop>\
    \ p,std::uint32_t turn_cost) {\n        using namespace transport_detail;using\
    \ I=std::int64_t;int n=size(p.size());if(!n)return 0;std::vector<std::uint32_t>xs;for(auto\
    \ z:p)xs.push_back(z.x);\n        std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());int\
    \ c=size(xs.size());\n        std::sort(p.begin(),p.end(),[](Stop a,Stop b){return\
    \ a.y!=b.y?a.y>b.y:a.x<b.x;});\n        constexpr I neg=std::numeric_limits<I>::min()/2;std::vector<I>r(std::size_t(c)+1,neg),l=r,rv(n),lv(n);std::vector<int>ix(n);\n\
    \        for(int i=0;i<n;++i)ix[i]=int(std::lower_bound(xs.begin(),xs.end(),p[i].x)-xs.begin())+1;\n\
    \        auto query=[&](const auto& tree,int k){I v=neg;for(;k;k-=k&-k)v=std::max(v,tree[k]);return\
    \ v;};\n        auto put=[&](auto& tree,int k,I v){for(std::size_t j=static_cast<unsigned>(k);j<tree.size();j+=j&-j)tree[j]=std::max(tree[j],v);};\n\
    \        I hiR=0,hiL=-I(turn_cost),fee=turn_cost;for(int a=0;a<n;){int b=a+1;while(b<n&&p[b].y==p[a].y)++b;\n\
    \            I v=std::max({I{0},hiL-fee,hiR-2*fee});for(int j=a;j<b;++j){v=std::max(v,query(r,ix[j]))+p[j].gain;rv[j]=v;}\n\
    \            v=std::max(hiR-fee,hiL-2*fee);for(int j=b;j-- >a;){v=std::max(v,query(l,c-ix[j]+1))+p[j].gain;lv[j]=v;}\n\
    \            for(int j=a;j<b;++j){put(r,ix[j],rv[j]);put(l,c-ix[j]+1,lv[j]);hiR=std::max(hiR,rv[j]);hiL=std::max(hiL,lv[j]);}a=b;}\n\
    \        return std::max(hiR,hiL);\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingStopsWithTurnEnergy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingStopsWithTurnEnergy.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n\nnamespace eez::daily\
    \ {\nstruct DescendingStopsWithTurnEnergy {\n    struct Stop{std::uint32_t x,y,gain;};\n\
    \    static std::int64_t maximum(std::vector<Stop> p,std::uint32_t turn_cost)\
    \ {\n        using namespace transport_detail;using I=std::int64_t;int n=size(p.size());if(!n)return\
    \ 0;std::vector<std::uint32_t>xs;for(auto z:p)xs.push_back(z.x);\n        std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());int\
    \ c=size(xs.size());\n        std::sort(p.begin(),p.end(),[](Stop a,Stop b){return\
    \ a.y!=b.y?a.y>b.y:a.x<b.x;});\n        constexpr I neg=std::numeric_limits<I>::min()/2;std::vector<I>r(std::size_t(c)+1,neg),l=r,rv(n),lv(n);std::vector<int>ix(n);\n\
    \        for(int i=0;i<n;++i)ix[i]=int(std::lower_bound(xs.begin(),xs.end(),p[i].x)-xs.begin())+1;\n\
    \        auto query=[&](const auto& tree,int k){I v=neg;for(;k;k-=k&-k)v=std::max(v,tree[k]);return\
    \ v;};\n        auto put=[&](auto& tree,int k,I v){for(std::size_t j=static_cast<unsigned>(k);j<tree.size();j+=j&-j)tree[j]=std::max(tree[j],v);};\n\
    \        I hiR=0,hiL=-I(turn_cost),fee=turn_cost;for(int a=0;a<n;){int b=a+1;while(b<n&&p[b].y==p[a].y)++b;\n\
    \            I v=std::max({I{0},hiL-fee,hiR-2*fee});for(int j=a;j<b;++j){v=std::max(v,query(r,ix[j]))+p[j].gain;rv[j]=v;}\n\
    \            v=std::max(hiR-fee,hiL-2*fee);for(int j=b;j-- >a;){v=std::max(v,query(l,c-ix[j]+1))+p[j].gain;lv[j]=v;}\n\
    \            for(int j=a;j<b;++j){put(r,ix[j],rv[j]);put(l,c-ix[j]+1,lv[j]);hiR=std::max(hiR,rv[j]);hiL=std::max(hiL,lv[j]);}a=b;}\n\
    \        return std::max(hiR,hiL);\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DescendingStopsWithTurnEnergy.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DescendingStopsWithTurnEnergy.hpp
layout: document
title: "\u4E0B\u5411\u304D\u5358\u8ABF\u79FB\u52D5\u3068\u6C34\u5E73\u79FB\u52D5\u65B9\
  \u5411\u53CD\u8EE2\u8CBB\u7528\u4ED8\u304D\u6700\u5927\u91CD\u307F\u7D4C\u8DEF"
---

## 問題

疎な平面上の報酬地点と向き替え費用が与えられる。上昇はできず、水平移動は現在の向きのみ。右向きで左上から出発し、各報酬を一度だけ得る行程の最大純益を求める。

## API

`DescendingStopsWithTurnEnergy::maximum(stops,turn_cost)` は `int64_t`。`Stop{x,y,gain}` の座標と報酬、旋回費用は `uint32_t`。開始は $x=0$、すべての点より上、右向き。途中の純益が負でも移動を続けられる。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

同高度で逆向きへの折返しが必要なら、無料の横移動を端まで延長してから反転できる。このため各高度の得点は左右どちらか一方の掃引で回収し、旋回は高度間にまとめられる。上の点から同じ向きで到達できる最高得点は、横座標の前方・後方最大値で得る。行の二方向を独立に処理してから次の高度へ反映する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DescendingStopsWithTurnEnergy.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using B=DescendingStopsWithTurnEnergy;
    std::vector<B::Stop> p{{1,2,5},{3,2,5},{1,1,8}};
    assert(B::maximum(p,3)==15);
}
~~~
{% endraw %}
