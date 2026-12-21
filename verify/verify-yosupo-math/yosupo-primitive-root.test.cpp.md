---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularOrder.hpp
    title: "\u4E57\u6CD5\u4F4D\u6570\u30FB\u539F\u59CB\u6839"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/primitive_root
    links:
    - https://judge.yosupo.jp/problem/primitive_root
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-primitive-root.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/primitive_root\"\n#line 2\
    \ \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline\
    \ constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\n\
    inline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a,\
    \ U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U\
    \ a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n   \
    \     if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s)\
    \ {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/math/ModularOrder.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModularOrder.hpp.html\n\n#line\
    \ 6 \"daily/math/ModularOrder.hpp\"\n#include <limits>\n#line 8 \"daily/math/ModularOrder.hpp\"\
    \n#include <optional>\n#line 10 \"daily/math/ModularOrder.hpp\"\n#include <utility>\n\
    #line 12 \"daily/math/ModularOrder.hpp\"\n\nnamespace eez::daily {\n\nclass ModularOrder\
    \ {\n    using U = std::uint64_t;\n    U m_ = 1, phi_ = 1;\n    std::vector<U>\
    \ phi_factors_;\n    bool cyclic_ = true;\n\n    static U mul(U a, U b, U m) {\n\
    \        if (!a || b <= std::numeric_limits<U>::max() / a) return a * b % m;\n\
    \        const auto add = [m](U x, U y) { return x < m - y ? x + y : x - (m -\
    \ y); };\n        U r = 0;\n        for (; b; b >>= 1, a = add(a, a)) if (b &\
    \ 1) r = add(r, a);\n        return r;\n    }\n\n    U power(U a, U k) const {\n\
    \        U r = 1 % m_;\n        for (; k; k >>= 1, a = mul(a, a, m_)) if (k &\
    \ 1) r = mul(r, a, m_);\n        return r;\n    }\n\n    static std::vector<U>\
    \ trial(U n) {\n        std::vector<U> f;\n        for (U p = 2; p <= n / p; ++p)\
    \ if (n % p == 0) {\n            f.push_back(p);\n            do { n /= p; } while\
    \ (n % p == 0);\n        }\n        if (n > 1) f.push_back(n);\n        return\
    \ f;\n    }\n\n    static void normalize(std::vector<U>& f, U n) {\n        std::sort(f.begin(),\
    \ f.end());\n        f.erase(std::unique(f.begin(), f.end()), f.end());\n    \
    \    for (const auto p : f) {\n            if (p < 2 || n % p) throw std::invalid_argument(\"\
    invalid factor list\");\n            do { n /= p; } while (n % p == 0);\n    \
    \    }\n        if (n != 1) throw std::invalid_argument(\"incomplete factor list\"\
    );\n    }\n\n    void setup(std::vector<U> f) {\n        if (!m_) throw std::invalid_argument(\"\
    zero modulus\");\n        normalize(f, m_);\n        phi_ = m_;\n        for (U\
    \ p : f) phi_ -= phi_ / p;\n        cyclic_ = m_ <= 2 || m_ == 4\n           \
    \    || (f.size() == 1 && f[0] != 2)\n               || (f.size() == 2 && f[0]\
    \ == 2 && m_ % 4 == 2);\n    }\n\npublic:\n    // Trial division; this overload\
    \ covers the standard 32-bit use case.\n    explicit ModularOrder(U modulus) :\
    \ m_(modulus) {\n        if (m_ > std::numeric_limits<std::uint32_t>::max())\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-math/yosupo-primitive-root.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int q;\n    if (!(std::cin >> q)) return 0;\n\
    \    while (q--) {\n        std::uint64_t p;\n        std::cin >> p;\n       \
    \ const eez::daily::ModularOrder plan(p, {p}, eez::daily::factorize_64(p - 1));\n\
    \        std::cout << plan.primitive_root().value() << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/primitive_root\"\n#include\
    \ \"../../daily/math/Factor64.hpp\"\n#include \"../../daily/math/ModularOrder.hpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int q;\n    if (!(std::cin >> q)) return 0;\n\
    \    while (q--) {\n        std::uint64_t p;\n        std::cin >> p;\n       \
    \ const eez::daily::ModularOrder plan(p, {p}, eez::daily::factorize_64(p - 1));\n\
    \        std::cout << plan.primitive_root().value() << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/math/Factor64.hpp
  - daily/math/ModularOrder.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-primitive-root.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-primitive-root.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-primitive-root.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-primitive-root.test.cpp.html
title: verify/verify-yosupo-math/yosupo-primitive-root.test.cpp
---
