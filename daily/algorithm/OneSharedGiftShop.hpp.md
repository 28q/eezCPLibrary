---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneSharedGiftShop.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSharedGiftShop.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneSharedGiftShop.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneSharedGiftShop.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SharedGiftShopPlan {\n    std::int32_t threshold;\n\
    \    std::vector<std::size_t> shop;\n};\ninline SharedGiftShopPlan one_shared_gift_shop(std::span<const\
    \ std::vector<std::int32_t>> a) {\n    if (a.empty() || a[0].size() < 2)\n   \
    \     throw std::invalid_argument(\"store and recipient counts\");\n    auto n\
    \ = a[0].size();\n    std::vector<std::size_t> best(n);\n    std::int32_t shared\
    \ = std::numeric_limits<std::int32_t>::min();\n    std::size_t shop = 0, x = 0,\
    \ y = 1;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (a[i].size()\
    \ != n)\n            throw std::invalid_argument(\"rectangular table\");\n   \
    \     std::size_t u = 0, v = 1;\n        if (a[i][v] > a[i][u])\n            std::swap(u,\
    \ v);\n        for (std::size_t j = 0; j < n; ++j) {\n            if (a[i][j]\
    \ > a[best[j]][j])\n                best[j] = i;\n            if (j < 2)\n   \
    \             continue;\n            if (a[i][j] > a[i][u]) {\n              \
    \  v = u;\n                u = j;\n            } else if (a[i][j] > a[i][v])\n\
    \                v = j;\n        }\n        if (!i || a[i][v] > shared) {\n  \
    \          shop = i;\n            x = u;\n            y = v;\n            shared\
    \ = a[i][v];\n        }\n    }\n    auto ans = shared;\n    for (std::size_t j\
    \ = 0; j < n; ++j)\n        ans = std::min(ans, a[best[j]][j]);\n    best[x] =\
    \ best[y] = shop;\n    return {ans, std::move(best)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSharedGiftShop.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneSharedGiftShop.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SharedGiftShopPlan {\n    std::int32_t threshold;\n\
    \    std::vector<std::size_t> shop;\n};\ninline SharedGiftShopPlan one_shared_gift_shop(std::span<const\
    \ std::vector<std::int32_t>> a) {\n    if (a.empty() || a[0].size() < 2)\n   \
    \     throw std::invalid_argument(\"store and recipient counts\");\n    auto n\
    \ = a[0].size();\n    std::vector<std::size_t> best(n);\n    std::int32_t shared\
    \ = std::numeric_limits<std::int32_t>::min();\n    std::size_t shop = 0, x = 0,\
    \ y = 1;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (a[i].size()\
    \ != n)\n            throw std::invalid_argument(\"rectangular table\");\n   \
    \     std::size_t u = 0, v = 1;\n        if (a[i][v] > a[i][u])\n            std::swap(u,\
    \ v);\n        for (std::size_t j = 0; j < n; ++j) {\n            if (a[i][j]\
    \ > a[best[j]][j])\n                best[j] = i;\n            if (j < 2)\n   \
    \             continue;\n            if (a[i][j] > a[i][u]) {\n              \
    \  v = u;\n                u = j;\n            } else if (a[i][j] > a[i][v])\n\
    \                v = j;\n        }\n        if (!i || a[i][v] > shared) {\n  \
    \          shop = i;\n            x = u;\n            y = v;\n            shared\
    \ = a[i][v];\n        }\n    }\n    auto ans = shared;\n    for (std::size_t j\
    \ = 0; j < n; ++j)\n        ans = std::min(ans, a[best[j]][j]);\n    best[x] =\
    \ best[y] = shop;\n    return {ans, std::move(best)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneSharedGiftShop.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneSharedGiftShop.hpp
layout: document
title: "\u53D7\u53D6\u4EBA\u6570\u3088\u308A\u4E00\u3064\u5C11\u306A\u3044\u5E97\u6570\
  \u3067\u3001\u6700\u3082\u4F4E\u3044\u8D08\u308A\u7269\u306E\u6E80\u8DB3\u5EA6\u3092\
  \u6700\u5927\u5316\u3059\u308B"
---

店と受取人ごとの満足度表がある。各人へ一つずつ贈り、訪ねられる店数は人数 $N$ より一つ少ない。各店で複数人分を購入できる。 各人の満足度の最小値を最大化し、その値と店の割当を返す。

## API

`one_shared_gift_shop(joy)`。行は店、列は人。店1以上・人2以上・長方形表。満足度は符号付き32ビット。

~~~cpp
#include "daily/algorithm/OneSharedGiftShop.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> j{ {2,8,1},{4,3,6} }; assert(one_shared_gift_shop(j).threshold==4);
}
~~~

## 正当性と計算量

全員を閾値以上にするには、各列に閾値以上の値があり、さらに同じ行で二つ以上の列が閾値を超える（等号可）ことが必要。後者の二人を同店に割り当て残りは個々の最良店にすれば十分。従って各列最大の最小と、各行で二番目に大きい値の最大の、小さい方が最適。

店数 $M$、人数 $N$ に対し時間 $O(MN)$、空間 $O(N)$。
