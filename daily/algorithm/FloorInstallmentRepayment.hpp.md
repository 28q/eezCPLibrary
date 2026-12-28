---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FloorInstallmentRepayment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloorInstallmentRepayment.hpp
  bundledCode: "#line 2 \"daily/algorithm/FloorInstallmentRepayment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FloorInstallmentRepayment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct InstallmentLimit{enum class Kind{impossible,finite,unlimited};Kind\
    \ kind;std::uint64_t divisor;};\ninline InstallmentLimit floor_installment_repayment(std::uint64_t\
    \ principal,std::uint64_t days,std::uint64_t minimum){\n    using U=std::uint64_t;using\
    \ K=InstallmentLimit::Kind;if(!principal)return {K::unlimited,0};if(!days)return\
    \ {K::impossible,0};\n    if(minimum && (principal-1)/minimum<days)return {K::unlimited,0};\n\
    \    auto possible=[&](U x){U r=principal,left=days;\n        while(r&&left){U\
    \ y=r/x;if(y<=minimum)return minimum&&(r-1)/minimum<left;\n            U chunk=std::min(left,(r-x*y)/y+1);r-=chunk*y;left-=chunk;}return\
    \ r==0;};\n    U lo=1,hi=principal;while(lo<hi){U d=hi-lo,m=lo+d/2+d%2;if(possible(m))lo=m;else\
    \ hi=m-1;}return {K::finite,lo};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloorInstallmentRepayment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FloorInstallmentRepayment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct InstallmentLimit{enum class Kind{impossible,finite,unlimited};Kind\
    \ kind;std::uint64_t divisor;};\ninline InstallmentLimit floor_installment_repayment(std::uint64_t\
    \ principal,std::uint64_t days,std::uint64_t minimum){\n    using U=std::uint64_t;using\
    \ K=InstallmentLimit::Kind;if(!principal)return {K::unlimited,0};if(!days)return\
    \ {K::impossible,0};\n    if(minimum && (principal-1)/minimum<days)return {K::unlimited,0};\n\
    \    auto possible=[&](U x){U r=principal,left=days;\n        while(r&&left){U\
    \ y=r/x;if(y<=minimum)return minimum&&(r-1)/minimum<left;\n            U chunk=std::min(left,(r-x*y)/y+1);r-=chunk*y;left-=chunk;}return\
    \ r==0;};\n    U lo=1,hi=principal;while(lo<hi){U d=hi-lo,m=lo+d/2+d%2;if(possible(m))lo=m;else\
    \ hi=m-1;}return {K::finite,lo};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FloorInstallmentRepayment.hpp
  requiredBy:
  - tests/multiset_expansion_09_samples.cpp
  - tests/multiset_expansion_09.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FloorInstallmentRepayment.hpp
layout: document
title: "\u6B8B\u9AD8\u306E\u6574\u6570\u5546\u3068\u6700\u4F4E\u984D\u3067\u8FD4\u6E08\
  \u3067\u304D\u308B\u6700\u5927\u5206\u6BCD\u3092\u6C42\u3081\u308B"
---

毎日、残りの元本 $R$ から $\max(M,\lfloor R/X\rfloor)$ を返し、完済したら停止する。分母 $X$ は期間を通して同じ正整数。 期限内に完済できる最大の分母、無上限または不可能を求める。

カタログでは同じ契約を二度数えず、[残量に比例する日次引き落としの最大除数を求める](GroupedQuotaRepayment.hpp.html) に統合している。このページと既存APIは今まで通り利用できる。

## API

`floor_installment_repayment(principal,days,minimum)` は `Kind::finite` と最大の `divisor`、または `unlimited,impossible` を返す。全入力非負64ビット。元本0は無上限。

~~~cpp
#include "daily/algorithm/FloorInstallmentRepayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=floor_installment_repayment(10,3,3); assert(r.kind==InstallmentLimit::Kind::finite && r.divisor==2);
}
~~~

## 正当性と計算量

分母が大きいほど一日後の残高は小さくならない（残高自体についても単調）。従って達成可能な分母を二分探索できる。現在の商 $y=\lfloor R/X\rfloor>M$ の返済は $(R-Xy)/y$ の整数商に1を足した日数だけ同じ額が続く。最低額に達した後は定額だけ。各判定で商が $\sqrt{P}$ を超す日数と、それ以下の異なる正商の数は、ともに $O(\sqrt P)$。

正元本 $P$、日数 $D$ に対して時間 $O(\min(D,\sqrt P)\log(P+2))$、空間 $O(1)$。
