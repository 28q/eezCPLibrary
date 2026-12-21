---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_math.cpp
    title: tests/daily_exact_math.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-primitive-root.test.cpp
    title: verify/verify-yosupo-math/yosupo-primitive-root.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/ModularOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/ModularOrder.hpp
  bundledCode: "#line 2 \"daily/math/ModularOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModularOrder.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass ModularOrder {\n    using U = std::uint64_t;\n\
    \    U m_ = 1, phi_ = 1;\n    std::vector<U> phi_factors_;\n    bool cyclic_ =\
    \ true;\n\n    static U mul(U a, U b, U m) {\n        if (!a || b <= std::numeric_limits<U>::max()\
    \ / a) return a * b % m;\n        const auto add = [m](U x, U y) { return x <\
    \ m - y ? x + y : x - (m - y); };\n        U r = 0;\n        for (; b; b >>= 1,\
    \ a = add(a, a)) if (b & 1) r = add(r, a);\n        return r;\n    }\n\n    U\
    \ power(U a, U k) const {\n        U r = 1 % m_;\n        for (; k; k >>= 1, a\
    \ = mul(a, a, m_)) if (k & 1) r = mul(r, a, m_);\n        return r;\n    }\n\n\
    \    static std::vector<U> trial(U n) {\n        std::vector<U> f;\n        for\
    \ (U p = 2; p <= n / p; ++p) if (n % p == 0) {\n            f.push_back(p);\n\
    \            do { n /= p; } while (n % p == 0);\n        }\n        if (n > 1)\
    \ f.push_back(n);\n        return f;\n    }\n\n    static void normalize(std::vector<U>&\
    \ f, U n) {\n        std::sort(f.begin(), f.end());\n        f.erase(std::unique(f.begin(),\
    \ f.end()), f.end());\n        for (const auto p : f) {\n            if (p < 2\
    \ || n % p) throw std::invalid_argument(\"invalid factor list\");\n          \
    \  do { n /= p; } while (n % p == 0);\n        }\n        if (n != 1) throw std::invalid_argument(\"\
    incomplete factor list\");\n    }\n\n    void setup(std::vector<U> f) {\n    \
    \    if (!m_) throw std::invalid_argument(\"zero modulus\");\n        normalize(f,\
    \ m_);\n        phi_ = m_;\n        for (U p : f) phi_ -= phi_ / p;\n        cyclic_\
    \ = m_ <= 2 || m_ == 4\n               || (f.size() == 1 && f[0] != 2)\n     \
    \          || (f.size() == 2 && f[0] == 2 && m_ % 4 == 2);\n    }\n\npublic:\n\
    \    // Trial division; this overload covers the standard 32-bit use case.\n \
    \   explicit ModularOrder(U modulus) : m_(modulus) {\n        if (m_ > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::invalid_argument(\"supply factors for a modulus larger\
    \ than uint32_t\");\n        setup(trial(m_));\n        phi_factors_ = trial(phi_);\n\
    \    }\n\n    // Lists must consist of primes and may contain repetitions.\n \
    \   ModularOrder(U modulus, std::vector<U> factors, std::vector<U> phi_factors)\
    \ : m_(modulus) {\n        setup(std::move(factors));\n        normalize(phi_factors,\
    \ phi_);\n        phi_factors_ = std::move(phi_factors);\n    }\n\n    U modulus()\
    \ const { return m_; }\n    U totient() const { return phi_; }\n\n    std::optional<U>\
    \ order(U a) const {\n        a %= m_;\n        if (std::gcd(a, m_) != 1) return\
    \ std::nullopt;\n        U k = phi_;\n        for (U p : phi_factors_)\n     \
    \       while (k % p == 0 && power(a, k / p) == 1) k /= p;\n        return k;\n\
    \    }\n\n    std::optional<U> primitive_root() const {\n        if (!cyclic_)\
    \ return std::nullopt;\n        if (m_ <= 2) return m_ - 1;\n        for (U a\
    \ = 2; a < m_; ++a) if (order(a) == phi_) return a;\n        return std::nullopt;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ModularOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/ModularOrder.hpp.html\n\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass ModularOrder {\n    using U = std::uint64_t;\n\
    \    U m_ = 1, phi_ = 1;\n    std::vector<U> phi_factors_;\n    bool cyclic_ =\
    \ true;\n\n    static U mul(U a, U b, U m) {\n        if (!a || b <= std::numeric_limits<U>::max()\
    \ / a) return a * b % m;\n        const auto add = [m](U x, U y) { return x <\
    \ m - y ? x + y : x - (m - y); };\n        U r = 0;\n        for (; b; b >>= 1,\
    \ a = add(a, a)) if (b & 1) r = add(r, a);\n        return r;\n    }\n\n    U\
    \ power(U a, U k) const {\n        U r = 1 % m_;\n        for (; k; k >>= 1, a\
    \ = mul(a, a, m_)) if (k & 1) r = mul(r, a, m_);\n        return r;\n    }\n\n\
    \    static std::vector<U> trial(U n) {\n        std::vector<U> f;\n        for\
    \ (U p = 2; p <= n / p; ++p) if (n % p == 0) {\n            f.push_back(p);\n\
    \            do { n /= p; } while (n % p == 0);\n        }\n        if (n > 1)\
    \ f.push_back(n);\n        return f;\n    }\n\n    static void normalize(std::vector<U>&\
    \ f, U n) {\n        std::sort(f.begin(), f.end());\n        f.erase(std::unique(f.begin(),\
    \ f.end()), f.end());\n        for (const auto p : f) {\n            if (p < 2\
    \ || n % p) throw std::invalid_argument(\"invalid factor list\");\n          \
    \  do { n /= p; } while (n % p == 0);\n        }\n        if (n != 1) throw std::invalid_argument(\"\
    incomplete factor list\");\n    }\n\n    void setup(std::vector<U> f) {\n    \
    \    if (!m_) throw std::invalid_argument(\"zero modulus\");\n        normalize(f,\
    \ m_);\n        phi_ = m_;\n        for (U p : f) phi_ -= phi_ / p;\n        cyclic_\
    \ = m_ <= 2 || m_ == 4\n               || (f.size() == 1 && f[0] != 2)\n     \
    \          || (f.size() == 2 && f[0] == 2 && m_ % 4 == 2);\n    }\n\npublic:\n\
    \    // Trial division; this overload covers the standard 32-bit use case.\n \
    \   explicit ModularOrder(U modulus) : m_(modulus) {\n        if (m_ > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::invalid_argument(\"supply factors for a modulus larger\
    \ than uint32_t\");\n        setup(trial(m_));\n        phi_factors_ = trial(phi_);\n\
    \    }\n\n    // Lists must consist of primes and may contain repetitions.\n \
    \   ModularOrder(U modulus, std::vector<U> factors, std::vector<U> phi_factors)\
    \ : m_(modulus) {\n        setup(std::move(factors));\n        normalize(phi_factors,\
    \ phi_);\n        phi_factors_ = std::move(phi_factors);\n    }\n\n    U modulus()\
    \ const { return m_; }\n    U totient() const { return phi_; }\n\n    std::optional<U>\
    \ order(U a) const {\n        a %= m_;\n        if (std::gcd(a, m_) != 1) return\
    \ std::nullopt;\n        U k = phi_;\n        for (U p : phi_factors_)\n     \
    \       while (k % p == 0 && power(a, k / p) == 1) k /= p;\n        return k;\n\
    \    }\n\n    std::optional<U> primitive_root() const {\n        if (!cyclic_)\
    \ return std::nullopt;\n        if (m_ <= 2) return m_ - 1;\n        for (U a\
    \ = 2; a < m_; ++a) if (order(a) == phi_) return a;\n        return std::nullopt;\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/ModularOrder.hpp
  requiredBy:
  - tests/daily_exact_math.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-primitive-root.test.cpp
