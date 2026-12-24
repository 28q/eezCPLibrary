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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFreshLabelSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumFreshLabelSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumFreshLabelSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFreshLabelSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_fresh_positive_sum_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_fresh_positive_sum_detail\ninline std::uint64_t minimum_fresh_positive_sum(std::span<const\
    \ std::uint32_t> p, std::uint32_t k) {\n    using namespace minimum_fresh_positive_sum_detail;\n\
    \n    check(p.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    U next = 1, left = k, sum = 0;\n    auto\
    \ take = [&](U n) {\n        n = std::min(n, left);\n        if (!n)\n       \
    \     return;\n        U m = n, b = 2 * next + n - 1;\n        if (m % 2)\n  \
    \          b /= 2;\n        else\n            m /= 2;\n        if (b > (std::numeric_limits<U>::max()\
    \ - sum) / m)\n            throw std::overflow_error(\"fresh label sum overflow\"\
    );\n        sum += m * b;\n        left -= n;\n        next += n;\n    };\n  \
    \  for (U x : a) {\n        if (x < next)\n            continue;\n        take(x\
    \ - next);\n        if (!left)\n            return sum;\n        next = x + 1;\n\
    \    }\n    take(left);\n    return sum;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumFreshLabelSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumFreshLabelSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_fresh_positive_sum_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_fresh_positive_sum_detail\ninline std::uint64_t minimum_fresh_positive_sum(std::span<const\
    \ std::uint32_t> p, std::uint32_t k) {\n    using namespace minimum_fresh_positive_sum_detail;\n\
    \n    check(p.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    U next = 1, left = k, sum = 0;\n    auto\
    \ take = [&](U n) {\n        n = std::min(n, left);\n        if (!n)\n       \
    \     return;\n        U m = n, b = 2 * next + n - 1;\n        if (m % 2)\n  \
    \          b /= 2;\n        else\n            m /= 2;\n        if (b > (std::numeric_limits<U>::max()\
    \ - sum) / m)\n            throw std::overflow_error(\"fresh label sum overflow\"\
    );\n        sum += m * b;\n        left -= n;\n        next += n;\n    };\n  \
    \  for (U x : a) {\n        if (x < next)\n            continue;\n        take(x\
    \ - next);\n        if (!left)\n            return sum;\n        next = x + 1;\n\
    \    }\n    take(left);\n    return sum;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumFreshLabelSum.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumFreshLabelSum.hpp
layout: document
title: "\u65E2\u5B58\u5024\u3092\u907F\u3051\u3066\u6B63\u306E\u7570\u306A\u308B K\
  \ \u5024\u3092\u8FFD\u52A0\u3059\u308B"
---

多重集合の既存値に含まれない正整数を、互いに重ならないよう $K$ 個追加する。 追加した値の合計の最小を求める。

## API

名前空間は `eez::daily`。`minimum_fresh_positive_sum(occupied,k)`。入力の重複や 0 は無視できる。答えが 64 bit を超えると `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MinimumFreshLabelSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_fresh_positive_sum(A{1,4,4,0},3)==10);
}
~~~

## 正当性と計算量

空いている小さい値を先に取る交換で合計は増えない。既存値の整列列を走査して、空き区間から必要数だけ一括で採用する。等差数列の和は偶数因子を先に割り、オーバーフローは加算前に検査する。

既存個数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。$K$ 回のループは不要。
