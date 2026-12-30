---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_38.cpp
    title: tests/multiset_expansion_38.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_38_samples.cpp
    title: tests/multiset_expansion_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PaidPrefixPermutationInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaidPrefixPermutationInventory.hpp
  bundledCode: "#line 2 \"daily/algorithm/PaidPrefixPermutationInventory.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/PaidPrefixPermutationInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\npaid_prefix_permutation_inventory(std::vector<std::uint32_t>\
    \ a, std::uint32_t erase, std::uint32_t insert) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 1000000)\n        throw std::length_error(\"items\");\n  \
    \  std::sort(a.begin(), a.end());\n    if (!a.empty() && !a[0])\n        throw\
    \ std::invalid_argument(\"positive value\");\n    bool one = !a.empty() && a[0]\
    \ == 1;\n    std::pair<U, std::uint32_t> best{(a.size() - one) * U(erase) + (!one)\
    \ * U(insert), 1};\n    U k = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n\
    \        if (!i || a[i - 1] != a[i]) {\n            ++k;\n            U deleted\
    \ = (a.size() - k) * erase, holes = a[i] - k;\n            if (deleted <= best.first\
    \ && (!holes || insert <= (best.first - deleted) / holes))\n                best\
    \ = std::min(best, std::pair<U, std::uint32_t>{deleted + holes * insert, a[i]});\n\
    \        }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaidPrefixPermutationInventory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PaidPrefixPermutationInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\npaid_prefix_permutation_inventory(std::vector<std::uint32_t>\
    \ a, std::uint32_t erase, std::uint32_t insert) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 1000000)\n        throw std::length_error(\"items\");\n  \
    \  std::sort(a.begin(), a.end());\n    if (!a.empty() && !a[0])\n        throw\
    \ std::invalid_argument(\"positive value\");\n    bool one = !a.empty() && a[0]\
    \ == 1;\n    std::pair<U, std::uint32_t> best{(a.size() - one) * U(erase) + (!one)\
    \ * U(insert), 1};\n    U k = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n\
    \        if (!i || a[i - 1] != a[i]) {\n            ++k;\n            U deleted\
    \ = (a.size() - k) * erase, holes = a[i] - k;\n            if (deleted <= best.first\
    \ && (!holes || insert <= (best.first - deleted) / holes))\n                best\
    \ = std::min(best, std::pair<U, std::uint32_t>{deleted + holes * insert, a[i]});\n\
    \        }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PaidPrefixPermutationInventory.hpp
  requiredBy:
  - tests/multiset_expansion_38_samples.cpp
  - tests/multiset_expansion_38.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PaidPrefixPermutationInventory.hpp
layout: document
title: "\u591A\u91CD\u96C6\u5408\u306E\u633F\u5165\u30FB\u524A\u9664\u3067\u6B63\u6574\
  \u6570\u306E\u521D\u671F\u533A\u9593\u3092\u4F5C\u308B\u6700\u5C0F\u8CBB\u7528"
---

多重集合から一要素を一律費用で削除し、任意の正整数を一律費用で挿入できる。最終形はある $m\ge1$ に対し $1,\dots,m$ を一つずつ含む。 最小費用と、その達成形の最小の $m$ を返す。

## API

`paid_prefix_permutation_inventory(values,erase,insert)`。値は正の32ビット、100万件以下。入力が空でも最終形は空にできない。

~~~cpp
#include "daily/algorithm/PaidPrefixPermutationInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,3};auto z=paid_prefix_permutation_inventory(a,4,2);assert(z.first==6&&z.second==3);
}
~~~

## 正当性と計算量

終端 $m$ までの異なる既存値数を $u$ とすると削除 $N-u$ 回、挿入 $m-u$ 回。次の既存値に届くまで $u$ は変わらないので、候補は1と各既存値で十分。

時間 $O(N\log N)$、空間 $O(N)$。