documentation_of: daily/math/ModularOrder.hpp
layout: document
title: "\u4E57\u6CD5\u4F4D\u6570\u30FB\u539F\u59CB\u6839"
---

正の法 $M$ と整数 $a$ に対して、$a^k\equiv1\pmod M$ を満たす最小の正整数 $k$ を求める。また、単元群が巡回なら最小の非負生成元を求める。

## API

- `eez::daily::ModularOrder(M)`：$1\le M\le 2^{32}-1$ の標準版。試し割りで前計算する。大きな法では素因数指定版を使う。
- `eez::daily::ModularOrder(M,factors,phi_factors)`：符号なし64ビットの法。$M$ と $\varphi(M)$ の素因数をそれぞれすべて渡す。
  各素因数は1回ずつでよく、重複してもよい。法0・不完全な因数列・対象を割り切れない値などには `invalid_argument`。各因数の素数性は検査しない。
- `modulus()`・`totient()`：法と $\varphi(M)$。
- `order(a)`：`uint64_t` の $a$ を法 $M$ に還元し、単元なら乗法位数、単元でなければ `nullopt`。
- `primitive_root()`：最小の非負生成元。単元群が巡回でなければ `std::nullopt`。
  法 $1$ では自明群として生成元は $0$、その位数は $1$ とする。

## 計算量

標準版の試し割りは最悪 $O(\sqrt M)$。
位数の照会は、重複込みの素因数個数を $K=\Omega(\varphi(M))$ として、
$O((K+1)\log M)$ 回の剰余乗算（$M\ge 2$）。積が64ビットを超える場合の各乗算は $O(\log M)$。
生成元は小さい候補から調べる。巡回群でも候補の探索には最悪 $O(M)$ 回の位数照会がかかる上界で、単なる剰余累乗1回分の処理ではない。法1では照会は定数時間。

~~~cpp
#include <cassert>
#include "daily/math/ModularOrder.hpp"
int main() {
    const eez::daily::ModularOrder m(14);
    assert(m.totient() == 6);
    assert(m.order(9) == 3 && !m.order(2));
    assert(m.primitive_root() == 3);
}
~~~
