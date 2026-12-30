---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SwappableBatteryRuntime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwappableBatteryRuntime.hpp
  bundledCode: "#line 2 \"daily/algorithm/SwappableBatteryRuntime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwappableBatteryRuntime.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t synchronized_battery_minutes(std::span<const\
    \ std::uint32_t> capacity, std::uint32_t devices) {\n    if (!devices) throw std::invalid_argument(\"\
    positive device count required\");\n    if (capacity.size() > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many batteries\");\n    std::uint64_t sum = 0;\n\
    \    for (auto x : capacity) sum += x;\n    std::uint64_t lo = 0, hi = sum / devices;\n\
    \    while (lo < hi) {\n        const auto mid = lo + (hi-lo+1)/2;\n        std::uint64_t\
    \ usable = 0;\n        for (auto x : capacity) usable += std::min<std::uint64_t>(x,\
    \ mid);\n        if (usable >= mid * devices) lo = mid; else hi = mid - 1;\n \
    \   }\n    return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwappableBatteryRuntime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SwappableBatteryRuntime.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t synchronized_battery_minutes(std::span<const\
    \ std::uint32_t> capacity, std::uint32_t devices) {\n    if (!devices) throw std::invalid_argument(\"\
    positive device count required\");\n    if (capacity.size() > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many batteries\");\n    std::uint64_t sum = 0;\n\
    \    for (auto x : capacity) sum += x;\n    std::uint64_t lo = 0, hi = sum / devices;\n\
    \    while (lo < hi) {\n        const auto mid = lo + (hi-lo+1)/2;\n        std::uint64_t\
    \ usable = 0;\n        for (auto x : capacity) usable += std::min<std::uint64_t>(x,\
    \ mid);\n        if (usable >= mid * devices) lo = mid; else hi = mid - 1;\n \
    \   }\n    return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SwappableBatteryRuntime.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwappableBatteryRuntime.hpp
layout: document
title: "K \u672C\u306E\u540C\u6642\u51E6\u7406\u3092\u5BB9\u91CF\u4ED8\u304D\u8CC7\
  \u6E90\u3067\u7D99\u7D9A\u3067\u304D\u308B\u6700\u5927\u6642\u9593"
---

容量の異なる資源がある。各整数時刻に相異なる $K$ 個の資源を選び、それぞれの残容量を 1 減らす。各時刻に選び直してよい。 非負残容量を保って毎時刻 $K$ 個を選べる最大整数時刻数を求める。

## API

`synchronized_battery_minutes(capacity, devices)` は `uint64_t` 分数を返す。$K=0$ は `invalid_argument`。電池は非負32ビット容量、個数は32ビット範囲内。電池が足りなければ 0。

~~~cpp
#include "daily/algorithm/SwappableBatteryRuntime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> cells{3,3,3};
    assert(synchronized_battery_minutes(cells,2)==4);
}
~~~

## 正当性と計算量

期間 $t$ では各電池を高々 $t$ 分しか使えないので、$\sum_i\min(a_i,t)\ge Kt$ が必要。逆にこの条件なら電池ごとの使用時間を合計 $Kt$ まで切り詰め、長さ $t$ の横列 $K$ 本に順に詰める。境界をまたいだ電池の前後は時刻が重ならないので実行できる。

総容量 $S$、電池数 $N$ として時間 $O(N\log(S+2))$、追加空間 $O(1)$。
