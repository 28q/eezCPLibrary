---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParityDeviationReduction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityDeviationReduction.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParityDeviationReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityDeviationReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_parity_deviation_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_parity_deviation_detail\ninline std::uint64_t minimum_parity_deviation(std::span<const\
    \ std::uint32_t> p) {\n    using namespace minimum_parity_deviation_detail;\n\n\
    \    check(p.size());\n    if (p.empty())\n        return 0;\n    std::vector<U>\
    \ a;\n    U lo = std::numeric_limits<U>::max(), answer = lo;\n    for (U x : p)\
    \ {\n        if (!x)\n            throw std::invalid_argument(\"positive values\
    \ required\");\n        U y = (x % 2) ? 2 * x : x;\n        a.push_back(y);\n\
    \        lo = std::min(lo, y);\n    }\n    std::make_heap(a.begin(), a.end());\n\
    \    for (;;) {\n        U hi = a.front();\n        answer = std::min(answer,\
    \ hi - lo);\n        if (hi % 2)\n            break;\n        std::pop_heap(a.begin(),\
    \ a.end());\n        a.back() = hi / 2;\n        lo = std::min(lo, a.back());\n\
    \        std::push_heap(a.begin(), a.end());\n    }\n    return answer;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityDeviationReduction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParityDeviationReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_parity_deviation_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_parity_deviation_detail\ninline std::uint64_t minimum_parity_deviation(std::span<const\
    \ std::uint32_t> p) {\n    using namespace minimum_parity_deviation_detail;\n\n\
    \    check(p.size());\n    if (p.empty())\n        return 0;\n    std::vector<U>\
    \ a;\n    U lo = std::numeric_limits<U>::max(), answer = lo;\n    for (U x : p)\
    \ {\n        if (!x)\n            throw std::invalid_argument(\"positive values\
    \ required\");\n        U y = (x % 2) ? 2 * x : x;\n        a.push_back(y);\n\
    \        lo = std::min(lo, y);\n    }\n    std::make_heap(a.begin(), a.end());\n\
    \    for (;;) {\n        U hi = a.front();\n        answer = std::min(answer,\
    \ hi - lo);\n        if (hi % 2)\n            break;\n        std::pop_heap(a.begin(),\
    \ a.end());\n        a.back() = hi / 2;\n        lo = std::min(lo, a.back());\n\
    \        std::push_heap(a.begin(), a.end());\n    }\n    return answer;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParityDeviationReduction.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParityDeviationReduction.hpp
layout: document
title: "\u5076\u6570\u534A\u6E1B\u30FB\u5947\u6570\u500D\u5316\u3067\u5024\u57DF\u3092\
  \u6700\u5C0F\u306B\u3059\u308B"
---

正整数に対し、選んだ値が偶数なら半分に、奇数なら 2 倍にできる。 最終的な最大値と最小値の差の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_parity_deviation(values)`。0 の入力は `invalid_argument`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ParityDeviationReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_parity_deviation(A{1,2,3,4})==1);
}
~~~

## 正当性と計算量

最初に奇数を倍にして各要素の可能な最大値を用意する。以降の選択肢は半減鎖で尽くされる。現状の最大値を下げない限り、他の値だけを下げても幅は小さくならない。最大値を半分にする候補を逐一試し、最大値が奇数ならそれ以上改善できない。

要素数 $N$、最大入力 $M$ として時間 $O(N\log M\log N)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
