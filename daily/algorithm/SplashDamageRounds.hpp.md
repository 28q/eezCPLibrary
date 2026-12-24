---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SplashDamageRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplashDamageRounds.hpp
  bundledCode: "#line 2 \"daily/algorithm/SplashDamageRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SplashDamageRounds.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_splash_damage_rounds_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_splash_damage_rounds_detail\ninline std::optional<std::uint64_t>\
    \ minimum_splash_damage_rounds(std::span<const std::uint32_t> hp,\n          \
    \                                                       std::uint32_t base,\n\
    \                                                                 std::uint32_t\
    \ extra) {\n    using namespace minimum_splash_damage_rounds_detail;\n\n    check(hp.size());\n\
    \    U hi = 0;\n    for (U x : hp)\n        hi += x;\n    if (!hi)\n        return\
    \ 0;\n    if (!base && !extra)\n        return std::nullopt;\n    auto ok = [&](U\
    \ rounds) {\n        U needs = 0;\n        for (U x : hp) {\n            if (!x\
    \ || (base && rounds >= (x + base - 1) / base))\n                continue;\n \
    \           if (!extra)\n                return false;\n            U rem = x\
    \ - rounds * base;\n            needs += (rem + extra - 1) / extra;\n        \
    \    if (needs > rounds)\n                return false;\n        }\n        return\
    \ true;\n    };\n    U lo = 0;\n    while (lo + 1 < hi) {\n        U mid = lo\
    \ + (hi - lo) / 2;\n        if (ok(mid))\n            hi = mid;\n        else\n\
    \            lo = mid;\n    }\n    return hi;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplashDamageRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SplashDamageRounds.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_splash_damage_rounds_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_splash_damage_rounds_detail\ninline std::optional<std::uint64_t>\
    \ minimum_splash_damage_rounds(std::span<const std::uint32_t> hp,\n          \
    \                                                       std::uint32_t base,\n\
    \                                                                 std::uint32_t\
    \ extra) {\n    using namespace minimum_splash_damage_rounds_detail;\n\n    check(hp.size());\n\
    \    U hi = 0;\n    for (U x : hp)\n        hi += x;\n    if (!hi)\n        return\
    \ 0;\n    if (!base && !extra)\n        return std::nullopt;\n    auto ok = [&](U\
    \ rounds) {\n        U needs = 0;\n        for (U x : hp) {\n            if (!x\
    \ || (base && rounds >= (x + base - 1) / base))\n                continue;\n \
    \           if (!extra)\n                return false;\n            U rem = x\
    \ - rounds * base;\n            needs += (rem + extra - 1) / extra;\n        \
    \    if (needs > rounds)\n                return false;\n        }\n        return\
    \ true;\n    };\n    U lo = 0;\n    while (lo + 1 < hi) {\n        U mid = lo\
    \ + (hi - lo) / 2;\n        if (ok(mid))\n            hi = mid;\n        else\n\
    \            lo = mid;\n    }\n    return hi;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SplashDamageRounds.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SplashDamageRounds.hpp
layout: document
title: "\u4E00\u6589\u30C0\u30E1\u30FC\u30B8\u3068\u5358\u4F53\u8FFD\u52A0\u30C0\u30E1\
  \u30FC\u30B8\u3067\u5168 HP \u3092\u5C3D\u304F\u3059"
---

各ラウンドは全員に $B$ ダメージ、選んだ 1 体には追加で $A$ ダメージを与える。負の HP は 0 と扱う。 全 HP を 0 にする最少ラウンド数を求める。

## API

名前空間は `eez::daily`。`minimum_splash_damage_rounds(hp,base,extra)`。両ダメージ 0 で正の HP がある場合だけ `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SplashDamageRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_splash_damage_rounds(A{8,9},2,3)==3);
}
~~~

## 正当性と計算量

ラウンド数 $r$ が使えるなら、一斉分を差し引いた各残余 $u$ は、その標的選択を $\lceil u/A\rceil$ 回必要とする。必要回数の和が $r$ 以下で必要十分。標的の選択順は無関係なので、不等式を二分探索する。$A=0$ は残余が 0 かだけで判定する。

要素数 $N$、HP 総和 $S$ に対して時間 $O(N\log S)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
