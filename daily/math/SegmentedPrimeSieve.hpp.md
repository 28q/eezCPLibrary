---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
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
    links: []
  bundledCode: "#line 2 \"daily/math/SegmentedPrimeSieve.hpp\"\n\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass SegmentedPrimeSieve {\n    std::uint32_t limit_;\n    std::vector<std::uint32_t>\
    \ primes_;\n\npublic:\n    explicit SegmentedPrimeSieve(std::uint32_t root_limit)\
    \ : limit_(root_limit) {\n        using U = std::uint64_t;\n        std::vector<bool>\
    \ composite;\n        if (U(limit_) >= composite.max_size()) throw std::length_error(\"\
    base sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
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
  code: "#pragma once\n\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SegmentedPrimeSieve {\n \
    \   std::uint32_t limit_;\n    std::vector<std::uint32_t> primes_;\n\npublic:\n\
    \    explicit SegmentedPrimeSieve(std::uint32_t root_limit) : limit_(root_limit)\
    \ {\n        using U = std::uint64_t;\n        std::vector<bool> composite;\n\
    \        if (U(limit_) >= composite.max_size()) throw std::length_error(\"base\
    \ sieve too large\");\n        composite.resize(static_cast<std::size_t>(U(limit_)\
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
  - tests/daily_math_complements.cpp
  timestamp: '2026-12-19 00:36:16+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-enumerate-primes.test.cpp
documentation_of: daily/math/SegmentedPrimeSieve.hpp
layout: document
title: "\u533A\u9593\u7BE9\u30FB\u5927\u304D\u3044\u533A\u9593\u306E\u7D20\u6570\u5217\
  \u6319"
---

整数区間 $[L,R]$ に対し、区間内の素数を求める。
$L$ が大きいときも $0$ から $L-1$ の判定表は作らない。

## API

- `SegmentedPrimeSieve(B)`：$B$ 以下の素数を前計算する。照会する全区間で $B\ge\lfloor\sqrt R\rfloor$ が必要。
- `flags(L,R)`：長さ $R-L+1$ のビット配列。添字 $i$ は $L+i$ が素数かを表す。
- `primes(L,R)`：区間内の素数を昇順で返す。$L>R$ の空区間ではどちらも空。
- 区間端点は符号なし64ビット。$0$ と $1$ は素数でない。$B$ が不足すると `std::out_of_range`。

## 計算量

構築は $O(B\log\log B)$ 時間・$O(B)$ 領域。
区間幅 $W=R-L+1$ の照会は $O(\pi(\sqrt R)+W(1+\log\log(R+3)))$ 時間、判定表は $O(W)$ ビット。
素数列も返す場合は列の分だけ別に領域を使う。実際に保持できる幅に区切って照会する。

~~~cpp
#include <cassert>
#include "daily/math/SegmentedPrimeSieve.hpp"
int main() {
    const eez::daily::SegmentedPrimeSieve sieve(1000);
    assert((sieve.primes(100, 110) == std::vector<std::uint64_t>{101,103,107,109}));
}
~~~
