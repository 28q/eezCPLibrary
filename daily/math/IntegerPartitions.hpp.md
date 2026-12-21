---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ring_and_combinatorics.cpp
    title: tests/daily_ring_and_combinatorics.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerPartitions.hpp
  bundledCode: "#line 2 \"daily/math/IntegerPartitions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Result[s] is the number of partitions\
    \ of s with each part <= max_part.\ntemplate<class T>\nstd::vector<T> integer_partitions(std::size_t\
    \ n, std::size_t max_part,\n                                  const T& zero, const\
    \ T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"partition table size overflows\");\n    std::vector<T> p(n+1,\
    \ zero);\n    p[0] = one;\n    for (std::size_t part=1; part<=std::min(n, max_part);\
    \ ++part)\n        for (std::size_t s=part; s<=n; ++s)\n            p[s] = p[s]+p[s-part];\n\
    \    return p;\n}\n\n// Result[s] is the unrestricted partition count p(s), using\
    \ Euler's\n// pentagonal recurrence. Unlike the bounded version, requires subtraction.\n\
    template<class T>\nstd::vector<T> partition_numbers(std::size_t n, const T& zero,\
    \ const T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n   \
    \     throw std::length_error(\"partition table size overflows\");\n    std::vector<T>\
    \ p(n+1, zero);\n    p[0] = one;\n    std::vector<std::size_t> offsets;\n    for\
    \ (std::size_t k=1, x=1; x<=n; ++k) {\n        offsets.push_back(x);\n       \
    \ if (k<=n-x) offsets.push_back(x+k);\n        if (k>(n-x)/3 || 3*k==n-x) break;\n\
    \        x+=3*k+1;\n    }\n    for (std::size_t s=1; s<=n; ++s) {\n        T value=zero;\n\
    \        for (std::size_t i=0; i<offsets.size() && offsets[i]<=s; ++i) {\n   \
    \         if (i%4<2) value=value+p[s-offsets[i]];\n            else value=value-p[s-offsets[i]];\n\
    \        }\n        p[s]=value;\n    }\n    return p;\n}\n\n// Result[k] is the\
    \ number of partitions of n with exactly k positive parts.\ntemplate<class T>\n\
    std::vector<T> integer_partitions_by_count(std::size_t n, std::size_t max_count,\n\
    \                                          const T& zero, const T& one) {\n  \
    \  if (n == std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    partition table size overflows\");\n    const std::size_t kmax = std::min(n, max_count);\n\
    \    std::vector<T> result(kmax+1, zero), p(n+1, zero);\n    p[0] = one;\n   \
    \ result[0] = p[n];\n    // Removing one from each of k positive parts leaves\
    \ a partition of n-k\n    // with at most k parts. Conjugation exchanges part\
    \ count and largest part.\n    for (std::size_t k=1; k<=kmax; ++k) {\n       \
    \ for (std::size_t s=k; s<=n-k; ++s) p[s] = p[s]+p[s-k];\n        result[k] =\
    \ p[n-k];\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerPartitions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Result[s] is the number of partitions\
    \ of s with each part <= max_part.\ntemplate<class T>\nstd::vector<T> integer_partitions(std::size_t\
    \ n, std::size_t max_part,\n                                  const T& zero, const\
    \ T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"partition table size overflows\");\n    std::vector<T> p(n+1,\
    \ zero);\n    p[0] = one;\n    for (std::size_t part=1; part<=std::min(n, max_part);\
    \ ++part)\n        for (std::size_t s=part; s<=n; ++s)\n            p[s] = p[s]+p[s-part];\n\
    \    return p;\n}\n\n// Result[s] is the unrestricted partition count p(s), using\
    \ Euler's\n// pentagonal recurrence. Unlike the bounded version, requires subtraction.\n\
    template<class T>\nstd::vector<T> partition_numbers(std::size_t n, const T& zero,\
    \ const T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n   \
    \     throw std::length_error(\"partition table size overflows\");\n    std::vector<T>\
    \ p(n+1, zero);\n    p[0] = one;\n    std::vector<std::size_t> offsets;\n    for\
    \ (std::size_t k=1, x=1; x<=n; ++k) {\n        offsets.push_back(x);\n       \
    \ if (k<=n-x) offsets.push_back(x+k);\n        if (k>(n-x)/3 || 3*k==n-x) break;\n\
    \        x+=3*k+1;\n    }\n    for (std::size_t s=1; s<=n; ++s) {\n        T value=zero;\n\
    \        for (std::size_t i=0; i<offsets.size() && offsets[i]<=s; ++i) {\n   \
    \         if (i%4<2) value=value+p[s-offsets[i]];\n            else value=value-p[s-offsets[i]];\n\
    \        }\n        p[s]=value;\n    }\n    return p;\n}\n\n// Result[k] is the\
    \ number of partitions of n with exactly k positive parts.\ntemplate<class T>\n\
    std::vector<T> integer_partitions_by_count(std::size_t n, std::size_t max_count,\n\
    \                                          const T& zero, const T& one) {\n  \
    \  if (n == std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    partition table size overflows\");\n    const std::size_t kmax = std::min(n, max_count);\n\
    \    std::vector<T> result(kmax+1, zero), p(n+1, zero);\n    p[0] = one;\n   \
    \ result[0] = p[n];\n    // Removing one from each of k positive parts leaves\
    \ a partition of n-k\n    // with at most k parts. Conjugation exchanges part\
    \ count and largest part.\n    for (std::size_t k=1; k<=kmax; ++k) {\n       \
    \ for (std::size_t s=k; s<=n-k; ++s) p[s] = p[s]+p[s-k];\n        result[k] =\
    \ p[n-k];\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/IntegerPartitions.hpp
  requiredBy:
  - tests/daily_ring_and_combinatorics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-partition-function.test.cpp
documentation_of: daily/math/IntegerPartitions.hpp
layout: document
title: "\u6574\u6570\u5206\u5272\u306E\u500B\u6570"
---

非負整数 $N$ に対して、和が $N$ になる正整数の多重集合の個数を求める。部分の最大値や個数で制限することもできる。

## API

- `partition_numbers(n,zero,one)`：各 $s\in[0,n]$ の無制限の分割数。
- `integer_partitions(n,b,zero,one)`：各 $s\in[0,n]$ の、使用する部分がすべて $b$ 以下である分割数。
- `integer_partitions_by_count(n,k,zero,one)`：$n$ の分割のうち部分がちょうど $i$ 個のものを、$i=0,\dots,\min(n,k)$ について返す。
- 空の多重集合を $0$ の分割1個と数える。無制限版は加算・減算、それ以外は加算のみを使う。すべての版で、入力した `zero` と `one` は係数型における0と1を指定する。
  固定幅整数で中間値や答えが範囲を超えないようにする。全APIで `n == SIZE_MAX` は `std::length_error`。

## 計算量

無制限版は五角数定理から $O(N\sqrt N)$ 時間。制限付き2種は $H=\min(N,K)>0$ なら $O(NH)$、$K=0$ では配列の初期化に $O(N)$。いずれも追加領域は $O(N)$。

~~~cpp
#include "daily/math/IntegerPartitions.hpp"
#include <cassert>
int main() {
    const auto all = eez::daily::partition_numbers(5,0,1);
    const auto by_count = eez::daily::integer_partitions_by_count(5,5,0,1);
    assert(all[5] == 7 && by_count[2] == 2);
}
~~~
