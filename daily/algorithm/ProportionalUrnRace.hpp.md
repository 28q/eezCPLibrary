---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalUrnRace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalUrnRace.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProportionalUrnRace.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalUrnRace.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<long\
    \ double> proportional_urn_race(std::array<unsigned,3> count,unsigned limit){\n\
    \    if(!limit||limit>150)throw std::invalid_argument(\"positive limit <=150\"\
    );\n    auto [a,b,c]=count;if(std::max({a,b,c})>=limit)return 0.L;if(!a&&!b&&!c)return\
    \ std::nullopt;\n    std::size_t w=limit+1;std::vector<long double> next(w*w),cur(w*w);\n\
    \    for(unsigned i=limit;i-->a;){for(unsigned j=limit;j-->b;)for(unsigned k=limit;k-->c;){auto\
    \ h=j*w+k;\n        cur[h]=1+(next[h]*i+cur[h+w]*j+cur[h+1]*k)/(i+j+k);}\n   \
    \     next.swap(cur);}return next[b*w+c];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalUrnRace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalUrnRace.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<long\
    \ double> proportional_urn_race(std::array<unsigned,3> count,unsigned limit){\n\
    \    if(!limit||limit>150)throw std::invalid_argument(\"positive limit <=150\"\
    );\n    auto [a,b,c]=count;if(std::max({a,b,c})>=limit)return 0.L;if(!a&&!b&&!c)return\
    \ std::nullopt;\n    std::size_t w=limit+1;std::vector<long double> next(w*w),cur(w*w);\n\
    \    for(unsigned i=limit;i-->a;){for(unsigned j=limit;j-->b;)for(unsigned k=limit;k-->c;){auto\
    \ h=j*w+k;\n        cur[h]=1+(next[h]*i+cur[h+w]*j+cur[h+1]*k)/(i+j+k);}\n   \
    \     next.swap(cur);}return next[b*w+c];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProportionalUrnRace.hpp
  requiredBy:
  - tests/multiset_expansion_14_samples.cpp
  - tests/multiset_expansion_14.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProportionalUrnRace.hpp
layout: document
title: "\u5F15\u3044\u305F\u8272\u3092\u4E00\u500B\u305A\u3064\u88DC\u5145\u3057\u3001\
  \u3069\u308C\u304B\u304C\u4E0A\u9650\u306B\u306A\u308B\u307E\u3067\u306E\u671F\u5F85\
  \u56DE\u6570\u3092\u6C42\u3081\u308B"
---

三色の玉から一個を等確率で引き、戻すとともに同色をもう一個入れる。各色の初期個数と共通の終了上限 $H$ が与えられる。 どれかの色が $H$ 個以上になるまでの期待抽選回数を返す。

## API

`proportional_urn_race(count,limit)`。上限は1..150。当初到達なら0、全色空なら `nullopt`。

~~~cpp
#include "daily/algorithm/ProportionalUrnRace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(proportional_urn_race({2,0,0},5)==3.L);
}
~~~

## 正当性と計算量

上限に達した状態の残り回数は0。未到達状態では1回に色 $i$ が増える確率が現在の個数 $a_i/\sum_j a_j$ なので、各遷移先の期待値の重み付き和に1を足す。各軸の個数が減る順に計算し、最初の軸は2面のみ保持する。

時間 $O(H^3)$、空間 $O(H^2)$。
