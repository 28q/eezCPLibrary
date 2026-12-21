---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/SegmentedMultiplicativeValues.hpp
    title: "\u6574\u6570\u533A\u9593\u306E\u7D20\u56E0\u6570\u5206\u89E3\u3068\u4E57\
      \u6CD5\u7684\u95A2\u6570"
  - icon: ':warning:'
    path: tests/daily_interval_counts_and_lattice.cpp
    title: tests/daily_interval_counts_and_lattice.cpp
  - icon: ':warning:'
    path: tests/daily_math_complements.cpp
    title: tests/daily_math_complements.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
    title: verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SegmentedPrimeSieve.hpp
  bundledCode: "#line 2 \"daily/math/SegmentedPrimeSieve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SegmentedPrimeSieve {\n    std::uint32_t limit_;\n\
    \    std::vector<std::uint32_t> primes_;\n\npublic:\n    explicit SegmentedPrimeSieve(std::uint32_t\
    \ root_limit) : limit_(root_limit) {\n        using U = std::uint64_t;\n     \
    \   std::vector<bool> composite;\n        if (U(limit_) >= composite.max_size())\
    \ throw std::length_error(\"base sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
    \ + 1));\n        for (U p = 2; p <= limit_; ++p) {\n            if (composite[p])\
    \ continue;\n            primes_.push_back(static_cast<std::uint32_t>(p));\n \
    \           if (p > limit_ / p) continue;\n            for (U j = p * p; j <=\
    \ limit_; j += p) composite[j] = true;\n        }\n    }\n\n    std::uint32_t\
    \ root_limit() const { return limit_; }\n\n    std::vector<bool> flags(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        using U = std::uint64_t;\n        if\
    \ (lo > hi) return {};\n        const U next = U(limit_) + 1;\n        if (hi\
    \ / next >= next) throw std::out_of_range(\"base sieve limit is too small\");\n\
    \        std::vector<bool> prime;\n        const U delta = hi - lo;\n        if\
    \ (delta >= prime.max_size()) throw std::length_error(\"sieve interval too large\"\
    );\n        prime.resize(static_cast<std::size_t>(delta + 1), true);\n       \
    \ if (!lo) prime[0] = false;\n        if (lo <= 1 && 1 <= hi) prime[1 - lo] =\
    \ false;\n        for (U p : primes_) {\n            const U square = p * p;\n\
    \            if (square > hi) break;\n            const U rem = lo % p, offset\
    \ = rem ? p - rem : 0;\n            if (offset > delta) continue;\n          \
    \  U j = lo + offset;\n            if (j < square) j = square;\n            for\
    \ (;;) {\n                prime[static_cast<std::size_t>(j - lo)] = false;\n \
    \               if (hi - j < p) break;\n                j += p;\n            }\n\
    \        }\n        return prime;\n    }\n\n    std::vector<std::uint64_t> primes(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        const auto f = flags(lo, hi);\n     \
    \   std::vector<std::uint64_t> out;\n        for (std::size_t i = 0; i < f.size();\
    \ ++i) if (f[i]) out.push_back(lo + i);\n        return out;\n    }\n};\n\n} \
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SegmentedPrimeSieve.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SegmentedPrimeSieve {\n    std::uint32_t limit_;\n\
    \    std::vector<std::uint32_t> primes_;\n\npublic:\n    explicit SegmentedPrimeSieve(std::uint32_t\
    \ root_limit) : limit_(root_limit) {\n        using U = std::uint64_t;\n     \
    \   std::vector<bool> composite;\n        if (U(limit_) >= composite.max_size())\
    \ throw std::length_error(\"base sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
    \ + 1));\n        for (U p = 2; p <= limit_; ++p) {\n            if (composite[p])\
    \ continue;\n            primes_.push_back(static_cast<std::uint32_t>(p));\n \
    \           if (p > limit_ / p) continue;\n            for (U j = p * p; j <=\
    \ limit_; j += p) composite[j] = true;\n        }\n    }\n\n    std::uint32_t\
    \ root_limit() const { return limit_; }\n\n    std::vector<bool> flags(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        using U = std::uint64_t;\n        if\
    \ (lo > hi) return {};\n        const U next = U(limit_) + 1;\n        if (hi\
    \ / next >= next) throw std::out_of_range(\"base sieve limit is too small\");\n\
    \        std::vector<bool> prime;\n        const U delta = hi - lo;\n        if\
    \ (delta >= prime.max_size()) throw std::length_error(\"sieve interval too large\"\
    );\n        prime.resize(static_cast<std::size_t>(delta + 1), true);\n       \
    \ if (!lo) prime[0] = false;\n        if (lo <= 1 && 1 <= hi) prime[1 - lo] =\
    \ false;\n        for (U p : primes_) {\n            const U square = p * p;\n\
    \            if (square > hi) break;\n            const U rem = lo % p, offset\
    \ = rem ? p - rem : 0;\n            if (offset > delta) continue;\n          \
    \  U j = lo + offset;\n            if (j < square) j = square;\n            for\
    \ (;;) {\n                prime[static_cast<std::size_t>(j - lo)] = false;\n \
    \               if (hi - j < p) break;\n                j += p;\n            }\n\
    \        }\n        return prime;\n    }\n\n    std::vector<std::uint64_t> primes(std::uint64_t\
    \ lo, std::uint64_t hi) const {\n        const auto f = flags(lo, hi);\n     \
    \   std::vector<std::uint64_t> out;\n        for (std::size_t i = 0; i < f.size();\
    \ ++i) if (f[i]) out.push_back(lo + i);\n        return out;\n    }\n};\n\n} \
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/SegmentedPrimeSieve.hpp
  requiredBy:
  - daily/math/SegmentedMultiplicativeValues.hpp
  - tests/daily_interval_counts_and_lattice.cpp
  - tests/daily_math_complements.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
documentation_of: daily/math/SegmentedPrimeSieve.hpp
layout: document
title: "\u533A\u9593\u7BE9\u30FB\u5927\u304D\u3044\u533A\u9593\u306E\u7D20\u6570\u5217\
  \u6319"
---

非負整数の閉区間 $[L,R]$ に対して、その範囲に入る素数の判定表または昇順の素数列を求める。
$L$ が大きいときも $0$ から $L-1$ の判定表は作らない。

## API

- `eez::daily::SegmentedPrimeSieve(B)`：`uint32_t` の $B$ 以下の素数を前計算する。各非空照会で $B\ge\lfloor\sqrt R\rfloor$ が必要。`root_limit()` で $B$ を取得できる。
- `flags(L,R)`：非空区間の長さ $R-L+1$ を持つ `vector<bool>`。添字 $i$ は $L+i$ が素数かを表す。
- `primes(L,R)`：区間内の素数を昇順で返す。$L>R$ の空区間ではどちらも空。
- 区間端点は `uint64_t`。0と1は素数でない。$B$ の不足は `out_of_range`、判定表の幅が配列上限を超えると `length_error`。空区間では平方根の上限は検査しない。

## 計算量

$B\ge4$ の構築は $O(B\log\log B)$ 時間。一時的な合成数表は $O(B)$ ビット、構築後は $B$ 以下の素数を `uint32_t` の列で保持する。
区間幅 $W=R-L+1$ の照会は $R\ge4$ で $O(\pi(\sqrt R)+W\log\log R)$ 時間、判定表は $O(W)$ ビット。
素数列も返す場合は列の分だけ別に領域を使う。照会ごとにその幅の判定表を作る。大きな範囲はメモリに収まる幅に分けて、同じ基底素数を再利用する。

~~~cpp
#include <cassert>
#include "daily/math/SegmentedPrimeSieve.hpp"
int main() {
    const eez::daily::SegmentedPrimeSieve sieve(1000);
    assert((sieve.primes(100, 110) == std::vector<std::uint64_t>{101,103,107,109}));
}
~~~
