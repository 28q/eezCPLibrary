---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_35.cpp
    title: tests/multiset_expansion_35.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_35_samples.cpp
    title: tests/multiset_expansion_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExhaustiveWishDistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExhaustiveWishDistribution.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExhaustiveWishDistribution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExhaustiveWishDistribution.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::optional<std::pair<std::size_t, std::vector<std::uint64_t>>>\n\
    exhaustive_wish_distribution(std::span<const std::uint64_t> a, std::uint64_t stock)\
    \ {\n    auto n = a.size();\n    if (!n && stock)\n        return std::nullopt;\n\
    \    std::vector<std::size_t> ord(n);\n    std::iota(ord.begin(), ord.end(), 0);\n\
    \    std::sort(ord.begin(), ord.end(), [&](auto i, auto j) { return a[i] < a[j];\
    \ });\n    std::vector<std::uint64_t> z(n);\n    std::size_t k = 0;\n    for (auto\
    \ i : ord) {\n        if (a[i] > stock)\n            break;\n        stock -=\
    \ a[i];\n        z[i] = a[i];\n        ++k;\n    }\n    if (stock) {\n       \
    \ if (k == n)\n            --k;\n        z[ord[k]] += stock;\n    }\n    return\
    \ std::pair{k, std::move(z)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExhaustiveWishDistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExhaustiveWishDistribution.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\ninline std::optional<std::pair<std::size_t, std::vector<std::uint64_t>>>\n\
    exhaustive_wish_distribution(std::span<const std::uint64_t> a, std::uint64_t stock)\
    \ {\n    auto n = a.size();\n    if (!n && stock)\n        return std::nullopt;\n\
    \    std::vector<std::size_t> ord(n);\n    std::iota(ord.begin(), ord.end(), 0);\n\
    \    std::sort(ord.begin(), ord.end(), [&](auto i, auto j) { return a[i] < a[j];\
    \ });\n    std::vector<std::uint64_t> z(n);\n    std::size_t k = 0;\n    for (auto\
    \ i : ord) {\n        if (a[i] > stock)\n            break;\n        stock -=\
    \ a[i];\n        z[i] = a[i];\n        ++k;\n    }\n    if (stock) {\n       \
    \ if (k == n)\n            --k;\n        z[ord[k]] += stock;\n    }\n    return\
    \ std::pair{k, std::move(z)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExhaustiveWishDistribution.hpp
  requiredBy:
  - tests/multiset_expansion_35.cpp
  - tests/multiset_expansion_35_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExhaustiveWishDistribution.hpp
layout: document
title: "\u975E\u8CA0\u6574\u6570\u306E\u6307\u5B9A\u7DCF\u548C\u914D\u5206\u3067\u76EE\
  \u6A19\u5024\u3068\u306E\u4E00\u81F4\u6570\u3092\u6700\u5927\u5316"
---

非負の個別希望数と在庫がある。各人に任意の非負整数を配り、全在庫を配り切る。 希望をちょうど満たせた最大人数と、元の人数順での配分を返す。

## API

`exhaustive_wish_distribution(wishes,stock)`。空の受取人に正の在庫がある場合だけ解なし。

~~~cpp
#include "daily/algorithm/ExhaustiveWishDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{2,1,1};auto z=exhaustive_wish_distribution(a,5);assert(z && z->first==2);
}
~~~

## 正当性と計算量

少ない希望から満たすと同じ個数を満たすのに必要な在庫は最小。残りは未達者に渡す。全希望を達成しても在庫が余れば一人が必ず超過する。

時間 $O(N\log N)$、空間 $O(N)$。
