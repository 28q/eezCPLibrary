---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCardSupplement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCardSupplement.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdversarialCardSupplement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCardSupplement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint32_t> adversarial_card_supplement(std::span<const\
    \ std::uint32_t> opponent,\n                                                 \
    \               std::span<const std::uint32_t> own,\n                        \
    \                                        std::uint32_t deck, std::size_t wins)\
    \ {\n    using U = std::uint32_t;\n    auto n = opponent.size();\n    if (!n ||\
    \ n > 1000000 || own.size() != n - 1 || wins > n)\n        throw std::invalid_argument(\"\
    hands\");\n    std::vector<U> a(opponent.begin(), opponent.end()), b(own.begin(),\
    \ own.end()), occupied = a;\n    occupied.insert(occupied.end(), b.begin(), b.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::sort(b.begin(), b.end());\n    std::sort(occupied.begin(),\
    \ occupied.end());\n    if (!occupied.front() || occupied.back() > deck ||\n \
    \       std::adjacent_find(occupied.begin(), occupied.end()) != occupied.end())\n\
    \        throw std::invalid_argument(\"rank range or repetition\");\n    auto\
    \ enough = [&](U x) {\n        std::vector<U> p = b;\n        p.insert(std::lower_bound(p.begin(),\
    \ p.end(), x), x);\n        std::size_t loss = 0;\n        for (auto y : a)\n\
    \            if (loss < n && p[loss] <= y)\n                ++loss;\n        return\
    \ n - loss >= wins;\n    };\n    std::uint64_t l = 1, r = std::uint64_t(deck)\
    \ + 1;\n    while (l < r) {\n        auto m = l + (r - l) / 2;\n        if (enough(static_cast<U>(m)))\n\
    \            r = m;\n        else\n            l = m + 1;\n    }\n    for (auto\
    \ it = std::lower_bound(occupied.begin(), occupied.end(), l); it != occupied.end()\
    \ && *it == l;\n         ++it)\n        ++l;\n    if (l > deck)\n        return\
    \ std::nullopt;\n    return static_cast<U>(l);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCardSupplement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCardSupplement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint32_t> adversarial_card_supplement(std::span<const\
    \ std::uint32_t> opponent,\n                                                 \
    \               std::span<const std::uint32_t> own,\n                        \
    \                                        std::uint32_t deck, std::size_t wins)\
    \ {\n    using U = std::uint32_t;\n    auto n = opponent.size();\n    if (!n ||\
    \ n > 1000000 || own.size() != n - 1 || wins > n)\n        throw std::invalid_argument(\"\
    hands\");\n    std::vector<U> a(opponent.begin(), opponent.end()), b(own.begin(),\
    \ own.end()), occupied = a;\n    occupied.insert(occupied.end(), b.begin(), b.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::sort(b.begin(), b.end());\n    std::sort(occupied.begin(),\
    \ occupied.end());\n    if (!occupied.front() || occupied.back() > deck ||\n \
    \       std::adjacent_find(occupied.begin(), occupied.end()) != occupied.end())\n\
    \        throw std::invalid_argument(\"rank range or repetition\");\n    auto\
    \ enough = [&](U x) {\n        std::vector<U> p = b;\n        p.insert(std::lower_bound(p.begin(),\
    \ p.end(), x), x);\n        std::size_t loss = 0;\n        for (auto y : a)\n\
    \            if (loss < n && p[loss] <= y)\n                ++loss;\n        return\
    \ n - loss >= wins;\n    };\n    std::uint64_t l = 1, r = std::uint64_t(deck)\
    \ + 1;\n    while (l < r) {\n        auto m = l + (r - l) / 2;\n        if (enough(static_cast<U>(m)))\n\
    \            r = m;\n        else\n            l = m + 1;\n    }\n    for (auto\
    \ it = std::lower_bound(occupied.begin(), occupied.end(), l); it != occupied.end()\
    \ && *it == l;\n         ++it)\n        ++l;\n    if (l > deck)\n        return\
    \ std::nullopt;\n    return static_cast<U>(l);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdversarialCardSupplement.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialCardSupplement.hpp
layout: document
title: "\u3069\u3093\u306A\u30AB\u30FC\u30C9\u306E\u5BFE\u5FDC\u3067\u3082\u6307\u5B9A\
  \u52DD\u6570\u3092\u4FDD\u8A3C\u3059\u308B\u3001\u6700\u5C0F\u306E\u8FFD\u52A0\u672D\
  \u3092\u6C42\u3081\u308B"
---

相手の $N$ 枚、自分の $N-1$ 枚、デッキ最大値が与えられる。未使用の一枚を手札に追加し、一対一で比較する。 どの対応に対しても指定勝数以上になる最小の追加札を返す。存在しなければ解なし。

## API

`adversarial_card_supplement(opponent,own,deck,wins)`。実札は1〜deckの相異なる整数、相手の札は1〜100万枚。大きい方が勝つ。

~~~cpp
#include "daily/algorithm/AdversarialCardSupplement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{28,51,29},b{50,52}; assert(adversarial_card_supplement(a,b,52,2)==30);
}
~~~

## 正当性と計算量

相手札を昇順に見て、負かせる最弱の自札（同値も非勝ち）と組ませると非勝ちの最大組数になる。追加札を強くしても保証勝数は減らないため、仮に使用済みの札も許して境界を二分探索し、境界以上の未使用の最小順位を選ぶ。

枚数 $N$、最大順位 $D$ として時間 $O(N\log N+N\log(D+1))$、空間 $O(N)$。
