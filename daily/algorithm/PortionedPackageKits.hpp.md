---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PortionedPackageKits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortionedPackageKits.hpp
  bundledCode: "#line 2 \"daily/algorithm/PortionedPackageKits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PortionedPackageKits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::size_t portion_kits(std::span<const std::uint32_t> recipe,const\
    \ std::vector<std::vector<std::uint32_t>>& packages){\n    if(recipe.empty()||recipe.size()!=packages.size())throw\
    \ std::invalid_argument(\"ingredients\");\n    using U=std::uint64_t;using I=std::pair<U,U>;\n\
    \    std::vector<std::vector<I>> lists(recipe.size());std::vector<std::size_t>\
    \ pos(recipe.size());\n    for(std::size_t i=0;i<recipe.size();++i){\n       \
    \ const U r=recipe[i];if(!r)throw std::invalid_argument(\"empty portion\");\n\
    \        for(U v:packages[i]){\n            U lo=std::max<U>(1,(10*v+11*r-1)/(11*r)),hi=10*v/(9*r);if(lo<=hi)lists[i].emplace_back(lo,hi);\n\
    \        }\n        std::sort(lists[i].begin(),lists[i].end());\n    }\n    std::size_t\
    \ answer=0;\n    for(;;){\n        U bound=1;\n        for(std::size_t i=0;i<lists.size();++i){if(pos[i]==lists[i].size())return\
    \ answer;bound=std::max(bound,lists[i][pos[i]].first);}\n        bool discarded=false;\n\
    \        for(std::size_t i=0;i<lists.size();++i)if(lists[i][pos[i]].second<bound){++pos[i];discarded=true;}\n\
    \        if(!discarded){for(auto& j:pos)++j;++answer;}\n    }\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortionedPackageKits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PortionedPackageKits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::size_t portion_kits(std::span<const std::uint32_t> recipe,const\
    \ std::vector<std::vector<std::uint32_t>>& packages){\n    if(recipe.empty()||recipe.size()!=packages.size())throw\
    \ std::invalid_argument(\"ingredients\");\n    using U=std::uint64_t;using I=std::pair<U,U>;\n\
    \    std::vector<std::vector<I>> lists(recipe.size());std::vector<std::size_t>\
    \ pos(recipe.size());\n    for(std::size_t i=0;i<recipe.size();++i){\n       \
    \ const U r=recipe[i];if(!r)throw std::invalid_argument(\"empty portion\");\n\
    \        for(U v:packages[i]){\n            U lo=std::max<U>(1,(10*v+11*r-1)/(11*r)),hi=10*v/(9*r);if(lo<=hi)lists[i].emplace_back(lo,hi);\n\
    \        }\n        std::sort(lists[i].begin(),lists[i].end());\n    }\n    std::size_t\
    \ answer=0;\n    for(;;){\n        U bound=1;\n        for(std::size_t i=0;i<lists.size();++i){if(pos[i]==lists[i].size())return\
    \ answer;bound=std::max(bound,lists[i][pos[i]].first);}\n        bool discarded=false;\n\
    \        for(std::size_t i=0;i<lists.size();++i)if(lists[i][pos[i]].second<bound){++pos[i];discarded=true;}\n\
    \        if(!discarded){for(auto& j:pos)++j;++answer;}\n    }\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PortionedPackageKits.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PortionedPackageKits.hpp
layout: document
title: "\u5404\u7A2E\u985E\u304B\u3089\u4E00\u3064\u305A\u3064\u9078\u3076\u5171\u901A\
  \u6574\u6570\u533A\u9593\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\uFF0890\u301C\
  110%\uFF09"
---

一人分に必要な各材料の重量と、材料別の不可分な袋の重さが与えられる。キットは各材料を未使用の 1 袋ずつ選び、同じ正整数 $s$ 人分の規定量の 90% 以上 110% 以下に収める。 互いに袋を共有しないキットの最大個数を求める。

## API

`portion_kits(recipe,packages)` は最大個数。規定量は正、袋の重さは非負32ビット。材料数 0・長さ不一致は不正。

~~~cpp
#include "daily/algorithm/PortionedPackageKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> r{100,50}; std::vector<std::vector<std::uint32_t>> q{ {90,220},{55,95} };
    assert(portion_kits(r,q)==2);
}
~~~

## 正当性と計算量

各袋は許容人数区間 $[\lceil10v/(11r)\rceil,\lfloor10v/(9r)\rfloor]$ を持つ。材料ごとに袋を重量順にすると両端とも単調である。各列の先頭の下限の最大を $s$ とする。上限が $s$ 未満の袋は、$s$ を強制する列の残りのどの袋とも使えず捨ててよい。全列が $s$ を含めたら先頭を組む。任意の最適キット集合を人数順に並べ、各材料の使用袋も重量順に付け直せる（逆転する 2 袋は区間の端の単調性により交換可）。最初のキットを先頭袋で置き換えても後続の袋は失われない。

材料数 $K$、袋の総数 $T$ として時間 $O(T\log T+KT+K)$、空間 $O(T+K)$。
