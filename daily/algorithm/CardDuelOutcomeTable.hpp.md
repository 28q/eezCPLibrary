---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CardDuelOutcomeTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CardDuelOutcomeTable.hpp
  bundledCode: "#line 2 \"daily/algorithm/CardDuelOutcomeTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CardDuelOutcomeTable.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass CardDuelOutcomeTable{\n    using V=std::uint32_t;using\
    \ U=std::uint64_t;V mod_;std::vector<std::vector<V>> choose_,d_;std::vector<V>\
    \ fact_;\n    void check(V n)const{if(n>=fact_.size())throw std::out_of_range(\"\
    table size\");}\npublic:\n    CardDuelOutcomeTable(V max_n,V mod=1000000007):mod_(mod){if(!mod||max_n>5000)throw\
    \ std::invalid_argument(\"positive modulus and bound <=5000\");\n        choose_.resize(max_n+1);d_.resize(max_n+1);fact_.resize(max_n+1);choose_[0]={1%mod};d_[0]={1%mod};fact_[0]=1%mod;\n\
    \        for(V n=1;n<=max_n;++n){fact_[n]=V(U(fact_[n-1])*n%mod);choose_[n].assign(n+1,1%mod);d_[n].assign(n+1,0);\n\
    \            for(V k=1;k<n;++k){choose_[n][k]=V((U(choose_[n-1][k-1])+choose_[n-1][k])%mod);\n\
    \                U x=U(k)*d_[n-1][k]+U(n-k)*d_[n-1][k-1];if(n>1)x+=U(n-1)*d_[n-2][k-1];d_[n][k]=V(x%mod);}}}\n\
    \    V count(V n,V a,V b)const{check(n);if(U(a)+b>n)return 0;auto m=a+b;return\
    \ V(U(fact_[n])*choose_[n][m]%mod_*d_[m][a]%mod_);}\n    std::optional<std::pair<std::vector<V>,std::vector<V>>>\
    \ example(V n,V a,V b)const{check(n);if(U(a)+b>n||((a==0)!=(b==0)))return std::nullopt;auto\
    \ m=a+b;\n        std::vector<V> p(n),q(n);for(V i=0;i<n;++i){p[i]=i+1;q[i]=i<m?(i+a)%m+1:i+1;}return\
    \ std::pair{std::move(p),std::move(q)};}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CardDuelOutcomeTable.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CardDuelOutcomeTable.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass CardDuelOutcomeTable{\n    using V=std::uint32_t;using\
    \ U=std::uint64_t;V mod_;std::vector<std::vector<V>> choose_,d_;std::vector<V>\
    \ fact_;\n    void check(V n)const{if(n>=fact_.size())throw std::out_of_range(\"\
    table size\");}\npublic:\n    CardDuelOutcomeTable(V max_n,V mod=1000000007):mod_(mod){if(!mod||max_n>5000)throw\
    \ std::invalid_argument(\"positive modulus and bound <=5000\");\n        choose_.resize(max_n+1);d_.resize(max_n+1);fact_.resize(max_n+1);choose_[0]={1%mod};d_[0]={1%mod};fact_[0]=1%mod;\n\
    \        for(V n=1;n<=max_n;++n){fact_[n]=V(U(fact_[n-1])*n%mod);choose_[n].assign(n+1,1%mod);d_[n].assign(n+1,0);\n\
    \            for(V k=1;k<n;++k){choose_[n][k]=V((U(choose_[n-1][k-1])+choose_[n-1][k])%mod);\n\
    \                U x=U(k)*d_[n-1][k]+U(n-k)*d_[n-1][k-1];if(n>1)x+=U(n-1)*d_[n-2][k-1];d_[n][k]=V(x%mod);}}}\n\
    \    V count(V n,V a,V b)const{check(n);if(U(a)+b>n)return 0;auto m=a+b;return\
    \ V(U(fact_[n])*choose_[n][m]%mod_*d_[m][a]%mod_);}\n    std::optional<std::pair<std::vector<V>,std::vector<V>>>\
    \ example(V n,V a,V b)const{check(n);if(U(a)+b>n||((a==0)!=(b==0)))return std::nullopt;auto\
    \ m=a+b;\n        std::vector<V> p(n),q(n);for(V i=0;i<n;++i){p[i]=i+1;q[i]=i<m?(i+a)%m+1:i+1;}return\
    \ std::pair{std::move(p),std::move(q)};}\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CardDuelOutcomeTable.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CardDuelOutcomeTable.hpp
layout: document
title: "\u53B3\u5BC6\u306A\u5927\u5C0F\u95A2\u4FC2\u306E\u500B\u6570\u3092\u6307\u5B9A\
  \u3057\u305F\u4E8C\u5217\u306E\u9806\u5217\u5BFE\u306E\u6570"
---

二人がそれぞれ $1$ から $N$ を一枚ずつ持ち、全札を一枚ずつ出す。値が大きい人が勝ち、同値は引分とする。 それぞれが $A,B$ 回勝つ二つの札順の組数と、条件を満たす一例を求める。

## API

`CardDuelOutcomeTable(max_n,mod=1000000007)` の `count(n,a,b), example(n,a,b)`。最大5000枚、任意の正32ビット法。構成例は法と独立し `nullopt` なら不可能。添字でなく札の値1..Nを返す。

~~~cpp
#include "daily/algorithm/CardDuelOutcomeTable.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    CardDuelOutcomeTable t(5); auto p=t.example(3,1,1); assert(t.count(3,1,1)==18 && p && !t.example(3,0,1));
}
~~~

## 正当性と計算量

一人目の順序を固定し、引分以外 $m=A+B$ 個の値を選ぶ。残りは不動点のない置換で上抜け数が $A$ の個数 $D(m,A)$（上下を反転しても同数）。最大の値を既存サイクルに挿す操作を用いる。上抜け辺への挿入なら上抜け数は不変、下抜け辺なら1増える。新しい2サイクルなら相手の値に $m-1$ 通りあり上抜け数が1増える。従って $D(m,a)=aD(m-1,a)+(m-a)D(m-1,a-1)+(m-1)D(m-2,a-1)$。答えは $N!\binom{N}{m}D(m,A)$。構成では $m$ 枚を $A$ だけ循環シフトし、残りを同値にする。

最大枚数 $M$ に対して前計算の時間・空間 $O(M^2)$、計数 $O(1)$、例の出力 $O(N)$。
