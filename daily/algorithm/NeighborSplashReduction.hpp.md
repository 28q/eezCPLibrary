---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_06.cpp
    title: tests/sequence_transforms/range_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSplashReduction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSplashReduction.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborSplashReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSplashReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NeighborSplashPlan{std::int64_t moves;std::vector<int>\
    \ uses;};\n// Firing an allowed center subtracts A there and B one step to either\
    \ side.\n// Each cell saturates at its OWN target (overkill is allowed).\ninline\
    \ std::optional<NeighborSplashPlan> neighbor_splash_reduction(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const int> allowed,\n        int a,int\
    \ b,std::size_t cell_budget=8'000'000){\n    if(a<=0 || b<=0 || p.size()!=q.size()\
    \ || p.size()!=allowed.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size());\n\
    \    if(!n)return NeighborSplashPlan{0,{}};\n    std::vector<std::int64_t> need(n);\n\
    \    std::int64_t maxneed=0;\n    for(int i=0;i<n;++i){\n        if(p[i]<q[i]\
    \ || (allowed[i]!=0 && allowed[i]!=1))return std::nullopt;\n        need[i]=std::int64_t(p[i])-q[i];maxneed=std::max(maxneed,need[i]);\n\
    \    }\n    if(maxneed==0)return NeighborSplashPlan{0,std::vector<int>(n)};\n\
    \    const int h=std::min(a,b);const auto upper=(maxneed+h-1)/h;\n    if(upper>=std::numeric_limits<int>::max())throw\
    \ std::length_error(\"splash count limit\");\n    const int k=int(upper),w=k+1;\n\
    \    if(std::size_t(w)>cell_budget/std::size_t(n)/std::size_t(w))throw std::length_error(\"\
    splash DP budget\");\n    const auto rows=std::size_t(w)*w;const auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<int> back(std::size_t(n)*rows,-1),suffix(w);\n    std::vector<std::int64_t>\
    \ dp(rows,inf),next(rows);\n    auto key=[&](int x,int y){return std::size_t(x)*w+y;};\n\
    \    for(int v=0;v<=(allowed[0]?k:0);++v)dp[key(0,v)]=v;\n    for(int i=0;i<n;++i){\n\
    \        std::fill(next.begin(),next.end(),inf);\n        for(int v=0;v<=(allowed[i]?k:0);++v){\n\
    \            int best=-1;\n            for(int u=k;u>=0;--u){\n              \
    \  if(dp[key(u,v)]!=inf && (best<0 || dp[key(u,v)]<dp[key(best,v)]))best=u;\n\
    \                suffix[u]=best;\n            }\n            for(int z=0;z<=((i+1<n\
    \ && allowed[i+1])?k:0);++z){\n                const auto rem=need[i]-std::int64_t(a)*v-std::int64_t(b)*z;\n\
    \                const auto required=rem<=0?0:(rem+b-1)/b;\n                if(required>k)continue;\n\
    \                const int u=suffix[std::size_t(required)];\n                if(u>=0){\n\
    \                    next[key(v,z)]=dp[key(u,v)]+z;\n                    back[std::size_t(i)*rows+key(v,z)]=u;\n\
    \                }\n            }\n        }\n        dp.swap(next);\n    }\n\
    \    int v=0;for(int x=1;x<=k;++x)if(dp[key(x,0)]<dp[key(v,0)])v=x;\n    if(dp[key(v,0)]==inf)return\
    \ std::nullopt;\n    NeighborSplashPlan result{dp[key(v,0)],std::vector<int>(n)};\n\
    \    for(int i=n-1,z=0;i>=0;--i){\n        result.uses[i]=v;const int u=back[std::size_t(i)*rows+key(v,z)];z=v;v=u;\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSplashReduction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSplashReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NeighborSplashPlan{std::int64_t moves;std::vector<int>\
    \ uses;};\n// Firing an allowed center subtracts A there and B one step to either\
    \ side.\n// Each cell saturates at its OWN target (overkill is allowed).\ninline\
    \ std::optional<NeighborSplashPlan> neighbor_splash_reduction(\n        std::span<const\
    \ int> p,std::span<const int> q,std::span<const int> allowed,\n        int a,int\
    \ b,std::size_t cell_budget=8'000'000){\n    if(a<=0 || b<=0 || p.size()!=q.size()\
    \ || p.size()!=allowed.size())return std::nullopt;\n    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size());\n\
    \    if(!n)return NeighborSplashPlan{0,{}};\n    std::vector<std::int64_t> need(n);\n\
    \    std::int64_t maxneed=0;\n    for(int i=0;i<n;++i){\n        if(p[i]<q[i]\
    \ || (allowed[i]!=0 && allowed[i]!=1))return std::nullopt;\n        need[i]=std::int64_t(p[i])-q[i];maxneed=std::max(maxneed,need[i]);\n\
    \    }\n    if(maxneed==0)return NeighborSplashPlan{0,std::vector<int>(n)};\n\
    \    const int h=std::min(a,b);const auto upper=(maxneed+h-1)/h;\n    if(upper>=std::numeric_limits<int>::max())throw\
    \ std::length_error(\"splash count limit\");\n    const int k=int(upper),w=k+1;\n\
    \    if(std::size_t(w)>cell_budget/std::size_t(n)/std::size_t(w))throw std::length_error(\"\
    splash DP budget\");\n    const auto rows=std::size_t(w)*w;const auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<int> back(std::size_t(n)*rows,-1),suffix(w);\n    std::vector<std::int64_t>\
    \ dp(rows,inf),next(rows);\n    auto key=[&](int x,int y){return std::size_t(x)*w+y;};\n\
    \    for(int v=0;v<=(allowed[0]?k:0);++v)dp[key(0,v)]=v;\n    for(int i=0;i<n;++i){\n\
    \        std::fill(next.begin(),next.end(),inf);\n        for(int v=0;v<=(allowed[i]?k:0);++v){\n\
    \            int best=-1;\n            for(int u=k;u>=0;--u){\n              \
    \  if(dp[key(u,v)]!=inf && (best<0 || dp[key(u,v)]<dp[key(best,v)]))best=u;\n\
    \                suffix[u]=best;\n            }\n            for(int z=0;z<=((i+1<n\
    \ && allowed[i+1])?k:0);++z){\n                const auto rem=need[i]-std::int64_t(a)*v-std::int64_t(b)*z;\n\
    \                const auto required=rem<=0?0:(rem+b-1)/b;\n                if(required>k)continue;\n\
    \                const int u=suffix[std::size_t(required)];\n                if(u>=0){\n\
    \                    next[key(v,z)]=dp[key(u,v)]+z;\n                    back[std::size_t(i)*rows+key(v,z)]=u;\n\
    \                }\n            }\n        }\n        dp.swap(next);\n    }\n\
    \    int v=0;for(int x=1;x<=k;++x)if(dp[key(x,0)]<dp[key(v,0)])v=x;\n    if(dp[key(v,0)]==inf)return\
    \ std::nullopt;\n    NeighborSplashPlan result{dp[key(v,0)],std::vector<int>(n)};\n\
    \    for(int i=n-1,z=0;i>=0;--i){\n        result.uses[i]=v;const int u=back[std::size_t(i)*rows+key(v,z)];z=v;v=u;\n\
    \    }\n    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborSplashReduction.hpp
  requiredBy:
  - tests/sequence_transforms/range_06.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborSplashReduction.hpp
layout: document
title: "\u4E2D\u5FC3\u3068\u4E21\u96A3\u306B\u7BC4\u56F2\u30C0\u30E1\u30FC\u30B8\u3092\
  \u4E0E\u3048\u3066\u6307\u5B9A\u5024\u307E\u3067\u4E0B\u3052\u308B"
---

許可された中心に一手を使い、中心を A、両隣を B だけ減らす。ただし各点はそれぞれの指定目標値で止まる。 最小手数と、各中心を選ぶ回数。

## API

`eez::daily::neighbor_splash_reduction(p,q,allowed,a,b,cell_budget)`

A,B は正、allowed は 0/1。飽和処理のため最適回数は任意順に実行可。不正・不能は `std::nullopt`、既定 800 万表セル・整数上限超過は `std::length_error`。

**計算量：** $O(N(K+1)^2)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSplashReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,5,2},q(3),allowed{0,1,0};
    auto a=neighbor_splash_reduction(p,q,allowed,3,1);
    assert(a && a->moves==2 && a->uses[1]==2);
}
~~~

## 成立する理由

必要減少量を $D_i=P_i-Q_i$ と置くと、中心の実行回数 x は $Bx_{i-1}+Ax_i+Bx_{i+1}\ge D_i$ を満たせばよい。各一手が担当する全位置に最低でも $\min(A,B)$ 効くので、各中心の回数を $K=\lceil\max D_i/\min(A,B)\rceil$ より大きくする必要はない。隣り合う回数 $(u,v)$ を状態とし、次の回数 z を決めると u への下限が決まる。v ごとに u の接尾最小値を取って遷移し、前駆から回数を復元する。
