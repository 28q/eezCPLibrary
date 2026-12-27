---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSuccessorStationLabelings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSuccessorStationLabelings.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotoneSuccessorStationLabelings.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSuccessorStationLabelings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MonotoneSuccessorStationLabelings.hpp\"\
    \n\nnamespace eez::daily {\nstruct MonotoneSuccessorStationLabelings {\n    static\
    \ std::uint32_t count(std::span<const int> next,int levels,std::uint32_t mod=998244353){\n\
    \        using namespace transport_detail;int n=size(next.size());check(levels>=0&&mod>0);std::vector<int>d(n),q;for(int\
    \ u:next){check(0<=u&&u<n);++d[u];}\n        if(!n||!levels)return n?0:1%mod;\n\
    \        std::vector<std::vector<std::uint32_t>> ways(n,std::vector<std::uint32_t>(levels,1%mod));\n\
    \        for(int u=0;u<n;++u)if(!d[u])q.push_back(u);\n        for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i],v=next[u];U sum=0;for(int j=0;j<levels;++j){\n\
    \                sum=(sum+ways[u][j])%mod;ways[v][j]=static_cast<std::uint32_t>(U(ways[v][j])*sum%mod);}\n\
    \            if(!--d[v])q.push_back(v);}\n        U ans=1%mod;for(int u=0;u<n;++u)if(d[u]){std::vector<std::uint32_t>\
    \ product(levels,1%mod);int v=u;do{\n                for(int j=0;j<levels;++j)product[j]=static_cast<std::uint32_t>(U(product[j])*ways[v][j]%mod);\n\
    \                d[v]=0;v=next[v];}while(v!=u);U sum=0;for(auto x:product)sum=(sum+x)%mod;ans=ans*sum%mod;}\n\
    \        return static_cast<std::uint32_t>(ans);\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSuccessorStationLabelings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSuccessorStationLabelings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct MonotoneSuccessorStationLabelings\
    \ {\n    static std::uint32_t count(std::span<const int> next,int levels,std::uint32_t\
    \ mod=998244353){\n        using namespace transport_detail;int n=size(next.size());check(levels>=0&&mod>0);std::vector<int>d(n),q;for(int\
    \ u:next){check(0<=u&&u<n);++d[u];}\n        if(!n||!levels)return n?0:1%mod;\n\
    \        std::vector<std::vector<std::uint32_t>> ways(n,std::vector<std::uint32_t>(levels,1%mod));\n\
    \        for(int u=0;u<n;++u)if(!d[u])q.push_back(u);\n        for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i],v=next[u];U sum=0;for(int j=0;j<levels;++j){\n\
    \                sum=(sum+ways[u][j])%mod;ways[v][j]=static_cast<std::uint32_t>(U(ways[v][j])*sum%mod);}\n\
    \            if(!--d[v])q.push_back(v);}\n        U ans=1%mod;for(int u=0;u<n;++u)if(d[u]){std::vector<std::uint32_t>\
    \ product(levels,1%mod);int v=u;do{\n                for(int j=0;j<levels;++j)product[j]=static_cast<std::uint32_t>(U(product[j])*ways[v][j]%mod);\n\
    \                d[v]=0;v=next[v];}while(v!=u);U sum=0;for(auto x:product)sum=(sum+x)%mod;ans=ans*sum%mod;}\n\
    \        return static_cast<std::uint32_t>(ans);\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MonotoneSuccessorStationLabelings.hpp
  requiredBy:
  - tests/sequence_transport/official2_29.cpp
  - tests/sequence_transport/batch2_29.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneSuccessorStationLabelings.hpp
layout: document
title: "\u5F8C\u7D99\u99C5\u3067\u5024\u3092\u4E0B\u3052\u306A\u3044\u5168\u99C5\u3078\
  \u306E\u6BB5\u968E\u5272\u5F53\u6570"
---

## 問題

各駅の後継駅と段階数 M がある。各駅の段階が後継駅の段階以下となるよう 1 から M を割り振る方法の個数を求める。

## API

`MonotoneSuccessorStationLabelings::count(next, levels, mod)`。各駅の後継は 0 始まり、自己参照可。各ラベルは 1 以上 `levels` 以下。正の32 bit法。空グラフには空の割当一通り。

## 計算量

$N$ 駅、$M$ 段階で時間・空間 $O(NM)$（0 段階は $O(N)$ 時間）。

## なぜ正しいか

一周すると不等号が元に戻るので、同じ閉路内の値は等しい。木の節点では、上限 $j$ のときに子に許される割当数を累積和で集計し、独立した子の分を積にする。最後に閉路全駅に同じ値 $j$ を置いて掛け合わせ、$j$ で足す。弱成分同士は独立。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneSuccessorStationLabelings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(MonotoneSuccessorStationLabelings::count(std::vector<int>{1,0,0},3)==6);
}
~~~
{% endraw %}
