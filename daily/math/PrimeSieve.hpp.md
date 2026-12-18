---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_math_fundamentals.cpp
    title: tests/daily_math_fundamentals.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PrimeSieve.hpp\"\n\n#include <cassert>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nclass PrimeSieve {\n    std::vector<std::uint32_t>\
    \ least_, primes_;\n\npublic:\n    explicit PrimeSieve(std::uint32_t n) {\n  \
    \      if (n >= least_.max_size()) throw std::length_error(\"prime sieve too large\"\
    );\n        least_.resize(std::size_t(n) + 1);\n        if (n >= 1) least_[1]\
    \ = 1;\n        for (std::uint64_t i = 2; i <= n; ++i) {\n            const auto\
    \ x = static_cast<std::uint32_t>(i);\n            if (!least_[x]) {\n        \
    \        least_[x] = x;\n                primes_.push_back(x);\n            }\n\
    \            for (auto p : primes_) {\n                const std::uint64_t y =\
    \ i * p;\n                if (y > n) break;\n                least_[y] = p;\n\
    \                if (p == least_[x]) break;\n            }\n        }\n    }\n\
    \n    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size()\
    \ - 1); }\n    const std::vector<std::uint32_t>& primes() const { return primes_;\
    \ }\n    std::uint32_t least_factor(std::uint32_t x) const {\n        assert(x\
    \ <= limit());\n        return least_[x];\n    }\n    bool is_prime(std::uint32_t\
    \ x) const { return x >= 2 && least_factor(x) == x; }\n\n    std::vector<std::pair<std::uint32_t,\
    \ int>> factorize(std::uint32_t x) const {\n        assert(1 <= x && x <= limit());\n\
    \        std::vector<std::pair<std::uint32_t, int>> result;\n        while (x\
    \ > 1) {\n            const auto p = least_[x];\n            if (result.empty()\
    \ || result.back().first != p) result.emplace_back(p, 0);\n            ++result.back().second;\n\
    \            x /= p;\n        }\n        return result;\n    }\n\n    std::vector<std::uint32_t>\
    \ totients() const {\n        std::vector<std::uint32_t> phi(least_.size());\n\
    \        if (limit() >= 1) phi[1] = 1;\n        for (std::size_t x = 2; x < phi.size();\
    \ ++x) {\n            const auto p = least_[x];\n            const auto q = x\
    \ / p;\n            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);\n        }\n\
    \        return phi;\n    }\n\n    std::vector<int> mobius() const {\n       \
    \ std::vector<int> mu(least_.size());\n        if (limit() >= 1) mu[1] = 1;\n\
    \        for (std::size_t x = 2; x < mu.size(); ++x) {\n            const auto\
    \ p = least_[x];\n            const auto q = x / p;\n            mu[x] = least_[q]\
    \ == p ? 0 : -mu[q];\n        }\n        return mu;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once\n\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass PrimeSieve {\n    std::vector<std::uint32_t> least_, primes_;\n\n\
    public:\n    explicit PrimeSieve(std::uint32_t n) {\n        if (n >= least_.max_size())\
    \ throw std::length_error(\"prime sieve too large\");\n        least_.resize(std::size_t(n)\
    \ + 1);\n        if (n >= 1) least_[1] = 1;\n        for (std::uint64_t i = 2;\
    \ i <= n; ++i) {\n            const auto x = static_cast<std::uint32_t>(i);\n\
    \            if (!least_[x]) {\n                least_[x] = x;\n             \
    \   primes_.push_back(x);\n            }\n            for (auto p : primes_) {\n\
    \                const std::uint64_t y = i * p;\n                if (y > n) break;\n\
    \                least_[y] = p;\n                if (p == least_[x]) break;\n\
    \            }\n        }\n    }\n\n    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size()\
    \ - 1); }\n    const std::vector<std::uint32_t>& primes() const { return primes_;\
    \ }\n    std::uint32_t least_factor(std::uint32_t x) const {\n        assert(x\
    \ <= limit());\n        return least_[x];\n    }\n    bool is_prime(std::uint32_t\
    \ x) const { return x >= 2 && least_factor(x) == x; }\n\n    std::vector<std::pair<std::uint32_t,\
    \ int>> factorize(std::uint32_t x) const {\n        assert(1 <= x && x <= limit());\n\
    \        std::vector<std::pair<std::uint32_t, int>> result;\n        while (x\
    \ > 1) {\n            const auto p = least_[x];\n            if (result.empty()\
    \ || result.back().first != p) result.emplace_back(p, 0);\n            ++result.back().second;\n\
    \            x /= p;\n        }\n        return result;\n    }\n\n    std::vector<std::uint32_t>\
    \ totients() const {\n        std::vector<std::uint32_t> phi(least_.size());\n\
    \        if (limit() >= 1) phi[1] = 1;\n        for (std::size_t x = 2; x < phi.size();\
    \ ++x) {\n            const auto p = least_[x];\n            const auto q = x\
    \ / p;\n            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);\n        }\n\
    \        return phi;\n    }\n\n    std::vector<int> mobius() const {\n       \
    \ std::vector<int> mu(least_.size());\n        if (limit() >= 1) mu[1] = 1;\n\
    \        for (std::size_t x = 2; x < mu.size(); ++x) {\n            const auto\
    \ p = least_[x];\n            const auto q = x / p;\n            mu[x] = least_[q]\
    \ == p ? 0 : -mu[q];\n        }\n        return mu;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PrimeSieve.hpp
  requiredBy:
  - tests/daily_math_fundamentals.cpp
  timestamp: '2026-12-19 00:12:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PrimeSieve.hpp
