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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnitOrHalvingWorkFees.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitOrHalvingWorkFees.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnitOrHalvingWorkFees.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitOrHalvingWorkFees.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct WorkFeePlan\
    \ {\n    std::uint64_t cost, units, halves;\n};\ninline WorkFeePlan unit_or_halving_work_fees(std::uint64_t\
    \ n, std::uint64_t m, std::uint32_t unit,\n                                  \
    \           std::uint32_t half) {\n    if (m > n || n > 1000000000000ULL || unit\
    \ > 1000000 || half > 1000000)\n        throw std::out_of_range(\"work fee domain\"\
    );\n    WorkFeePlan z{0, 0, 0};\n    while (n > m && n / 2 >= m) {\n        auto\
    \ k = n - n / 2;\n        if (k * unit <= half) {\n            z.cost += k * unit;\n\
    \            z.units += k;\n        } else {\n            z.cost += half;\n  \
    \          ++z.halves;\n        }\n        n /= 2;\n    }\n    z.cost += (n -\
    \ m) * unit;\n    z.units += n - m;\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitOrHalvingWorkFees.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitOrHalvingWorkFees.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct WorkFeePlan\
    \ {\n    std::uint64_t cost, units, halves;\n};\ninline WorkFeePlan unit_or_halving_work_fees(std::uint64_t\
    \ n, std::uint64_t m, std::uint32_t unit,\n                                  \
    \           std::uint32_t half) {\n    if (m > n || n > 1000000000000ULL || unit\
    \ > 1000000 || half > 1000000)\n        throw std::out_of_range(\"work fee domain\"\
    );\n    WorkFeePlan z{0, 0, 0};\n    while (n > m && n / 2 >= m) {\n        auto\
    \ k = n - n / 2;\n        if (k * unit <= half) {\n            z.cost += k * unit;\n\
    \            z.units += k;\n        } else {\n            z.cost += half;\n  \
    \          ++z.halves;\n        }\n        n /= 2;\n    }\n    z.cost += (n -\
    \ m) * unit;\n    z.units += n - m;\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnitOrHalvingWorkFees.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnitOrHalvingWorkFees.hpp
layout: document
title: "\u4E00\u4EF6\u305A\u3064\u524A\u6E1B\u307E\u305F\u306F\u5207\u6368\u3066\u534A\
  \u6E1B\u3057\u3066\u3061\u3087\u3046\u3069\u76EE\u6A19\u4EF6\u6570\u306B\u3059\u308B\
  \u6700\u5C0F\u6599\u91D1"
---

仕事が $N$ 件あり、一件削減と現在件数の切捨て半減に別々の非負固定費用がかかる。 目標 $M$ 件にする最小料金と、最適解の単位削減・半減の使用回数を返す。

## API

`unit_or_halving_work_fees(n,m,unit,half)`。$0\le m\le n\le 10^{12}$、各費用は100万以下。

~~~cpp
#include "daily/algorithm/UnitOrHalvingWorkFees.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=unit_or_halving_work_fees(100,5,1,10); assert(a.cost==37);
}
~~~

## 正当性と計算量

現在値の半分が目標以上なら、まず半分までを半減一回か単位削減で進める。後で初めて半減を使う解で半減前に行った単位削減は、先に半減した後に同じ地点まで進めても回数が増えない。半分が目標未満なら単位削減のみ。

時間 $O(\log(N+2))$、追加空間 $O(1)$。
