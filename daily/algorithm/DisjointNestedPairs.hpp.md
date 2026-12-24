---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNestedPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointNestedPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointNestedPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNestedPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_nested_pairs_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_nested_pairs_detail\ninline std::uint64_t maximum_nested_pairs(std::span<const\
    \ std::uint32_t> p, std::uint32_t r) {\n    using namespace maximum_nested_pairs_detail;\n\
    \n    check(p.size());\n    if (!r)\n        throw std::invalid_argument(\"positive\
    \ ratio required\");\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t i = 0;\n    for (std::size_t\
    \ j = (a.size() + 1) / 2; j < a.size() && i < a.size() / 2; ++j)\n        if (U(r)\
    \ * a[i] <= a[j])\n            ++i;\n    return i;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointNestedPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointNestedPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_nested_pairs_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_nested_pairs_detail\ninline std::uint64_t maximum_nested_pairs(std::span<const\
    \ std::uint32_t> p, std::uint32_t r) {\n    using namespace maximum_nested_pairs_detail;\n\
    \n    check(p.size());\n    if (!r)\n        throw std::invalid_argument(\"positive\
    \ ratio required\");\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t i = 0;\n    for (std::size_t\
    \ j = (a.size() + 1) / 2; j < a.size() && i < a.size() / 2; ++j)\n        if (U(r)\
    \ * a[i] <= a[j])\n            ++i;\n    return i;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointNestedPairs.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointNestedPairs.hpp
layout: document
title: "\u500D\u7387\u6761\u4EF6\u3092\u6E80\u305F\u3059\u5927\u5C0F\u306E\u7BB1\u3092\
  \ 1 \u5BFE 1 \u306B\u91CD\u306D\u308B"
---

箱を互いに重ならない大小のペアにし、内箱 $x$ に対し外箱 $y$ は $y\ge rx$ を満たす必要がある。箱を 2 段以上連鎖させない。 作れるペア数の最大値を返す。

## API

名前空間は `eez::daily`。`maximum_nested_pairs(sizes,r)`。倍率 $r\ge1$ が必要。0 なら `invalid_argument`。箱のサイズ自体は 0 でもよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DisjointNestedPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_nested_pairs(A{1,1,3,9},3)==2);
}
~~~

## 正当性と計算量

$k$ 組できるなら、内箱たちを最小 $k$ 個、外箱たちを最大 $k$ 個に置き換えても条件を損なわない。各組は昇順に対応させてよい（交差を解消できる）。従って前半を内箱候補、後半を外箱候補に固定し、最小の未使用内箱を収納できたとき最小の空き外箱に詰める。

箱数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
