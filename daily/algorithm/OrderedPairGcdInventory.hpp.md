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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPairGcdInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPairGcdInventory.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedPairGcdInventory.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPairGcdInventory.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily {\n//\
    \ Recover the unique descending source bag, including zeros. The target is the\n\
    // full ordered-pair gcd table with its diagonal, flattened in any order.\ninline\
    \ std::optional<std::vector<std::uint32_t>>\nrecover_ordered_gcd_bag(std::span<const\
    \ std::uint32_t> table) {\n    auto isqrt = [](std::size_t v) {\n        std::size_t\
    \ lo = 0, hi = v;\n        while (lo < hi) {\n            const std::size_t m\
    \ = lo + (hi - lo) / 2 + 1;\n            if (m > v / m)\n                hi =\
    \ m - 1;\n            else\n                lo = m;\n        }\n        return\
    \ lo;\n    };\n    const std::size_t n = isqrt(table.size());\n    if (n * n !=\
    \ table.size())\n        return std::nullopt;\n    std::map<std::uint32_t, std::size_t>\
    \ left;\n    std::size_t zeros = 0;\n    for (auto v : table) {\n        if (v\
    \ == 0)\n            ++zeros;\n        else\n            ++left[v];\n    }\n \
    \   const std::size_t z = isqrt(zeros);\n    if (z * z != zeros)\n        return\
    \ std::nullopt;\n    auto take = [&](std::uint32_t v, std::size_t c) {\n     \
    \   auto it = left.find(v);\n        if (it == left.end() || it->second < c)\n\
    \            return false;\n        it->second -= c;\n        if (!it->second)\n\
    \            left.erase(it);\n        return true;\n    };\n    std::vector<std::uint32_t>\
    \ p;\n    p.reserve(n);\n    while (p.size() < n - z) {\n        if (left.empty())\n\
    \            return std::nullopt;\n        const auto x = left.rbegin()->first;\n\
    \        if (!take(x, 1 + 2 * z))\n            return std::nullopt;\n        for\
    \ (const auto y : p)\n            if (!take(std::gcd(x, y), 2))\n            \
    \    return std::nullopt;\n        p.push_back(x);\n    }\n    if (!left.empty())\n\
    \        return std::nullopt;\n    p.resize(n, 0);\n    return p;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPairGcdInventory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPairGcdInventory.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily {\n//\
    \ Recover the unique descending source bag, including zeros. The target is the\n\
    // full ordered-pair gcd table with its diagonal, flattened in any order.\ninline\
    \ std::optional<std::vector<std::uint32_t>>\nrecover_ordered_gcd_bag(std::span<const\
    \ std::uint32_t> table) {\n    auto isqrt = [](std::size_t v) {\n        std::size_t\
    \ lo = 0, hi = v;\n        while (lo < hi) {\n            const std::size_t m\
    \ = lo + (hi - lo) / 2 + 1;\n            if (m > v / m)\n                hi =\
    \ m - 1;\n            else\n                lo = m;\n        }\n        return\
    \ lo;\n    };\n    const std::size_t n = isqrt(table.size());\n    if (n * n !=\
    \ table.size())\n        return std::nullopt;\n    std::map<std::uint32_t, std::size_t>\
    \ left;\n    std::size_t zeros = 0;\n    for (auto v : table) {\n        if (v\
    \ == 0)\n            ++zeros;\n        else\n            ++left[v];\n    }\n \
    \   const std::size_t z = isqrt(zeros);\n    if (z * z != zeros)\n        return\
    \ std::nullopt;\n    auto take = [&](std::uint32_t v, std::size_t c) {\n     \
    \   auto it = left.find(v);\n        if (it == left.end() || it->second < c)\n\
    \            return false;\n        it->second -= c;\n        if (!it->second)\n\
    \            left.erase(it);\n        return true;\n    };\n    std::vector<std::uint32_t>\
    \ p;\n    p.reserve(n);\n    while (p.size() < n - z) {\n        if (left.empty())\n\
    \            return std::nullopt;\n        const auto x = left.rbegin()->first;\n\
    \        if (!take(x, 1 + 2 * z))\n            return std::nullopt;\n        for\
    \ (const auto y : p)\n            if (!take(std::gcd(x, y), 2))\n            \
    \    return std::nullopt;\n        p.push_back(x);\n    }\n    if (!left.empty())\n\
    \        return std::nullopt;\n    p.resize(n, 0);\n    return p;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedPairGcdInventory.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:43:15+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedPairGcdInventory.hpp
layout: document
title: "\u5168\u9806\u5E8F\u5BFE\u306E GCD \u8868\u304B\u3089\u5143\u306E\u591A\u91CD\
  \u96C6\u5408\u3092\u5FA9\u5143\u3059\u308B"
---

非負整数の多重集合 $P$ から、**対角を含む全順序対**について $\gcd(P_i,P_j)$ を一つずつ書き出し、順番を消す。与えられた多重集合 $Q$ がこの操作で生成できるかを判定し、可能なら元の $P$ を復元する。

## API

`eez::daily::recover_ordered_gcd_bag(table)` に、順不同の表を `std::span<const std::uint32_t>` で渡す。元の値を降順に並べたベクタを返し、不可能なら `std::nullopt`。元の順序は表からは決まらない。重複と 0 を許し、空表は空のベクタに復元する。正の値のみの例は [Codeforces 582A — GCD Table](https://codeforces.com/problemset/problem/582/A)。

~~~cpp
#include "daily/algorithm/OrderedPairGcdInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using A = std::vector<std::uint32_t>;
    const A q{0, 6, 10, 10, 2, 2, 6, 10, 6};
    auto p = eez::daily::recover_ordered_gcd_bag(q);
    assert(p && *p == (A{10, 6, 0}));
    assert(!eez::daily::recover_ordered_gcd_bag(A{0, 0, 1, 1}));
}
~~~

## 正当性と計算量

元の個数を $N$、0 の個数を $Z$ とすれば、表の要素数は $N^2$ で、0 は $Z^2$ 個ある。どちらかが平方数でないなら不可能。

復元済みの正数どうしの順序対、復元済みの正数と 0 の間の順序対、および全ての 0 同士の対を表から除いておく。残りの最大値 $x$ は未復元の正数の最大値に等しい。その数自身の対角が残っており、未復元の数が関わる GCD はそれを超えないからである。そこで対角と 0 との組を合わせて $x$ を $1+2Z$ 個取り除き、既知の各正数 $y$ に対して $\gcd(x,y)$ を 2 個取り除く。不足が出れば不可能。この過程は元の値を一意に決め、最後に表を過不足なく使い切れば生成可能である。

表の相異なる値の数を $D$、最大値を $V$ とすると時間 $O(N^2(\log D+\log V))$、入力を除く空間 $O(N+D)$。計算量表記では対数の引数は最低 2 とする。
