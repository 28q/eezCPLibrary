---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeadTrumpTrickWinner.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeadTrumpTrickWinner.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeadTrumpTrickWinner.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeadTrumpTrickWinner.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\n\
    lead_trump_trick_winner(std::span<const std::pair<std::uint32_t, std::int32_t>>\
    \ cards,\n                        std::optional<std::uint32_t> trump = std::nullopt)\
    \ {\n    if (cards.empty())\n        return std::nullopt;\n    auto key = [&](std::size_t\
    \ i) {\n        auto [s, r] = cards[i];\n        return std::pair<int, std::int32_t>{trump\
    \ && s == *trump ? 2 : s == cards[0].first ? 1 : 0, r};\n    };\n    std::size_t\
    \ win = 0;\n    for (std::size_t i = 1; i < cards.size(); ++i)\n        if (key(i)\
    \ > key(win))\n            win = i;\n    return win;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeadTrumpTrickWinner.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeadTrumpTrickWinner.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::size_t>\n\
    lead_trump_trick_winner(std::span<const std::pair<std::uint32_t, std::int32_t>>\
    \ cards,\n                        std::optional<std::uint32_t> trump = std::nullopt)\
    \ {\n    if (cards.empty())\n        return std::nullopt;\n    auto key = [&](std::size_t\
    \ i) {\n        auto [s, r] = cards[i];\n        return std::pair<int, std::int32_t>{trump\
    \ && s == *trump ? 2 : s == cards[0].first ? 1 : 0, r};\n    };\n    std::size_t\
    \ win = 0;\n    for (std::size_t i = 1; i < cards.size(); ++i)\n        if (key(i)\
    \ > key(win))\n            win = i;\n    return win;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeadTrumpTrickWinner.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeadTrumpTrickWinner.hpp
layout: document
title: "\u30EA\u30FC\u30C9\u30B9\u30FC\u30C8\u3068\u5207\u308A\u672D\u306E\u512A\u5148\
  \u9806\u4F4D\u3067\u5404\u30C8\u30EA\u30C3\u30AF\u306E\u52DD\u8005\u3092\u6C42\u3081\
  \u308B"
---

一巡のカードを出された順に並べる。切り札があれば切り札、なければ先頭のスートが勝候補で、その中の最高ランクが勝つ。同ランクは先出し優先。 勝者のカード添字を返す。切り札なしのゲームにも対応。

## API

`lead_trump_trick_winner(cards,trump)`。各カードは非負32ビットのスートと符号付き32ビットのランク。空手札は解なし。手持ちからのフォロー義務判定は行わない。

~~~cpp
#include "daily/algorithm/LeadTrumpTrickWinner.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::int32_t>> cards{ {1,9},{2,12},{3,2} }; assert(lead_trump_trick_winner(cards)==0 && lead_trump_trick_winner(cards,3)==2);
}
~~~

## 正当性と計算量

候補順序を、切り札・リードスート・その他の三階級、その中のランクの順と考える。先頭カードが必ずリードスートなので、その他が勝つことはない。現在の勝者より厳密に強いときだけ更新すれば先出し同点規則も保たれる。

一巡の枚数 $N$ に対し時間 $O(N)$、空間 $O(1)$。
