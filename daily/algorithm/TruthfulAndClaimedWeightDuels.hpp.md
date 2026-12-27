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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TruthfulAndClaimedWeightDuels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TruthfulAndClaimedWeightDuels.hpp
  bundledCode: "#line 2 \"daily/algorithm/TruthfulAndClaimedWeightDuels.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/TruthfulAndClaimedWeightDuels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct WeightDuelScores{std::size_t\
    \ truthful,claimed;};\ninline WeightDuelScores weight_duel_scores(std::vector<std::int64_t>\
    \ first,std::vector<std::int64_t> second){\n    if(first.size()!=second.size())throw\
    \ std::invalid_argument(\"equal sizes\");\n    std::sort(first.begin(),first.end());std::sort(second.begin(),second.end());\n\
    \    if(std::adjacent_find(first.begin(),first.end())!=first.end()||std::adjacent_find(second.begin(),second.end())!=second.end())throw\
    \ std::invalid_argument(\"distinct weights\");\n    for(std::size_t i=0,j=0;i<first.size()&&j<second.size();){if(first[i]==second[j])throw\
    \ std::invalid_argument(\"distinct weights\");if(first[i]<second[j])++i;else ++j;}\n\
    \    auto wins=[](auto const&a,auto const&b){std::size_t j=0;for(auto x:a)if(j<b.size()&&x>b[j])++j;return\
    \ j;};\n    return {first.size()-wins(second,first),wins(first,second)};\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TruthfulAndClaimedWeightDuels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TruthfulAndClaimedWeightDuels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct WeightDuelScores{std::size_t\
    \ truthful,claimed;};\ninline WeightDuelScores weight_duel_scores(std::vector<std::int64_t>\
    \ first,std::vector<std::int64_t> second){\n    if(first.size()!=second.size())throw\
    \ std::invalid_argument(\"equal sizes\");\n    std::sort(first.begin(),first.end());std::sort(second.begin(),second.end());\n\
    \    if(std::adjacent_find(first.begin(),first.end())!=first.end()||std::adjacent_find(second.begin(),second.end())!=second.end())throw\
    \ std::invalid_argument(\"distinct weights\");\n    for(std::size_t i=0,j=0;i<first.size()&&j<second.size();){if(first[i]==second[j])throw\
    \ std::invalid_argument(\"distinct weights\");if(first[i]<second[j])++i;else ++j;}\n\
    \    auto wins=[](auto const&a,auto const&b){std::size_t j=0;for(auto x:a)if(j<b.size()&&x>b[j])++j;return\
    \ j;};\n    return {first.size()-wins(second,first),wins(first,second)};\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TruthfulAndClaimedWeightDuels.hpp
  requiredBy:
  - tests/multiset_expansion_14_samples.cpp
  - tests/multiset_expansion_14.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TruthfulAndClaimedWeightDuels.hpp
layout: document
title: "\u91CD\u3055\u3092\u6B63\u76F4\u306B\u544A\u3052\u308B\u5834\u5408\u3068\u4EFB\
  \u610F\u306B\u5BA3\u8A00\u3059\u308B\u5834\u5408\u306E\u6700\u826F\u52DD\u6570\u3092\
  \u4E26\u3079\u3066\u6C42\u3081\u308B"
---

同枚数で重さが相異なる二組の石がある。先手は一枚を選んで重さを宣言し、後手は宣言より重い最小の石、なければ最軽の石を出す。得点は実際の重さで決まる。 先手が真の重さしか言えない場合と宣言を自由に選べる場合の最大得点を求める。

## API

`weight_duel_scores(first,second)`。重さは相対順のみを使う符号付き64ビット。全ての石の重みは互いに異なること。`truthful,claimed` を返す。

~~~cpp
#include "daily/algorithm/TruthfulAndClaimedWeightDuels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=weight_duel_scores({1,4},{2,3}); assert(s.truthful==1 && s.claimed==1);
}
~~~

## 正当性と計算量

正直戦の後手は、勝てるとき最小の勝ち札を使い、無理なら最軽を捨てる。この行動はどの提示順でも後手の最大勝数を保つ（最適な対応の二札を交換）。宣言自由なら後手の各札を前後の重みの間の宣言で引き出せるため、先手が勝てる対の最大マッチング数が答え。どちらの最大数も昇順で勝てる最小札を割り当てる。

枚数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
