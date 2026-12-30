---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisplayGiftOrCash.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisplayGiftOrCash.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisplayGiftOrCash.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisplayGiftOrCash.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct GiftCashPlan{std::uint64_t\
    \ cost;std::vector<std::optional<std::size_t>> gift;};\ninline GiftCashPlan gift_or_cash(std::span<const\
    \ std::uint32_t> prices,std::span<const std::size_t> requests){\n    if(!std::is_sorted(prices.begin(),prices.end()))throw\
    \ std::invalid_argument(\"sorted gift prices required\");\n    for(auto k:requests)if(k>=prices.size())throw\
    \ std::out_of_range(\"gift index\");\n    std::vector<std::size_t> ids(requests.size());std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return requests[i]>requests[j];});\n    GiftCashPlan out{0,std::vector<std::optional<std::size_t>>(ids.size())};std::size_t\
    \ j=0;\n    for(auto i:ids){auto k=requests[i];auto cost=prices[k];if(j<=k &&\
    \ prices[j]<cost){cost=prices[j];out.gift[i]=j++;}\n        if(cost>std::numeric_limits<std::uint64_t>::max()-out.cost)throw\
    \ std::overflow_error(\"gift costs\");\n        out.cost+=cost;}\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisplayGiftOrCash.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisplayGiftOrCash.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct GiftCashPlan{std::uint64_t\
    \ cost;std::vector<std::optional<std::size_t>> gift;};\ninline GiftCashPlan gift_or_cash(std::span<const\
    \ std::uint32_t> prices,std::span<const std::size_t> requests){\n    if(!std::is_sorted(prices.begin(),prices.end()))throw\
    \ std::invalid_argument(\"sorted gift prices required\");\n    for(auto k:requests)if(k>=prices.size())throw\
    \ std::out_of_range(\"gift index\");\n    std::vector<std::size_t> ids(requests.size());std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return requests[i]>requests[j];});\n    GiftCashPlan out{0,std::vector<std::optional<std::size_t>>(ids.size())};std::size_t\
    \ j=0;\n    for(auto i:ids){auto k=requests[i];auto cost=prices[k];if(j<=k &&\
    \ prices[j]<cost){cost=prices[j];out.gift[i]=j++;}\n        if(cost>std::numeric_limits<std::uint64_t>::max()-out.cost)throw\
    \ std::overflow_error(\"gift costs\");\n        out.cost+=cost;}\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisplayGiftOrCash.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisplayGiftOrCash.hpp
layout: document
title: "\u5404\u8981\u7D20\u306E\u6DFB\u5B57\u4E0A\u9650\u4ED8\u304D\u4E00\u5BFE\u4E00\
  \u5272\u5F53\u3068\u500B\u5225\u306E\u4EE3\u66FF\u8CBB\u7528\u306E\u6700\u5C0F\u5316"
---

商品価格は番号順に非減少で、各実物の在庫は 1 個。希望番号 $k_i$ の人には番号 $j\le k_i$ の未使用品を買うか、$k_i$ 番商品の価格と同額の現金を渡せる。 全員に贈る最少支出と商品・現金の内訳を求める。

## API

`gift_or_cash(prices,requests)`。商品番号は0始まり。各人の `gift` が `nullopt` なら希望額の現金。値下がり順や不明な番号は不正。支出は64ビット以内。

~~~cpp
#include "daily/algorithm/DisplayGiftOrCash.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> prices{1,3,8}; std::vector<std::size_t> requests{2,2,0}; auto p=gift_or_cash(prices,requests); assert(p.cost==5);
}
~~~

## 正当性と計算量

現金代が高い人から順に処理する。今の最安未使用品がその人の希望額より安ければ割り当ててよい。もし他人に使っていたなら、今の人を現金から置き換えて他人に現金を渡しても支出は増えない。他の実物があれば、希望順位を満たす場合は入れ替え、満たさない場合は他人の現金額がその実物代以下なので現金に替える。誰も使っていなければ単にこの人を安くできる。

人数 $N$・商品数 $M$ として時間 $O(M+N\log N)$、追加空間 $O(N)$。
