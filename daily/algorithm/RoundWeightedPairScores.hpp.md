---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundWeightedPairScores.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundWeightedPairScores.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoundWeightedPairScores.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundWeightedPairScores.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RoundPairPlan{std::uint64_t score=0;std::vector<std::pair<std::size_t,std::size_t>>\
    \ rounds;};\ninline RoundPairPlan round_weighted_pair_scores(std::span<const std::uint32_t>\
    \ a){\n    using U=std::uint64_t;using M=std::uint32_t;if(a.size()>18||a.size()%2)throw\
    \ std::invalid_argument(\"even size at most 18\");for(auto x:a)if(!x)throw std::invalid_argument(\"\
    positive values\");\n    M n=M(a.size()),end=M(1)<<n;std::vector<std::vector<M>>\
    \ g(n,std::vector<M>(n));for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)g[i][j]=std::gcd(a[i],a[j]);\n\
    \    std::vector<U> dp(end);std::vector<std::pair<std::uint8_t,std::uint8_t>>\
    \ last(end);\n    for(M mask=0;mask<end;++mask){auto used=M(std::popcount(mask));if(used%2)continue;U\
    \ round=used/2+1;\n        for(M x=(end-1)^mask;x;x&=x-1){M i=M(std::countr_zero(x));for(M\
    \ y=x&(x-1);y;y&=y-1){M j=M(std::countr_zero(y)),next=mask|(M(1)<<i)|(M(1)<<j);U\
    \ val=dp[mask]+round*g[i][j];if(val>dp[next]){dp[next]=val;last[next]={std::uint8_t(i),std::uint8_t(j)};}}}}\n\
    \    RoundPairPlan out;out.score=dp.back();for(M mask=end-1;mask;){auto [i,j]=last[mask];out.rounds.emplace_back(i,j);mask^=(M(1)<<i)|(M(1)<<j);}std::reverse(out.rounds.begin(),out.rounds.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundWeightedPairScores.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundWeightedPairScores.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RoundPairPlan{std::uint64_t score=0;std::vector<std::pair<std::size_t,std::size_t>>\
    \ rounds;};\ninline RoundPairPlan round_weighted_pair_scores(std::span<const std::uint32_t>\
    \ a){\n    using U=std::uint64_t;using M=std::uint32_t;if(a.size()>18||a.size()%2)throw\
    \ std::invalid_argument(\"even size at most 18\");for(auto x:a)if(!x)throw std::invalid_argument(\"\
    positive values\");\n    M n=M(a.size()),end=M(1)<<n;std::vector<std::vector<M>>\
    \ g(n,std::vector<M>(n));for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)g[i][j]=std::gcd(a[i],a[j]);\n\
    \    std::vector<U> dp(end);std::vector<std::pair<std::uint8_t,std::uint8_t>>\
    \ last(end);\n    for(M mask=0;mask<end;++mask){auto used=M(std::popcount(mask));if(used%2)continue;U\
    \ round=used/2+1;\n        for(M x=(end-1)^mask;x;x&=x-1){M i=M(std::countr_zero(x));for(M\
    \ y=x&(x-1);y;y&=y-1){M j=M(std::countr_zero(y)),next=mask|(M(1)<<i)|(M(1)<<j);U\
    \ val=dp[mask]+round*g[i][j];if(val>dp[next]){dp[next]=val;last[next]={std::uint8_t(i),std::uint8_t(j)};}}}}\n\
    \    RoundPairPlan out;out.score=dp.back();for(M mask=end-1;mask;){auto [i,j]=last[mask];out.rounds.emplace_back(i,j);mask^=(M(1)<<i)|(M(1)<<j);}std::reverse(out.rounds.begin(),out.rounds.end());return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RoundWeightedPairScores.hpp
  requiredBy:
  - tests/multiset_expansion_10.cpp
  - tests/multiset_expansion_10_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundWeightedPairScores.hpp
layout: document
title: "\u30E9\u30A6\u30F3\u30C9\u304C\u9032\u3080\u307B\u3069\u91CD\u304F\u306A\u308B\
  \u6700\u5927\u516C\u7D04\u6570\u30DA\u30A2\u5F97\u70B9\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

偶数個の品から未使用の二品を毎回選び、$r$ 回目には二値の最大公約数の $r$ 倍を得る。全品を一度ずつ使う。 総得点の最大値と、その得点を出す添字対の順番を求める。

## API

`round_weighted_pair_scores(a)` は `score,rounds` を返す。正の32ビット値、高々18個の偶数長。空の答えは0。

~~~cpp
#include "daily/algorithm/RoundWeightedPairScores.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{3,4,6,8}; auto r=round_weighted_pair_scores(a); assert(r.score==11 && r.rounds.size()==2);
}
~~~

## 正当性と計算量

使った添字の集合だけで次のラウンド番号と残る選択肢が決まる。全ての未使用対を試し、次の使用済集合に最大得点を記録する。最後の対をたどれば手順になる。ラウンド倍率があるので、毎手で最小添字の品を強制すると誤る。

時間 $O(N^2 2^N+N^2\log V)$、空間 $O(2^N+N^2)$。$V$ は値の上限。
