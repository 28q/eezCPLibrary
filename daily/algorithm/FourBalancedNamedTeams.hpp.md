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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FourBalancedNamedTeams.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourBalancedNamedTeams.hpp
  bundledCode: "#line 2 \"daily/algorithm/FourBalancedNamedTeams.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FourBalancedNamedTeams.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t four_balanced_named_teams(std::span<const\
    \ std::uint32_t> w,\n                                               std::uint32_t\
    \ mod = 998244353, unsigned sum_cap = 1000000) {\n    if (!mod)\n        throw\
    \ std::invalid_argument(\"positive modulus\");\n    std::uint64_t s = 0;\n   \
    \ for (auto x : w) {\n        if (!x)\n            throw std::invalid_argument(\"\
    positive weights\");\n        s += x;\n        if (s > sum_cap)\n            throw\
    \ std::length_error(\"team sum cap\");\n    }\n    if (w.size() < 4 || s % 2)\n\
    \        return 0;\n    auto h = static_cast<std::size_t>(s / 2);\n    std::vector<std::uint32_t>\
    \ d(h + 1);\n    d[0] = 1 % mod;\n    for (auto x : w)\n        if (x <= h) {\n\
    \            for (std::size_t j = h + 1; j-- > x;)\n                d[j] = static_cast<std::uint32_t>((std::uint64_t(d[j])\
    \ + d[j - x]) % mod);\n        }\n    std::uint64_t z = d[h];\n    return static_cast<std::uint32_t>(z\
    \ * ((z + std::uint64_t(mod) - 2 % mod) % mod) % mod);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourBalancedNamedTeams.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FourBalancedNamedTeams.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint32_t four_balanced_named_teams(std::span<const\
    \ std::uint32_t> w,\n                                               std::uint32_t\
    \ mod = 998244353, unsigned sum_cap = 1000000) {\n    if (!mod)\n        throw\
    \ std::invalid_argument(\"positive modulus\");\n    std::uint64_t s = 0;\n   \
    \ for (auto x : w) {\n        if (!x)\n            throw std::invalid_argument(\"\
    positive weights\");\n        s += x;\n        if (s > sum_cap)\n            throw\
    \ std::length_error(\"team sum cap\");\n    }\n    if (w.size() < 4 || s % 2)\n\
    \        return 0;\n    auto h = static_cast<std::size_t>(s / 2);\n    std::vector<std::uint32_t>\
    \ d(h + 1);\n    d[0] = 1 % mod;\n    for (auto x : w)\n        if (x <= h) {\n\
    \            for (std::size_t j = h + 1; j-- > x;)\n                d[j] = static_cast<std::uint32_t>((std::uint64_t(d[j])\
    \ + d[j - x]) % mod);\n        }\n    std::uint64_t z = d[h];\n    return static_cast<std::uint32_t>(z\
    \ * ((z + std::uint64_t(mod) - 2 % mod) % mod) % mod);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FourBalancedNamedTeams.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FourBalancedNamedTeams.hpp
layout: document
title: "\u56DB\u3064\u306E\u540D\u524D\u4ED8\u304D\u975E\u7A7A\u30C1\u30FC\u30E0\u306B\
  \u5206\u3051\u3001\u4E8C\u7D44\u305D\u308C\u305E\u308C\u306E\u6226\u529B\u3092\u4E00\
  \u81F4\u3055\u305B\u308B\u5272\u5F53\u6570\u3092\u6C42\u3081\u308B"
---

各人は正の整数戦力を持つ。全員を四つの区別する非空チームに配り、AとBの戦力合計、CとDの戦力合計をそれぞれ等しくする。 条件を満たす割当数を指定法で返す。

## API

`four_balanced_named_teams(weights,mod,sum_cap)`。正の32ビット戦力、任意の正の32ビット法。全戦力和の既定上限は100万。人数4未満なら0。

~~~cpp
#include "daily/algorithm/FourBalancedNamedTeams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,2,2}; assert(four_balanced_named_teams(a)==8);
}
~~~

## 正当性と計算量

各人に二つの独立な符号を付け、$(+,+),(-,-),(+,-),(-,+)$ をA,B,C,Dに対応させる。各符号列の重み付き和が両方0なら二組の等和と同値。等しい二分の符号列数を $Z$ とすれば空許可の答えは $Z^2$。正の戦力なので一組の片側が空なら両側空で、二つの空組の場合を各 $Z$ 通り引く。$Z$ は半分の和の部分集合DPで求まる。

戦力和 $S$ に対し時間 $O(NS)$、空間 $O(S)$。
