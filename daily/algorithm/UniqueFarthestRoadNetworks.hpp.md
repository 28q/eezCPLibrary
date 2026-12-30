---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFarthestRoadNetworks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueFarthestRoadNetworks.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniqueFarthestRoadNetworks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFarthestRoadNetworks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniqueFarthestRoadNetworks.hpp\"\
    \n\nnamespace eez::daily {\nstruct UniqueFarthestRoadNetworks {\n    static int\
    \ count(int n,int mod){\n        using I=std::int64_t;transport_detail::check(n>=2&&mod>0);const\
    \ std::size_t len=std::size_t(n)+1;\n        std::vector<std::vector<int>> choose(len,std::vector<int>(len)),joins=choose,dp=choose;\n\
    \        std::vector<int> p2(len),inside(len);choose[0][0]=inside[0]=p2[0]=1%mod;\n\
    \        for(int i=1;i<n;++i){p2[i]=int(2LL*p2[i-1]%mod);inside[i]=int(I(inside[i-1])*p2[i-1]%mod);\n\
    \            choose[i][0]=choose[i][i]=1%mod;for(int j=1;j<i;++j)choose[i][j]=int((I(choose[i-1][j])+choose[i-1][j-1])%mod);\n\
    \            int b=p2[i]?p2[i]-1:mod-1;joins[i][0]=1%mod;for(int j=1;j<n;++j)joins[i][j]=int(I(joins[i][j-1])*b%mod);}\n\
    \        dp[1][1]=1%mod;for(int used=1;used<n-1;++used)for(int prev=1;prev<=used;++prev)if(dp[used][prev]){\n\
    \            int remain=n-1-used;for(int j=1;j<=remain;++j){I ways=I(dp[used][prev])*choose[remain][j]%mod;\n\
    \                ways=ways*inside[j]%mod*joins[prev][j]%mod;dp[used+j][j]=int((dp[used+j][j]+ways)%mod);}}\n\
    \        I ans=0;for(int p=1;p<n;++p)ans=(ans+I(dp[n-1][p])*joins[p][1])%mod;return\
    \ int(ans);\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueFarthestRoadNetworks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFarthestRoadNetworks.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct UniqueFarthestRoadNetworks\
    \ {\n    static int count(int n,int mod){\n        using I=std::int64_t;transport_detail::check(n>=2&&mod>0);const\
    \ std::size_t len=std::size_t(n)+1;\n        std::vector<std::vector<int>> choose(len,std::vector<int>(len)),joins=choose,dp=choose;\n\
    \        std::vector<int> p2(len),inside(len);choose[0][0]=inside[0]=p2[0]=1%mod;\n\
    \        for(int i=1;i<n;++i){p2[i]=int(2LL*p2[i-1]%mod);inside[i]=int(I(inside[i-1])*p2[i-1]%mod);\n\
    \            choose[i][0]=choose[i][i]=1%mod;for(int j=1;j<i;++j)choose[i][j]=int((I(choose[i-1][j])+choose[i-1][j-1])%mod);\n\
    \            int b=p2[i]?p2[i]-1:mod-1;joins[i][0]=1%mod;for(int j=1;j<n;++j)joins[i][j]=int(I(joins[i][j-1])*b%mod);}\n\
    \        dp[1][1]=1%mod;for(int used=1;used<n-1;++used)for(int prev=1;prev<=used;++prev)if(dp[used][prev]){\n\
    \            int remain=n-1-used;for(int j=1;j<=remain;++j){I ways=I(dp[used][prev])*choose[remain][j]%mod;\n\
    \                ways=ways*inside[j]%mod*joins[prev][j]%mod;dp[used+j][j]=int((dp[used+j][j]+ways)%mod);}}\n\
    \        I ans=0;for(int p=1;p<n;++p)ans=(ans+I(dp[n-1][p])*joins[p][1])%mod;return\
    \ int(ans);\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniqueFarthestRoadNetworks.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniqueFarthestRoadNetworks.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u304C\u552F\u4E00\u306E\u6700\u9060\u70B9\u3068\u306A\
  \u308B\u9023\u7D50\u7121\u5411\u30B0\u30E9\u30D5\u6570"
---

## 問題

駅数 $N$ と正の法 $M$ が与えられる。駅 $0$ から見た唯一の最遠駅が駅 $N-1$ である単純連結無向グラフの個数を $M$ で割った余りを求める。

## API

`count(n, mod)` に $2\le N$ と正の 32 ビット符号付き法を渡す。頂点ラベルを区別する。法が合成数でも可。

## 計算量

時間 $O(N^3)$、空間 $O(N^2)$。

## なぜ正しいか

始点から距離順に層を付ける。直前層の大きさを $p$、次の層の大きさを $j$ とすると、直前層への辺は各頂点で空でないため $(2^p-1)^j$ 通り、層内は $2^{\binom j2}$ 通り。二つ以上離れた層には辺を張れない。未使用ラベルから中間層を順に選んだ後、指定終点を単独の最終層にすれば各グラフが一度だけ現れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniqueFarthestRoadNetworks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(UniqueFarthestRoadNetworks::count(3,100)==1);
    assert(UniqueFarthestRoadNetworks::count(2,1)==0);
}
~~~
{% endraw %}
