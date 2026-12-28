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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingRosterTotalPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingRosterTotalPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/DoublingRosterTotalPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingRosterTotalPlan.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ doubling_roster_total_plan(std::uint32_t n) {\n    if (!n)\n        throw std::invalid_argument(\"\
    positive total\");\n    auto d = std::bit_width(n) - 1;\n    std::uint64_t rem\
    \ = n - 1, v = 1;\n    std::vector<std::uint32_t> z{1};\n    for (unsigned k =\
    \ d; k > 0; --k) {\n        v = std::min(2 * v, rem / k);\n        rem -= v;\n\
    \        z.push_back(static_cast<std::uint32_t>(v));\n    }\n    return z;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingRosterTotalPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingRosterTotalPlan.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ doubling_roster_total_plan(std::uint32_t n) {\n    if (!n)\n        throw std::invalid_argument(\"\
    positive total\");\n    auto d = std::bit_width(n) - 1;\n    std::uint64_t rem\
    \ = n - 1, v = 1;\n    std::vector<std::uint32_t> z{1};\n    for (unsigned k =\
    \ d; k > 0; --k) {\n        v = std::min(2 * v, rem / k);\n        rem -= v;\n\
    \        z.push_back(static_cast<std::uint32_t>(v));\n    }\n    return z;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoublingRosterTotalPlan.hpp
  requiredBy:
  - tests/multiset_expansion_38_samples.cpp
  - tests/multiset_expansion_38.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoublingRosterTotalPlan.hpp
layout: document
title: "\u4EBA\u6570\u3092\u524D\u65E5\u4EE5\u4E0A\u4E8C\u500D\u4EE5\u4E0B\u306B\u5897\
  \u3084\u3057\u3001\u5EF6\u3079\u4EBA\u6570\u3092\u76EE\u6A19\u306B\u3059\u308B\u6700\
  \u77ED\u8A08\u753B\u3092\u6C42\u3081\u308B"
---

初日は一人。翌日の人数は今日の人数以上かつその二倍以下の任意の整数にできる。初日を含む人数総和を $N$ にする。 日数が最少の、初日を含む人数列を返す。

## API

`doubling_roster_total_plan(n)`。正の32ビット延べ人数。

~~~cpp
#include "daily/algorithm/DoublingRosterTotalPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=doubling_roster_total_plan(9);assert(v.size()==4 && v[0]+v[1]+v[2]+v[3]==9);
}
~~~

## 正当性と計算量

追加 $d$ 日の最大延べ人数は $2^{d+1}-1$ なので、この上限が目標以上となる最小の $d$ を使う。残日数を $s$、残り合計を $R$ とし、次の人数を $\min(2c,\lfloor R/s\rfloor)$ にする。前者なら残りの最大容量を保つ。後者なら、その人数を保ち終盤だけ1増やせば余りを吸収できる。

時間・出力空間 $O(\log N)$。
