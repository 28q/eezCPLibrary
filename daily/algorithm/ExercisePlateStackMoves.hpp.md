---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExercisePlateStackMoves.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExercisePlateStackMoves.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExercisePlateStackMoves.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExercisePlateStackMoves.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t exercise_plate_stack_moves(std::span<const\
    \ std::vector<std::uint32_t>> counts){\n    using U=std::uint64_t;auto n=counts.size();if(!n)return\
    \ 0;auto w=counts[0].size();U all=0;for(auto const& row:counts){if(row.size()!=w)throw\
    \ std::invalid_argument(\"equal row widths\");for(auto x:row){if(x>std::numeric_limits<U>::max()/2-all)throw\
    \ std::overflow_error(\"total repetitions\");all+=x;}}\n    std::vector<std::vector<U>>\
    \ common(n,std::vector<U>(n)),dp=common;for(std::size_t i=0;i<n;++i){auto mn=counts[i];for(std::size_t\
    \ j=i;j<n;++j){U sum=0;for(std::size_t k=0;k<w;++k){mn[k]=std::min(mn[k],counts[j][k]);sum+=mn[k];}common[i][j]=sum;}}\n\
    \    for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){auto\
    \ r=l+len-1;if(l==r){dp[l][r]=2*common[l][r];continue;}U best=std::numeric_limits<U>::max();\n\
    \        for(auto k=l;k<r;++k)best=std::min(best,dp[l][k]+dp[k+1][r]-2*common[l][r]);\n\
    \        dp[l][r]=best;}\n    return dp[0][n-1];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExercisePlateStackMoves.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExercisePlateStackMoves.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t exercise_plate_stack_moves(std::span<const\
    \ std::vector<std::uint32_t>> counts){\n    using U=std::uint64_t;auto n=counts.size();if(!n)return\
    \ 0;auto w=counts[0].size();U all=0;for(auto const& row:counts){if(row.size()!=w)throw\
    \ std::invalid_argument(\"equal row widths\");for(auto x:row){if(x>std::numeric_limits<U>::max()/2-all)throw\
    \ std::overflow_error(\"total repetitions\");all+=x;}}\n    std::vector<std::vector<U>>\
    \ common(n,std::vector<U>(n)),dp=common;for(std::size_t i=0;i<n;++i){auto mn=counts[i];for(std::size_t\
    \ j=i;j<n;++j){U sum=0;for(std::size_t k=0;k<w;++k){mn[k]=std::min(mn[k],counts[j][k]);sum+=mn[k];}common[i][j]=sum;}}\n\
    \    for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){auto\
    \ r=l+len-1;if(l==r){dp[l][r]=2*common[l][r];continue;}U best=std::numeric_limits<U>::max();\n\
    \        for(auto k=l;k<r;++k)best=std::min(best,dp[l][k]+dp[k+1][r]-2*common[l][r]);\n\
    \        dp[l][r]=best;}\n    return dp[0][n-1];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExercisePlateStackMoves.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExercisePlateStackMoves.hpp
layout: document
title: "\u9806\u306B\u6307\u5B9A\u3055\u308C\u308B\u30D7\u30EC\u30FC\u30C8\u306E\u591A\
  \u91CD\u96C6\u5408\u3092\u6700\u5C11\u306E\u7A4D\u307F\u964D\u308D\u3057\u3067\u7528\
  \u610F\u3059\u308B"
---

各運動に必要な種類別プレート枚数が順に与えられる。一本のバーの端に一枚ずつ積み降ろしする。運動時は枚数が一致すれば内側の順番は任意。 空で始まり空で終わる全手順の最少操作回数を求める。

## API

`exercise_plate_stack_moves(counts)` は同じ幅の非負32ビット行を受け、64ビット回数を返す。全運動の枚数合計の2倍が64ビットを超す場合は例外。

~~~cpp
#include "daily/algorithm/ExercisePlateStackMoves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> a{ {1,0},{1,1},{0,1} }; assert(exercise_plate_stack_moves(a)==6);
}
~~~

## 正当性と計算量

区間の各種類の最小枚数を合計したものを $C$ とする。この $C$ 枚は底に置き続けてよい。任意経路で各種の下側からその最小枚数だけを無視すると残余の合法経路になり、出入りに少なくとも $2C$ 手を省けるからである。残余では全運動を通して存在する種類がなく、最初の底の一枚も必ず外れる。従ってある連続する運動の間に残余が空になる。区間をそこで分け、左右の最少手数和から二重に数えた底の出入り $2C$ を引いたものの最小を採る。

運動数 $E$、品種数 $W$ として時間 $O(E^2W+E^3)$、空間 $O(E^2+W)$。
