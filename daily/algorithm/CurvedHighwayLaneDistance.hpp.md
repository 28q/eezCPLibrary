---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CurvedHighwayLaneDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CurvedHighwayLaneDistance.hpp
  bundledCode: "#line 2 \"daily/algorithm/CurvedHighwayLaneDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CurvedHighwayLaneDistance.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CurvedHighwayLaneDistance.hpp\"\
    \n#include <deque>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct CurvedHighwayLaneDistance {\n    struct Curve{int stretch,slope;};\n\
    \    static std::optional<std::int64_t> minimum(int m,const std::vector<int>&\
    \ length,const std::vector<Curve>& curve,\n                                  \
    \             int k,int r,int first,int last){\n        using transport_detail::check;using\
    \ I=std::int64_t;const I inf=std::numeric_limits<I>::max()/4;\n        int n=transport_detail::size(length.size());check(n>0&&n<=100000&&m>0&&m<=100000&&first>=0&&first<m&&last>=0&&last<m);\n\
    \        check(curve.size()+1==length.size()&&k>0&&k<=1000000&&r>=0&&r<=1000000);\n\
    \        std::vector<I> dp(m,inf),next(m);dp[first]=0;\n        for(int h=0;h<n;++h){int\
    \ len=length[h];check(len>=0&&len<=1000000);int reach=std::min(len/k,m-1);\n \
    \           std::fill(next.begin(),next.end(),inf);\n            for(int sign:{1,-1}){std::deque<std::pair<int,I>>\
    \ q;\n                for(int i=0;i<m;++i){int v=sign==1?i:m-1-i;while(!q.empty()&&q.front().first<i-reach)q.pop_front();\n\
    \                    if(dp[v]!=inf){I x=dp[v]-I(r)*i;while(!q.empty()&&q.back().second>=x)q.pop_back();q.emplace_back(i,x);}\n\
    \                    if(!q.empty())next[v]=std::min(next[v],q.front().second+I(r)*i+len);\n\
    \                }}\n            if(h+1<n){auto [s,c]=curve[h];check(s>=-1000000&&s<=1000000&&c>=-1000000&&c<=1000000);\n\
    \                for(int v=0;v<m;++v){I price=s+I(c)*(v+1);check(price>=0);if(next[v]!=inf)next[v]+=price;}}\n\
    \            dp.swap(next);\n        }\n        if(dp[last]==inf)return std::nullopt;\n\
    \        return dp[last];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CurvedHighwayLaneDistance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CurvedHighwayLaneDistance.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct CurvedHighwayLaneDistance\
    \ {\n    struct Curve{int stretch,slope;};\n    static std::optional<std::int64_t>\
    \ minimum(int m,const std::vector<int>& length,const std::vector<Curve>& curve,\n\
    \                                               int k,int r,int first,int last){\n\
    \        using transport_detail::check;using I=std::int64_t;const I inf=std::numeric_limits<I>::max()/4;\n\
    \        int n=transport_detail::size(length.size());check(n>0&&n<=100000&&m>0&&m<=100000&&first>=0&&first<m&&last>=0&&last<m);\n\
    \        check(curve.size()+1==length.size()&&k>0&&k<=1000000&&r>=0&&r<=1000000);\n\
    \        std::vector<I> dp(m,inf),next(m);dp[first]=0;\n        for(int h=0;h<n;++h){int\
    \ len=length[h];check(len>=0&&len<=1000000);int reach=std::min(len/k,m-1);\n \
    \           std::fill(next.begin(),next.end(),inf);\n            for(int sign:{1,-1}){std::deque<std::pair<int,I>>\
    \ q;\n                for(int i=0;i<m;++i){int v=sign==1?i:m-1-i;while(!q.empty()&&q.front().first<i-reach)q.pop_front();\n\
    \                    if(dp[v]!=inf){I x=dp[v]-I(r)*i;while(!q.empty()&&q.back().second>=x)q.pop_back();q.emplace_back(i,x);}\n\
    \                    if(!q.empty())next[v]=std::min(next[v],q.front().second+I(r)*i+len);\n\
    \                }}\n            if(h+1<n){auto [s,c]=curve[h];check(s>=-1000000&&s<=1000000&&c>=-1000000&&c<=1000000);\n\
    \                for(int v=0;v<m;++v){I price=s+I(c)*(v+1);check(price>=0);if(next[v]!=inf)next[v]+=price;}}\n\
    \            dp.swap(next);\n        }\n        if(dp[last]==inf)return std::nullopt;\n\
    \        return dp[last];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CurvedHighwayLaneDistance.hpp
  requiredBy:
  - tests/sequence_transport/official2_42.cpp
  - tests/sequence_transport/batch2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CurvedHighwayLaneDistance.hpp
layout: document
title: "\u30AB\u30FC\u30D6\u306E\u5185\u5916\u5DEE\u3068\u76F4\u7DDA\u306E\u4F59\u88D5\
  \u3092\u8003\u3048\u305F\u6700\u77ED\u8D70\u884C\u8DDD\u96E2"
---

## 問題

直線とカーブを交互に走る多車線道路で、車線変更に必要な直進距離と追加距離が与えられる。両端の指定車線をつなぐ最短走行距離を求める。

## API

`minimum(m,length,curve,k,r,first,last)`。車線番号は 0 始まり、曲線長は `stretch+slope*(lane+1)`。直線で隣車線へ移るには $k$ だけ進み追加 $r$ を払う。曲線長は非負。$N,M\le10^5$、各係数の絶対値は $10^6$ 以下。到達不能は `nullopt`。

## 計算量

時間 $O(NM)$、補助空間 $O(M)$。

## なぜ正しいか

直線長 $l$ における車線差は $\lfloor l/k\rfloor$ 以内、費用は $l+r|i-j|$。前の位置 $j$ が左にある場合は $dp[j]-rj$、右なら $dp[j]+rj$ の区間最小を用いる。単調キューで両向きに一走査し、その先にあるカーブの車線別費用を加える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CurvedHighwayLaneDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using H=CurvedHighwayLaneDistance;
    assert(H::minimum(3,{10,10},{{9,-2}},5,1,0,0)==27);
}
~~~
{% endraw %}
