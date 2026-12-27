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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedSeatPromotions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReservedSeatPromotions.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReservedSeatPromotions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedSeatPromotions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SeatPromotionCounts{std::size_t rides,promotions;};\n\
    inline SeatPromotionCounts reserved_seat_promotions(std::size_t seats,std::span<const\
    \ std::pair<std::size_t,std::uint32_t>> tickets){\n    std::map<std::uint32_t,std::size_t>\
    \ customer;std::vector<std::size_t> count(seats);std::size_t rides=0;\n    for(auto\
    \ [s,c]:tickets){if(s>=seats)throw std::out_of_range(\"seat\");++count[s];rides=std::max(rides,++customer[c]);}std::size_t\
    \ prefix=0;\n    for(std::size_t i=0;i<seats;++i){prefix+=count[i];rides=std::max(rides,prefix/(i+1)+(prefix%(i+1)!=0));}\n\
    \    std::size_t prom=0;for(auto v:count)if(v>rides)prom+=v-rides;return {rides,prom};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReservedSeatPromotions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedSeatPromotions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SeatPromotionCounts{std::size_t rides,promotions;};\n\
    inline SeatPromotionCounts reserved_seat_promotions(std::size_t seats,std::span<const\
    \ std::pair<std::size_t,std::uint32_t>> tickets){\n    std::map<std::uint32_t,std::size_t>\
    \ customer;std::vector<std::size_t> count(seats);std::size_t rides=0;\n    for(auto\
    \ [s,c]:tickets){if(s>=seats)throw std::out_of_range(\"seat\");++count[s];rides=std::max(rides,++customer[c]);}std::size_t\
    \ prefix=0;\n    for(std::size_t i=0;i<seats;++i){prefix+=count[i];rides=std::max(rides,prefix/(i+1)+(prefix%(i+1)!=0));}\n\
    \    std::size_t prom=0;for(auto v:count)if(v>rides)prom+=v-rides;return {rides,prom};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReservedSeatPromotions.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReservedSeatPromotions.hpp
layout: document
title: "\u5E0C\u671B\u5E2D\u4ED8\u304D\u306E\u5238\u3092\u904B\u884C\u56DE\u306B\u5206\
  \u3051\u3001\u5FC5\u8981\u56DE\u6570\u3068\u524D\u5E2D\u3078\u306E\u6607\u683C\u6570\
  \u3092\u9806\u306B\u6700\u5C0F\u5316\u3059\u308B"
---

各券に顧客と希望席番号がある。一回の運行に各顧客・各席は一度まで。希望席か、それより小さい番号の席を使え、後者なら昇格一件と数える。 全券を使うための最少運行回数と、その回数における最少昇格数を返す。

## API

`reserved_seat_promotions(seat_count,tickets)`。各券は `{0始まり席,顧客番号}`。空なら両方0。

~~~cpp
#include "daily/algorithm/ReservedSeatPromotions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::uint32_t>> a{ {1,0},{1,1},{1,2} }; auto z=reserved_seat_promotions(2,a); assert(z.rides==2 && z.promotions==1);
}
~~~

## 正当性と計算量

同じ顧客の最大券数および、先頭 $j$ 席を希望する総数を $j$ で割り切り上げた値の最大が回数の下界 $R$。希望席に最大 $R$ 枚残し、超過分を前方の空きへ置けることは接頭辞条件から従う。顧客と割当済み席を二部グラフの両側にして各券を辺とすれば最大次数は $R$ 以下。二部多重グラフの辺彩色定理により $R$ 色、すなわち $R$ 回で運行できる。各席の超過分だけが昇格を強制され、この構成は下界通り。

券数 $N$、顧客種類 $C$、席数 $S$ として時間 $O(N\log(C+2)+S)$、空間 $O(C+S)$。
