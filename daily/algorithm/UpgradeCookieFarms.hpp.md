---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UpgradeCookieFarms.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpgradeCookieFarms.hpp
  bundledCode: "#line 2 \"daily/algorithm/UpgradeCookieFarms.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UpgradeCookieFarms.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct CookieFarmPlan{long\
    \ double time;std::size_t farms;};\ninline CookieFarmPlan upgrade_cookie_farms(long\
    \ double cost,long double increase,long double target,long double rate=2,std::size_t\
    \ limit=2000000){\n    if(!(cost>0&&cost<=1e9L&&increase>=0&&increase<=1e9L&&target>=0&&target<=1e9L&&rate>0&&rate<=1e9L))throw\
    \ std::invalid_argument(\"finite farm parameters\");\n    std::size_t n=0;long\
    \ double elapsed=0;while(cost<target*(increase/(rate+increase))){if(n==limit)throw\
    \ std::length_error(\"purchase cap\");elapsed+=cost/rate;rate+=increase;++n;}return\
    \ {elapsed+target/rate,n};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpgradeCookieFarms.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UpgradeCookieFarms.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct CookieFarmPlan{long\
    \ double time;std::size_t farms;};\ninline CookieFarmPlan upgrade_cookie_farms(long\
    \ double cost,long double increase,long double target,long double rate=2,std::size_t\
    \ limit=2000000){\n    if(!(cost>0&&cost<=1e9L&&increase>=0&&increase<=1e9L&&target>=0&&target<=1e9L&&rate>0&&rate<=1e9L))throw\
    \ std::invalid_argument(\"finite farm parameters\");\n    std::size_t n=0;long\
    \ double elapsed=0;while(cost<target*(increase/(rate+increase))){if(n==limit)throw\
    \ std::length_error(\"purchase cap\");elapsed+=cost/rate;rate+=increase;++n;}return\
    \ {elapsed+target/rate,n};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UpgradeCookieFarms.hpp
  requiredBy:
  - tests/multiset_expansion_17.cpp
  - tests/multiset_expansion_17_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UpgradeCookieFarms.hpp
layout: document
title: "\u751F\u7523\u7269\u3092\u8FB2\u5834\u306B\u518D\u6295\u8CC7\u3059\u308B\u304B\
  \u5F85\u3064\u304B\u3092\u9078\u3073\u76EE\u6A19\u91CF\u3078\u306E\u5230\u9054\u6642\
  \u523B\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

生産速度 $r$ で資源を得る。農場を同価格 $C$ で買うと速度が毎回 $F$ 増える。初期資源は0、売却は不可。 目標量 $X$ を同時に保有できる最短時間と、その農場購入数を返す。

## API

`upgrade_cookie_farms(cost,increase,target,initial_rate=2,limit=2000000)`。有限の正価格・正初期速度、非負増分・目標、各数は $10^9$ 以下。購入回数上限は精度や実行時間のため明示、超えると例外。

~~~cpp
#include "daily/algorithm/UpgradeCookieFarms.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=upgrade_cookie_farms(2,2,8); assert(p.farms==2 && p.time<3);
}
~~~

## 正当性と計算量

買う農場が決まっていれば、買える最も早い時刻に買うのが最適。現速度 $s$ でさらに一つ買う方が早い条件は $C/s+X/(s+F)<X/s$、すなわち $C<XF/(s+F)$。右辺は $s$ と共に減るので、買った手に利益がなくなった時点で止めてよい。

購入した農場数 $B$ に対し時間 $O(B+1)$、空間 $O(1)$。
