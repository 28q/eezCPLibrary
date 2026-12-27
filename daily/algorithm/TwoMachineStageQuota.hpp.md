---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMachineStageQuota.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMachineStageQuota.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoMachineStageQuota.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMachineStageQuota.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MachineStage{std::uint32_t units_a,price_a,units_b,price_b;};\ninline\
    \ std::uint64_t two_machine_stage_quota(std::span<const MachineStage> stages,std::uint32_t\
    \ budget){\n    using U=std::uint64_t;if(stages.empty())throw std::invalid_argument(\"\
    nonempty stages\");U upper=std::numeric_limits<U>::max();\n    for(auto [a,p,b,q]:stages){if(!a||!b||!p||!q||a>10000||b>10000)throw\
    \ std::invalid_argument(\"positive price, bounded capacity\");\n        upper=std::min(upper,U(budget/std::min(p,q))*std::max(a,b));}\n\
    \    auto ok=[&](U t){U left=budget;for(auto [a,p,b,q]:stages){if(U(p)*b>U(q)*a){std::swap(a,b);std::swap(p,q);}\n\
    \        U best=left+1;auto bound=std::min<U>(a/std::gcd(a,b)-1,left/q);\n   \
    \     for(U j=0;j<=bound;++j){auto rem=t>j*b?t-j*b:0,need=(rem+a-1)/a,exp=j*q;if(need<=(left-exp)/p)best=std::min(best,exp+need*p);}\n\
    \        if(best>left)return false;\n        left-=best;}return true;};\n    U\
    \ lo=0,hi=upper;while(lo<hi){auto m=lo+(hi-lo+1)/2;if(ok(m))lo=m;else hi=m-1;}return\
    \ lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMachineStageQuota.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMachineStageQuota.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MachineStage{std::uint32_t units_a,price_a,units_b,price_b;};\ninline\
    \ std::uint64_t two_machine_stage_quota(std::span<const MachineStage> stages,std::uint32_t\
    \ budget){\n    using U=std::uint64_t;if(stages.empty())throw std::invalid_argument(\"\
    nonempty stages\");U upper=std::numeric_limits<U>::max();\n    for(auto [a,p,b,q]:stages){if(!a||!b||!p||!q||a>10000||b>10000)throw\
    \ std::invalid_argument(\"positive price, bounded capacity\");\n        upper=std::min(upper,U(budget/std::min(p,q))*std::max(a,b));}\n\
    \    auto ok=[&](U t){U left=budget;for(auto [a,p,b,q]:stages){if(U(p)*b>U(q)*a){std::swap(a,b);std::swap(p,q);}\n\
    \        U best=left+1;auto bound=std::min<U>(a/std::gcd(a,b)-1,left/q);\n   \
    \     for(U j=0;j<=bound;++j){auto rem=t>j*b?t-j*b:0,need=(rem+a-1)/a,exp=j*q;if(need<=(left-exp)/p)best=std::min(best,exp+need*p);}\n\
    \        if(best>left)return false;\n        left-=best;}return true;};\n    U\
    \ lo=0,hi=upper;while(lo<hi){auto m=lo+(hi-lo+1)/2;if(ok(m))lo=m;else hi=m-1;}return\
    \ lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoMachineStageQuota.hpp
  requiredBy:
  - tests/multiset_expansion_13_samples.cpp
  - tests/multiset_expansion_13.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoMachineStageQuota.hpp
layout: document
title: "\u5404\u5DE5\u7A0B\u306B\u4E8C\u6A5F\u7A2E\u304B\u3089\u8A2D\u5099\u3092\u8CB7\
  \u3044\u3001\u6700\u3082\u9045\u3044\u5DE5\u7A0B\u306E\u80FD\u529B\u3092\u6700\u5927\
  \u5316\u3059\u308B"
---

各工程には能力と価格の違う二機種の設備があり、いずれも何台でも導入できる。工程の能力はその工程に買った設備能力の和。 全工程を通す共通処理能力の予算内での最大値を求める。

## API

`two_machine_stage_quota(stages,budget)`。各 `MachineStage{units_a,price_a,units_b,price_b}` は正、各能力は1万以下。予算は32ビット、工程は1以上。

~~~cpp
#include "daily/algorithm/TwoMachineStageQuota.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<MachineStage> a{ {4,3,7,6},{2,1,5,3} }; assert(two_machine_stage_quota(a,7)==4);
}
~~~

## 正当性と計算量

目標 $t$ が定まれば工程別の最低購入額を合計する。能力単価の安い側を $A$ としたとき、高い方の台数が $a/\gcd(a,b)$ 以上なら同じ能力の安い機種に交換できる。その未満の台数だけ列挙し、残りを安い機種で埋める。実現性は $t$ に単調なので二分探索する。

工程数 $N$、一機の最大能力 $U$、能力上界 $T$ として時間 $O(NU\log(T+2))$、入力以外の空間 $O(1)$。
