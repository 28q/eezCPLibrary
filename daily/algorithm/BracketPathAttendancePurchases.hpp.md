---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_31.cpp
    title: tests/sequence_transport/batch2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_31.cpp
    title: tests/sequence_transport/official2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BracketPathAttendancePurchases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BracketPathAttendancePurchases.hpp
  bundledCode: "#line 2 \"daily/algorithm/BracketPathAttendancePurchases.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/BracketPathAttendancePurchases.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BracketPathAttendancePurchases.hpp\"\
    \n#include <bit>\n\nnamespace eez::daily {\nstruct BracketPathAttendancePurchases\
    \ {\n    using U=std::uint64_t;\n    static U minimum(std::span<const int> miss,std::span<const\
    \ std::uint32_t> price){\n        using namespace transport_detail;(void)size(miss.size());std::size_t\
    \ n=miss.size();check(n>0&&std::has_single_bit(n)&&price.size()==n-1);\n     \
    \   int h=static_cast<int>(std::bit_width(n)-1);for(int m:miss)check(m>=0);constexpr\
    \ U inf=std::numeric_limits<U>::max();\n        std::vector<std::vector<U>> dp(n*2,std::vector<U>(h+2,inf));\n\
    \        for(std::size_t i=0;i<n;++i)for(int j=0;j<=std::min(miss[i],h);++j)dp[n+i][j]=0;\n\
    \        for(std::size_t i=n;i-->1;){for(int j=0;j<=h;++j){auto both=[&](int k,U\
    \ cost){U a=dp[2*i][k],b=dp[2*i+1][k];return a==inf||b==inf?inf:a+b+cost;};\n\
    \                dp[i][j]=std::min(both(j,price[i-1]),both(j+1,0));}}\n      \
    \  return dp[1][0];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BracketPathAttendancePurchases.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BracketPathAttendancePurchases.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n\nnamespace eez::daily\
    \ {\nstruct BracketPathAttendancePurchases {\n    using U=std::uint64_t;\n   \
    \ static U minimum(std::span<const int> miss,std::span<const std::uint32_t> price){\n\
    \        using namespace transport_detail;(void)size(miss.size());std::size_t\
    \ n=miss.size();check(n>0&&std::has_single_bit(n)&&price.size()==n-1);\n     \
    \   int h=static_cast<int>(std::bit_width(n)-1);for(int m:miss)check(m>=0);constexpr\
    \ U inf=std::numeric_limits<U>::max();\n        std::vector<std::vector<U>> dp(n*2,std::vector<U>(h+2,inf));\n\
    \        for(std::size_t i=0;i<n;++i)for(int j=0;j<=std::min(miss[i],h);++j)dp[n+i][j]=0;\n\
    \        for(std::size_t i=n;i-->1;){for(int j=0;j<=h;++j){auto both=[&](int k,U\
    \ cost){U a=dp[2*i][k],b=dp[2*i+1][k];return a==inf||b==inf?inf:a+b+cost;};\n\
    \                dp[i][j]=std::min(both(j,price[i-1]),both(j+1,0));}}\n      \
    \  return dp[1][0];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BracketPathAttendancePurchases.hpp
  requiredBy:
  - tests/sequence_transport/batch2_31.cpp
  - tests/sequence_transport/official2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BracketPathAttendancePurchases.hpp
layout: document
title: "\u5B8C\u5168\u4E8C\u5206\u6728\u306E\u6839\u8449\u30D1\u30B9\u306B\u9078\u629E\
  \u6570\u4E0B\u9650\u3092\u8AB2\u3059\u6700\u5C0F\u91CD\u307F\u9078\u629E"
---

## 問題

完全二分トーナメントの試合価格と、各参加者の許容欠席数が与えられる。どの勝敗でも各参加者の試合欠席枠を満たすよう試合券を前もって買う最小費用を求める。

## API

`minimum(miss, price)`。`miss` は左から並べた葉（チーム）の欠席上限、チーム数 $N$ は二の冪。`price` は二分ヒープ番号 $1,\ldots,N-1$ の試合価格をこの順で詰めた配列。$N=1$ なら価格列は空。

## 計算量

時間 $O(N\log N)$、空間 $O(N\log N)$。

## なぜ正しいか

どのチームも自分の葉から根まで勝ち上がる可能性がある。したがって全葉についてその根経路の未購入試合数が上限以内であればよい。各頂点で「既に祖先で欠席した数」を状態とし、現在の試合を買えばそのまま子へ、買わなければ欠席数を一つ増やして子へ渡す。子部分木の費用は独立に足せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BracketPathAttendancePurchases.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> miss{1,1,0,1};std::vector<std::uint32_t> price{1,1,1};
    assert(BracketPathAttendancePurchases::minimum(miss,price)==2);
}
~~~
{% endraw %}
