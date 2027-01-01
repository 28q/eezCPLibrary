---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstVisitWeightedTreeService.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstVisitWeightedTreeService.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstVisitWeightedTreeService.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FirstVisitWeightedTreeService.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FirstVisitWeightedTreeService.hpp\"\
    \n\nnamespace eez::daily {\nstruct FirstVisitWeightedTreeService {\n    using\
    \ U=std::uint64_t;struct Result{U time,cost;};\n    static Result minimum(std::span<const\
    \ int> p,std::span<const std::uint32_t> rate,bool return_to_root){\n        using\
    \ namespace transport_detail;Tree t(p);check(p.size()==rate.size()&&t.n<=200000);for(auto\
    \ x:rate)check(x<=100000000);\n        std::vector<U> weight(rate.begin(),rate.end()),size(t.n,1),closed(t.n),open(t.n);std::vector<int>\
    \ height(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;auto& children=t.child[v];\n            std::sort(children.begin(),children.end(),[&](int\
    \ a,int b){U left=size[a]*weight[b],right=size[b]*weight[a];return left!=right?left<right:a<b;});\n\
    \            U time=0;for(int c:children){closed[v]+=closed[c]+(time+1)*weight[c];time+=2*size[c];size[v]+=size[c];weight[v]+=weight[c];height[v]=std::max(height[v],height[c]+1);}\n\
    \            if(children.empty())continue;\n            U tail_time=0,tail_weight=0;open[v]=std::numeric_limits<U>::max();\n\
    \            for(auto jt=children.rbegin();jt!=children.rend();++jt){int c=*jt;if(height[c]+1==height[v]){\n\
    \                    U cost=closed[v]-closed[c]-(2*size[c])*tail_weight+tail_time*weight[c]+open[c];open[v]=std::min(open[v],cost);}\n\
    \                tail_time+=2*size[c];tail_weight+=weight[c];}}\n        int r=t.root;return\
    \ {2*(size[r]-1)-(return_to_root?0:height[r]),return_to_root?closed[r]:open[r]};\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstVisitWeightedTreeService.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstVisitWeightedTreeService.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct FirstVisitWeightedTreeService\
    \ {\n    using U=std::uint64_t;struct Result{U time,cost;};\n    static Result\
    \ minimum(std::span<const int> p,std::span<const std::uint32_t> rate,bool return_to_root){\n\
    \        using namespace transport_detail;Tree t(p);check(p.size()==rate.size()&&t.n<=200000);for(auto\
    \ x:rate)check(x<=100000000);\n        std::vector<U> weight(rate.begin(),rate.end()),size(t.n,1),closed(t.n),open(t.n);std::vector<int>\
    \ height(t.n);\n        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;auto& children=t.child[v];\n            std::sort(children.begin(),children.end(),[&](int\
    \ a,int b){U left=size[a]*weight[b],right=size[b]*weight[a];return left!=right?left<right:a<b;});\n\
    \            U time=0;for(int c:children){closed[v]+=closed[c]+(time+1)*weight[c];time+=2*size[c];size[v]+=size[c];weight[v]+=weight[c];height[v]=std::max(height[v],height[c]+1);}\n\
    \            if(children.empty())continue;\n            U tail_time=0,tail_weight=0;open[v]=std::numeric_limits<U>::max();\n\
    \            for(auto jt=children.rbegin();jt!=children.rend();++jt){int c=*jt;if(height[c]+1==height[v]){\n\
    \                    U cost=closed[v]-closed[c]-(2*size[c])*tail_weight+tail_time*weight[c]+open[c];open[v]=std::min(open[v],cost);}\n\
    \                tail_time+=2*size[c];tail_weight+=weight[c];}}\n        int r=t.root;return\
    \ {2*(size[r]-1)-(return_to_root?0:height[r]),return_to_root?closed[r]:open[r]};\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FirstVisitWeightedTreeService.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstVisitWeightedTreeService.hpp
layout: document
title: "\u6728\u306E\u6700\u77ED\u5168\u57DF\u5DE1\u56DE\u306B\u304A\u3051\u308B\u521D\
  \u56DE\u8A2A\u554F\u6642\u523B\u306E\u91CD\u307F\u4ED8\u304D\u548C\u6700\u5C0F\u5316"
---

## 問題

各駅に増加率が付いた木が与えられる。根から全駅を訪れる時間を最小化し、その中で各頂点の初回到着時刻と増加率の積の和を最小化する。根への帰着を要求するか選択できる。

## API

`minimum(parent,rate,return_to_root)`。各辺は一時間、各頂点の初訪時刻×増加率が費用。$N\le 2\times10^5$、各増加率は $10^8$ 以下とし全中間値を `uint64_t` に収める。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

最短の帰着巡回では各子部分木を途中で抜けず、一回ずつ往復する。子の処理時間 $l$ と部分木の増加率和 $w$ に対し、隣接交換すると $l_a w_b\le l_b w_a$ の順が有利。終点自由なら最深の子一つだけを最後に片道で処理する必要がある。他の子は同じ比較順のままで、その子を末尾に移す費用差は後続の時間和・重み和から求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstVisitWeightedTreeService.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};std::vector<std::uint32_t> w{0,5,1};
    auto r=FirstVisitWeightedTreeService::minimum(p,w,false);assert(r.time==3 && r.cost==8);
}
~~~
{% endraw %}
