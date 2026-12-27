---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RisingEmptyBottleCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingEmptyBottleCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/RisingEmptyBottleCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RisingEmptyBottleCost.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct BottleExchangeTotal{std::uint64_t drinks,exchanges;};\ninline std::optional<BottleExchangeTotal>\
    \ rising_empty_bottle_cost(std::uint32_t initial,std::uint32_t fee,std::uint32_t\
    \ step){\n    if(!fee)throw std::invalid_argument(\"positive redemption price\"\
    );\n    using U=std::uint64_t;if(!initial)return BottleExchangeTotal{0,0};if(!step&&fee==1)return\
    \ std::nullopt;\n    auto ok=[&](U k){if(!k)return true;U rem=initial-1;if(U(fee-1)>rem/k)return\
    \ false;rem-=k*(fee-1);U a=k,b=k-1;if(a%2==0)a/=2;else b/=2;auto tri=a*b;return\
    \ !tri||step<=rem/tri;};\n    U lo=0,hi=U(initial)+1;while(lo<hi){auto m=lo+(hi-lo+1)/2;if(ok(m))lo=m;else\
    \ hi=m-1;}return BottleExchangeTotal{initial+lo,lo};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingEmptyBottleCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RisingEmptyBottleCost.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct BottleExchangeTotal{std::uint64_t drinks,exchanges;};\ninline std::optional<BottleExchangeTotal>\
    \ rising_empty_bottle_cost(std::uint32_t initial,std::uint32_t fee,std::uint32_t\
    \ step){\n    if(!fee)throw std::invalid_argument(\"positive redemption price\"\
    );\n    using U=std::uint64_t;if(!initial)return BottleExchangeTotal{0,0};if(!step&&fee==1)return\
    \ std::nullopt;\n    auto ok=[&](U k){if(!k)return true;U rem=initial-1;if(U(fee-1)>rem/k)return\
    \ false;rem-=k*(fee-1);U a=k,b=k-1;if(a%2==0)a/=2;else b/=2;auto tri=a*b;return\
    \ !tri||step<=rem/tri;};\n    U lo=0,hi=U(initial)+1;while(lo<hi){auto m=lo+(hi-lo+1)/2;if(ok(m))lo=m;else\
    \ hi=m-1;}return BottleExchangeTotal{initial+lo,lo};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RisingEmptyBottleCost.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RisingEmptyBottleCost.hpp
layout: document
title: "\u5024\u4E0A\u304C\u308A\u3059\u308B\u7A7A\u74F6\u4EA4\u63DB\u3067\u98F2\u3081\
  \u308B\u672C\u6570\u3092\u307E\u3068\u3081\u3066\u8A08\u7B97\u3059\u308B"
---

初めに満瓶があり、飲んでできた空瓶を所定本数渡せば新たな満瓶一本と交換できる。交換のたび次の要求本数が一定量増える。 飲める最大本数と交換回数を求める。永久に交換できる場合は区別する。

## API

`rising_empty_bottle_cost(initial,fee,step)`。全て非負32ビット、初回要求は1以上。有限なら `drinks,exchanges`、無限なら `nullopt`。

~~~cpp
#include "daily/algorithm/RisingEmptyBottleCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=rising_empty_bottle_cost(13,6,1); assert(z && z->drinks==15 && z->exchanges==2);
}
~~~

## 正当性と計算量

交換後に飲めば空瓶一つが戻る。$k$ 回交換すると累計消費は $k(f-1)+d k(k-1)/2$。各交換直後は空瓶を少なくとも一つ残す必要があり、累計消費が初期本数より小さいことが必要十分。単調性から二分探索する。初回要求1・値上げ0だけは初期瓶があれば無限。

時間 $O(\log(N+2))$、空間 $O(1)$。$N$ は初期本数。
