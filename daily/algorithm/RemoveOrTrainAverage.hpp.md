---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RemoveOrTrainAverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemoveOrTrainAverage.hpp
  bundledCode: "#line 2 \"daily/algorithm/RemoveOrTrainAverage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RemoveOrTrainAverage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RemoveTrainAverage {\n    std::uint64_t numerator, denominator;\n\
    \    std::size_t removed;\n};\ninline RemoveTrainAverage remove_or_train_average(std::span<const\
    \ std::uint32_t> a, std::uint32_t cap,\n                                     \
    \             std::uint32_t budget) {\n    using U = std::uint64_t;\n    if (a.empty()\
    \ || a.size() > 100000 || cap > 100000000 || budget > 1000000000)\n        throw\
    \ std::out_of_range(\"training limits\");\n    std::vector<std::uint32_t> p(a.begin(),\
    \ a.end());\n    U sum = 0;\n    for (auto x : p) {\n        if (x > 100000000)\n\
    \            throw std::out_of_range(\"power limit\");\n        sum += x;\n  \
    \  }\n    std::sort(p.begin(), p.end());\n    RemoveTrainAverage z{0, 1, 0};\n\
    \    for (std::size_t r = 0; r < p.size() && r <= budget; ++r) {\n        U n\
    \ = p.size() - r, v = sum + std::min<U>(n * cap, budget - r);\n        if (!r\
    \ || v * z.denominator > z.numerator * n)\n            z = {v, n, r};\n      \
    \  sum -= p[r];\n    }\n    auto g = std::gcd(z.numerator, z.denominator);\n \
    \   z.numerator /= g;\n    z.denominator /= g;\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemoveOrTrainAverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RemoveOrTrainAverage.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RemoveTrainAverage {\n    std::uint64_t numerator, denominator;\n\
    \    std::size_t removed;\n};\ninline RemoveTrainAverage remove_or_train_average(std::span<const\
    \ std::uint32_t> a, std::uint32_t cap,\n                                     \
    \             std::uint32_t budget) {\n    using U = std::uint64_t;\n    if (a.empty()\
    \ || a.size() > 100000 || cap > 100000000 || budget > 1000000000)\n        throw\
    \ std::out_of_range(\"training limits\");\n    std::vector<std::uint32_t> p(a.begin(),\
    \ a.end());\n    U sum = 0;\n    for (auto x : p) {\n        if (x > 100000000)\n\
    \            throw std::out_of_range(\"power limit\");\n        sum += x;\n  \
    \  }\n    std::sort(p.begin(), p.end());\n    RemoveTrainAverage z{0, 1, 0};\n\
    \    for (std::size_t r = 0; r < p.size() && r <= budget; ++r) {\n        U n\
    \ = p.size() - r, v = sum + std::min<U>(n * cap, budget - r);\n        if (!r\
    \ || v * z.denominator > z.numerator * n)\n            z = {v, n, r};\n      \
    \  sum -= p[r];\n    }\n    auto g = std::gcd(z.numerator, z.denominator);\n \
    \   z.numerator /= g;\n    z.denominator /= g;\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RemoveOrTrainAverage.hpp
  requiredBy:
  - tests/multiset_expansion_25_samples.cpp
  - tests/multiset_expansion_25.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RemoveOrTrainAverage.hpp
layout: document
title: "\u4EBA\u3092\u4E00\u4EBA\u5916\u3059\u304B\u500B\u4EBA\u306B\u9650\u5EA6\u4ED8\
  \u304D\u306E\u5358\u4F4D\u8A13\u7DF4\u3092\u4F7F\u3044\u3001\u6B8B\u3063\u305F\u4EBA\
  \u306E\u5E73\u5747\u3092\u6700\u5927\u5316\u3059\u308B"
---

一操作で一人を除外するか、残す人一人の能力を1上げる。一人の上昇量に共通の上限があり、総操作予算内で少なくとも一人を残す。 達成できる最高平均を正確な分数で、除外人数とともに返す。

## API

`remove_or_train_average(values,cap,budget)`。1〜10万人、能力・個人上限は $10^8$ 以下、操作予算は $10^9$ 以下。

~~~cpp
#include "daily/algorithm/RemoveOrTrainAverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,9}; auto p=remove_or_train_average(a,3,2); assert(p.numerator==10 && p.denominator==1);
}
~~~

## 正当性と計算量

除外人数を決めると低い能力から除外するのが最適。残予算と個人上限の残人数倍の小さい方が、そのまま能力総和の上昇量。能力を整列して除外人数ごとに正確な有理数比較を行う。

時間 $O(N\log N)$、空間 $O(N)$。
