---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoSlotChambers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedTwoSlotChambers.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedTwoSlotChambers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoSlotChambers.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoSlotChambers{std::uint64_t numerator=0;std::vector<std::vector<std::size_t>>\
    \ rooms;};\ninline TwoSlotChambers balanced_two_slot_chambers(std::span<const\
    \ std::uint32_t> mass,std::uint32_t chambers){\n    using U=std::uint64_t;if(!chambers||chambers>1000000||mass.size()>2*std::size_t(chambers))throw\
    \ std::invalid_argument(\"room capacity\");std::vector<std::pair<std::uint32_t,std::size_t>>\
    \ p(2*std::size_t(chambers),{0,mass.size()});\n    U total=0;for(std::size_t i=0;i<mass.size();++i){p[i]={mass[i],i};total+=mass[i];}std::sort(p.begin(),p.end());TwoSlotChambers\
    \ out;out.rooms.resize(chambers);\n    for(std::size_t i=0;i<chambers;++i){auto\
    \ [a,ja]=p[i];auto [b,jb]=p[p.size()-1-i];if(ja!=mass.size())out.rooms[i].push_back(ja);if(jb!=mass.size())out.rooms[i].push_back(jb);\n\
    \        U scaled=(U(a)+b)*chambers,delta=scaled>=total?scaled-total:total-scaled;if(delta>std::numeric_limits<U>::max()-out.numerator)throw\
    \ std::overflow_error(\"chamber deviation\");out.numerator+=delta;}\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedTwoSlotChambers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoSlotChambers.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoSlotChambers{std::uint64_t numerator=0;std::vector<std::vector<std::size_t>>\
    \ rooms;};\ninline TwoSlotChambers balanced_two_slot_chambers(std::span<const\
    \ std::uint32_t> mass,std::uint32_t chambers){\n    using U=std::uint64_t;if(!chambers||chambers>1000000||mass.size()>2*std::size_t(chambers))throw\
    \ std::invalid_argument(\"room capacity\");std::vector<std::pair<std::uint32_t,std::size_t>>\
    \ p(2*std::size_t(chambers),{0,mass.size()});\n    U total=0;for(std::size_t i=0;i<mass.size();++i){p[i]={mass[i],i};total+=mass[i];}std::sort(p.begin(),p.end());TwoSlotChambers\
    \ out;out.rooms.resize(chambers);\n    for(std::size_t i=0;i<chambers;++i){auto\
    \ [a,ja]=p[i];auto [b,jb]=p[p.size()-1-i];if(ja!=mass.size())out.rooms[i].push_back(ja);if(jb!=mass.size())out.rooms[i].push_back(jb);\n\
    \        U scaled=(U(a)+b)*chambers,delta=scaled>=total?scaled-total:total-scaled;if(delta>std::numeric_limits<U>::max()-out.numerator)throw\
    \ std::overflow_error(\"chamber deviation\");out.numerator+=delta;}\n    return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedTwoSlotChambers.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedTwoSlotChambers.hpp
layout: document
title: "\u5404\u7D44\u30B5\u30A4\u30BA 2 \u4EE5\u4E0B\u306E\u5206\u5272\u3067\u7D44\
  \u548C\u3068\u5E73\u5747\u306E\u7D76\u5BFE\u5DEE\u7DCF\u548C\u3092\u6700\u5C0F\u5316"
---

質量のある品を、各室に高々二品ずつ全て割り当てる。室内の総質量と全室平均との絶対差を各室で取る。 絶対差の総和を最小にする部屋割りと、最小値の厳密な分子を返す。

## API

`balanced_two_slot_chambers(mass,c)`。1..100万室、非負32ビット質量、品数は $2C$ 以下。結果の `rooms` は元添字、`numerator/C` が偏差総和。分子が64ビットを超すと `overflow_error`。

~~~cpp
#include "daily/algorithm/BalancedTwoSlotChambers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> m{8,7,5}; auto r=balanced_two_slot_chambers(m,2); assert(r.numerator==8 && r.rooms.size()==2);
}
~~~

## 正当性と計算量

空き枠を質量0の仮想品として補う。最軽と最重を組ませると、別々の相手と組む場合に比べ二つの組の重さが同じ総量のまま近づく。平均からの絶対差は凸なので両組の偏差和は増えない。繰り返して軽い側と重い側から一個ずつ取る組が最適となる。

時間 $O(C\log C)$、空間 $O(C)$。
