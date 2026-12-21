---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularPowerOrbit.hpp
    title: "\u51AA\u5270\u4F59\u306E\u51FA\u73FE\u6307\u6570\u30FB\u5468\u671F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/ModularPowerOrbit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModularPowerOrbit.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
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
    \    return result;\n}\n} // namespace eez::daily\n#line 7 \"daily/math/ModularPowerOrbit.hpp\"\
    \n#include <optional>\n#line 9 \"daily/math/ModularPowerOrbit.hpp\"\n#include\
    \ <utility>\n#line 11 \"daily/math/ModularPowerOrbit.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass ModularPowerOrbit {\n    using U = std::uint64_t;\n    using W =\
    \ __uint128_t;\n    U modulus_, unit_modulus_, unit_order_ = 1;\n    U width_\
    \ = 1, start_inverse_ = 0, giant_ = 0;\n    std::vector<U> prefix_;\n    std::vector<std::pair<U,\
    \ U>> babies_;\n\n    static U mul(U a, U b, U m) { return static_cast<U>(W(a)\
    \ * b % m); }\n    static U power(U a, U n, U m) {\n        U r = 1;\n       \
    \ for (; n; n >>= 1, a = mul(a, a, m))\n            if (n & 1) r = mul(r, a, m);\n\
    \        return r;\n    }\n    static U ceil_sqrt(U n) {\n        U l = 0, r =\
    \ U(1) << 32;\n        while (r - l > 1) {\n            const U mid = l + (r -\
    \ l) / 2;\n            if (W(mid) * mid >= n) r = mid;\n            else l = mid;\n\
    \        }\n        return r;\n    }\n\npublic:\n    struct Occurrences { U first,\
    \ period; };\n\n    // The baby table uses at most max_babies entries.\n    explicit\
    \ ModularPowerOrbit(U base, U modulus, U max_babies = 1'000'000)\n        : modulus_(modulus),\
    \ unit_modulus_(modulus) {\n        if (!modulus_ || !max_babies) throw std::invalid_argument(\"\
    zero modulus or baby table budget\");\n        base %= modulus_;\n        U actual\
    \ = 1 % modulus_;\n        for (U g = std::gcd(base, unit_modulus_); g > 1; g\
    \ = std::gcd(base, unit_modulus_)) {\n            prefix_.push_back(actual);\n\
    \            actual = mul(actual, base, modulus_);\n            unit_modulus_\
    \ /= g;\n        }\n        if (unit_modulus_ == 1) return;\n        base %= unit_modulus_;\n\
    \n        // Unit order divides phi. Keep only the necessary prime powers.\n \
    \       unit_order_ = unit_modulus_;\n        U last = 0;\n        for (U p :\
    \ factorize_64(unit_modulus_))\n            if (p != last) { unit_order_ -= unit_order_\
    \ / p; last = p; }\n        for (U p : factorize_64(unit_order_))\n          \
    \  if (unit_order_ % p == 0 && power(base, unit_order_ / p, unit_modulus_) ==\
    \ 1)\n                unit_order_ /= p;\n\n        const U t = preperiod() % unit_order_;\n\
    \        start_inverse_ = power(base, t ? unit_order_ - t : 0, unit_modulus_);\n\
    \        width_ = std::min(ceil_sqrt(unit_order_), max_babies);\n        if (width_\
    \ > babies_.max_size()) throw std::length_error(\"baby table too large\");\n \
    \       U r = 1;\n        babies_.reserve(width_);\n        for (U j = 0; j <\
    \ width_; ++j) {\n            babies_.emplace_back(r, j);\n            r = mul(r,\
    \ base, unit_modulus_);\n        }\n        std::sort(babies_.begin(), babies_.end());\n\
    \        giant_ = power(base, unit_order_ - width_, unit_modulus_);\n    }\n\n\
    \    U preperiod() const { return prefix_.size(); }\n    U period() const { return\
    \ unit_order_; }\n\n    std::optional<Occurrences> occurrences(U residue) const\
    \ {\n        residue %= modulus_;\n        for (U i = 0; i < preperiod(); ++i)\n\
    \            if (prefix_[i] == residue) return Occurrences{i, 0};\n        if\
    \ (residue % (modulus_ / unit_modulus_) != 0) return std::nullopt;\n        if\
    \ (unit_modulus_ == 1) return Occurrences{preperiod(), 1};\n        if (std::gcd(residue,\
    \ unit_modulus_) != 1) return std::nullopt;\n        U x = mul(residue % unit_modulus_,\
    \ start_inverse_, unit_modulus_);\n        for (U i = 0;; i += width_) {\n   \
    \         const auto it = std::lower_bound(babies_.begin(), babies_.end(), std::pair<U,\
    \ U>{x, 0});\n            if (it != babies_.end() && it->first == x && it->second\
    \ < unit_order_ - i)\n                return Occurrences{preperiod() + i + it->second,\
    \ unit_order_};\n            if (unit_order_ - i <= width_) break;\n         \
    \   x = mul(x, giant_, unit_modulus_);\n        }\n        return std::nullopt;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/modular_power_orbit.cpp\"\
    \n#include <cassert>\n#line 4 \"tests/modular_power_orbit.cpp\"\n#include <limits>\n\
    #line 7 \"tests/modular_power_orbit.cpp\"\n\nusing eez::daily::ModularPowerOrbit;\n\
    using U = std::uint64_t;\n\nstatic void expect(const ModularPowerOrbit& orbit,\
    \ U y, U first, U period) {\n    const auto r = orbit.occurrences(y);\n    assert(r\
    \ && r->first == first && r->period == period);\n}\n\nint main() {\n    for (int\
    \ m = 1; m <= 117; ++m)\n        for (int a = 0; a < m; ++a) {\n            std::vector<int>\
    \ first(m, -1);\n            int length = 0, r = 1 % m;\n            while (first[r]\
    \ < 0) {\n                first[r] = length++;\n                r = r * a % m;\n\
    \            }\n            const U t = first[r], period = length - first[r];\n\
    \            // Include one-entry giant-step tables, plus balanced and in-between\
    \ sizes.\n            const ModularPowerOrbit orbit(a + 7 * m, m, 1 + (a + m)\
    \ % 19);\n            assert(orbit.preperiod() == t && orbit.period() == period);\n\
    \            for (int y = 0; y < m; ++y) {\n                if (first[y] < 0)\
    \ assert(!orbit.occurrences(y + 5 * m));\n                else expect(orbit, y\
    \ + 5 * m, first[y], U(first[y]) < t ? 0 : period);\n            }\n        }\n\
    \    constexpr U M = std::numeric_limits<U>::max(), p = 18446744073709551557ULL;\n\
    \    {\n        ModularPowerOrbit orbit(2, M, 3);\n        assert(orbit.preperiod()\
    \ == 0 && orbit.period() == 64);\n        for (unsigned i = 0; i < 64; ++i) expect(orbit,\
    \ U(1) << i, i, 64);\n        assert(!orbit.occurrences(3) && !orbit.occurrences(7));\n\
    \    }\n    {\n        const ModularPowerOrbit orbit(p - 1, p, 1);\n        assert(orbit.preperiod()\
    \ == 0 && orbit.period() == 2);\n        expect(orbit, 1, 0, 2);\n        expect(orbit,\
    \ p - 1, 1, 2);\n        assert(!orbit.occurrences(p - 2));\n    }\n    {\n  \
    \      constexpr U a = U(1) << 62;\n        const ModularPowerOrbit orbit(2, 3\
    \ * a, 1);\n        assert(orbit.preperiod() == 62 && orbit.period() == 2);\n\
    \        for (unsigned i = 0; i < 62; ++i) expect(orbit, U(1) << i, i, 0);\n \
    \       expect(orbit, a, 62, 2);\n        expect(orbit, 2 * a, 63, 2);\n     \
    \   assert(!orbit.occurrences(0) && !orbit.occurrences(a + 1));\n    }\n    {\n\
    \        const ModularPowerOrbit orbit(0, M);\n        assert(orbit.preperiod()\
    \ == 1 && orbit.period() == 1);\n        expect(orbit, 1, 0, 0);\n        expect(orbit,\
    \ 0, 1, 1);\n        assert(!orbit.occurrences(M - 1));\n        const ModularPowerOrbit\
    \ singleton(M, 1);\n        expect(singleton, M, 0, 1);\n    }\n    {\n      \
    \  const ModularPowerOrbit orbit(3, 998244353);\n        assert(orbit.period()\
    \ == 998244352);\n        expect(orbit, 332748118, 998244351, 998244352);\n  \
    \      expect(orbit, 998244352, 499122176, 998244352);\n    }\n    for (const\
    \ auto& [m, b] : {std::pair<U,U>{0, 1}, std::pair<U,U>{1, 0}}) {\n        bool\
    \ bad = false;\n        try { (void)ModularPowerOrbit(2, m, b); } catch (const\
    \ std::invalid_argument&) { bad = true; }\n        assert(bad);\n    }\n}\n"
  code: "#include \"../daily/math/ModularPowerOrbit.hpp\"\n#include <cassert>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nusing\
    \ eez::daily::ModularPowerOrbit;\nusing U = std::uint64_t;\n\nstatic void expect(const\
    \ ModularPowerOrbit& orbit, U y, U first, U period) {\n    const auto r = orbit.occurrences(y);\n\
    \    assert(r && r->first == first && r->period == period);\n}\n\nint main() {\n\
    \    for (int m = 1; m <= 117; ++m)\n        for (int a = 0; a < m; ++a) {\n \
    \           std::vector<int> first(m, -1);\n            int length = 0, r = 1\
    \ % m;\n            while (first[r] < 0) {\n                first[r] = length++;\n\
    \                r = r * a % m;\n            }\n            const U t = first[r],\
    \ period = length - first[r];\n            // Include one-entry giant-step tables,\
    \ plus balanced and in-between sizes.\n            const ModularPowerOrbit orbit(a\
    \ + 7 * m, m, 1 + (a + m) % 19);\n            assert(orbit.preperiod() == t &&\
    \ orbit.period() == period);\n            for (int y = 0; y < m; ++y) {\n    \
    \            if (first[y] < 0) assert(!orbit.occurrences(y + 5 * m));\n      \
    \          else expect(orbit, y + 5 * m, first[y], U(first[y]) < t ? 0 : period);\n\
    \            }\n        }\n    constexpr U M = std::numeric_limits<U>::max(),\
    \ p = 18446744073709551557ULL;\n    {\n        ModularPowerOrbit orbit(2, M, 3);\n\
    \        assert(orbit.preperiod() == 0 && orbit.period() == 64);\n        for\
    \ (unsigned i = 0; i < 64; ++i) expect(orbit, U(1) << i, i, 64);\n        assert(!orbit.occurrences(3)\
    \ && !orbit.occurrences(7));\n    }\n    {\n        const ModularPowerOrbit orbit(p\
    \ - 1, p, 1);\n        assert(orbit.preperiod() == 0 && orbit.period() == 2);\n\
    \        expect(orbit, 1, 0, 2);\n        expect(orbit, p - 1, 1, 2);\n      \
    \  assert(!orbit.occurrences(p - 2));\n    }\n    {\n        constexpr U a = U(1)\
    \ << 62;\n        const ModularPowerOrbit orbit(2, 3 * a, 1);\n        assert(orbit.preperiod()\
    \ == 62 && orbit.period() == 2);\n        for (unsigned i = 0; i < 62; ++i) expect(orbit,\
    \ U(1) << i, i, 0);\n        expect(orbit, a, 62, 2);\n        expect(orbit, 2\
    \ * a, 63, 2);\n        assert(!orbit.occurrences(0) && !orbit.occurrences(a +\
    \ 1));\n    }\n    {\n        const ModularPowerOrbit orbit(0, M);\n        assert(orbit.preperiod()\
    \ == 1 && orbit.period() == 1);\n        expect(orbit, 1, 0, 0);\n        expect(orbit,\
    \ 0, 1, 1);\n        assert(!orbit.occurrences(M - 1));\n        const ModularPowerOrbit\
    \ singleton(M, 1);\n        expect(singleton, M, 0, 1);\n    }\n    {\n      \
    \  const ModularPowerOrbit orbit(3, 998244353);\n        assert(orbit.period()\
    \ == 998244352);\n        expect(orbit, 332748118, 998244351, 998244352);\n  \
    \      expect(orbit, 998244352, 499122176, 998244352);\n    }\n    for (const\
    \ auto& [m, b] : {std::pair<U,U>{0, 1}, std::pair<U,U>{1, 0}}) {\n        bool\
    \ bad = false;\n        try { (void)ModularPowerOrbit(2, m, b); } catch (const\
    \ std::invalid_argument&) { bad = true; }\n        assert(bad);\n    }\n}\n"
  dependsOn:
  - daily/math/ModularPowerOrbit.hpp
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: tests/modular_power_orbit.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/modular_power_orbit.cpp
layout: document
redirect_from:
- /library/tests/modular_power_orbit.cpp
- /library/tests/modular_power_orbit.cpp.html
title: tests/modular_power_orbit.cpp
---
