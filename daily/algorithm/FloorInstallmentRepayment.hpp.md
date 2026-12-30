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
title: "\u6574\u6570\u5546\u306B\u3088\u308B\u6E1B\u5C11\u6F38\u5316\u5F0F\u306E\u5230\
  \u9054\u671F\u9650\u4ED8\u304D\u6700\u5927\u9664\u6570"
---

非負整数 $P,M,D$ に対し、正整数 $X$ を固定して $R_0=P$、$R_{i+1}=\max(0,R_i-\max(M,\lfloor R_i/X\rfloor))$ とする。$R_D=0$ を満たす最大の $X$、無上限、または実行不能を求める。

関連する一般版: [整数商で減少する漸化式の最大除数](GroupedQuotaRepayment.hpp.html)。

## API

`floor_installment_repayment(principal,days,minimum)` は `Kind::finite` と最大の `divisor`、または `unlimited,impossible` を返す。全入力非負64ビット。$P=0$ は無上限。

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

更新後の $R$ は $X$ と更新前の $R$ について単調非減少なので、条件を満たす最大の $X$ を二分探索する。現在の商 $y=\lfloor R/X\rfloor>M$ が変わらない反復回数は $\lfloor(R-Xy)/y\rfloor+1$。商が $M$ 以下になれば定数減算だけになる。商が $\sqrt P$ を超える反復回数と、それ以下の異なる正の商の数は、いずれも $O(\sqrt P)$。

初期値 $P>0$、反復上限 $D$ に対して時間 $O(\min(D,\sqrt P)\log(P+2))$、空間 $O(1)$。
