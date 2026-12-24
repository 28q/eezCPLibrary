---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedGiftEqualization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedGiftEqualization.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairedGiftEqualization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedGiftEqualization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace paired_gift_equalization_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace paired_gift_equalization_detail\n\
    inline std::uint64_t paired_gift_equalization(std::span<const std::uint32_t> a,\n\
    \                                              std::span<const std::uint32_t>\
    \ b) {\n    using namespace paired_gift_equalization_detail;\n\n    check(a.size());\n\
    \    check(b.size());\n    if (a.size() != b.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    if (a.empty())\n        return 0;\n    auto x = *std::min_element(a.begin(),\
    \ a.end()), y = *std::min_element(b.begin(), b.end());\n    U t = 0;\n    for\
    \ (std::size_t i = 0; i < a.size(); ++i)\n        t += std::max(a[i] - x, b[i]\
    \ - y);\n    return t;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedGiftEqualization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedGiftEqualization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace paired_gift_equalization_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace paired_gift_equalization_detail\n\
    inline std::uint64_t paired_gift_equalization(std::span<const std::uint32_t> a,\n\
    \                                              std::span<const std::uint32_t>\
    \ b) {\n    using namespace paired_gift_equalization_detail;\n\n    check(a.size());\n\
    \    check(b.size());\n    if (a.size() != b.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    if (a.empty())\n        return 0;\n    auto x = *std::min_element(a.begin(),\
    \ a.end()), y = *std::min_element(b.begin(), b.end());\n    U t = 0;\n    for\
    \ (std::size_t i = 0; i < a.size(); ++i)\n        t += std::max(a[i] - x, b[i]\
    \ - y);\n    return t;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairedGiftEqualization.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedGiftEqualization.hpp
layout: document
title: "\u540C\u4E00\u306E\u7BB1\u3067 2 \u7A2E\u306E\u54C1\u3092\u4E00\u7DD2\u306B\
  \u6E1B\u3089\u3057\u3066\u5168\u7BB1\u3092\u305D\u308D\u3048\u308B"
---

各箱に品 A・品 B がある。一手は 1 箱だけで A を 1 減らす、B を 1 減らす、または両方を 1 減らす。 全箱の A 個数と B 個数をそれぞれ等しくする最少手数を求める。

## API

名前空間は `eez::daily`。`paired_gift_equalization(first,second)`。長さ不一致なら `invalid_argument`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/PairedGiftEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(paired_gift_equalization(A{1,4,2},A{3,1,4})==8);
}
~~~

## 正当性と計算量

共通目標はそれぞれ元の最小値より大きくできず、最小値をそのまま使えば費用が最小。一箱の余剰が $(u,v)$ のとき、一手で各種類は 1 ずつしか減らせないので $\max(u,v)$ が下界。同時に減らせるだけ減らせば達成でき、箱間で手は共有できない。

箱数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
