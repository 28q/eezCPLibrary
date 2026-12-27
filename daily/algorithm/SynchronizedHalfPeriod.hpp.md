---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronizedHalfPeriod.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronizedHalfPeriod.hpp
  bundledCode: "#line 2 \"daily/algorithm/SynchronizedHalfPeriod.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronizedHalfPeriod.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nsynchronized_half_period(std::span<const std::uint64_t> a,\
    \ std::uint64_t k) {\n    using U = std::uint64_t;\n    if (a.empty() || !k ||\
    \ k > 1000000000000000000ULL)\n        throw std::invalid_argument(\"switch bounds\"\
    );\n    U t = *std::max_element(a.begin(), a.end());\n    if (t > 1000000000000000000ULL)\n\
    \        throw std::out_of_range(\"start time\");\n    U lo = 0, hi = k - 1;\n\
    \    for (U x : a) {\n        auto phase = (t - x) % (2 * k);\n        if (phase\
    \ < k)\n            hi = std::min(hi, k - 1 - phase);\n        else\n        \
    \    lo = std::max(lo, 2 * k - phase);\n    }\n    if (lo > hi)\n        return\
    \ std::nullopt;\n    return std::pair{t + lo, t + hi};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronizedHalfPeriod.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronizedHalfPeriod.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nsynchronized_half_period(std::span<const std::uint64_t> a,\
    \ std::uint64_t k) {\n    using U = std::uint64_t;\n    if (a.empty() || !k ||\
    \ k > 1000000000000000000ULL)\n        throw std::invalid_argument(\"switch bounds\"\
    );\n    U t = *std::max_element(a.begin(), a.end());\n    if (t > 1000000000000000000ULL)\n\
    \        throw std::out_of_range(\"start time\");\n    U lo = 0, hi = k - 1;\n\
    \    for (U x : a) {\n        auto phase = (t - x) % (2 * k);\n        if (phase\
    \ < k)\n            hi = std::min(hi, k - 1 - phase);\n        else\n        \
    \    lo = std::max(lo, 2 * k - phase);\n    }\n    if (lo > hi)\n        return\
    \ std::nullopt;\n    return std::pair{t + lo, t + hi};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SynchronizedHalfPeriod.hpp
  requiredBy:
  - tests/multiset_expansion_26_samples.cpp
  - tests/multiset_expansion_26.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SynchronizedHalfPeriod.hpp
layout: document
title: "\u958B\u59CB\u6642\u523B\u304C\u7570\u306A\u308B\u540C\u5468\u671F\u306E\u70B9\
  \u706F\u5668\u3059\u3079\u3066\u304C\u30AA\u30F3\u306B\u306A\u308B\u6700\u521D\u306E\
  \u533A\u9593\u3092\u6C42\u3081\u308B"
---

各装置は指定された整数時刻に点灯し、その後は $K$ 時刻オン、$K$ 時刻オフを繰り返す。全装置設置後の整数時刻を考える。 全装置が点灯する最初の閉区間を返す、存在しなければ解なし。

## API

`synchronized_half_period(starts,k)`。開始時刻と $K$ は $10^{18}$ 以下、装置は一台以上、$K$ は正。

~~~cpp
#include "daily/algorithm/SynchronizedHalfPeriod.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,2,3}; auto t=synchronized_half_period(a,3); assert(t && t->first==3 && t->second==3);
}
~~~

## 正当性と計算量

最後の開始時刻 $T$ の装置が点灯する最初の半周期 $[T,T+K-1]$ で十分。以後は全体が周期 $2K$ で繰り返す。この範囲で他装置のオン時刻は必ず一つの接頭区間か接尾区間になるため、位相差から両端だけを交差させる。

時間 $O(N)$、空間 $O(1)$。
