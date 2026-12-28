---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightPricedBuyerLots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightPricedBuyerLots.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightPricedBuyerLots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightPricedBuyerLots.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::vector<std::optional<std::size_t>>>\nweight_priced_buyer_lots(std::span<const\
    \ std::uint32_t> w,\n                         std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> b) {\n    using U = std::uint64_t;\n    std::vector<std::size_t>\
    \ p(w.size()), q(b.size());\n    std::iota(p.begin(), p.end(), std::size_t{});\n\
    \    std::iota(q.begin(), q.end(), std::size_t{});\n    std::sort(p.begin(), p.end(),\
    \ [&](auto i, auto j) { return w[i] > w[j]; });\n    std::sort(q.begin(), q.end(),\
    \ [&](auto i, auto j) { return b[i].second > b[j].second; });\n    std::vector<std::optional<std::size_t>>\
    \ who(w.size());\n    U z = 0;\n    std::size_t t = 0;\n    for (auto j : q)\n\
    \        for (unsigned i = 0; i < b[j].first && t < p.size(); ++i) {\n       \
    \     auto x = p[t++];\n            auto d = U(w[x]) * b[j].second;\n        \
    \    if (d > std::numeric_limits<U>::max() - z)\n                throw std::overflow_error(\"\
    sale\");\n            z += d;\n            who[x] = j;\n        }\n    return\
    \ {z, who};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightPricedBuyerLots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightPricedBuyerLots.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::vector<std::optional<std::size_t>>>\nweight_priced_buyer_lots(std::span<const\
    \ std::uint32_t> w,\n                         std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> b) {\n    using U = std::uint64_t;\n    std::vector<std::size_t>\
    \ p(w.size()), q(b.size());\n    std::iota(p.begin(), p.end(), std::size_t{});\n\
    \    std::iota(q.begin(), q.end(), std::size_t{});\n    std::sort(p.begin(), p.end(),\
    \ [&](auto i, auto j) { return w[i] > w[j]; });\n    std::sort(q.begin(), q.end(),\
    \ [&](auto i, auto j) { return b[i].second > b[j].second; });\n    std::vector<std::optional<std::size_t>>\
    \ who(w.size());\n    U z = 0;\n    std::size_t t = 0;\n    for (auto j : q)\n\
    \        for (unsigned i = 0; i < b[j].first && t < p.size(); ++i) {\n       \
    \     auto x = p[t++];\n            auto d = U(w[x]) * b[j].second;\n        \
    \    if (d > std::numeric_limits<U>::max() - z)\n                throw std::overflow_error(\"\
    sale\");\n            z += d;\n            who[x] = j;\n        }\n    return\
    \ {z, who};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightPricedBuyerLots.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightPricedBuyerLots.hpp
layout: document
title: "\u91CD\u3055\u306E\u7570\u306A\u308B\u54C1\u3092\u500B\u6570\u4E0A\u9650\u4ED8\
  \u304D\u306E\u8CB7\u624B\u3078\u5272\u308A\u5F53\u3066\u3001\u5F93\u91CF\u4FA1\u683C\
  \u306E\u7DCF\u53CE\u5165\u3092\u6700\u5927\u5316\u3059\u308B"
---

品は不可分で重さを持つ。買手は個数上限を持ち、品の重さに自分の単価を掛けた額を払う。 最大収入と各品の売却先番号を返す。未販売の品は空。

## API

`weight_priced_buyer_lots(weight,buyers)`。買手は(個数上限,単価)。非負32ビット、売上が64ビットを超える場合は例外。

~~~cpp
#include "daily/algorithm/WeightPricedBuyerLots.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>w{1,5,3};std::vector<std::pair<std::uint32_t,std::uint32_t>>b{ {1,4},{1,2} };assert(weight_priced_buyer_lots(w,b).first==26);
}
~~~

## 正当性と計算量

価格が非負なので重い品から採用できる。二つの割当で重い品の単価が低ければ交換して損をしない。単価順の枠を個数だけ順に消費すれば、巨大な枠数を展開する必要はない。

品数 $N$、買手数 $M$ として時間 $O(N\log(N+2)+M\log(M+2))$、空間 $O(N+M)$。
