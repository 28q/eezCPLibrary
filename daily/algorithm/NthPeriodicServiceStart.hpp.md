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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NthPeriodicServiceStart.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NthPeriodicServiceStart.hpp
  bundledCode: "#line 2 \"daily/algorithm/NthPeriodicServiceStart.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NthPeriodicServiceStart.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PeriodicServiceStart{std::uint64_t time;std::size_t\
    \ server;};\ninline std::optional<PeriodicServiceStart> nth_periodic_service_start(std::span<const\
    \ std::uint64_t> periods,std::uint64_t ordinal){\n    using U=std::uint64_t;if(!ordinal)throw\
    \ std::invalid_argument(\"positive ordinal\");for(auto p:periods)if(!p)throw std::invalid_argument(\"\
    positive period\");if(periods.empty())return std::nullopt;\n    auto reached=[&](U\
    \ t){U left=ordinal;for(auto p:periods){U q=t/p;if(q>=left-1)return true;left-=q+1;}return\
    \ false;};\n    U lo=0,hi=std::numeric_limits<U>::max();if(!reached(hi))throw\
    \ std::overflow_error(\"service time\");while(lo<hi){U mid=lo+(hi-lo)/2;if(reached(mid))hi=mid;else\
    \ lo=mid+1;}\n    U rank=ordinal;if(lo)for(auto p:periods)rank-=1+(lo-1)/p;\n\
    \    for(std::size_t i=0;i<periods.size();++i)if(lo%periods[i]==0&&!--rank)return\
    \ PeriodicServiceStart{lo,i};\n    throw std::logic_error(\"periodic rank lost\"\
    );\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NthPeriodicServiceStart.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NthPeriodicServiceStart.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PeriodicServiceStart{std::uint64_t time;std::size_t\
    \ server;};\ninline std::optional<PeriodicServiceStart> nth_periodic_service_start(std::span<const\
    \ std::uint64_t> periods,std::uint64_t ordinal){\n    using U=std::uint64_t;if(!ordinal)throw\
    \ std::invalid_argument(\"positive ordinal\");for(auto p:periods)if(!p)throw std::invalid_argument(\"\
    positive period\");if(periods.empty())return std::nullopt;\n    auto reached=[&](U\
    \ t){U left=ordinal;for(auto p:periods){U q=t/p;if(q>=left-1)return true;left-=q+1;}return\
    \ false;};\n    U lo=0,hi=std::numeric_limits<U>::max();if(!reached(hi))throw\
    \ std::overflow_error(\"service time\");while(lo<hi){U mid=lo+(hi-lo)/2;if(reached(mid))hi=mid;else\
    \ lo=mid+1;}\n    U rank=ordinal;if(lo)for(auto p:periods)rank-=1+(lo-1)/p;\n\
    \    for(std::size_t i=0;i<periods.size();++i)if(lo%periods[i]==0&&!--rank)return\
    \ PeriodicServiceStart{lo,i};\n    throw std::logic_error(\"periodic rank lost\"\
    );\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NthPeriodicServiceStart.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NthPeriodicServiceStart.hpp
layout: document
title: "\u540C\u6642\u306B\u958B\u3044\u305F\u5468\u671F\u7A93\u53E3\u3067\u6307\u5B9A\
  \u756A\u306E\u5BA2\u304C\u547C\u3070\u308C\u308B\u6642\u523B\u3068\u62C5\u5F53\u3092\
  \u6C42\u3081\u308B"
---

全窓口は時刻0から休まず、窓口ごとの固定時間で次の受付を始める。複数窓口が同時に空けば元の窓口番号が小さい順に待ち客を呼ぶ。 指定した一始まりの受付番号について、開始時刻と担当窓口を求める。

## API

`nth_periodic_service_start(periods,ordinal)` は `time,server` を返す。窓口は0始まり、周期・番号は正64ビット。窓口なしは `nullopt`。開始時刻が64ビットを超す場合は例外。

~~~cpp
#include "daily/algorithm/NthPeriodicServiceStart.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> p{10,5}; auto r=nth_periodic_service_start(p,5); assert(r && r->server==1 && r->time==10);
}
~~~

## 正当性と計算量

時刻 $t$ までの窓口ごとの受付開始数は $1+\lfloor t/p_i\rfloor$。これらの和が希望番号以上になる最初の時刻を二分探索する。その直前までの人数を除き、時刻 $t$ に受付を開始する窓口を番号順に数えて該当者を特定する。

64ビット時刻では時間 $O(N)$（二分探索は最大64回）、空間 $O(1)$。
