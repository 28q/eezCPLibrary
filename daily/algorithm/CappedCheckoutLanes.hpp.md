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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedCheckoutLanes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedCheckoutLanes.hpp
  bundledCode: "#line 2 \"daily/algorithm/CappedCheckoutLanes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedCheckoutLanes.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CheckoutLane{std::uint32_t capacity,per_item,setup;};\n\
    inline std::optional<std::uint64_t> earliest_capped_checkout(std::span<const CheckoutLane>\
    \ lanes,std::size_t r,std::uint64_t goal){\n    using U=std::uint64_t;U hi=0;for(auto\
    \ x:lanes){if(!x.per_item)throw std::invalid_argument(\"positive processing time\"\
    );hi=std::max(hi,U(x.setup)+U(x.capacity)*x.per_item);}if(!goal)return 0;\n  \
    \  r=std::min(r,lanes.size());auto enough=[&](U time){std::vector<U> capacity;capacity.reserve(lanes.size());for(auto\
    \ x:lanes)capacity.push_back(time<x.setup?0:std::min<U>(x.capacity,(time-x.setup)/x.per_item));\n\
    \        std::sort(capacity.rbegin(),capacity.rend());U need=goal;for(std::size_t\
    \ i=0;i<r;++i){if(capacity[i]>=need)return true;need-=capacity[i];}return false;};\n\
    \    if(!enough(hi))return std::nullopt;\n    U lo=0;while(lo<hi){U m=lo+(hi-lo)/2;if(enough(m))hi=m;else\
    \ lo=m+1;}return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedCheckoutLanes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedCheckoutLanes.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CheckoutLane{std::uint32_t capacity,per_item,setup;};\n\
    inline std::optional<std::uint64_t> earliest_capped_checkout(std::span<const CheckoutLane>\
    \ lanes,std::size_t r,std::uint64_t goal){\n    using U=std::uint64_t;U hi=0;for(auto\
    \ x:lanes){if(!x.per_item)throw std::invalid_argument(\"positive processing time\"\
    );hi=std::max(hi,U(x.setup)+U(x.capacity)*x.per_item);}if(!goal)return 0;\n  \
    \  r=std::min(r,lanes.size());auto enough=[&](U time){std::vector<U> capacity;capacity.reserve(lanes.size());for(auto\
    \ x:lanes)capacity.push_back(time<x.setup?0:std::min<U>(x.capacity,(time-x.setup)/x.per_item));\n\
    \        std::sort(capacity.rbegin(),capacity.rend());U need=goal;for(std::size_t\
    \ i=0;i<r;++i){if(capacity[i]>=need)return true;need-=capacity[i];}return false;};\n\
    \    if(!enough(hi))return std::nullopt;\n    U lo=0;while(lo<hi){U m=lo+(hi-lo)/2;if(enough(m))hi=m;else\
    \ lo=m+1;}return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedCheckoutLanes.hpp
  requiredBy:
  - tests/multiset_expansion_12_samples.cpp
  - tests/multiset_expansion_12.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedCheckoutLanes.hpp
layout: document
title: "\u9078\u3079\u308B\u30EC\u30B8\u6570\u3092\u5236\u9650\u3057\u3066\u6307\u5B9A\
  \u500B\u6570\u306E\u7CBE\u7B97\u304C\u7D42\u308F\u308B\u6700\u521D\u306E\u6642\u523B\
  \u3092\u6C42\u3081\u308B"
---

各レジは固定の準備時間後に一定時間ごとに一品を処理し、生涯の処理数にも上限がある。高々 $R$ 台を同時に選べる。 全レジ合計で目標個数が終わる最早時刻を求める。

## API

`earliest_capped_checkout(lanes,r,goal)`。各 `CheckoutLane{capacity,per_item,setup}` の要素は32ビット、per_item は正。目標0は0、全容量が足りなければ `nullopt`。

~~~cpp
#include "daily/algorithm/CappedCheckoutLanes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<CheckoutLane>a{ {3,2,2},{4,1,5} }; assert(earliest_capped_checkout(a,2,5)==8);
}
~~~

## 正当性と計算量

時刻 $t$ までの一台の能力は $t$ が準備時間 $p$ より前なら0、それ以降は $\min(m,\lfloor(t-p)/s\rfloor)$。上位 $R$ 台の能力和が希望数以上なら可能であり、これは時刻に対し単調。全台の処理完了時刻の最大までの範囲で二分探索する。

レジ数 $N$、上限時刻 $T$ として時間 $O(N\log(N+2)\log(T+2))$、空間 $O(N)$。
