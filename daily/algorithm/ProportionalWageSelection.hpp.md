---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalWageSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalWageSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProportionalWageSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalWageSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <numeric>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace minimum_proportional_pay_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_proportional_pay_detail\n\
    inline std::optional<std::pair<std::uint64_t, std::uint64_t>>\nminimum_proportional_pay(std::span<const\
    \ std::uint32_t> q, std::span<const std::uint32_t> w,\n                      \
    \   std::uint32_t k) {\n    using namespace minimum_proportional_pay_detail;\n\
    \n    check(q.size());\n    check(w.size());\n    if (q.size() != w.size())\n\
    \        throw std::invalid_argument(\"different lengths\");\n    U total = 0,\
    \ top = 0;\n    std::vector<std::size_t> ord;\n    for (std::size_t i = 0; i <\
    \ q.size(); ++i) {\n        if (!q[i])\n            throw std::invalid_argument(\"\
    quality must be positive\");\n        total += q[i];\n        top = std::max<U>(top,\
    \ w[i]);\n        ord.push_back(i);\n    }\n    if (k > q.size())\n        return\
    \ std::nullopt;\n    if (!k)\n        return std::pair<U, U>{0, 1};\n    if (top\
    \ && total > std::numeric_limits<U>::max() / top)\n        throw std::length_error(\"\
    wage numerator bound\");\n    std::sort(ord.begin(), ord.end(), [&](auto i, auto\
    \ j) {\n        U a = U(w[i]) * q[j], b = U(w[j]) * q[i];\n        return a !=\
    \ b ? a < b : i < j;\n    });\n    std::vector<std::uint32_t> heap;\n    U sum\
    \ = 0;\n    std::optional<std::pair<U, U>> best;\n    for (auto i : ord) {\n \
    \       heap.push_back(q[i]);\n        sum += q[i];\n        std::push_heap(heap.begin(),\
    \ heap.end());\n        if (heap.size() > k) {\n            std::pop_heap(heap.begin(),\
    \ heap.end());\n            sum -= heap.back();\n            heap.pop_back();\n\
    \        }\n        if (heap.size() == k) {\n            U n = sum * w[i], d =\
    \ q[i];\n            if (!best || n / d < best->first / best->second ||\n    \
    \            (n / d == best->first / best->second &&\n                 (n % d)\
    \ * best->second < (best->first % best->second) * d))\n                best =\
    \ std::pair{n, d};\n        }\n    }\n    U g = std::gcd(best->first, best->second);\n\
    \    best->first /= g;\n    best->second /= g;\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalWageSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalWageSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <numeric>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace minimum_proportional_pay_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_proportional_pay_detail\n\
    inline std::optional<std::pair<std::uint64_t, std::uint64_t>>\nminimum_proportional_pay(std::span<const\
    \ std::uint32_t> q, std::span<const std::uint32_t> w,\n                      \
    \   std::uint32_t k) {\n    using namespace minimum_proportional_pay_detail;\n\
    \n    check(q.size());\n    check(w.size());\n    if (q.size() != w.size())\n\
    \        throw std::invalid_argument(\"different lengths\");\n    U total = 0,\
    \ top = 0;\n    std::vector<std::size_t> ord;\n    for (std::size_t i = 0; i <\
    \ q.size(); ++i) {\n        if (!q[i])\n            throw std::invalid_argument(\"\
    quality must be positive\");\n        total += q[i];\n        top = std::max<U>(top,\
    \ w[i]);\n        ord.push_back(i);\n    }\n    if (k > q.size())\n        return\
    \ std::nullopt;\n    if (!k)\n        return std::pair<U, U>{0, 1};\n    if (top\
    \ && total > std::numeric_limits<U>::max() / top)\n        throw std::length_error(\"\
    wage numerator bound\");\n    std::sort(ord.begin(), ord.end(), [&](auto i, auto\
    \ j) {\n        U a = U(w[i]) * q[j], b = U(w[j]) * q[i];\n        return a !=\
    \ b ? a < b : i < j;\n    });\n    std::vector<std::uint32_t> heap;\n    U sum\
    \ = 0;\n    std::optional<std::pair<U, U>> best;\n    for (auto i : ord) {\n \
    \       heap.push_back(q[i]);\n        sum += q[i];\n        std::push_heap(heap.begin(),\
    \ heap.end());\n        if (heap.size() > k) {\n            std::pop_heap(heap.begin(),\
    \ heap.end());\n            sum -= heap.back();\n            heap.pop_back();\n\
    \        }\n        if (heap.size() == k) {\n            U n = sum * w[i], d =\
    \ q[i];\n            if (!best || n / d < best->first / best->second ||\n    \
    \            (n / d == best->first / best->second &&\n                 (n % d)\
    \ * best->second < (best->first % best->second) * d))\n                best =\
    \ std::pair{n, d};\n        }\n    }\n    U g = std::gcd(best->first, best->second);\n\
    \    best->first /= g;\n    best->second /= g;\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProportionalWageSelection.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProportionalWageSelection.hpp
layout: document
title: "\u500B\u5225\u4E0B\u9650\u3092\u6E80\u305F\u3059\u6BD4\u4F8B\u914D\u5206\u306E\
  \ K \u8981\u7D20\u9078\u629E\u6700\u5C0F\u8CBB\u7528"
---

各人は正の品質 $q_i$ と最低額 $w_i$ を持つ。選んだ全員の配分は品質に比例し、各人の最低額以上とする。 ちょうど $K$ 人の総配分の最小値を既約分数で返す。

## API

名前空間は `eez::daily`。`minimum_proportional_pay(quality,wage,k)`。$K>N$ は `nullopt`、不正な品質・長さは `invalid_argument`。全品質和と最大最低額の積を 64 bit 内に制限（超過は `length_error`）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ProportionalWageSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=minimum_proportional_pay(A{10,20,5},A{70,50,30},2); assert(r && r->first==105 && r->second==1);
}
~~~

## 正当性と計算量

候補者を要求比率 $w_i/q_i$ の昇順に処理する。現在比率を上限に選べる人の中で、品質和が最小となる $K$ 人を最大ヒープで持つ。ある最適集合で最大要求比率となる人を処理した時点では、その集合も候補に含まれ、品質和はそれ以下。一方で計算した比例配分は後から緩めなくても最低額を満たす。分数比較は整数商と剰余積を比べ、浮動小数を使用しない。

人数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
