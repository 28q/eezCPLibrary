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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepresentativeValueRange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepresentativeValueRange.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepresentativeValueRange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepresentativeValueRange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RepresentativeValueRange{std::int32_t\
    \ low,high;std::vector<std::size_t> index;};\ninline std::optional<RepresentativeValueRange>\
    \ representative_range(const std::vector<std::vector<std::int32_t>>& bags){\n\
    \    if(bags.empty())return std::nullopt;\n    using Item=std::pair<std::int32_t,std::size_t>;std::vector<Item>\
    \ a;\n    for(std::size_t i=0;i<bags.size();++i){if(bags[i].empty())return std::nullopt;for(auto\
    \ v:bags[i])a.emplace_back(v,i);}\n    std::sort(a.begin(),a.end());std::size_t\
    \ covered=0,l=0;std::vector<std::size_t> cnt(bags.size());\n    RepresentativeValueRange\
    \ best{a.front().first,a.back().first,{}};\n    for(const auto& [high,g]:a){\n\
    \        if(!cnt[g]++)++covered;\n        while(covered==bags.size()){\n     \
    \       auto [low,j]=a[l++];auto width=std::int64_t(high)-low;\n            if(width<std::int64_t(best.high)-best.low){best.low=low;best.high=high;}\n\
    \            if(!--cnt[j])--covered;\n        }\n    }\n    for(const auto& bag:bags){auto\
    \ it=std::find_if(bag.begin(),bag.end(),[&](auto v){return best.low<=v && v<=best.high;});best.index.push_back(it-bag.begin());}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepresentativeValueRange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepresentativeValueRange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RepresentativeValueRange{std::int32_t\
    \ low,high;std::vector<std::size_t> index;};\ninline std::optional<RepresentativeValueRange>\
    \ representative_range(const std::vector<std::vector<std::int32_t>>& bags){\n\
    \    if(bags.empty())return std::nullopt;\n    using Item=std::pair<std::int32_t,std::size_t>;std::vector<Item>\
    \ a;\n    for(std::size_t i=0;i<bags.size();++i){if(bags[i].empty())return std::nullopt;for(auto\
    \ v:bags[i])a.emplace_back(v,i);}\n    std::sort(a.begin(),a.end());std::size_t\
    \ covered=0,l=0;std::vector<std::size_t> cnt(bags.size());\n    RepresentativeValueRange\
    \ best{a.front().first,a.back().first,{}};\n    for(const auto& [high,g]:a){\n\
    \        if(!cnt[g]++)++covered;\n        while(covered==bags.size()){\n     \
    \       auto [low,j]=a[l++];auto width=std::int64_t(high)-low;\n            if(width<std::int64_t(best.high)-best.low){best.low=low;best.high=high;}\n\
    \            if(!--cnt[j])--covered;\n        }\n    }\n    for(const auto& bag:bags){auto\
    \ it=std::find_if(bag.begin(),bag.end(),[&](auto v){return best.low<=v && v<=best.high;});best.index.push_back(it-bag.begin());}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepresentativeValueRange.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepresentativeValueRange.hpp
layout: document
title: "\u5404\u888B\u3092\u5C11\u306A\u304F\u3068\u3082\u4E00\u5EA6\u8986\u3046\u6700\
  \u77ED\u306E\u5024\u57DF\u3092\u6C42\u3081\u308B"
---

複数の整数袋が与えられる。各袋から 1 個ずつ代表を選ぶ。 全代表を含む幅最小の閉区間と各袋の代表添字を求める。

## API

`representative_range(bags)` は `optional<RepresentativeValueRange>`。空の袋がある場合・袋が 0 個の場合は解なし。同じ幅は左端の小さい方を採用する。

~~~cpp
#include "daily/algorithm/RepresentativeValueRange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {4,10,15,24,26},{0,9,12,20},{5,18,22,30} };
    auto p=representative_range(a); assert(p && p->low==20 && p->high==24);
}
~~~

## 正当性と計算量

全要素を値順にまとめ、右端を進めながら全袋を覆う限り左端を縮める。最適区間の両端は選んだ値でよく、各右端で最も狭い候補を必ず検査する。最良区間を得てから各袋を再走査する。

合計 $T$ 要素、袋数 $K$ に対し時間 $O(T\log T+K)$、空間 $O(T+K)$。

## 用途

CF1413C *Perform Easily* では、音符 $b_i$ と六つの弦の値 $a_j$ に対して、音符ごとの候補袋 $\{b_i-a_j\}$ を作る。各音符で使う弦を一つずつ選んで差の幅を最小化する問題は、この API の一回の呼び出しに帰着する（別の操作ではない）。
