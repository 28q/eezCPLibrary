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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ModularDraftEqualityGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModularDraftEqualityGame.hpp
  bundledCode: "#line 2 \"daily/algorithm/ModularDraftEqualityGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ModularDraftEqualityGame.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\ninline bool modular_draft_second_equal(std::uint32_t m,\
    \ std::span<const std::uint32_t> a) {\n    if (m < 2 || a.size() % 2)\n      \
    \  throw std::invalid_argument(\"even number of cards and m>=2\");\n    auto width\
    \ = m % 2 ? m : m / 2;\n    std::map<std::uint32_t, bool> odd;\n    bool phase\
    \ = false;\n    for (auto x : a) {\n        auto r = x % m, c = r % width;\n \
    \       odd[c] = !odd[c];\n        phase ^= r >= width;\n    }\n    for (auto\
    \ [_, v] : odd)\n        if (v)\n            return false;\n    return !phase;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModularDraftEqualityGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ModularDraftEqualityGame.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\ninline bool modular_draft_second_equal(std::uint32_t m,\
    \ std::span<const std::uint32_t> a) {\n    if (m < 2 || a.size() % 2)\n      \
    \  throw std::invalid_argument(\"even number of cards and m>=2\");\n    auto width\
    \ = m % 2 ? m : m / 2;\n    std::map<std::uint32_t, bool> odd;\n    bool phase\
    \ = false;\n    for (auto x : a) {\n        auto r = x % m, c = r % width;\n \
    \       odd[c] = !odd[c];\n        phase ^= r >= width;\n    }\n    for (auto\
    \ [_, v] : odd)\n        if (v)\n            return false;\n    return !phase;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ModularDraftEqualityGame.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ModularDraftEqualityGame.hpp
layout: document
title: "\u4EA4\u4E92\u306B\u6570\u3092\u53D6\u308B\u30C9\u30E9\u30D5\u30C8\u3067\u5F8C\
  \u624B\u304C\u4E21\u8005\u306E\u5408\u8A08\u3092\u6CD5M\u3067\u4E00\u81F4\u3055\u305B\
  \u3089\u308C\u308B\u304B\u5224\u5B9A\u3059\u308B"
---

偶数枚の公開整数カードを先手と後手が一枚ずつ交互に選んで取り切る。両者の合計の剰余が等しいと後手の勝ち、それ以外は先手の勝ち。 最善手どうしで後手が勝てるかを返す。

## API

`modular_draft_second_equal(modulus,cards)`。法は正の32ビットで2以上、札は非負32ビットで剰余に正規化する。空札なら後手勝ち。

~~~cpp
#include "daily/algorithm/ModularDraftEqualityGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,4,2,5}; assert(modular_draft_second_equal(6,a) && !modular_draft_second_equal(7,a));
}
~~~

## 正当性と計算量

加法で自分の負と等しい剰余の集合を $H$ と置く（奇数法なら0のみ、偶数法なら0と半周）。$H$ を法とする各類で札数が偶数なら、同じ類内でペアにして相手の相方を取れる。各ペアの差は向きによらず、非零の半周差ペアの個数の偶奇は半周側の札数で決まる。逆も残り枚数に関する帰納法で従う。過去の点差を含めても、後手勝ちには各類が偶数かつ、それらの固定差と過去差の和が0であることが必要。最初の二手後に各類が偶数となるには、現状態の奇数類は0か2個。2個なら先手がどちらの類からも始められ、後手は他方で応じるしかない。各札の半周成分は符号によらず一定なので、双方で勝つには両代表の差がその負と等しい必要があるが、それなら両代表は同じ類で矛盾する。奇数類0なら先手と後手は同じ類で取る必要があり、固定差条件に帰着する。

出現剰余数 $D$ として時間 $O(N\log(D+2))$、空間 $O(D)$。
