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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueThreeStoneDuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueThreeStoneDuel.hpp
  bundledCode: "#line 2 \"daily/algorithm/ResidueThreeStoneDuel.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueThreeStoneDuel.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n\nnamespace eez::daily {\ninline bool residue_three_stone_duel(std::span<const\
    \ std::uint32_t> stones){\n    std::array<std::size_t,3> c{};for(auto x:stones)++c[x%3];\n\
    \    auto win=[&](std::size_t a,std::size_t b){if(!a)return false;--a;auto pairs=std::min(a,b);a-=pairs;b-=pairs;\n\
    \        auto used=std::size_t(1)+2*pairs+(a>0);if(a)--a;\n        return (a||b)&&((used%2+c[0]%2)%2==1);};return\
    \ win(c[1],c[2])||win(c[2],c[1]);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueThreeStoneDuel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueThreeStoneDuel.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n\nnamespace eez::daily {\ninline bool residue_three_stone_duel(std::span<const\
    \ std::uint32_t> stones){\n    std::array<std::size_t,3> c{};for(auto x:stones)++c[x%3];\n\
    \    auto win=[&](std::size_t a,std::size_t b){if(!a)return false;--a;auto pairs=std::min(a,b);a-=pairs;b-=pairs;\n\
    \        auto used=std::size_t(1)+2*pairs+(a>0);if(a)--a;\n        return (a||b)&&((used%2+c[0]%2)%2==1);};return\
    \ win(c[1],c[2])||win(c[2],c[1]);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ResidueThreeStoneDuel.hpp
  requiredBy:
  - tests/multiset_expansion_14.cpp
  - tests/multiset_expansion_14_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ResidueThreeStoneDuel.hpp
layout: document
title: "\u7D2F\u7A4D\u548C\u30923\u306E\u500D\u6570\u306B\u3057\u305F\u4EBA\u304C\u8CA0\
  \u3051\u308B\u77F3\u53D6\u308A\u3067\u5148\u624B\u304C\u52DD\u3066\u308B\u304B\u5224\
  \u5B9A\u3059\u308B"
---

二人が交互に袋から一個ずつ石を取る。今まで取った値の合計が3の倍数になれば、その手番の人が即座に負ける。袋が空になり誰も即敗北しなければ後手勝ち。 双方が最善を尽くした場合に先手が勝つかを返す。

## API

`residue_three_stone_duel(stones)`。非負32ビット石価値。空袋では後手勝ち。

~~~cpp
#include "daily/algorithm/ResidueThreeStoneDuel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1}; assert(residue_three_stone_duel(a));
}
~~~

## 正当性と計算量

先手は最初に余り1か2を選ぶ。初手1なら、その後の安全な非零列は（追加の1から始まる）1,2,1,2,…に強制される。0札は非零和を変えず安全なので、強制列のどこに挟んでも安全手の合計と手番の偶奇しか変わらない。使える非零札と全0札を使った後も石が残れば、次手が負ける。枯渇なら後手勝ち。初手2も交換して同様に調べる。

石数 $N$ で時間 $O(N)$、空間 $O(1)$。
