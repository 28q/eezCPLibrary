---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParityTargetRemovalGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityTargetRemovalGame.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParityTargetRemovalGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityTargetRemovalGame.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline bool\
    \ parity_target_removal_game(std::uint32_t odd, std::uint32_t even, std::uint64_t\
    \ k) {\n    std::uint64_t n = std::uint64_t(odd) + even;\n    if (k > n)\n   \
    \     throw std::invalid_argument(\"more remaining than available\");\n    auto\
    \ d = n - k;\n    if (!d)\n        return odd % 2;\n    if (!k)\n        return\
    \ false;\n    auto h = d / 2;\n    if (d % 2)\n        return odd > h && (k %\
    \ 2 || even > h);\n    return k % 2 && even <= h;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityTargetRemovalGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParityTargetRemovalGame.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline bool\
    \ parity_target_removal_game(std::uint32_t odd, std::uint32_t even, std::uint64_t\
    \ k) {\n    std::uint64_t n = std::uint64_t(odd) + even;\n    if (k > n)\n   \
    \     throw std::invalid_argument(\"more remaining than available\");\n    auto\
    \ d = n - k;\n    if (!d)\n        return odd % 2;\n    if (!k)\n        return\
    \ false;\n    auto h = d / 2;\n    if (d % 2)\n        return odd > h && (k %\
    \ 2 || even > h);\n    return k % 2 && even <= h;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParityTargetRemovalGame.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParityTargetRemovalGame.hpp
layout: document
title: "\u6307\u5B9A\u500B\u6570\u306B\u306A\u308B\u307E\u3067\u53CC\u65B9\u304C\u4E00\
  \u500B\u305A\u3064\u9664\u304F\u30B2\u30FC\u30E0\u3067\u3001\u6B8B\u308A\u7DCF\u548C\
  \u3092\u5947\u6570\u306B\u3067\u304D\u308B\u304B\u5224\u5B9A\u3059\u308B"
---

奇数・偶数の個数が与えられる。先手と後手が交互に一個除き、ちょうど $K$ 個を残す。先手は残りの和を奇数に、後手は偶数にすることを目指す。 双方最善の結果が奇数かを返す。

## API

`parity_target_removal_game(odd,even,k)`。個数は非負32ビット、残す個数は総数以下。

~~~cpp
#include "daily/algorithm/ParityTargetRemovalGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(parity_target_removal_game(2,1,1));
}
~~~

## 正当性と計算量

最後に選ぶ側は、両方の種類が残っていれば最終手で勝てる。同じ種類だけなら結果は既定：偶数のみなら偶数、奇数のみなら $K$ の偶奇である。相手が片方の種類を全て取り去れるかは自分の削除回数と在庫の比較で判定できる。両種類を残したい場合、自分の前半の手では個数の多い方を取り、相手が一方に集中しても最後の選択肢を保つ。

時間・空間 $O(1)$。
