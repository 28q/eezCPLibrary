---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TrainingMultiplierBottleneck.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainingMultiplierBottleneck.hpp
  bundledCode: "#line 2 \"daily/algorithm/TrainingMultiplierBottleneck.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TrainingMultiplierBottleneck.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_trained_product_cap_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_trained_product_cap_detail\ninline std::uint64_t minimum_trained_product_cap(std::span<const\
    \ std::uint32_t> p,\n                                                 std::span<const\
    \ std::uint32_t> f,\n                                                 std::uint64_t\
    \ k) {\n    using namespace minimum_trained_product_cap_detail;\n\n    check(p.size());\n\
    \    check(f.size());\n    if (p.size() != f.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    std::vector<std::uint32_t> a(p.begin(), p.end()), b(f.begin(),\
    \ f.end());\n    std::sort(a.begin(), a.end());\n    std::sort(b.rbegin(), b.rend());\n\
    \    U lo = 0, hi = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n     \
    \   hi = std::max(hi, U(a[i]) * b[i]);\n    while (lo < hi) {\n        U m = lo\
    \ + (hi - lo) / 2, req = 0;\n        for (std::size_t i = 0; i < a.size(); ++i)\n\
    \            if (b[i] && a[i] > m / b[i])\n                req += a[i] - m / b[i];\n\
    \        if (req <= k)\n            hi = m;\n        else\n            lo = m\
    \ + 1;\n    }\n    return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainingMultiplierBottleneck.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TrainingMultiplierBottleneck.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_trained_product_cap_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_trained_product_cap_detail\ninline std::uint64_t minimum_trained_product_cap(std::span<const\
    \ std::uint32_t> p,\n                                                 std::span<const\
    \ std::uint32_t> f,\n                                                 std::uint64_t\
    \ k) {\n    using namespace minimum_trained_product_cap_detail;\n\n    check(p.size());\n\
    \    check(f.size());\n    if (p.size() != f.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    std::vector<std::uint32_t> a(p.begin(), p.end()), b(f.begin(),\
    \ f.end());\n    std::sort(a.begin(), a.end());\n    std::sort(b.rbegin(), b.rend());\n\
    \    U lo = 0, hi = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n     \
    \   hi = std::max(hi, U(a[i]) * b[i]);\n    while (lo < hi) {\n        U m = lo\
    \ + (hi - lo) / 2, req = 0;\n        for (std::size_t i = 0; i < a.size(); ++i)\n\
    \            if (b[i] && a[i] > m / b[i])\n                req += a[i] - m / b[i];\n\
    \        if (req <= k)\n            hi = m;\n        else\n            lo = m\
    \ + 1;\n    }\n    return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TrainingMultiplierBottleneck.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TrainingMultiplierBottleneck.hpp
layout: document
title: "\u5358\u4F4D\u6E1B\u7B97\u4E88\u7B97\u3068\u500D\u7387\u306E\u5272\u5F53\u3067\
  \u6700\u5927\u306E\u7A4D\u3092\u6700\u5C0F\u5316"
---

値 $a_i$ と倍率 $f_j$ の 2 袋を一対一に割り当てる。先に $K$ 手まで値を単位減算でき、負にはできない。 割り当て後の最大積を最小化する。

## API

名前空間は `eez::daily`。`minimum_trained_product_cap(values,multipliers,budget)`。個数不一致は `invalid_argument`。空入力は 0。倍率 0 も可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TrainingMultiplierBottleneck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_trained_product_cap(A{3,5},A{2,4},2)==8);
}
~~~

## 正当性と計算量

上限 $T$ の下、倍率 $f>0$ が許す値は $\lfloor T/f\rfloor$ 以下。元値が大きいほど大きな許容量を与えると切り捨て量の総和は増えない（交差を交換）。従って元値昇順・倍率降順の対応が予算消費を最小にする。この対応で必要減算数が $K$ 以下かを二分探索する。

個数 $N$、初期最大積 $V$ として時間 $O(N\log N+N\log V)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
