---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/SumTwoSquares.hpp
    title: "\u4E8C\u5E73\u65B9\u548C\u306E\u500B\u6570\u3068\u5168\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/SumTwoSquares.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SumTwoSquares.hpp.html\n\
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
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/math/ModularSquareRoots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModularSquareRoots.hpp.html\n\
    #line 8 \"daily/math/ModularSquareRoots.hpp\"\n#include <optional>\n#include <span>\n\
    #line 11 \"daily/math/ModularSquareRoots.hpp\"\n#include <utility>\n#line 13 \"\
    daily/math/ModularSquareRoots.hpp\"\n\nnamespace eez::daily {\nnamespace square_root_detail\
    \ {\nusing U = std::uint64_t;\nusing W = __uint128_t;\n\ninline U mul(U a, U b,\
    \ U m) { return static_cast<U>(W(a) * b % m); }\ninline U sub(U a, U b, U m) {\
    \ return a >= b ? a - b : m - (b - a); }\ninline U power(U a, U n, U m) {\n  \
    \  U result = 1;\n    for (; n; n >>= 1, a = mul(a, a, m))\n        if (n & 1)\
    \ result = mul(result, a, m);\n    return result;\n}\n\n// p is already known\
    \ to be prime.\ninline std::optional<U> prime_root(U a, U p) {\n    if (p == 2\
    \ || a == 0) return a;\n    if (power(a, (p - 1) / 2, p) != 1) return std::nullopt;\n\
    \    const int s = std::countr_zero(p - 1);\n    const U q = (p - 1) >> s;\n \
    \   U r = power(a, q / 2 + 1, p);\n    if (s == 1) return r;\n    U z = 2;\n \
    \   while (power(z, (p - 1) / 2, p) != p - 1) ++z;\n    U c = power(z, q, p),\
    \ t = power(a, q, p);\n    int m = s;\n    while (t != 1) {\n        U tt = mul(t,\
    \ t, p);\n        int i = 1;\n        while (tt != 1) { tt = mul(tt, tt, p); ++i;\
    \ }\n        U b = c;\n        for (int j = i + 1; j < m; ++j) b = mul(b, b, p);\n\
    \        c = mul(b, b, p);\n        r = mul(r, b, p);\n        t = mul(t, c, p);\n\
    \        m = i;\n    }\n    return r;\n}\n\ninline U inverse(U a, U m) {\n   \
    \ U b = m, x = 1, y = 0;\n    while (b) {\n        const U q = a / b;\n      \
    \  const U r = a % b;\n        const U z = sub(x, mul(q, y, m), m);\n        a\
    \ = b; b = r; x = y; y = z;\n    }\n    return x;\n}\n\ninline std::pair<U, std::vector<U>>\
    \ local(U a, U p, U q, unsigned e) {\n    a %= q;\n    if (!a) {\n        U stride\
    \ = 1;\n        for (unsigned j = 0; j < (e + 1) / 2; ++j) stride *= p;\n    \
    \    return {stride, {0}};\n    }\n    unsigned v = 0;\n    for (; a % p == 0;\
    \ a /= p) ++v;\n    if (v % 2) return {1, {}};\n    U scale = 1;\n    for (unsigned\
    \ j = 0; j < v / 2; ++j) scale *= p;\n    // For v=2h, divide out p^(2h) before\
    \ lifting the unit roots.\n    const U mod = q / scale / scale;\n    std::vector<U>\
    \ roots;\n    if (p == 2) {\n        roots.push_back(1);\n        for (U cur =\
    \ 2; cur < mod; cur *= 2) {\n            std::vector<U> next;\n            for\
    \ (U r : roots)\n                for (U x : {r, r + cur})\n                  \
    \  if (mul(x, x, cur * 2) == a % (cur * 2)) next.push_back(x);\n            if\
    \ (next.empty()) return {1, {}};\n            roots = std::move(next);\n     \
    \   }\n    } else {\n        const auto u = prime_root(a % p, p);\n        if\
    \ (!u) return {1, {}};\n        U r = *u;\n        if (mod != p) {\n         \
    \   const U inv = power(mul(2, r, p), p - 2, p);\n            for (U cur = p;\
    \ cur < mod; cur *= p) {\n                const U next = cur * p;\n          \
    \      // The modular difference is divisible by the old modulus cur.\n      \
    \          const U delta = sub(a % next, mul(r, r, next), next);\n           \
    \     r += cur * mul(delta / cur, inv, p);\n            }\n        }\n       \
    \ roots = {r, mod - r};\n    }\n    for (U& r : roots) r *= scale;\n    return\
    \ {q / scale, std::move(roots)};\n}\n} // namespace square_root_detail\n\ninline\
    \ std::optional<std::uint64_t> modular_sqrt_prime(std::uint64_t a, std::uint64_t\
    \ p) {\n    if (!is_prime_64(p)) throw std::invalid_argument(\"prime square root\
    \ needs a prime modulus\");\n    return square_root_detail::prime_root(a % p,\
    \ p);\n}\n\nclass ModularSquareRoots {\n    using U = std::uint64_t;\n    U modulus_,\
    \ stride_;\n    std::vector<U> residues_;\n    ModularSquareRoots(U modulus, U\
    \ stride, std::vector<U> residues)\n        : modulus_(modulus), stride_(stride),\
    \ residues_(std::move(residues)) {}\n    friend ModularSquareRoots modular_square_roots(U,\
    \ U);\n\npublic:\n    U modulus() const { return modulus_; }\n    U stride() const\
    \ { return stride_; }\n    std::span<const U> residues() const { return residues_;\
    \ }\n    U count() const { return (modulus_ / stride_) * residues_.size(); }\n\
    \    std::optional<U> kth(U k) const {\n        if (k >= count()) return std::nullopt;\n\
    \        return (k / residues_.size()) * stride_ + residues_[k % residues_.size()];\n\
    \    }\n};\n\ninline ModularSquareRoots modular_square_roots(std::uint64_t a,\
    \ std::uint64_t m) {\n    using namespace square_root_detail;\n    if (!m) throw\
    \ std::invalid_argument(\"square root needs a positive modulus\");\n    const\
    \ auto factors = factorize_64(m);\n    std::vector<U> residues{0};\n    U stride\
    \ = 1;\n    for (std::size_t i = 0, j; i < factors.size(); i = j) {\n        const\
    \ U p = factors[i];\n        U q = 1;\n        for (j = i; j < factors.size()\
    \ && factors[j] == p; ++j) q *= p;\n        auto [next_stride, roots] = local(a,\
    \ p, q, static_cast<unsigned>(j - i));\n        if (roots.empty()) return ModularSquareRoots(m,\
    \ 1, {});\n        // Combine modulo the chosen strides, not the full prime powers.\n\
    \        const U inv = inverse(stride % next_stride, next_stride);\n        std::vector<U>\
    \ next;\n        next.reserve(residues.size() * roots.size());\n        for (U\
    \ x : residues)\n            for (U y : roots) {\n                const U k =\
    \ mul(sub(y, x % next_stride, next_stride), inv, next_stride);\n             \
    \   next.push_back(x + stride * k);\n            }\n        stride *= next_stride;\n\
    \        residues = std::move(next);\n    }\n    std::sort(residues.begin(), residues.end());\n\
    \    return ModularSquareRoots(m, stride, std::move(residues));\n}\n\n} // namespace\
    \ eez::daily\n#line 11 \"daily/math/SumTwoSquares.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class TwoSquareOrder { canonical, ordered };\n\nclass SumTwoSquares\
    \ {\n    using U = std::uint64_t;\n    using W = __int128_t;\n    using UW = __uint128_t;\n\
    \    using Gaussian = std::pair<W, W>;\n    U n_, choices_ = 1;\n    Gaussian\
    \ fixed_{1, 0};\n    std::vector<std::pair<U, unsigned>> split_;\n\n    static\
    \ U isqrt(U n) {\n        U l = 0, r = U(1) << 32;\n        while (r - l > 1)\
    \ {\n            const U m = l + (r - l) / 2;\n            if (UW(m) * m <= n)\
    \ l = m;\n            else r = m;\n        }\n        return l;\n    }\n\n   \
    \ static bool square(U n) {\n        const U x = isqrt(n);\n        return x *\
    \ x == n;\n    }\n\n    static Gaussian mul(Gaussian a, Gaussian b) {\n      \
    \  return {a.first * b.first - a.second * b.second,\n                a.first *\
    \ b.second + a.second * b.first};\n    }\n\n    static Gaussian prime_pair(U p)\
    \ {\n        const auto root = modular_sqrt_prime(p - 1, p);\n        if (!root)\
    \ throw std::logic_error(\"missing square root of -1 for a split prime\");\n \
    \       U a = p, b = std::min(*root, p - *root);\n        while (UW(b) * b > p)\
    \ {\n            const U r = a % b;\n            a = b;\n            b = r;\n\
    \        }\n        const U rest = p - b * b, c = isqrt(rest);\n        if (c\
    \ * c != rest) throw std::logic_error(\"Cornacchia did not find a split prime\
    \ pair\");\n        return {b, c};\n    }\n\npublic:\n    explicit SumTwoSquares(U\
    \ n) : n_(n) {\n        if (!n) return;\n        const auto factors = factorize_64(n);\n\
    \        for (std::size_t i = 0, j; i < factors.size(); i = j) {\n           \
    \ const U p = factors[i];\n            j = i + 1;\n            while (j < factors.size()\
    \ && factors[j] == p) ++j;\n            const auto e = static_cast<unsigned>(j\
    \ - i);\n            if (p == 2) {\n                for (unsigned t = 0; t < e;\
    \ ++t) fixed_ = mul(fixed_, {1, 1});\n            } else if (p % 4 == 3) {\n \
    \               if (e % 2) { choices_ = 0; return; }\n                for (unsigned\
    \ t = 0; t < e / 2; ++t) fixed_ = mul(fixed_, {p, 0});\n            } else {\n\
    \                split_.emplace_back(p, e);\n                choices_ *= (e +\
    \ 1);\n            }\n        }\n    }\n\n    U count(TwoSquareOrder order = TwoSquareOrder::canonical)\
    \ const {\n        if (!n_) return 1;\n        if (!choices_) return 0;\n    \
    \    const U axis = square(n_);\n        if (order == TwoSquareOrder::ordered)\
    \ return choices_ + axis;\n        const U diagonal = n_ % 2 == 0 && square(n_\
    \ / 2);\n        return static_cast<U>((UW(choices_) + axis + diagonal) / 2);\n\
    \    }\n\n    std::vector<std::pair<U, U>> enumerate(TwoSquareOrder order = TwoSquareOrder::canonical)\
    \ const {\n        if (!n_) return {{0, 0}};\n        if (!choices_) return {};\n\
    \        std::vector<Gaussian> partial{fixed_};\n        for (const auto& [p,\
    \ e] : split_) {\n            const auto pi = prime_pair(p);\n            std::vector<Gaussian>\
    \ power{Gaussian{1, 0}};\n            for (unsigned j = 0; j < e; ++j) power.push_back(mul(power.back(),\
    \ pi));\n            std::vector<Gaussian> factor;\n            for (unsigned\
    \ j = 0; j <= e; ++j) {\n                const auto q = power[e - j];\n      \
    \          factor.push_back(mul(power[j], {q.first, -q.second}));\n          \
    \  }\n            std::vector<Gaussian> next;\n            if (partial.size()\
    \ > next.max_size() / (e + 1))\n                throw std::length_error(\"too\
    \ many two-square representations\");\n            next.reserve(partial.size()\
    \ * (e + 1));\n            for (const auto& a : partial)\n                for\
    \ (const auto& b : factor) next.push_back(mul(a, b));\n            partial = std::move(next);\n\
    \        }\n        const auto abs = [](W a) { return static_cast<U>(a < 0 ? -a\
    \ : a); };\n        std::vector<std::pair<U, U>> result;\n        result.reserve(partial.size());\n\
    \        for (const auto& a : partial) {\n            U x = abs(a.first), y =\
    \ abs(a.second);\n            if (x > y) std::swap(x, y);\n            result.emplace_back(x,\
    \ y);\n            if (order == TwoSquareOrder::ordered && x != y) result.emplace_back(y,\
    \ x);\n        }\n        std::sort(result.begin(), result.end());\n        result.erase(std::unique(result.begin(),\
    \ result.end()), result.end());\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 3 \"tests/sum_two_squares.cpp\"\n#include <cassert>\n#line\
    \ 6 \"tests/sum_two_squares.cpp\"\n#include <iostream>\n#include <limits>\n#line\
    \ 9 \"tests/sum_two_squares.cpp\"\n\nusing eez::daily::SumTwoSquares;\nusing eez::daily::TwoSquareOrder;\n\
    using U = std::uint64_t;\nusing W = __uint128_t;\nusing Pair = std::pair<U,U>;\n\
    \nstatic U power(U a, unsigned e) {\n    W r = 1;\n    while (e--) r *= a;\n \
    \   assert(r <= std::numeric_limits<U>::max());\n    return static_cast<U>(r);\n\
    }\n\nstatic void check(U n, U canonical_count, U ordered_count) {\n    const SumTwoSquares\
    \ square(n);\n    assert(square.count() == canonical_count && square.count(TwoSquareOrder::ordered)\
    \ == ordered_count);\n    const auto canonical = square.enumerate(), ordered =\
    \ square.enumerate(TwoSquareOrder::ordered);\n    assert(canonical.size() == canonical_count\
    \ && ordered.size() == ordered_count);\n    assert(std::is_sorted(canonical.begin(),\
    \ canonical.end()) && std::is_sorted(ordered.begin(), ordered.end()));\n    assert(std::adjacent_find(canonical.begin(),\
    \ canonical.end()) == canonical.end());\n    assert(std::adjacent_find(ordered.begin(),\
    \ ordered.end()) == ordered.end());\n    std::vector<Pair> expanded;\n    for\
    \ (const auto& [x,y] : canonical) {\n        assert(x <= y && W(x)*x + W(y)*y\
    \ == n);\n        expanded.emplace_back(x,y);\n        if (x != y) expanded.emplace_back(y,x);\n\
    \    }\n    std::sort(expanded.begin(), expanded.end());\n    assert(expanded\
    \ == ordered);\n}\n\nint main() {\n    constexpr U limit = 36000;\n    std::vector<std::vector<Pair>>\
    \ truth(limit + 1);\n    for (U x = 0; 2*x*x <= limit; ++x)\n        for (U y\
    \ = x; x*x+y*y <= limit; ++y) truth[x*x+y*y].emplace_back(x,y);\n    std::size_t\
    \ witnesses = 0;\n    for (U n = 0; n <= limit; ++n) {\n        const auto& expected\
    \ = truth[n];\n        const SumTwoSquares index(n);\n        const auto pairs\
    \ = index.enumerate();\n        assert(index.count() == expected.size() && pairs\
    \ == expected);\n        std::vector<Pair> ordered;\n        for (const auto&\
    \ [x,y] : expected) {\n            ordered.emplace_back(x,y);\n            if\
    \ (x != y) ordered.emplace_back(y,x);\n        }\n        std::sort(ordered.begin(),\
    \ ordered.end());\n        assert(index.count(TwoSquareOrder::ordered) == ordered.size());\n\
    \        assert(index.enumerate(TwoSquareOrder::ordered) == ordered);\n      \
    \  witnesses += expected.size();\n    }\n    check(18446744073709551557ULL, 1,\
    \ 2);\n    check(18446744073709551533ULL, 1, 2);\n    check(std::numeric_limits<U>::max(),\
    \ 0, 0);\n    check(std::numeric_limits<U>::max() - 1, 0, 0);\n    check(U(1)\
    \ << 63, 1, 1);\n    check(U(1) << 62, 1, 2);\n    check(power(5,27), 14, 28);\n\
    \    check(power(13,11)*power(17,5), 36, 72);\n    check(power(3,38), 1, 2);\n\
    \    check(power(3,39), 0, 0);\n    check(power(5,26), 14, 28);\n    check(2*power(5,26),\
    \ 14, 27);\n    const U high_square = power((U(1)<<32)-1, 2);\n    check(high_square,\
    \ 41, 82); // Four split Fermat primes, each squared.\n    std::cout << limit\
    \ + 1 << \" exhaustive values, \" << witnesses << \" canonical witnesses\\n\"\
    ;\n}\n"
  code: "#include \"../daily/math/SumTwoSquares.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <limits>\n#include <vector>\n\nusing eez::daily::SumTwoSquares;\nusing eez::daily::TwoSquareOrder;\n\
    using U = std::uint64_t;\nusing W = __uint128_t;\nusing Pair = std::pair<U,U>;\n\
    \nstatic U power(U a, unsigned e) {\n    W r = 1;\n    while (e--) r *= a;\n \
    \   assert(r <= std::numeric_limits<U>::max());\n    return static_cast<U>(r);\n\
    }\n\nstatic void check(U n, U canonical_count, U ordered_count) {\n    const SumTwoSquares\
    \ square(n);\n    assert(square.count() == canonical_count && square.count(TwoSquareOrder::ordered)\
    \ == ordered_count);\n    const auto canonical = square.enumerate(), ordered =\
    \ square.enumerate(TwoSquareOrder::ordered);\n    assert(canonical.size() == canonical_count\
    \ && ordered.size() == ordered_count);\n    assert(std::is_sorted(canonical.begin(),\
    \ canonical.end()) && std::is_sorted(ordered.begin(), ordered.end()));\n    assert(std::adjacent_find(canonical.begin(),\
    \ canonical.end()) == canonical.end());\n    assert(std::adjacent_find(ordered.begin(),\
    \ ordered.end()) == ordered.end());\n    std::vector<Pair> expanded;\n    for\
    \ (const auto& [x,y] : canonical) {\n        assert(x <= y && W(x)*x + W(y)*y\
    \ == n);\n        expanded.emplace_back(x,y);\n        if (x != y) expanded.emplace_back(y,x);\n\
    \    }\n    std::sort(expanded.begin(), expanded.end());\n    assert(expanded\
    \ == ordered);\n}\n\nint main() {\n    constexpr U limit = 36000;\n    std::vector<std::vector<Pair>>\
    \ truth(limit + 1);\n    for (U x = 0; 2*x*x <= limit; ++x)\n        for (U y\
    \ = x; x*x+y*y <= limit; ++y) truth[x*x+y*y].emplace_back(x,y);\n    std::size_t\
    \ witnesses = 0;\n    for (U n = 0; n <= limit; ++n) {\n        const auto& expected\
    \ = truth[n];\n        const SumTwoSquares index(n);\n        const auto pairs\
    \ = index.enumerate();\n        assert(index.count() == expected.size() && pairs\
    \ == expected);\n        std::vector<Pair> ordered;\n        for (const auto&\
    \ [x,y] : expected) {\n            ordered.emplace_back(x,y);\n            if\
    \ (x != y) ordered.emplace_back(y,x);\n        }\n        std::sort(ordered.begin(),\
    \ ordered.end());\n        assert(index.count(TwoSquareOrder::ordered) == ordered.size());\n\
    \        assert(index.enumerate(TwoSquareOrder::ordered) == ordered);\n      \
    \  witnesses += expected.size();\n    }\n    check(18446744073709551557ULL, 1,\
    \ 2);\n    check(18446744073709551533ULL, 1, 2);\n    check(std::numeric_limits<U>::max(),\
    \ 0, 0);\n    check(std::numeric_limits<U>::max() - 1, 0, 0);\n    check(U(1)\
    \ << 63, 1, 1);\n    check(U(1) << 62, 1, 2);\n    check(power(5,27), 14, 28);\n\
    \    check(power(13,11)*power(17,5), 36, 72);\n    check(power(3,38), 1, 2);\n\
    \    check(power(3,39), 0, 0);\n    check(power(5,26), 14, 28);\n    check(2*power(5,26),\
    \ 14, 27);\n    const U high_square = power((U(1)<<32)-1, 2);\n    check(high_square,\
    \ 41, 82); // Four split Fermat primes, each squared.\n    std::cout << limit\
    \ + 1 << \" exhaustive values, \" << witnesses << \" canonical witnesses\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/math/SumTwoSquares.hpp
  - daily/math/Factor64.hpp
  - daily/math/ModularSquareRoots.hpp
  isVerificationFile: false
  path: tests/sum_two_squares.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sum_two_squares.cpp
layout: document
redirect_from:
- /library/tests/sum_two_squares.cpp
- /library/tests/sum_two_squares.cpp.html
title: tests/sum_two_squares.cpp
---
