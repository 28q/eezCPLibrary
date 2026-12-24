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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaUnionRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaUnionRetention.hpp
  bundledCode: "#line 2 \"daily/algorithm/QuotaUnionRetention.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaUnionRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nnamespace maximum_retained_union_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_retained_union_detail\ninline std::optional<std::uint64_t>\
    \ maximum_retained_union(std::span<const std::uint32_t> p,\n                 \
    \                                          std::span<const std::uint32_t> q,\n\
    \                                                           std::uint32_t a, std::uint32_t\
    \ b) {\n    using namespace maximum_retained_union_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    if (a > p.size() || b > q.size())\n        return std::nullopt;\n\
    \    std::map<U, unsigned> tags;\n    for (auto x : p)\n        tags[x] |= 1;\n\
    \    for (auto x : q)\n        tags[x] |= 2;\n    U count[4] = {};\n    for (auto\
    \ [x, t] : tags) {\n        (void)x;\n        ++count[t];\n    }\n    U exclusive\
    \ = std::min<U>(a, count[1]) + std::min<U>(b, count[2]);\n    return exclusive\
    \ + std::min<U>(count[3], U(a) + b - exclusive);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaUnionRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaUnionRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nnamespace maximum_retained_union_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_retained_union_detail\ninline std::optional<std::uint64_t>\
    \ maximum_retained_union(std::span<const std::uint32_t> p,\n                 \
    \                                          std::span<const std::uint32_t> q,\n\
    \                                                           std::uint32_t a, std::uint32_t\
    \ b) {\n    using namespace maximum_retained_union_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    if (a > p.size() || b > q.size())\n        return std::nullopt;\n\
    \    std::map<U, unsigned> tags;\n    for (auto x : p)\n        tags[x] |= 1;\n\
    \    for (auto x : q)\n        tags[x] |= 2;\n    U count[4] = {};\n    for (auto\
    \ [x, t] : tags) {\n        (void)x;\n        ++count[t];\n    }\n    U exclusive\
    \ = std::min<U>(a, count[1]) + std::min<U>(b, count[2]);\n    return exclusive\
    \ + std::min<U>(count[3], U(a) + b - exclusive);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuotaUnionRetention.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuotaUnionRetention.hpp
layout: document
title: "2 \u888B\u304B\u3089\u6307\u5B9A\u500B\u6570\u3060\u3051\u6B8B\u3057\u3066\
  \u548C\u96C6\u5408\u306E\u7A2E\u985E\u6570\u3092\u6700\u5927\u306B\u3059\u308B"
---

2 袋 $P,Q$ からそれぞれちょうど $a,b$ 個を残し、残りを消す。 両袋を合わせたときの異なる値の数の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_retained_union(p,q,a,b)`。指定数を残せなければ `nullopt`。元の重複は個体として扱う。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/QuotaUnionRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_retained_union(A{1,1,2},A{2,3,4},1,2)==3);
}
~~~

## 正当性と計算量

専用の色はその袋でしか救えず、共通色の保存先はどちらでもよい。片側専用を枠まで優先し、残枠を共通色の保存に充てる。他方で共通色を救えず専用が余る解は、同じ側で交換して種類数を減らさず直せる。残る枠は元々の個体で埋められる。

総要素数 $N$、異なる色数 $D$ に対して時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
