---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedTripReimbursements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedTripReimbursements.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoundedTripReimbursements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedTripReimbursements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct RoundedTripPlan\
    \ {\n    std::uint64_t transferred;\n    std::vector<std::uint64_t> final_paid;\n\
    };\ninline RoundedTripPlan rounded_trip_reimbursements(std::span<const std::uint64_t>\
    \ a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"traveler count\");\n    if (a.empty())\n        return {0,\
    \ {}};\n    std::vector<std::size_t> p(a.size());\n    U sum = 0;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n        if (a[i] > 1000000000000ULL)\n        \
    \    throw std::out_of_range(\"expense\");\n        sum += a[i];\n        p[i]\
    \ = i;\n    }\n    std::sort(p.begin(), p.end(), [&](auto x, auto y) { return\
    \ a[x] > a[y]; });\n    auto lo = sum / a.size(), extra = sum % a.size();\n  \
    \  RoundedTripPlan z{0, std::vector<U>(a.size())};\n    for (std::size_t j = 0;\
    \ j < p.size(); ++j) {\n        auto i = p[j];\n        U t = lo + (j < extra);\n\
    \        z.final_paid[i] = t;\n        if (a[i] > t)\n            z.transferred\
    \ += a[i] - t;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedTripReimbursements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedTripReimbursements.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct RoundedTripPlan\
    \ {\n    std::uint64_t transferred;\n    std::vector<std::uint64_t> final_paid;\n\
    };\ninline RoundedTripPlan rounded_trip_reimbursements(std::span<const std::uint64_t>\
    \ a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"traveler count\");\n    if (a.empty())\n        return {0,\
    \ {}};\n    std::vector<std::size_t> p(a.size());\n    U sum = 0;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n        if (a[i] > 1000000000000ULL)\n        \
    \    throw std::out_of_range(\"expense\");\n        sum += a[i];\n        p[i]\
    \ = i;\n    }\n    std::sort(p.begin(), p.end(), [&](auto x, auto y) { return\
    \ a[x] > a[y]; });\n    auto lo = sum / a.size(), extra = sum % a.size();\n  \
    \  RoundedTripPlan z{0, std::vector<U>(a.size())};\n    for (std::size_t j = 0;\
    \ j < p.size(); ++j) {\n        auto i = p[j];\n        U t = lo + (j < extra);\n\
    \        z.final_paid[i] = t;\n        if (a[i] > t)\n            z.transferred\
    \ += a[i] - t;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RoundedTripReimbursements.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundedTripReimbursements.hpp
layout: document
title: "\u6700\u7D42\u8CA0\u62C5\u3092\u4E00\u30BB\u30F3\u30C8\u4EE5\u5185\u306B\u305D\
  \u308D\u3048\u308B\u65C5\u884C\u7CBE\u7B97\u3067\u3001\u304A\u91D1\u3092\u52D5\u304B\
  \u3059\u7DCF\u91CF\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

各人の支払済み額を最小通貨単位の非負整数で与える。任意の二人間で、整数額の精算を行う。 最終負担の差を高々1にするときの最小移動金額と、達成できる各人の最終負担を返す。

## API

`rounded_trip_reimbursements(paid)`。各額 $10^{12}$ 以下、100万人以下。最終負担が元より小さければその差を受け取る人。

~~~cpp
#include "daily/algorithm/RoundedTripReimbursements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1000,2000,3000}; assert(rounded_trip_reimbursements(a).transferred==1000);
}
~~~

## 正当性と計算量

総額保存により最終負担は平均の床・天井の二値で、その人数も決まる。大きい最終負担を元支払額の大きい人に割り当てると絶対差総和は最小（逆のペアは交換できる）。受取る差の合計だけを、払う側と直接精算すればその金額で達成する。

時間 $O(N\log N)$、空間 $O(N)$。
