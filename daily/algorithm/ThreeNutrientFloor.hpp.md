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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNutrientFloor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeNutrientFloor.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeNutrientFloor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNutrientFloor.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NutrientFood{std::uint8_t kind;std::uint32_t\
    \ cost,amount;};\ninline std::uint64_t three_nutrient_floor(std::span<const NutrientFood>\
    \ foods,std::uint32_t budget){\n    using U=std::uint64_t;if(foods.size()>std::numeric_limits<std::uint32_t>::max()||U(budget)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"food table\");\n    std::array<std::vector<U>,3> table;for(auto&v:table)v.assign(std::size_t(budget)+1,0);\n\
    \    for(auto f:foods){if(f.kind>=3)throw std::out_of_range(\"nutrition kind\"\
    );auto&v=table[f.kind];if(f.cost>budget)continue;\n        for(std::size_t j=v.size();j-->f.cost;)v[j]=std::max(v[j],v[j-f.cost]+f.amount);}\n\
    \    U hi=std::min({table[0].back(),table[1].back(),table[2].back()}),lo=0;\n\
    \    while(lo<hi){U diff=hi-lo,v=lo+diff/2+diff%2,cost=0;for(auto const&t:table)cost+=U(std::lower_bound(t.begin(),t.end(),v)-t.begin());if(cost<=budget)lo=v;else\
    \ hi=v-1;}\n    return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeNutrientFloor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNutrientFloor.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct NutrientFood{std::uint8_t kind;std::uint32_t\
    \ cost,amount;};\ninline std::uint64_t three_nutrient_floor(std::span<const NutrientFood>\
    \ foods,std::uint32_t budget){\n    using U=std::uint64_t;if(foods.size()>std::numeric_limits<std::uint32_t>::max()||U(budget)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"food table\");\n    std::array<std::vector<U>,3> table;for(auto&v:table)v.assign(std::size_t(budget)+1,0);\n\
    \    for(auto f:foods){if(f.kind>=3)throw std::out_of_range(\"nutrition kind\"\
    );auto&v=table[f.kind];if(f.cost>budget)continue;\n        for(std::size_t j=v.size();j-->f.cost;)v[j]=std::max(v[j],v[j-f.cost]+f.amount);}\n\
    \    U hi=std::min({table[0].back(),table[1].back(),table[2].back()}),lo=0;\n\
    \    while(lo<hi){U diff=hi-lo,v=lo+diff/2+diff%2,cost=0;for(auto const&t:table)cost+=U(std::lower_bound(t.begin(),t.end(),v)-t.begin());if(cost<=budget)lo=v;else\
    \ hi=v-1;}\n    return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeNutrientFloor.hpp
  requiredBy:
  - tests/multiset_expansion_09_samples.cpp
  - tests/multiset_expansion_09.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeNutrientFloor.hpp
layout: document
title: "\u4E88\u7B97\u5185\u306E\u9078\u629E\u3067\u4E09\u7A2E\u985E\u306E\u5C5E\u6027\
  \u5225\u7DCF\u548C\u306E\u6700\u5C0F\u5024\u3092\u6700\u5927\u5316"
---

各食材は価格と栄養の種類一つ、栄養量を持つ。一つの食材は高々一度だけ選べる。 予算を超えずに得られる三種類の合計摂取量の最小値を最大化する。

## API

`three_nutrient_floor(foods,budget)`。`NutrientFood{kind,cost,amount}` で kind は0..2、価格・量・予算・食材数は非負32ビット。価格0可。

~~~cpp
#include "daily/algorithm/ThreeNutrientFloor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<NutrientFood> f{ {0,2,7},{1,1,6},{2,4,5} }; assert(three_nutrient_floor(f,7)==5);
}
~~~

## 正当性と計算量

種類ごとに0/1ナップサックを行い、各予算以下で達成できる最大栄養量の単調表を得る。試す最低量 $v$ に到達する最小費用を各表で下限検索し、三費用の合計で判定する。種類間の食材が独立だからこの費用は同時達成の最小費用。

食材数 $N$・予算 $B$・達成量上限 $V$ に対し時間 $O(N(B+1)+B+\log(V+2)\log(B+2))$、空間 $O(B+1)$。