layout: document
title: "\u7D20\u6570\u7BE9\u30FB\u6700\u5C0F\u7D20\u56E0\u6570"
---

整数 $N\geq 0$ に対して、$N$ 以下の素数と各整数の最小素因数を求める。
篩を使い、同じ範囲で素因数分解・オイラーのトーシェント関数・メビウス関数も求められる。

## API

- `PrimeSieve(N)`：区間 $[0,N]$ の線形篩を構築する。時間・空間ともに $O(N)$。
- `limit()`：$N$ を返す。
- `primes()`：昇順の素数列を参照で返す。コピーを除いて $O(1)$。
- `is_prime(x)`, `least_factor(x)`：$0\leq x\leq N$ に対して素数判定・最小素因数。各 $O(1)$。
  `least_factor(0)=0`、`least_factor(1)=1` とする。
- `factorize(x)`：$1\leq x\leq N$ に対して、$(p,e)$ を素数 $p$ の昇順で返す。$x=1$ なら空。
  時間は素因数の重複込みの個数に比例し、$x\geq 2$ で $O(\log x)$。
- `totients()`, `mobius()`：$[0,N]$ の関数値の配列を新たに構築する。各 $O(N)$ 時間・追加空間。
  正の整数で通常の $\varphi,\mu$ に従い、添字 $0$ は両方 $0$ とする。

## 制約

- 上限と値は符号なし32ビット整数。構築時に $N+1$ 個の32ビット値と素数列を保持する。
  素数列だけが必要な巨大範囲では、より省メモリな篩を選ぶ。
- `primes()` の参照は元の篩を破棄・移動した後は使わない。

~~~cpp
#include <cassert>
#include "daily/math/PrimeSieve.hpp"

int main() {
    const eez::daily::PrimeSieve s(100);
    assert(s.primes().size() == 25);
    assert(s.is_prime(97) && s.least_factor(91) == 7);
    const auto f = s.factorize(84); // 2^2 * 3 * 7
    assert(f.size() == 3 && f[0].first == 2 && f[0].second == 2);
    assert(s.totients()[12] == 4 && s.mobius()[30] == -1);
}
~~~
