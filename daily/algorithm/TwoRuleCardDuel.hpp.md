---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_05_samples.cpp
    title: tests/multiset_expansion_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRuleCardDuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRuleCardDuel.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoRuleCardDuel.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRuleCardDuel.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct SignedDuelPlan{std::size_t wins;std::vector<std::size_t> cards;};\n\
    inline SignedDuelPlan high_low_card_duels(std::span<const std::int32_t> high,std::span<const\
    \ std::int32_t> low,std::span<const std::int32_t> hand){\n    const auto n=hand.size();if(high.size()>n\
    \ || low.size()!=n-high.size())throw std::invalid_argument(\"round count\");\n\
    \    std::vector<std::size_t> ids(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return hand[i]<hand[j];});SignedDuelPlan p{0,std::vector<std::size_t>(n,n)};\n\
    \    auto phase=[&](auto foes,std::vector<std::size_t> deck,std::size_t off,bool\
    \ higher){\n        std::vector<std::size_t> ord(foes.size());std::iota(ord.begin(),ord.end(),std::size_t{0});\n\
    \        std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return higher?foes[i]<foes[j]:foes[i]>foes[j];});if(!higher)std::reverse(deck.begin(),deck.end());\n\
    \        std::size_t next=0;std::vector<std::size_t> spare;\n        for(auto\
    \ i:ord){while(next<deck.size() && !(higher?hand[deck[next]]>foes[i]:hand[deck[next]]<foes[i]))spare.push_back(deck[next++]);\n\
    \            if(next<deck.size()){p.cards[off+i]=deck[next++];++p.wins;}}\n  \
    \      for(auto i:ord)if(p.cards[off+i]==n){p.cards[off+i]=spare.back();spare.pop_back();}\n\
    \    };\n    phase(high,std::vector<std::size_t>(ids.begin()+low.size(),ids.end()),0,true);\n\
    \    phase(low,std::vector<std::size_t>(ids.begin(),ids.begin()+low.size()),high.size(),false);\n\
    \    return p;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRuleCardDuel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRuleCardDuel.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct SignedDuelPlan{std::size_t wins;std::vector<std::size_t> cards;};\n\
    inline SignedDuelPlan high_low_card_duels(std::span<const std::int32_t> high,std::span<const\
    \ std::int32_t> low,std::span<const std::int32_t> hand){\n    const auto n=hand.size();if(high.size()>n\
    \ || low.size()!=n-high.size())throw std::invalid_argument(\"round count\");\n\
    \    std::vector<std::size_t> ids(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return hand[i]<hand[j];});SignedDuelPlan p{0,std::vector<std::size_t>(n,n)};\n\
    \    auto phase=[&](auto foes,std::vector<std::size_t> deck,std::size_t off,bool\
    \ higher){\n        std::vector<std::size_t> ord(foes.size());std::iota(ord.begin(),ord.end(),std::size_t{0});\n\
    \        std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return higher?foes[i]<foes[j]:foes[i]>foes[j];});if(!higher)std::reverse(deck.begin(),deck.end());\n\
    \        std::size_t next=0;std::vector<std::size_t> spare;\n        for(auto\
    \ i:ord){while(next<deck.size() && !(higher?hand[deck[next]]>foes[i]:hand[deck[next]]<foes[i]))spare.push_back(deck[next++]);\n\
    \            if(next<deck.size()){p.cards[off+i]=deck[next++];++p.wins;}}\n  \
    \      for(auto i:ord)if(p.cards[off+i]==n){p.cards[off+i]=spare.back();spare.pop_back();}\n\
    \    };\n    phase(high,std::vector<std::size_t>(ids.begin()+low.size(),ids.end()),0,true);\n\
    \    phase(low,std::vector<std::size_t>(ids.begin(),ids.begin()+low.size()),high.size(),false);\n\
    \    return p;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRuleCardDuel.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  - tests/multiset_expansion_05_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRuleCardDuel.hpp
layout: document
title: "\u5927\u5C0F\u6761\u4EF6\u304C\u6DF7\u5728\u3059\u308B\u4E8C\u5217\u9593\u306E\
  \u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0"
---

各位置 $i$ の値 $b_i$ と不等号の向きが与えられる。同数の値からなる列 $A$ の要素を重複なく各位置に割り当てる。厳密な大小条件が満たされた位置を数える。 条件を満たす位置数の最大値と割当を求める。

## API

`high_low_card_duels(high_rounds,low_rounds,hand)` は勝数と手札の元添字（大札ラウンド順、その後小札ラウンド順）。ラウンド数不一致は不正。重複値可。

~~~cpp
#include "daily/algorithm/TwoRuleCardDuel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{3,7},b{2,6},h{1,4,5,8}; auto p=high_low_card_duels(a,b,h); assert(p.wins==4);
}
~~~

## 正当性と計算量

大を出すラウンドには手札の大きい側を割り当ててよい。大小ラウンドで割当が逆なら、入れ替えるだけでどちらも悪化しない。各群では易しい相手から、勝てる最も弱いカードを貪欲に対応させる。この交換により後の難しい相手に必要な札を温存できる。残ったカードは負けるラウンドへ任意に配ってよい。

総ラウンド数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
