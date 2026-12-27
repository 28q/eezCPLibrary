---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairAdditionDigitSumTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairAdditionDigitSumTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairAdditionDigitSumTotal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairAdditionDigitSumTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ pair_addition_digit_sum_total(std::span<const std::uint64_t> a, unsigned base\
    \ = 10) {\n    using U = std::uint64_t;\n    if (base < 2 || base > 36 || a.size()\
    \ > 1000000)\n        throw std::invalid_argument(\"digit sum bounds\");\n   \
    \ U hi = 0, ds = 0;\n    for (auto v : a) {\n        if (v > 1000000000000000ULL)\n\
    \            throw std::out_of_range(\"values <=1e15\");\n        hi = std::max(hi,\
    \ v);\n        while (v) {\n            ds += v % base;\n            v /= base;\n\
    \        }\n    }\n    U answer = 2 * a.size() * ds;\n    std::vector<U> r;\n\
    \    r.reserve(a.size());\n    for (U p = base; p <= 2 * hi;) {\n        r.clear();\n\
    \        for (auto v : a)\n            r.push_back(v % p);\n        std::sort(r.begin(),\
    \ r.end());\n        std::size_t j = r.size();\n        U carry = 0;\n       \
    \ for (auto x : r) {\n            while (j && r[j - 1] + x >= p)\n           \
    \     --j;\n            carry += r.size() - j;\n        }\n        answer -= (base\
    \ - 1) * carry;\n        if (p > 2 * hi / base)\n            break;\n        p\
    \ *= base;\n    }\n    return answer;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairAdditionDigitSumTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairAdditionDigitSumTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ pair_addition_digit_sum_total(std::span<const std::uint64_t> a, unsigned base\
    \ = 10) {\n    using U = std::uint64_t;\n    if (base < 2 || base > 36 || a.size()\
    \ > 1000000)\n        throw std::invalid_argument(\"digit sum bounds\");\n   \
    \ U hi = 0, ds = 0;\n    for (auto v : a) {\n        if (v > 1000000000000000ULL)\n\
    \            throw std::out_of_range(\"values <=1e15\");\n        hi = std::max(hi,\
    \ v);\n        while (v) {\n            ds += v % base;\n            v /= base;\n\
    \        }\n    }\n    U answer = 2 * a.size() * ds;\n    std::vector<U> r;\n\
    \    r.reserve(a.size());\n    for (U p = base; p <= 2 * hi;) {\n        r.clear();\n\
    \        for (auto v : a)\n            r.push_back(v % p);\n        std::sort(r.begin(),\
    \ r.end());\n        std::size_t j = r.size();\n        U carry = 0;\n       \
    \ for (auto x : r) {\n            while (j && r[j - 1] + x >= p)\n           \
    \     --j;\n            carry += r.size() - j;\n        }\n        answer -= (base\
    \ - 1) * carry;\n        if (p > 2 * hi / base)\n            break;\n        p\
    \ *= base;\n    }\n    return answer;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairAdditionDigitSumTotal.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairAdditionDigitSumTotal.hpp
layout: document
title: "\u5168\u9806\u5E8F\u5BFE\u306E\u548C\u306E\u6841\u548C\u3092\u3001\u6841\u3054\
  \u3068\u306E\u7E70\u4E0A\u304C\u308A\u6570\u304B\u3089\u5408\u8A08\u3059\u308B"
---

非負整数列が与えられる。同じ添字も含む全順序対 $(i,j)$ の和 $a_i+a_j$ を指定基数で表し、各桁の和を計算する。 全順序対の桁和の総和を返す。

## API

`pair_addition_digit_sum_total(values,base=10)`。$2\le base\le36$、各値 $10^{15}$ 以下、100万件以下。空入力は0。

~~~cpp
#include "daily/algorithm/PairAdditionDigitSumTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{5,9}; assert(pair_addition_digit_sum_total(a)==20);
}
~~~

## 正当性と計算量

繰り上がり一回につき、二つの元の桁和の総和は $b-1$ 減る。桁境界 $p=b^t$ に入る繰り上がりは $(a_i\bmod p)+(a_j\bmod p)\ge p$ と同値。剰余列の昇順に二本ポインタで該当順序対を数え、各桁の減少分を引く。

桁数 $D$ として時間 $O(DN\log N)$、空間 $O(N)$。
