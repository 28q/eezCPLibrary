---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_23.cpp
    title: tests/sequence_transport/batch2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_23.cpp
    title: tests/sequence_transport/official2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedSpecialStationTypeCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedSpecialStationTypeCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/LimitedSpecialStationTypeCount.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedSpecialStationTypeCount.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LimitedSpecialStationTypeCount.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\ninline std::uint32_t limited_special_station_type_count(const\
    \ std::vector<int>& p,std::uint32_t m,std::uint32_t k,int x,std::uint32_t mod){\n\
    \    using namespace transport_detail;Tree t(p);check(k>=1 && k<=m && x>=0 &&\
    \ mod>0);using B=std::array<U,3>;x=std::min(x,t.n);std::vector<std::vector<B>>\
    \ dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;auto&\
    \ a=dp[v];a.resize(x?2:1);a[0]={U(k-1)%mod,0,U(m-k)%mod};if(x)a[1][1]=1%mod;\n\
    \        for(int u:t.child[v]){const auto& b=dp[u];auto len=std::min<std::size_t>(static_cast<std::size_t>(x)+1,a.size()+b.size()-1);std::vector<B>\
    \ out(len);\n            for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size()\
    \ && i+j<len;++j)for(int left=0;left<3;++left)for(int right=0;right<3;++right){\n\
    \                if((left==1 && right!=0)||(right==1 && left!=0))continue;\n \
    \               auto& z=out[i+j][left];z=(z+a[i][left]*b[j][right])%mod;}\n  \
    \          a.swap(out);std::vector<B>().swap(dp[u]);}}\n    U ans=0;for(const\
    \ auto& row:dp[t.root])for(U z:row)ans=(ans+z)%mod;\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedSpecialStationTypeCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedSpecialStationTypeCount.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t limited_special_station_type_count(const std::vector<int>&\
    \ p,std::uint32_t m,std::uint32_t k,int x,std::uint32_t mod){\n    using namespace\
    \ transport_detail;Tree t(p);check(k>=1 && k<=m && x>=0 && mod>0);using B=std::array<U,3>;x=std::min(x,t.n);std::vector<std::vector<B>>\
    \ dp(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;auto&\
    \ a=dp[v];a.resize(x?2:1);a[0]={U(k-1)%mod,0,U(m-k)%mod};if(x)a[1][1]=1%mod;\n\
    \        for(int u:t.child[v]){const auto& b=dp[u];auto len=std::min<std::size_t>(static_cast<std::size_t>(x)+1,a.size()+b.size()-1);std::vector<B>\
    \ out(len);\n            for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size()\
    \ && i+j<len;++j)for(int left=0;left<3;++left)for(int right=0;right<3;++right){\n\
    \                if((left==1 && right!=0)||(right==1 && left!=0))continue;\n \
    \               auto& z=out[i+j][left];z=(z+a[i][left]*b[j][right])%mod;}\n  \
    \          a.swap(out);std::vector<B>().swap(dp[u]);}}\n    U ans=0;for(const\
    \ auto& row:dp[t.root])for(U z:row)ans=(ans+z)%mod;\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LimitedSpecialStationTypeCount.hpp
  requiredBy:
  - tests/sequence_transport/official2_23.cpp
  - tests/sequence_transport/batch2_23.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LimitedSpecialStationTypeCount.hpp
layout: document
title: "\u30E9\u30D9\u30EB K \u306E\u500B\u6570\u4E0A\u9650\u3068\u96A3\u63A5\u30E9\
  \u30D9\u30EB\u5236\u7D04\u4ED8\u304D\u6728\u5F69\u8272\u6570"
---

## 問題

木の各駅に 1 から M の種別を付ける。種別 K の駅は高々 X 個で、その隣の種別は全て K 未満であるときの全割当数を求める。

## API

`limited_special_station_type_count(parent,m,k,x,mod)`。種別は $1,\dots,m$、特別種別 $1\le k\le m$、利用上限 $x\ge0$、法は正の 32 bit。

## 計算量

$H=\min(X,N)$ として時間 $O(N(H+1)^2)$、空間 $O(N(H+1))$。

## なぜ正しいか

駅の種別を「$k$ 未満・$k$・$k$ 超過」の三群に集約し、部分木の特別駅数ごとに数える。親子に特別駅があれば、相手は必ず未満群。各子の許される組を畳み込み、特別駅数が上限を超える項を捨てる。根の三群・全許容個数の和が答え。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LimitedSpecialStationTypeCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(limited_special_station_type_count({-1,0},3,2,2,100)==6);
}
~~~
{% endraw %}
