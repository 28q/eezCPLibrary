---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VatUpgradePour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VatUpgradePour.hpp
  bundledCode: "#line 2 \"daily/algorithm/VatUpgradePour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/VatUpgradePour.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_vat_actions_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_vat_actions_detail\ninline std::uint64_t minimum_vat_actions(std::span<const\
    \ std::uint32_t> buckets,\n                                         std::span<const\
    \ std::uint32_t> vat,\n                                         std::size_t event_limit\
    \ = 3000000) {\n    using namespace minimum_vat_actions_detail;\n\n    check(buckets.size());\n\
    \    check(vat.size());\n    if (buckets.size() != vat.size())\n        throw\
    \ std::invalid_argument(\"different lengths\");\n    U upgrades = 0;\n    bool\
    \ water = false;\n    std::map<U, U> drops;\n    std::size_t events = 0;\n   \
    \ for (std::size_t i = 0; i < vat.size(); ++i) {\n        U v = vat[i], b = buckets[i];\n\
    \        if (!v)\n            continue;\n        water = true;\n        if (v\
    \ <= b)\n            continue;\n        upgrades += v - b;\n        U t = 1, old\
    \ = v - b;\n        while (old) {\n            U z = (v - 1) / t;\n          \
    \  if (!z)\n                break;\n            t = (v - 1) / z + 1;\n       \
    \     U required = (v - 1) / t + 1, now = required > b ? required - b : 0;\n \
    \           if (events == event_limit)\n                throw std::length_error(\"\
    quotient change limit\");\n            ++events;\n            drops[t] += old\
    \ - now;\n            old = now;\n        }\n    }\n    if (!water)\n        return\
    \ 0;\n    U best = upgrades + 1;\n    for (auto [t, d] : drops) {\n        upgrades\
    \ -= d;\n        best = std::min(best, t + upgrades);\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VatUpgradePour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/VatUpgradePour.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_vat_actions_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_vat_actions_detail\ninline std::uint64_t minimum_vat_actions(std::span<const\
    \ std::uint32_t> buckets,\n                                         std::span<const\
    \ std::uint32_t> vat,\n                                         std::size_t event_limit\
    \ = 3000000) {\n    using namespace minimum_vat_actions_detail;\n\n    check(buckets.size());\n\
    \    check(vat.size());\n    if (buckets.size() != vat.size())\n        throw\
    \ std::invalid_argument(\"different lengths\");\n    U upgrades = 0;\n    bool\
    \ water = false;\n    std::map<U, U> drops;\n    std::size_t events = 0;\n   \
    \ for (std::size_t i = 0; i < vat.size(); ++i) {\n        U v = vat[i], b = buckets[i];\n\
    \        if (!v)\n            continue;\n        water = true;\n        if (v\
    \ <= b)\n            continue;\n        upgrades += v - b;\n        U t = 1, old\
    \ = v - b;\n        while (old) {\n            U z = (v - 1) / t;\n          \
    \  if (!z)\n                break;\n            t = (v - 1) / z + 1;\n       \
    \     U required = (v - 1) / t + 1, now = required > b ? required - b : 0;\n \
    \           if (events == event_limit)\n                throw std::length_error(\"\
    quotient change limit\");\n            ++events;\n            drops[t] += old\
    \ - now;\n            old = now;\n        }\n    }\n    if (!water)\n        return\
    \ 0;\n    U best = upgrades + 1;\n    for (auto [t, d] : drops) {\n        upgrades\
    \ -= d;\n        best = std::min(best, t + upgrades);\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/VatUpgradePour.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VatUpgradePour.hpp
layout: document
title: "\u500B\u5225\u5BB9\u91CF\u5897\u5206\u3068\u5168\u6210\u5206\u540C\u6642\u52A0\
  \u7B97\u306B\u3088\u308B\u4E0A\u9650\u5230\u9054\u306E\u6700\u5C11\u64CD\u4F5C\u6570"
---

バケツ $i$ の容量と水槽 $i$ の必要量がある。一手は 1 個のバケツ容量を 1 増やすか、全バケツで対応水槽へそれぞれ容量ぶんを注ぐ。 すべての水槽を必要量以上にする最少手数を求める。

## API

名前空間は `eez::daily`。`minimum_vat_actions(buckets,vat,event_limit=3000000)`。長さ不一致は `invalid_argument`。生成する商の変化点の延べ件数が上限超なら `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/VatUpgradePour.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_vat_actions(A{1,3},A{6,8})==4);
}
~~~

## 正当性と計算量

容量拡張は注水より前に移して損しない。注水を $t$ 回に固定すると、各槽の拡張費用は $\max(0,\lceil v_i/t\rceil-b_i)$。その総和は $t$ の増加で段階的に減る。$\lfloor(v_i-1)/t\rfloor$ の一定区間の末端を割り算で求め、変化点でだけ減分を集める。費用 $t$ 自体は狭義増加なので、一定区間の先頭だけ調べれば最適。

槽数 $N$、列挙した延べ変化点数 $E$ として時間 $O(N+E\log E)$、追加空間 $O(E)$。各槽の変化点は $O(\sqrt{v_i})$。 対数の引数は計算量表記では最低 2 とする。
