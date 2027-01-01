---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DelayedSupplyBatchCommitments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DelayedSupplyBatchCommitments.hpp
  bundledCode: "#line 2 \"daily/algorithm/DelayedSupplyBatchCommitments.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/DelayedSupplyBatchCommitments.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BatchCommitment\
    \ {\n    bool filled;\n    std::uint64_t closing_stock;\n};\ninline std::vector<BatchCommitment>\n\
    delayed_supply_batch_commitments(std::uint64_t stock,\n                      \
    \           std::span<const std::pair<std::uint32_t, std::uint32_t>> periods)\
    \ {\n    std::vector<BatchCommitment> result;\n    for (auto [arrive, demand]\
    \ : periods) {\n        bool ok = stock >= demand;\n        if (ok)\n        \
    \    stock -= demand;\n        if (arrive > std::numeric_limits<std::uint64_t>::max()\
    \ - stock)\n            throw std::overflow_error(\"closing stock\");\n      \
    \  stock += arrive;\n        result.push_back({ok, stock});\n    }\n    return\
    \ result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DelayedSupplyBatchCommitments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DelayedSupplyBatchCommitments.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BatchCommitment\
    \ {\n    bool filled;\n    std::uint64_t closing_stock;\n};\ninline std::vector<BatchCommitment>\n\
    delayed_supply_batch_commitments(std::uint64_t stock,\n                      \
    \           std::span<const std::pair<std::uint32_t, std::uint32_t>> periods)\
    \ {\n    std::vector<BatchCommitment> result;\n    for (auto [arrive, demand]\
    \ : periods) {\n        bool ok = stock >= demand;\n        if (ok)\n        \
    \    stock -= demand;\n        if (arrive > std::numeric_limits<std::uint64_t>::max()\
    \ - stock)\n            throw std::overflow_error(\"closing stock\");\n      \
    \  stock += arrive;\n        result.push_back({ok, stock});\n    }\n    return\
    \ result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DelayedSupplyBatchCommitments.hpp
  requiredBy:
  - tests/multiset_expansion_30.cpp
  - tests/multiset_expansion_30_samples.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DelayedSupplyBatchCommitments.hpp
layout: document
title: "\u5F53\u671F\u751F\u7523\u304C\u6B21\u671F\u304B\u3089\u4F7F\u3048\u308B\u5728\
  \u5EAB\u3067\u3001\u4E00\u62EC\u8981\u6C42\u306E\u6210\u7ACB\u53EF\u5426\u3092\u9806\
  \u306B\u6C42\u3081\u308B"
---

初期在庫、各期の入荷量と一括需要が与えられる。期首在庫で需要全量を満たせない場合、要求は取り消され、在庫を消費しない。当期入荷は判定後に届く。 各要求を満たせたかと、各期末の在庫を返す。

## API

`delayed_supply_batch_commitments(initial,periods)`。periodsは(期末入荷,期首需要)。在庫と個数は非負。64ビット在庫を超える場合は例外。

~~~cpp
#include "daily/algorithm/DelayedSupplyBatchCommitments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>p{ {5,4},{0,5} };auto z=delayed_supply_batch_commitments(0,p);assert(!z[0].filled && z[1].filled);
}
~~~

## 正当性と計算量

各期の期首に使える未消費在庫だけを保持する。需要未満では部分消費せず、足りる場合だけ需要を差し引く。この後に入荷を加えると次期開始時の在庫と一致する。

期数 $D$ に対し時間・出力空間 $O(D)$、出力以外 $O(1)$。
