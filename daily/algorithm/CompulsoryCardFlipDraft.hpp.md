---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompulsoryCardFlipDraft.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompulsoryCardFlipDraft.hpp
  bundledCode: "#line 2 \"daily/algorithm/CompulsoryCardFlipDraft.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CompulsoryCardFlipDraft.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ compulsory_card_flip_draft(std::span<const std::pair<std::int32_t, std::int32_t>>\
    \ a) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"card count\"\
    );\n    std::int64_t sum = 0, loss = std::numeric_limits<std::int64_t>::max();\n\
    \    bool odd = false;\n    for (auto [x, y] : a) {\n        sum += std::max(x,\
    \ y);\n        auto d = std::int64_t(std::max(x, y)) - std::min(x, y);\n     \
    \   loss = std::min(loss, d);\n        odd ^= x > y;\n    }\n    return odd ?\
    \ sum - loss : sum;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompulsoryCardFlipDraft.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompulsoryCardFlipDraft.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ compulsory_card_flip_draft(std::span<const std::pair<std::int32_t, std::int32_t>>\
    \ a) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"card count\"\
    );\n    std::int64_t sum = 0, loss = std::numeric_limits<std::int64_t>::max();\n\
    \    bool odd = false;\n    for (auto [x, y] : a) {\n        sum += std::max(x,\
    \ y);\n        auto d = std::int64_t(std::max(x, y)) - std::min(x, y);\n     \
    \   loss = std::min(loss, d);\n        odd ^= x > y;\n    }\n    return odd ?\
    \ sum - loss : sum;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompulsoryCardFlipDraft.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompulsoryCardFlipDraft.hpp
layout: document
title: "\u4E00\u679A\u53CD\u8EE2\u3057\u3066\u304B\u3089\u4ED6\u65B9\u304C\u4EFB\u610F\
  \u306E\u4E00\u679A\u3092\u5F97\u308B\u516C\u958B\u30AB\u30FC\u30C9\u30B2\u30FC\u30E0\
  \u306E\u6700\u9069\u5F97\u70B9\u3092\u6C42\u3081\u308B"
---

各カードは両面に整数を持ち、すべて指定の面から始まる。最小化側が残る一枚を必ず裏返し、最大化側が任意の一枚を取り、現在の表の整数を得る。全カードで繰り返す。 双方最善での最大化側の合計得点を返す。

## API

`compulsory_card_flip_draft(cards)`。各対は初期表と裏の符号付き32ビット整数、100万枚以下。負値・同値を許し、空なら0。

~~~cpp
#include "daily/algorithm/CompulsoryCardFlipDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>>a{ {6,4},{2,1},{5,3} }; assert(compulsory_card_flip_draft(a)==12);
}
~~~

## 正当性と計算量

各カードで得たい側を良、反対を悪とする。初期の表の良面枚数が偶数なら、反転直後は奇数なので最大化側が良面を一枚取って偶数に戻し、全て良面で取れる。初期奇数なら最小化側が良面を毎回一枚反転し、全て良面で取り切ることを防げる。一方、面差最小の一枚だけ所望面を逆にすれば偶数戦略を使えるため、損は最小面差ちょうど。同値カードはどちらを良としても損0。

時間 $O(N)$、空間 $O(1)$。
