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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestBinomialCardPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestBinomialCardPair.hpp
  bundledCode: "#line 2 \"daily/algorithm/BestBinomialCardPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestBinomialCardPair.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<std::size_t,std::size_t>> best_binomial_card_pair(std::span<const\
    \ std::uint32_t> cards){\n    if(cards.size()<2)return std::nullopt;\n    auto\
    \ hi=std::size_t(std::max_element(cards.begin(),cards.end())-cards.begin()),pick=hi?0u:std::size_t(1);std::uint64_t\
    \ best=std::numeric_limits<std::uint64_t>::max();\n    for(std::size_t i=0;i<cards.size();++i)if(i!=hi){auto\
    \ v=std::uint64_t(2)*cards[i],n=std::uint64_t(cards[hi]);auto d=v<n?n-v:v-n;if(d<best){best=d;pick=i;}}\n\
    \    return std::pair{hi,pick};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestBinomialCardPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestBinomialCardPair.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<std::size_t,std::size_t>> best_binomial_card_pair(std::span<const\
    \ std::uint32_t> cards){\n    if(cards.size()<2)return std::nullopt;\n    auto\
    \ hi=std::size_t(std::max_element(cards.begin(),cards.end())-cards.begin()),pick=hi?0u:std::size_t(1);std::uint64_t\
    \ best=std::numeric_limits<std::uint64_t>::max();\n    for(std::size_t i=0;i<cards.size();++i)if(i!=hi){auto\
    \ v=std::uint64_t(2)*cards[i],n=std::uint64_t(cards[hi]);auto d=v<n?n-v:v-n;if(d<best){best=d;pick=i;}}\n\
    \    return std::pair{hi,pick};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BestBinomialCardPair.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestBinomialCardPair.hpp
layout: document
title: "\u4E8C\u679A\u306E\u6574\u6570\u672D\u3092\u4E8C\u9805\u4FC2\u6570\u306E\u4E0A\
  \u6BB5\u3068\u4E0B\u6BB5\u306B\u4F7F\u3044\u3001\u4FC2\u6570\u3092\u6700\u5927\u5316\
  \u3059\u308B"
---

非負整数札から異なる二枚を選び、$r\le n$ として二項係数 $\binom nr$ を作る。 最大の係数を与える上段・下段の元添字を返す。

## API

`best_binomial_card_pair(cards)` は非負32ビット入力。二枚未満なら `nullopt`。巨大な係数自体は計算しない。

~~~cpp
#include "daily/algorithm/BestBinomialCardPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{6,9,4,2,11}; auto p=best_binomial_card_pair(a); assert(p && a[p->first]==11 && a[p->second]==6);
}
~~~

## 正当性と計算量

下段 $r$ 固定なら上段は大きいほどよいので最大札を上段にできる。上段固定の二項係数は対称かつ中央まで単調増加するから、残りの札のうち $|2r-n|$ 最小の札を選べばよい。

時間 $O(N)$、空間 $O(1)$。
