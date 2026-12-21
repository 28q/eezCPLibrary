---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/subset_convolution.hpp
    title: "\u90E8\u5206\u96C6\u5408\u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: daily/fps/CountingSeries.hpp
    title: "\u90E8\u5206\u548C\u306E\u500B\u6570\u30FBEuler \u5909\u63DB\u30FBStirling\
      \ \u6570\u30FBBell \u6570\u3068\u6BCD\u95A2\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/fps/FPS.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5FAE\u7A4D\u5206\u30FB\u5DE8\u5927\u6307\u6570\u30FB\u591A\u9805\u5F0F\u9664\
      \u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/fps/LabeledStructures.hpp
    title: "\u9023\u7D50\u30B0\u30E9\u30D5\u30FBDAG\u30FB\u5199\u50CF\u30FB\u8449\u306E\
      \u6570\u5225\u306E\u6728\u3068\u30E9\u30D9\u30EB\u4ED8\u304D\u69CB\u9020\u306E\
      \u6570\u3048\u4E0A\u3052"
  - icon: ':heavy_check_mark:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/fps/SeriesComposition.hpp
    title: "FPS \u5408\u6210\u30FB\u5408\u6210\u9006\u95A2\u6570\u30FBPower Projection\u30FB\
      Lagrange \u53CD\u8EE2"
  - icon: ':warning:'
    path: daily/fps/SetSeries.hpp
    title: "\u96C6\u5408\u3079\u304D\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5408\u6210\u30FB\u3079\u304D\u5C04\u5F71\u3068\u96C6\u5408\u5206\u5272"
  - icon: ':heavy_check_mark:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/LabeledStructures.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/LabeledStructures.hpp.html\n\
    #line 2 \"daily/fps/CountingSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/CountingSeries.hpp.html\n\
    #line 2 \"daily/fps/FPS.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FPS.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 2 \"daily/math/ModularSquareRoots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModularSquareRoots.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #line 4 \"daily/math/Factor64.hpp\"\n#include <array>\n#line 8 \"daily/math/Factor64.hpp\"\
    \n#include <numeric>\n#line 11 \"daily/math/Factor64.hpp\"\n\nnamespace eez::daily\
    \ {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline constexpr\
    \ std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\ninline\
    \ constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a, U b,\
    \ U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U a,\
    \ U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n      \
    \  if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s) {\n\
    \    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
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
    \    return result;\n}\n} // namespace eez::daily\n#line 8 \"daily/math/ModularSquareRoots.hpp\"\
    \n#include <optional>\n#line 11 \"daily/math/ModularSquareRoots.hpp\"\n#include\
    \ <utility>\n#line 13 \"daily/math/ModularSquareRoots.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace square_root_detail {\nusing U = std::uint64_t;\nusing W = __uint128_t;\n\
    \ninline U mul(U a, U b, U m) { return static_cast<U>(W(a) * b % m); }\ninline\
    \ U sub(U a, U b, U m) { return a >= b ? a - b : m - (b - a); }\ninline U power(U\
    \ a, U n, U m) {\n    U result = 1;\n    for (; n; n >>= 1, a = mul(a, a, m))\n\
    \        if (n & 1) result = mul(result, a, m);\n    return result;\n}\n\n// p\
    \ is already known to be prime.\ninline std::optional<U> prime_root(U a, U p)\
    \ {\n    if (p == 2 || a == 0) return a;\n    if (power(a, (p - 1) / 2, p) !=\
    \ 1) return std::nullopt;\n    const int s = std::countr_zero(p - 1);\n    const\
    \ U q = (p - 1) >> s;\n    U r = power(a, q / 2 + 1, p);\n    if (s == 1) return\
    \ r;\n    U z = 2;\n    while (power(z, (p - 1) / 2, p) != p - 1) ++z;\n    U\
    \ c = power(z, q, p), t = power(a, q, p);\n    int m = s;\n    while (t != 1)\
    \ {\n        U tt = mul(t, t, p);\n        int i = 1;\n        while (tt != 1)\
    \ { tt = mul(tt, tt, p); ++i; }\n        U b = c;\n        for (int j = i + 1;\
    \ j < m; ++j) b = mul(b, b, p);\n        c = mul(b, b, p);\n        r = mul(r,\
    \ b, p);\n        t = mul(t, c, p);\n        m = i;\n    }\n    return r;\n}\n\
    \ninline U inverse(U a, U m) {\n    U b = m, x = 1, y = 0;\n    while (b) {\n\
    \        const U q = a / b;\n        const U r = a % b;\n        const U z = sub(x,\
    \ mul(q, y, m), m);\n        a = b; b = r; x = y; y = z;\n    }\n    return x;\n\
    }\n\ninline std::pair<U, std::vector<U>> local(U a, U p, U q, unsigned e) {\n\
    \    a %= q;\n    if (!a) {\n        U stride = 1;\n        for (unsigned j =\
    \ 0; j < (e + 1) / 2; ++j) stride *= p;\n        return {stride, {0}};\n    }\n\
    \    unsigned v = 0;\n    for (; a % p == 0; a /= p) ++v;\n    if (v % 2) return\
    \ {1, {}};\n    U scale = 1;\n    for (unsigned j = 0; j < v / 2; ++j) scale *=\
    \ p;\n    // For v=2h, divide out p^(2h) before lifting the unit roots.\n    const\
    \ U mod = q / scale / scale;\n    std::vector<U> roots;\n    if (p == 2) {\n \
    \       roots.push_back(1);\n        for (U cur = 2; cur < mod; cur *= 2) {\n\
    \            std::vector<U> next;\n            for (U r : roots)\n           \
    \     for (U x : {r, r + cur})\n                    if (mul(x, x, cur * 2) ==\
    \ a % (cur * 2)) next.push_back(x);\n            if (next.empty()) return {1,\
    \ {}};\n            roots = std::move(next);\n        }\n    } else {\n      \
    \  const auto u = prime_root(a % p, p);\n        if (!u) return {1, {}};\n   \
    \     U r = *u;\n        if (mod != p) {\n            const U inv = power(mul(2,\
    \ r, p), p - 2, p);\n            for (U cur = p; cur < mod; cur *= p) {\n    \
    \            const U next = cur * p;\n                // The modular difference\
    \ is divisible by the old modulus cur.\n                const U delta = sub(a\
    \ % next, mul(r, r, next), next);\n                r += cur * mul(delta / cur,\
    \ inv, p);\n            }\n        }\n        roots = {r, mod - r};\n    }\n \
    \   for (U& r : roots) r *= scale;\n    return {q / scale, std::move(roots)};\n\
    }\n} // namespace square_root_detail\n\ninline std::optional<std::uint64_t> modular_sqrt_prime(std::uint64_t\
    \ a, std::uint64_t p) {\n    if (!is_prime_64(p)) throw std::invalid_argument(\"\
    prime square root needs a prime modulus\");\n    return square_root_detail::prime_root(a\
    \ % p, p);\n}\n\nclass ModularSquareRoots {\n    using U = std::uint64_t;\n  \
    \  U modulus_, stride_;\n    std::vector<U> residues_;\n    ModularSquareRoots(U\
    \ modulus, U stride, std::vector<U> residues)\n        : modulus_(modulus), stride_(stride),\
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
    \ eez::daily\n#line 2 \"daily/fps/FormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html\n\
    #line 11 \"daily/fps/FormalPowerSeries.hpp\"\n\nnamespace eez::daily {\n\n// Convolution\
    \ accepts two spans and returns their ordinary product.\ntemplate<class F,class\
    \ Convolution>\nclass FormalPowerSeries {\npublic:\n    using Poly=std::vector<F>;\n\
    private:\n    Convolution conv_;\n    static std::size_t grow(std::size_t m,std::size_t\
    \ n) { return m+std::min(m,n-m); }\n\n    static F inv_unit(F a) {\n        if(a==F{0})\
    \ throw std::domain_error(\"zero FPS denominator\");\n        const F inv=[&]\
    \ {\n            if constexpr(requires { a.inv(); }) return a.inv();\n       \
    \     else return F{1}/a;\n        }();\n        if(!(a*inv==F{1})) throw std::domain_error(\"\
    FPS denominator is not a unit\");\n        return inv;\n    }\n\n    static F\
    \ scalar_power(F a,std::uint64_t k) {\n        F r{1};\n        while(k) {\n \
    \           if(k&1) r=r*a;\n            k>>=1;\n            if(k) a=a*a;\n   \
    \     }\n        return r;\n    }\n\n    static Poly integer_inverses(std::size_t\
    \ n) {\n        Poly r(n,F{1});\n        if(n<=1) return r;\n        for(std::size_t\
    \ i=1;i<n;++i) r[i]=r[i-1]*static_cast<F>(i);\n        auto inv=inv_unit(r.back());\n\
    \        for(auto i=n-1;i>0;--i) {\n            r[i]=r[i-1]*inv;\n           \
    \ inv=inv*static_cast<F>(i);\n        }\n        return r;\n    }\n\n    Poly\
    \ log_with(std::span<const F> a,std::span<const F> divisions,std::size_t n) {\n\
    \        Poly result(n,F{0});\n        if(n<=1) return result;\n        Poly derivative(std::min(n,a.size())-1,F{0});\n\
    \        for(std::size_t i=1;i<=derivative.size();++i) derivative[i-1]=a[i]*static_cast<F>(i);\n\
    \        const auto prod=multiply(derivative,inverse(a,n-1),n-1);\n        for(std::size_t\
    \ i=1;i<n;++i) result[i]=prod[i-1]*divisions[i];\n        return result;\n   \
    \ }\n\n    Poly exp_with(std::span<const F> a,std::span<const F> divisions,std::size_t\
    \ n) {\n        Poly g{F{1}},h{F{1}};\n        while(g.size()<n) {\n         \
    \   const auto m=g.size(),next=grow(m,n),len=next-m;\n            // g = exp(a)\
    \ mod x^m. Only the low len coefficients of 1/g\n            // are needed. Reuse\
    \ the previous inverse and lift its high half.\n            if(h.size()<len) {\n\
    \                const auto k=h.size();\n                auto gh=multiply(g,h,m);\n\
    \                auto high=multiply(h,std::span<const F>(gh).subspan(k),m-k);\n\
    \                for(const auto& x:high) h.push_back(F{0}-x);\n            }\n\
    \            // D=x*d/dx. g*Da-Dg vanishes below x^m, and Dg has degree <m.\n\
    \            // The high block times h is D(a-log g), shifted right by m.\n  \
    \          Poly da(std::min(next,a.size()),F{0});\n            for(std::size_t\
    \ i=1;i<da.size();++i) da[i]=a[i]*static_cast<F>(i);\n            auto residual=multiply(g,da,next);\n\
    \            auto correction=multiply(h,std::span<const F>(residual).subspan(m),len);\n\
    \            for(std::size_t i=0;i<len;++i) correction[i]=correction[i]*divisions[m+i];\n\
    \            auto high=multiply(g,correction,len);\n            g.insert(g.end(),high.begin(),high.end());\n\
    \        }\n        return g;\n    }\n\n    static std::size_t valuation(std::span<const\
    \ F> a,std::size_t n) {\n        std::size_t i=0;\n        for(;i<std::min(a.size(),n)\
    \ && a[i]==F{0};++i) {}\n        return i==std::min(a.size(),n)?n:i;\n    }\n\n\
    public:\n    explicit FormalPowerSeries(Convolution conv) : conv_(std::move(conv))\
    \ {}\n\n    Poly multiply(std::span<const F> a,std::span<const F> b,std::size_t\
    \ n) {\n        if(!n || a.empty() || b.empty()) return Poly(n,F{0});\n      \
    \  auto c=conv_(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));\n\
    \        c.resize(n,F{0});\n        return c;\n    }\n\n    Poly inverse(std::span<const\
    \ F> a,std::size_t n) {\n        if(!n) return {};\n        if(a.empty()) throw\
    \ std::invalid_argument(\"FPS inverse needs a unit constant\");\n        Poly\
    \ g{inv_unit(a[0])};\n        while(g.size()<n) {\n            const auto k=g.size(),m=grow(k,n);\n\
    \            // ag = 1 + x^k e. The low k coefficients of g stay unchanged.\n\
    \            auto ag=multiply(a,g,m);\n            auto high=multiply(g,std::span<const\
    \ F>(ag).subspan(k),m-k);\n            for(const auto& x:high) g.push_back(F{0}-x);\n\
    \        }\n        return g;\n    }\n\n    Poly logarithm(std::span<const F>\
    \ a,std::size_t n) {\n        if(!n) return {};\n        if(a.empty() || !(a[0]==F{1}))\
    \ throw std::invalid_argument(\"FPS log needs constant one\");\n        return\
    \ log_with(a,integer_inverses(n),n);\n    }\n\n    Poly exponential(std::span<const\
    \ F> a,std::size_t n) {\n        if(!n) return {};\n        if(!a.empty() && !(a[0]==F{0}))\
    \ throw std::invalid_argument(\"FPS exp needs constant zero\");\n        return\
    \ exp_with(a,integer_inverses(n),n);\n    }\n\n    Poly power(std::span<const\
    \ F> a,std::uint64_t k,std::size_t n) {\n        Poly result(n,F{0});\n      \
    \  if(!n) return result;\n        if(!k) { result[0]=F{1};return result; }\n \
    \       if(k==1) { std::copy_n(a.begin(),std::min(n,a.size()),result.begin());return\
    \ result; }\n        const auto v=valuation(a,n);\n        if(v==n || (v && k>(n-1)/v))\
    \ return result;\n        const auto shift=v?std::size_t(k)*v:0, len=n-shift;\n\
    \        const auto lead=a[v],scale=inv_unit(lead);\n        const auto src=a.subspan(v,std::min(a.size()-v,len));\n\
    \        Poly normalized(src.begin(),src.end());\n        for(auto& x:normalized)\
    \ x=x*scale;\n        const auto div=integer_inverses(len);\n        auto log=log_with(normalized,div,len);\n\
    \        for(auto& x:log) x=x*static_cast<F>(k);\n        const auto g=exp_with(log,div,len);\n\
    \        const auto c=scalar_power(lead,k);\n        for(std::size_t i=0;i<len;++i)\
    \ result[i+shift]=g[i]*c;\n        return result;\n    }\n\n    // ChooseRoot\
    \ returns an optional scalar square root; either sign is valid.\n    template<class\
    \ ChooseRoot>\n    std::optional<Poly> square_root(std::span<const F> a,std::size_t\
    \ n,ChooseRoot choose) {\n        Poly result(n,F{0});\n        const auto v=valuation(a,n);\n\
    \        if(v==n) return result;\n        if(v&1) return std::nullopt;\n     \
    \   const auto c=choose(a[v]);\n        if(!c || !((*c) * (*c)==a[v])) return\
    \ std::nullopt;\n        const auto half=inv_unit(F{2});\n        const auto len=n-v;\n\
    \        const auto src=a.subspan(v,std::min(a.size()-v,len));\n        Poly g{*c};\n\
    \        while(g.size()<len) {\n            const auto m=grow(g.size(),len);\n\
    \            auto t=multiply(src,inverse(g,m),m);\n            for(std::size_t\
    \ i=0;i<m;++i) t[i]=(t[i]+(i<g.size()?g[i]:F{0}))*half;\n            g=std::move(t);\n\
    \        }\n        std::copy(g.begin(),g.end(),result.begin()+v/2);\n       \
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/fps/SparseFormalPowerSeries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/SparseFormalPowerSeries.hpp.html\n\
    #line 11 \"daily/fps/SparseFormalPowerSeries.hpp\"\n\nnamespace eez::daily {\n\
    \ntemplate<class F>\nclass SparseFormalPowerSeries {\npublic:\n    using Term=std::pair<std::size_t,F>;\n\
    \    using Poly=std::vector<F>;\nprivate:\n    std::vector<Term> terms_;\n\n \
    \   static F invert(F a) {\n        if(a==F{0}) throw std::domain_error(\"zero\
    \ sparse FPS denominator\");\n        const F b=[&] {\n            if constexpr(requires\
    \ { a.inv(); }) return a.inv();\n            else return F{1}/a;\n        }();\n\
    \        if(!(a*b==F{1})) throw std::domain_error(\"nonunit sparse FPS denominator\"\
    );\n        return b;\n    }\n    static Poly inverse_integers(std::size_t n)\
    \ {\n        Poly t(n,F{1});\n        if(n<=1) return t;\n        for(std::size_t\
    \ i=1;i<n;++i) t[i]=t[i-1]*static_cast<F>(i);\n        auto u=invert(t.back());\n\
    \        for(auto i=n-1;i>0;--i) {\n            t[i]=t[i-1]*u;\n            u=u*static_cast<F>(i);\n\
    \        }\n        return t;\n    }\n\n    F constant() const { return !terms_.empty()\
    \ && !terms_.front().first ? terms_.front().second : F{0}; }\n\n    Poly shifted_power(F\
    \ alpha,F value,std::size_t n) const {\n        const auto d=terms_.front().first;\n\
    \        if(terms_.size()==1 || terms_[1].first-d>=n) {\n            Poly g(n,F{0});g[0]=value;return\
    \ g;\n        }\n        const auto scale=invert(terms_.front().second);\n   \
    \     const auto div=inverse_integers(n);\n        std::vector<Term> coeff;\n\
    \        std::vector<F> weighted;\n        for(std::size_t j=1;j<terms_.size();++j)\
    \ {\n            const auto [i,x]=terms_[j];\n            if(i-d>=n) break;\n\
    \            coeff.push_back({i-d,x*scale});\n            weighted.push_back(static_cast<F>(i-d)*(alpha+F{1}));\n\
    \        }\n        Poly g(n,F{0});\n        g[0]=value;\n        for(std::size_t\
    \ i=1;i<n;++i) {\n            const auto deg=static_cast<F>(i);\n            F\
    \ s{0};\n            for(std::size_t j=0;j<coeff.size();++j) {\n             \
    \   const auto [q,x]=coeff[j];\n                if(q>i) break;\n             \
    \   s=s+(weighted[j]-deg)*x*g[i-q];\n            }\n            g[i]=s*div[i];\n\
    \        }\n        return g;\n    }\npublic:\n    explicit SparseFormalPowerSeries(std::span<const\
    \ Term> terms) {\n        for(std::size_t i=0;i<terms.size();++i) {\n        \
    \    if(i && terms[i-1].first>=terms[i].first)\n                throw std::invalid_argument(\"\
    sparse FPS terms must strictly increase\");\n            if(!(terms[i].second==F{0}))\
    \ terms_.push_back(terms[i]);\n        }\n    }\n\n    Poly inverse(std::size_t\
    \ n) const {\n        if(!n) return {};\n        const auto c=invert(constant());\n\
    \        Poly g(n,F{0});\n        g[0]=c;\n        for(std::size_t i=1;i<n;++i)\
    \ {\n            F s{0};\n            for(std::size_t j=1;j<terms_.size();++j)\
    \ {\n                const auto [q,x]=terms_[j];\n                if(q>i) break;\n\
    \                s=s+x*g[i-q];\n            }\n            g[i]=(F{0}-s)*c;\n\
    \        }\n        return g;\n    }\n\n    Poly logarithm(std::size_t n) const\
    \ {\n        if(!n) return {};\n        if(!(constant()==F{1})) throw std::invalid_argument(\"\
    sparse FPS log needs constant one\");\n        Poly out(n,F{0});\n        if(terms_.size()==1\
    \ || terms_[1].first>=n) return out;\n        const auto div=inverse_integers(n);\n\
    \        Poly d(n,F{0});\n        for(const auto& [q,x]:terms_) if(q && q<n) d[q]=static_cast<F>(q)*x;\n\
    \        for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<terms_.size();++j)\
    \ {\n                const auto [q,x]=terms_[j];\n                if(q>=i) break;\n\
    \                d[i]=d[i]-x*d[i-q];\n            }\n            out[i]=d[i]*div[i];\n\
    \        }\n        return out;\n    }\n\n    Poly exponential(std::size_t n)\
    \ const {\n        if(!n) return {};\n        if(!(constant()==F{0})) throw std::invalid_argument(\"\
    sparse FPS exp needs constant zero\");\n        if(terms_.empty() || terms_.front().first>=n)\
    \ {\n            Poly g(n,F{0});g[0]=F{1};return g;\n        }\n        const\
    \ auto div=inverse_integers(n);\n        auto coeff=terms_;\n        for(auto&\
    \ [q,x]:coeff) x=x*static_cast<F>(q);\n        Poly g(n,F{0});\n        g[0]=F{1};\n\
    \        for(std::size_t i=1;i<n;++i) {\n            F s{0};\n            for(const\
    \ auto& [q,x]:coeff) {\n                if(q>i) break;\n                s=s+x*g[i-q];\n\
    \            }\n            g[i]=s*div[i];\n        }\n        return g;\n   \
    \ }\n\n    Poly power(std::uint64_t k,std::size_t n) const {\n        if(!n) return\
    \ {};\n        Poly out(n,F{0});\n        if(!k) { out[0]=F{1};return out; }\n\
    \        if(k==1) {\n            for(const auto& [q,x]:terms_) if(q<n) out[q]=x;\n\
    \            return out;\n        }\n        if(terms_.empty()) return out;\n\
    \        const auto v=terms_.front().first;\n        if(v && k>(n-1)/v) return\
    \ out;\n        const auto shift=v?std::size_t(k)*v:0;\n        F c{1},x=terms_.front().second;\n\
    \        const auto alpha=static_cast<F>(k);\n        while(k) {\n           \
    \ if(k&1) c=c*x;\n            k>>=1;\n            if(k) x=x*x;\n        }\n  \
    \      auto g=shifted_power(alpha,c,n-shift);\n        std::copy(g.begin(),g.end(),out.begin()+shift);\n\
    \        return out;\n    }\n\n    template<class ChooseRoot>\n    std::optional<Poly>\
    \ square_root(std::size_t n,ChooseRoot choose) const {\n        Poly out(n,F{0});\n\
    \        if(terms_.empty() || terms_.front().first>=n) return out;\n        const\
    \ auto [v,c]=terms_.front();\n        if(v&1) return std::nullopt;\n        const\
    \ auto s=choose(c);\n        if(!s || !((*s)*(*s)==c)) return std::nullopt;\n\
    \        auto g=shifted_power(invert(F{2}),*s,n-v);\n        std::copy(g.begin(),g.end(),out.begin()+v/2);\n\
    \        return out;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/fps/TaylorShift.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/TaylorShift.hpp.html\n#line\
    \ 7 \"daily/fps/TaylorShift.hpp\"\n\nnamespace eez::daily {\n\n// ascending coefficients\
    \ of f(x+shift); convolution must return a full product\n// (it may omit trailing\
    \ zeros). inv is called once, at (n-1)!.\ntemplate<class T, class Convolution,\
    \ class Inverse>\nstd::vector<T> taylor_shift(std::span<const T> f, const T& shift,\
    \ const T& zero,\n                           const T& one, Convolution conv, Inverse\
    \ inv) {\n    const std::size_t n = f.size();\n    if (n <= 1) return std::vector<T>(f.begin(),\
    \ f.end());\n    std::vector<T> fact(n, one), ifact(n, one), a(n, zero), b(n,\
    \ zero);\n    T integer = one;\n    for (std::size_t i=1; i<n; ++i) {\n      \
    \  fact[i] = fact[i-1]*integer;\n        integer = integer + one;\n    }\n   \
    \ if (fact.back() == zero) throw std::invalid_argument(\"Taylor shift requires\
    \ invertible factorial\");\n    ifact.back() = inv(fact.back());\n    integer\
    \ = integer - one;\n    for (std::size_t i=n-1; i>0; --i) {\n        ifact[i-1]\
    \ = ifact[i]*integer;\n        integer = integer - one;\n    }\n    T power =\
    \ one;\n    for (std::size_t i=0; i<n; ++i) {\n        a[n-1-i] = f[i]*fact[i];\n\
    \        b[i] = power*ifact[i];\n        power = power*shift;\n    }\n    auto\
    \ ab = conv(a, b);\n    for (std::size_t i=0; i<n; ++i)\n        a[i] = n-1-i\
    \ < ab.size() ? ab[n-1-i]*ifact[i] : zero;\n    return a;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/fps/RationalFunctionCoefficient.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/RationalFunctionCoefficient.hpp.html\n\
    #line 8 \"daily/fps/RationalFunctionCoefficient.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// [x^n] P(x)/Q(x), where Q(0) is a unit in the coefficient ring.\ntemplate<class\
    \ T,class Convolution,class Inverse>\nT rational_function_coefficient(std::vector<T>\
    \ p,std::vector<T> q,std::uint64_t n,\n                                  const\
    \ T& zero,Convolution conv,Inverse inv) {\n    const auto trim=[&](auto& a){ while(!a.empty()&&a.back()==zero)\
    \ a.pop_back(); };\n    const auto extract=[&](const auto& a,std::size_t parity){\n\
    \        std::vector<T> b;\n        b.reserve(a.size()/2+(parity==0&&a.size()%2));\n\
    \        for(std::size_t i=parity;i<a.size();) {\n            b.push_back(a[i]);\n\
    \            if(a.size()-i<=2) break;\n            i+=2;\n        }\n        trim(b);return\
    \ b;\n    };\n    trim(p);trim(q);\n    if(q.empty()||q[0]==zero) throw std::invalid_argument(\"\
    nonunit denominator constant\");\n    while(n&&!p.empty()) {\n        auto reflected=q;\n\
    \        for(std::size_t i=1;i<reflected.size();) {\n            reflected[i]=zero-reflected[i];\n\
    \            if(reflected.size()-i<=2) break;\n            i+=2;\n        }\n\
    \        p=extract(conv(p,reflected),n&1);\n        q=extract(conv(q,reflected),0);\n\
    \        n>>=1;\n    }\n    return p.empty() ? zero : p[0]*inv(q[0]);\n}\n\n}\
    \ // namespace eez::daily\n#line 11 \"daily/fps/FPS.hpp\"\n#include <string_view>\n\
    #line 13 \"daily/fps/FPS.hpp\"\n\nnamespace eez::daily {\n\n// Low coefficients\
    \ first. Explicit precision is a length, including any zero padding.\ntemplate<class\
    \ F = ntt998::mint, auto Conv = ntt998::convolution>\nclass FPS : public std::vector<F>\
    \ {\n    using Vec = std::vector<F>;\n    using Size = std::size_t;\n    using\
    \ Sparse = SparseFormalPowerSeries<F>;\n    static auto dense() { return FormalPowerSeries<F,decltype(Conv)>(Conv);\
    \ }\n\n    std::optional<Sparse> sparse(Size n) const {\n        std::vector<typename\
    \ Sparse::Term> terms;\n        for (Size i=0; i<std::min(n,this->size()); ++i)\
    \ if ((*this)[i]!=F(0)) {\n            if (terms.size()==16) return std::nullopt;\n\
    \            terms.emplace_back(i,(*this)[i]);\n        }\n        return Sparse(terms);\n\
    \    }\n    struct Support {\n        std::array<Size,16> index{};\n        Size\
    \ count=0;\n    };\n    // Stop at the seventeenth term, so dense inputs usually\
    \ cost just a short scan.\n    static std::optional<Support> support(std::span<const\
    \ F> f) {\n        Support s;\n        for (Size i=0; i<f.size(); ++i) if (f[i]!=F(0))\
    \ {\n            if (s.count==s.index.size()) return std::nullopt;\n         \
    \   s.index[s.count++]=i;\n        }\n        return s;\n    }\n    FPS parity(Size\
    \ bit) const {\n        FPS r;\n        r.reserve((size()+1-bit)/2);\n       \
    \ for (Size i=bit; i<size(); i+=2) r.push_back((*this)[i]);\n        return r;\n\
    \    }\npublic:\n    using Vec::Vec;\n    using Vec::size;\n    using Vec::begin;\n\
    \    using Vec::end;\n    FPS() = default;\n    FPS(Vec v) : Vec(std::move(v))\
    \ {}\n\n    F coeff(Size i) const { return i<size() ? (*this)[i] : F(0); }\n \
    \   void trim() { while (size() && this->back()==F(0)) this->pop_back(); }\n \
    \   FPS pre(Size n) const {\n        FPS r(begin(),begin()+std::min(n,size()));\n\
    \        r.resize(n);\n        return r;\n    }\n    FPS rev() const { return\
    \ FPS(this->rbegin(),this->rend()); }\n    FPS even() const { return parity(0);\
    \ }\n    FPS odd() const { return parity(1); }\n    FPS operator>>(Size k) const\
    \ { return FPS(begin()+std::min(size(),k),end()); }\n    FPS operator<<(Size k)\
    \ const {\n        FPS r(k);\n        r.insert(r.end(),begin(),end());\n     \
    \   return r;\n    }\n    FPS& operator+=(const FPS& g) {\n        if (size()<g.size())\
    \ this->resize(g.size());\n        for (Size i=0; i<g.size(); ++i) (*this)[i]+=g[i];\n\
    \        return *this;\n    }\n    FPS& operator-=(const FPS& g) {\n        if\
    \ (size()<g.size()) this->resize(g.size());\n        for (Size i=0; i<g.size();\
    \ ++i) (*this)[i]-=g[i];\n        return *this;\n    }\n    FPS& operator+=(F\
    \ c) {\n        if (!size()) this->resize(1);\n        (*this)[0]+=c;\n      \
    \  return *this;\n    }\n    FPS& operator-=(F c) { return *this+=-c; }\n    FPS&\
    \ operator*=(F c) { for (F& x:*this) x*=c; return *this; }\n    FPS& operator/=(F\
    \ c) { return *this *= c.inv(); }\n    FPS& operator*=(const FPS& g) { return\
    \ *this = *this * g; }\n    FPS& operator/=(const FPS& g) { return *this = div(g,size());\
    \ }\n    FPS operator-() const { return *this * F(-1); }\n    friend FPS operator+(FPS\
    \ f,const FPS& g) { f+=g; return f; }\n    friend FPS operator-(FPS f,const FPS&\
    \ g) { f-=g; return f; }\n    friend FPS operator+(FPS f,F c) { f+=c; return f;\
    \ }\n    friend FPS operator+(F c,FPS f) { f+=c; return f; }\n    friend FPS operator-(FPS\
    \ f,F c) { f-=c; return f; }\n    friend FPS operator-(F c,FPS f) { f*=F(-1);\
    \ f+=c; return f; }\n    friend FPS operator/(F c,const FPS& f) { return f.inv(f.size())*c;\
    \ }\n    friend FPS operator*(FPS f,F c) { f*=c; return f; }\n    friend FPS operator*(F\
    \ c,FPS f) { f*=c; return f; }\n    friend FPS operator/(FPS f,F c) { f/=c; return\
    \ f; }\n    friend FPS operator*(const FPS& f,const FPS& g) {\n        if (!f.size()\
    \ || !g.size()) return {};\n        return f.mul(g,f.size()+g.size()-1);\n   \
    \ }\n    // Series division at the precision of the numerator. Polynomial division\
    \ uses divmod.\n    friend FPS operator/(const FPS& f,const FPS& g) { return f.div(g,f.size());\
    \ }\n    FPS mul(const FPS& g,Size n) const {\n        std::span<const F> a(this->data(),std::min(n,size()));\n\
    \        std::span<const F> b(g.data(),std::min(n,g.size()));\n        while (!a.empty()\
    \ && a.back()==F(0)) a=a.first(a.size()-1);\n        while (!b.empty() && b.back()==F(0))\
    \ b=b.first(b.size()-1);\n        if (a.empty() || b.empty()) return FPS(n);\n\
    \        if (std::min(a.size(),b.size())>32) {\n            auto s=support(a);\n\
    \            const bool left=bool(s);\n            if (!left) s=support(b);\n\
    \            if (s) {\n                FPS r(n);\n                auto u=left\
    \ ? a : b;\n                auto v=left ? b : a;\n                for (Size t=0;\
    \ t<s->count; ++t) {\n                    const Size i=s->index[t],len=std::min(v.size(),n-i);\n\
    \                    const F x=u[i];\n                    for (Size j=0; j<len;\
    \ ++j) r[i+j]+=(left ? x*v[j] : v[j]*x);\n                }\n                return\
    \ r;\n            }\n        }\n        return dense().multiply(a,b,n);\n    }\n\
    \    FPS div(const FPS& g,Size n) const {\n        if (!n) return {};\n      \
    \  if (g.coeff(0)==F(0)) throw std::domain_error(\"zero FPS denominator\");\n\
    \        if (auto s=support(std::span<const F>(g.data(),std::min(n,g.size()))))\
    \ {\n            // g[0] is nonzero, hence its index is the first support entry.\n\
    \            const F inv0=g[0].inv();\n            if (inv0*g[0]!=F(1)) throw\
    \ std::domain_error(\"nonunit FPS denominator\");\n            FPS r=pre(n);\n\
    \            for (Size i=0; i<n; ++i) {\n                for (Size j=1; j<s->count\
    \ && s->index[j]<=i; ++j) {\n                    auto k=s->index[j];\n       \
    \             r[i]-=g[k]*r[i-k];\n                }\n                r[i]*=inv0;\n\
    \            }\n            return r;\n        }\n        return mul(g.inv(n),n);\n\
    \    }\n\n    FPS diff() const {\n        FPS r(size() ? size()-1 : 0);\n    \
    \    for (Size i=1; i<size(); ++i) r[i-1]=(*this)[i]*F(i);\n        return r;\n\
    \    }\n    FPS integral() const {\n        FPS r(size()+1);\n        F fact=1;\n\
    \        for (Size i=1; i<=size(); ++i) { r[i]=fact; fact*=F(i); }\n        F\
    \ a=fact.inv();\n        for (Size i=size(); i; --i) { r[i]*=a*(*this)[i-1]; a*=F(i);\
    \ }\n        return r;\n    }\n    F eval(F x) const {\n        F r=0;\n     \
    \   for (Size i=size(); i; --i) r=r*x+(*this)[i-1];\n        return r;\n    }\n\
    \    FPS scale(F x) const {\n        FPS r=*this;\n        F p=1;\n        for\
    \ (auto& a:r) { a*=p; p*=x; }\n        return r;\n    }\n    FPS shift(F c) const\
    \ {\n        return taylor_shift<F>(*this,c,0,1,Conv,[](F x){ return x.inv();\
    \ });\n    }\n    FPS substitute_power(Size k) const {\n        if (!size()) return\
    \ {};\n        if (!k) return FPS{eval(1)};\n        if (size()-1>(this->max_size()-1)/k)\
    \ throw std::length_error(\"FPS substitution\");\n        FPS r((size()-1)*k+1);\n\
    \        for (Size i=0; i<size(); ++i) r[i*k]=(*this)[i];\n        return r;\n\
    \    }\n\n    FPS inv(Size n) const {\n        if (auto s=sparse(n)) return s->inverse(n);\n\
    \        return dense().inverse(*this,n);\n    }\n    FPS log(Size n) const {\n\
    \        if (auto s=sparse(n)) return s->logarithm(n);\n        return dense().logarithm(*this,n);\n\
    \    }\n    FPS exp(Size n) const {\n        if (auto s=sparse(n)) return s->exponential(n);\n\
    \        return dense().exponential(*this,n);\n    }\n    template<std::integral\
    \ I> requires (sizeof(I)<=8)\n    FPS pow(I k,Size n) const {\n        using U=std::uint64_t;\n\
    \        if constexpr (std::signed_integral<I>)\n            if (k<0) return inv(n).pow(U(0)-U(k),n);\n\
    \        if (auto s=sparse(n)) return s->power(U(k),n);\n        return dense().power(*this,U(k),n);\n\
    \    }\n    FPS pow(F alpha,Size n) const { return (log(n)*alpha).exp(n); }\n\n\
    \    // Decimal exponent: valuation needs a saturated integer, leading coefficient\n\
    \    // needs k mod (p-1), and the normalized logarithm needs k mod p.\n    FPS\
    \ pow(std::string_view k,Size n) const requires std::same_as<F,ntt998::mint> {\n\
    \        const bool neg=k.starts_with('-');\n        if (neg || k.starts_with('+'))\
    \ k.remove_prefix(1);\n        if (k.empty()) throw std::invalid_argument(\"missing\
    \ FPS exponent\");\n        Size cap=0;\n        std::uint64_t e=0;\n        F\
    \ a=0;\n        for (char c:k) {\n            if (c<'0' || c>'9') throw std::invalid_argument(\"\
    bad FPS exponent\");\n            const unsigned d=c-'0';\n            cap=cap>n/10\
    \ || (cap==n/10 && d>n%10) ? n : cap*10+d;\n            e=(e*10+d)%(ntt998::mod-1);\n\
    \            a=a*10+d;\n        }\n        if (!cap) return FPS{1}.pre(n);\n \
    \       if (neg && coeff(0)==F(0)) throw std::domain_error(\"negative FPS power\"\
    );\n        Size v=0;\n        while (v<std::min(size(),n) && (*this)[v]==F(0))\
    \ ++v;\n        if (v==std::min(size(),n) || (v && cap>(n-1)/v)) return FPS(n);\n\
    \        const Size off=v*cap;\n        F lead=(*this)[v];\n        FPS unit(begin()+v,begin()+std::min(size(),v+n-off));\n\
    \        unit/=lead;\n        return (unit.pow(neg ? -a : a,n-off)*(neg ? lead.inv()\
    \ : lead).pow(e))<<off;\n    }\n    template<class Choose>\n    std::optional<FPS>\
    \ sqrt(Size n,Choose choose) const {\n        if (auto s=sparse(n)) return s->square_root(n,choose);\n\
    \        return dense().square_root(*this,n,choose);\n    }\n    std::optional<FPS>\
    \ sqrt(Size n) const requires std::same_as<F,ntt998::mint> {\n        return sqrt(n,[](F\
    \ a)->std::optional<F> {\n            if (auto r=modular_sqrt_prime(a.val(),ntt998::mod))\
    \ return F(*r);\n            return std::nullopt;\n        });\n    }\n\n    //\
    \ Omitting the precision preserves the input length.\n    FPS inv() const { return\
    \ inv(size()); }\n    FPS log() const { return log(size()); }\n    FPS exp() const\
    \ { return exp(size()); }\n    template<class K> FPS pow(K k) const { return pow(k,size());\
    \ }\n    std::optional<FPS> sqrt() const requires std::same_as<F,ntt998::mint>\
    \ { return sqrt(size()); }\n\n    std::pair<FPS,FPS> divmod(FPS g) const {\n \
    \       g.trim();\n        if (!g.size()) throw std::domain_error(\"zero polynomial\
    \ divisor\");\n        FPS r=*this;\n        r.trim();\n        if (r.size()<g.size())\
    \ return {{},std::move(r)};\n        Size n=r.size()-g.size()+1;\n        FPS\
    \ q=r.rev().div(g.rev(),n).rev();\n        r-=q*g;\n        r.trim();\n      \
    \  return {std::move(q),std::move(r)};\n    }\n    friend FPS operator%(const\
    \ FPS& f,const FPS& g) { return f.divmod(g).second; }\n    F nth(const FPS& denominator,std::uint64_t\
    \ k) const {\n        return rational_function_coefficient<F>(*this,denominator,k,F(0),Conv,[](F\
    \ a){ return a.inv(); });\n    }\n};\n\nnamespace fps998 { using Series=FPS<ntt998::mint>;\
    \ }\n} // namespace eez::daily\n#line 4 \"daily/fps/CountingSeries.hpp\"\n\nnamespace\
    \ eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\n\nnamespace\
    \ counting_detail {\ninline usize length(usize n) {\n    if (n>=ntt998::max_size/2)\
    \ throw std::length_error(\"counting series degree\");\n    return n+1;\n}\ninline\
    \ Series factorial(usize n,bool inverse) {\n    Series a(length(n),1);\n    for\
    \ (usize i=1; i<=n; ++i) a[i]=a[i-1]*i;\n    if (inverse) {\n        a[n]=a[n].inv();\n\
    \        for (usize i=n; i; --i) a[i-1]=a[i]*i;\n    }\n    return a;\n}\ninline\
    \ void check(const Series& f) {\n    if (f.coeff(0)!=0) throw std::invalid_argument(\"\
    expected zero constant\");\n}\n} // namespace counting_detail\n\ninline Series\
    \ to_egf(Series f) {\n    if (f.empty()) return f;\n    auto a=counting_detail::factorial(f.size()-1,true);\n\
    \    for (usize i=0; i<f.size(); ++i) f[i]*=a[i];\n    return f;\n}\ninline Series\
    \ from_egf(Series f) {\n    mint a=1;\n    for (usize i=1; i<f.size(); ++i) f[i]*=(a*=i);\n\
    \    return f;\n}\n\n// Sum d*a[d] over the divisors of each index, then integrate\
    \ the log derivative.\ninline Series euler_transform(const Series& a) {\n    if\
    \ (a.empty()) return {};\n    counting_detail::check(a);\n    Series d(a.size()-1);\n\
    \    for (usize i=1; i<a.size(); ++i) if (a[i]!=0) {\n        const mint x=a[i]*i;\n\
    \        for (usize j=i; j<a.size(); j+=i) d[j-1]+=x;\n    }\n    return d.integral().exp(a.size());\n\
    }\ninline Series inverse_euler_transform(const Series& f) {\n    if (f.empty())\
    \ return {};\n    Series d=f.log(f.size()).diff();\n    for (usize i=1; i<=d.size();\
    \ ++i)\n        for (usize j=2*i; j<=d.size(); j+=i) d[j-1]-=d[i-1];\n    return\
    \ d.integral();\n}\ninline Series mset(const Series& a) { return euler_transform(a);\
    \ }\ninline Series pset(Series a) {\n    // (1+x^i) = (1-x^(2i))/(1-x^i). Descend\
    \ to read the original a[i].\n    for (usize i=a.size()/2; i; --i) if (2*i<a.size())\
    \ a[2*i]-=a[i];\n    return euler_transform(a);\n}\ninline Series seq(const Series&\
    \ a) {\n    counting_detail::check(a);\n    return (Series{1}-a).inv(a.size());\n\
    }\ninline Series labeled_set(const Series& a) { return a.exp(a.size()); }\ninline\
    \ Series labeled_cycle(const Series& a) {\n    counting_detail::check(a);\n  \
    \  return -(Series{1}-a).log(a.size());\n}\ninline Series cycle(const Series&\
    \ a) {\n    // Burnside: sum phi(k)/k * log(1/(1-a(x^k))).\n    auto b=labeled_cycle(a).diff();\n\
    \    std::vector<usize> phi(a.size());\n    for (usize i=1; i<a.size(); ++i) phi[i]=i;\n\
    \    for (usize i=2; i<a.size(); ++i) if (phi[i]==i)\n        for (usize j=i;\
    \ j<a.size(); j+=i) phi[j]-=phi[j]/i;\n    if (a.empty()) return {};\n    Series\
    \ d(a.size()-1);\n    for (usize i=1; i<a.size(); ++i)\n        for (usize j=1;\
    \ i*j<a.size(); ++j) d[i*j-1]+=mint(phi[i])*b[j-1];\n    return d.integral();\n\
    }\n\ntemplate<std::integral T>\nSeries unbounded_subset_sum_count(const std::vector<T>&\
    \ w,usize s) {\n    Series a(counting_detail::length(s));\n    for (T x:w) {\n\
    \        if (x<=0) throw std::invalid_argument(\"positive weights required\");\n\
    \        if (std::uint64_t(x)<=s) a[usize(x)]+=1;\n    }\n    return mset(a);\n\
    }\ntemplate<std::integral T>\nSeries subset_sum_count(const std::vector<T>& w,usize\
    \ s) {\n    Series a(counting_detail::length(s));\n    mint scale=1;\n    for\
    \ (T x:w) {\n        if (x<0) throw std::invalid_argument(\"negative weight\"\
    );\n        if (!x) scale*=2;\n        else if (std::uint64_t(x)<=s) a[usize(x)]+=1;\n\
    \    }\n    return pset(std::move(a))*scale;\n}\ntemplate<std::integral T,std::integral\
    \ U>\nSeries bounded_subset_sum_count(const std::vector<T>& w,const std::vector<U>&\
    \ cap,usize s) {\n    if (w.size()!=cap.size()) throw std::invalid_argument(\"\
    weight/cap size mismatch\");\n    Series a(counting_detail::length(s));\n    mint\
    \ scale=1;\n    for (usize i=0; i<w.size(); ++i) {\n        if (w[i]<0 || cap[i]<0)\
    \ throw std::invalid_argument(\"negative weight or cap\");\n        if (!w[i])\
    \ { scale*=mint(cap[i])+1; continue; }\n        auto x=std::uint64_t(w[i]),c=std::uint64_t(cap[i]);\n\
    \        if (x>s) continue;\n        a[x]+=1;\n        if (c<s/x) a[x*(c+1)]-=1;\n\
    \    }\n    return euler_transform(a)*scale;\n}\n// Product of (skip + take*x^w).\
    \ The same weights are applied to every choice.\ntemplate<std::integral T>\nSeries\
    \ weighted_subset_sum_count(const std::vector<T>& w,usize s,mint take,mint skip=1)\
    \ {\n    Series count(counting_detail::length(s));\n    usize total=0;\n    for\
    \ (T x:w) {\n        if (x<0) throw std::invalid_argument(\"negative weight\"\
    );\n        if (std::uint64_t(x)<=s) count[usize(x)]+=1;\n        if (total<=s)\
    \ total=std::uint64_t(x)>s-total ? s+1 : total+usize(x);\n    }\n    if (skip==0)\
    \ {\n        Series r(s+1);\n        if (total<=s) r[total]=take.pow(w.size());\n\
    \        return r;\n    }\n    // Aggregate equal degrees in the logarithmic derivative.\n\
    \    const mint z=take*skip.inv();\n    mint scale=skip.pow(w.size());\n    for\
    \ (T x:w) if (!x) scale*=1+z;\n    Series d(s);\n    for (usize i=1; i<=s; ++i)\
    \ if (count[i]!=0) {\n        mint term=count[i]*i*z;\n        for (usize j=i;\
    \ j<=s; j+=i) {\n            d[j-1]+=term;\n            term*=-z;\n        }\n\
    \    }\n    return d.integral().exp(s+1)*scale;\n}\ninline Series partition_numbers(usize\
    \ n) {\n    Series a(counting_detail::length(n),1);\n    a[0]=0;\n    return mset(a);\n\
    }\ninline Series bell_numbers(usize n) {\n    auto a=counting_detail::factorial(n,true);\n\
    \    a[0]=0;\n    return from_egf(labeled_set(a));\n}\n\n// Rising factorial R_(2m)(x)\
    \ = R_m(x) R_m(x+m).\ninline Series stirling_first_row(usize n,bool signed_first=false)\
    \ {\n    counting_detail::length(n);\n    if (!n) return {1};\n    const usize\
    \ m=n/2;\n    auto a=stirling_first_row(m);\n    a*=a.shift(m);\n    if (n%2)\
    \ a=(a<<1)+a*mint(n-1);\n    if (signed_first)\n        for (usize i=0; i<=n;\
    \ ++i) if ((n-i)%2) a[i]=-a[i];\n    return a;\n}\ninline Series stirling_second_row(usize\
    \ n) {\n    auto a=counting_detail::factorial(n,true),b=a;\n    for (usize i=0;\
    \ i<=n; ++i) {\n        a[i]*=mint(i).pow(n);\n        if (i%2) b[i]=-b[i];\n\
    \    }\n    return a.mul(b,n+1);\n}\ninline Series stirling_first_column(usize\
    \ n,usize k,bool signed_first=false) {\n    const auto len=counting_detail::length(n);\n\
    \    if (k>n) return Series(len);\n    auto f=-Series{1,-1}.log(len);\n    auto\
    \ r=from_egf(f.pow(k,len)*counting_detail::factorial(k,true)[k]);\n    if (signed_first)\n\
    \        for (usize i=0; i<=n; ++i) if (i%2 != k%2) r[i]=-r[i];\n    return r;\n\
    }\ninline Series stirling_second_column(usize n,usize k) {\n    const auto len=counting_detail::length(n);\n\
    \    if (k>n) return Series(len);\n    auto f=counting_detail::factorial(n,true);\n\
    \    f[0]=0;\n    return from_egf(f.pow(k,len)*counting_detail::factorial(k,true)[k]);\n\
    }\n} // namespace eez::daily::fps998\n#line 2 \"daily/fps/SeriesComposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/SeriesComposition.hpp.html\n\
    #line 4 \"daily/fps/SeriesComposition.hpp\"\n\nnamespace eez::daily::fps998 {\n\
    using ntt998::mint;\nusing ntt998::usize;\n\n// result[i] = sum_j a[i+j]*b[j]\
    \ for every full window of length |b|.\ninline Series middle_product(const Series&\
    \ a,const Series& b) {\n    if (b.empty()) throw std::invalid_argument(\"empty\
    \ middle product kernel\");\n    if (a.size()<b.size()) return {};\n    Series\
    \ r=a*b.rev();\n    return Series(r.begin()+b.size()-1,r.begin()+a.size());\n\
    }\n\nnamespace substitution_detail {\n// Bivariate Bostan-Mori for [x^(N-1)] P(x)/(1-y*g(x)).\n\
    // A row for y^j has h coefficients in x, padded to 2h to avoid carries.\n// Each\
    \ step halves h, doubles the number of rows, and takes odd x powers\n// of P Q(-x,y)\
    \ and even x powers of Q Q(-x,y). At h=1, Q=1 since g(0)=0.\ntemplate<bool transpose>\n\
    Series transform(const Series& g,const Series& a,usize n) {\n    if (!n) return\
    \ {};\n    if (g.coeff(0)!=0) throw std::invalid_argument(\"inner constant must\
    \ vanish\");\n    if (n>ntt998::max_size/8) throw std::length_error(\"composition\
    \ length\");\n    const usize N=std::bit_ceil(n);\n    if (N==1) return a.pre(1);\n\
    \    Series p(2*N),q(3*N);\n    q[0]=1;\n    for (usize i=0; i<std::min(n,g.size());\
    \ ++i) q[2*N+i]=-g[i];\n    for (usize i=0; i<std::min(n,a.size()); ++i)\n   \
    \     p[transpose ? 2*i : N-1-i]=a[i];\n    std::vector<Series> kernels;\n   \
    \ for (usize h=N; h>1; h/=2) {\n        Series neg=q;\n        for (usize i=1;\
    \ i<neg.size(); i+=2) neg[i]=-neg[i];\n        if constexpr (transpose) {\n  \
    \          kernels.push_back(std::move(neg));\n        } else {\n            auto\
    \ prod=p*neg;\n            for (usize j=0; j<2*N; j+=h)\n                for (usize\
    \ i=0; i<h/2; ++i) p[j+i]=prod[2*(j+i)+1];\n            for (usize j=0; j<2*N;\
    \ j+=h)\n                std::fill(p.begin()+j+h/2,p.begin()+j+h,mint(0));\n \
    \       }\n        if (h>2) {\n            auto prod=q*(transpose ? kernels.back()\
    \ : neg);\n            q.assign(2*N+h/2,0);\n            for (usize j=0; j<=2*N;\
    \ j+=h)\n                for (usize i=0; i<h/2; ++i) q[j+i]=prod[2*(j+i)];\n \
    \       }\n    }\n    if constexpr (!transpose) return p.even().pre(n);\n\n  \
    \  // Adjoint of each numerator step: scatter to the selected odd powers,\n  \
    \  // then correlate with the saved kernel and discard row padding.\n    for (usize\
    \ h=2; h<=N; h*=2) {\n        Series w(4*N);\n        for (usize j=0; j<2*N; j+=h)\n\
    \            for (usize i=0; i<h/2; ++i) w[2*(j+i)+1]=p[j+i];\n        auto& k=kernels.back();\n\
    \        std::reverse(k.begin(),k.end());\n        auto prod=w*k;\n        p.assign(2*N,0);\n\
    \        for (usize j=0; j<2*N; j+=2*h)\n            for (usize i=0; i<h; ++i)\
    \ p[j+i]=prod[k.size()-1+j+i];\n        kernels.pop_back();\n    }\n    return\
    \ Series(p.begin()+N-n,p.begin()+N).rev();\n}\n} // namespace substitution_detail\n\
    \ninline Series compose(const Series& f,const Series& g,usize n) {\n    return\
    \ substitution_detail::transform<true>(g,f,n);\n}\ninline Series power_projection(const\
    \ Series& g,const Series& weight,usize n) {\n    return substitution_detail::transform<false>(g,weight,n);\n\
    }\ninline Series power_coefficients(const Series& g,const Series& a,usize d) {\n\
    \    if (d>=ntt998::max_size/8) throw std::length_error(\"power coefficients degree\"\
    );\n    return power_projection(g,a.pre(d+1).rev(),d+1);\n}\n\n// For h=g^(-1)\
    \ under composition, Lagrange inversion gives\n// [t^(m-k)] (t/h(t))^m = m/k *\
    \ [x^m] g(x)^k for k=1,...,m.\ninline Series revert(const Series& g,usize n) {\n\
    \    if (!n) return {};\n    if (g.coeff(0)!=0) throw std::invalid_argument(\"\
    reversion constant\");\n    if (n==1) return {0};\n    if (g.coeff(1)==0) throw\
    \ std::invalid_argument(\"reversion linear term\");\n    const usize m=n-1;\n\
    \    Series p=power_coefficients(g,{1},m);\n    p=(p>>1).integral();\n    auto\
    \ a=p.rev().pre(m);\n    a/=a[0];\n    return (a.pow(-mint(m).inv(),m)/g[1])<<1;\n\
    }\n\n// [x^n] f(y(x)) for y=x*phi(y), valid also when phi(0)=0.\ninline mint lagrange_inversion(const\
    \ Series& f,const Series& phi,usize n) {\n    if (!n) return f.coeff(0);\n   \
    \ if (n>ntt998::max_size/2) throw std::length_error(\"Lagrange degree\");\n  \
    \  auto p=phi.pow(n,n);\n    mint ans=0;\n    for (usize i=1; i<=n && i<f.size();\
    \ ++i) ans+=f[i]*i*p[n-i];\n    return ans*mint(n).inv();\n}\n} // namespace eez::daily::fps998\n\
    #line 5 \"daily/fps/LabeledStructures.hpp\"\n\nnamespace eez::daily::fps998 {\n\
    \n// block[i] counts structures on a fixed i-element label set (not divided by\
    \ i!).\ninline Series assemblies(const Series& block) {\n    return from_egf(labeled_set(to_egf(block)));\n\
    }\ninline Series components(const Series& all) {\n    return from_egf(to_egf(all).log(all.size()));\n\
    }\n\n// Count assemblies on exactly n labels, separated by the number k of blocks.\n\
    // n! [x^n] B(x)^k/k! for B(x) = sum_i block[i] x^i/i!.\ninline Series assembly_profile(const\
    \ Series& block,usize n) {\n    if (n>=ntt998::max_size/8) throw std::length_error(\"\
    assembly profile length\");\n    auto p=power_coefficients(to_egf(block.pre(n+1)),{1},n);\n\
    \    return to_egf(std::move(p))*counting_detail::factorial(n,false)[n];\n}\n\n\
    inline Series permutations_by_cycle_weight(const Series& weight) {\n    counting_detail::check(weight);\n\
    \    Series block=weight;\n    mint fact=1;\n    for (usize i=1; i<weight.size();\
    \ ++i) {\n        block[i]*=fact;\n        fact*=i;\n    }\n    return assemblies(block);\n\
    }\n\n// Connected undirected simple labeled graphs. Each chosen edge contributes\
    \ w.\ninline Series connected_graphs(usize n,mint w=1) {\n    Series all(counting_detail::length(n),1);\n\
    \    mint factor=1;\n    for (usize i=1; i<=n; ++i) {\n        all[i]=all[i-1]*factor;\n\
    \        factor*=1+w;\n    }\n    return components(all);\n}\n\n// Inclusion-exclusion\
    \ on the nonempty set of sources, normalized by\n// n! * 2^binom(n,2), turns the\
    \ recurrence into one formal inverse.\ninline Series labeled_dags(usize n) {\n\
    \    auto q=counting_detail::factorial(n,true);\n    Series scale(n+1,1);\n  \
    \  mint p=1,ip=1,inv=1;\n    const mint half=mint(2).inv();\n    for (usize i=1;\
    \ i<=n; ++i) {\n        scale[i]=scale[i-1]*p;\n        inv*=ip;\n        q[i]*=i%2\
    \ ? -inv : inv;\n        p*=2;\n        ip*=half;\n    }\n    Series a=from_egf(q.inv(n+1));\n\
    \    for (usize i=1; i<=n; ++i) a[i]*=scale[i];\n    return a;\n}\n\n// A functional\
    \ graph is a set of cycles of rooted labeled trees.\ninline Series functional_graphs(usize\
    \ n,const Series& cycle_weight) {\n    if (n>=ntt998::max_size/8) throw std::length_error(\"\
    functional graph length\");\n    const auto len=counting_detail::length(n);\n\
    \    counting_detail::check(cycle_weight);\n    Series rooted(len);\n    for (usize\
    \ i=1; i<=n; ++i) rooted[i]=mint(i).pow(i-1);\n    Series weights=cycle_weight.pre(len);\n\
    \    Series outer(len);\n    if (n) outer=(weights>>1).integral();\n    return\
    \ from_egf(compose(outer,to_egf(rooted),len).exp(len));\n}\n\n// Prufer words:\
    \ degree v is one plus the number of occurrences of v.\ninline mint degree_weighted_trees(usize\
    \ n,const Series& weight) {\n    if (!n) throw std::invalid_argument(\"positive\
    \ vertex count required\");\n    if (n==1) return weight.coeff(0);\n    const\
    \ auto len=counting_detail::length(n-2);\n    auto f=to_egf(weight.pre(len+1)>>1);\n\
    \    return f.pow(n,len)[n-2]*counting_detail::factorial(n-2,false)[n-2];\n}\n\
    // Leaves are precisely the labels missing from the Prufer word for n>=2.\n//\
    \ Choose and order its t distinct labels, then partition the n-2 positions.\n\
    inline Series trees_by_leaves(usize n) {\n    if (!n) throw std::invalid_argument(\"\
    positive vertex count required\");\n    if (n==1) return {1,0};\n    Series result(counting_detail::length(n));\n\
    \    auto s=stirling_second_row(n-2);\n    mint falling=1;\n    for (usize t=0;\
    \ t<=n-2; ++t) {\n        result[n-t]=s[t]*falling;\n        falling*=n-t;\n \
    \   }\n    return result;\n}\n} // namespace eez::daily::fps998\n#line 2 \"daily/fps/SetSeries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/SetSeries.hpp.html\n#line 2\
    \ \"daily/convolution/subset_convolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/subset_convolution.hpp.html\n\
    #line 8 \"daily/convolution/subset_convolution.hpp\"\n\nnamespace eez::daily {\n\
    // h[S] = sum_{T subset S} f[T] * g[S ^ T], in that multiplication order.\n//\
    \ Tables index subsets by bitmask. Equal empty tables return an empty table.\n\
    // F is a ring (zero F(0), +=, -=, *) and need not have commutative multiplication.\n\
    template<class F>\nstd::vector<F> subset_convolution(const std::vector<F>& f,\
    \ const std::vector<F>& g) {\n    using Size = std::size_t;\n    const Size m\
    \ = f.size();\n    if (m != g.size() || (m && !std::has_single_bit(m)))\n    \
    \    throw std::invalid_argument(\"expected equal power-of-two table sizes\");\n\
    \    if (!m) return {};\n    const int n = std::bit_width(m) - 1, stride = n +\
    \ 1;\n    std::vector<F> a, b;\n    if (m > a.max_size() / stride) throw std::length_error(\"\
    subset table too large\");\n    a.assign(m * stride, F(0));\n    b.assign(m *\
    \ stride, F(0));\n    std::vector<unsigned char> rank(m);\n    for (Size s = 0;\
    \ s < m; ++s) {\n        rank[s] = std::popcount(s);\n        a[s * stride + rank[s]]\
    \ = f[s];\n        b[s * stride + rank[s]] = g[s];\n    }\n\n    auto blocks =\
    \ [&](auto op) {\n        for (Size h = 1; h < m; h *= 2)\n            for (Size\
    \ base = 0; base < m; base += 2 * h)\n                for (Size s = base; s <\
    \ base + h; ++s) op(s, s + h);\n    };\n    blocks([&](Size s, Size t) {\n   \
    \     const Size i = s * stride, j = t * stride;\n        for (int r = 0; r <=\
    \ rank[s]; ++r) {\n            a[j + r] += a[i + r];\n            b[j + r] +=\
    \ b[i + r];\n        }\n    });\n\n    // High-to-low ranks let products overwrite\
    \ a. Ranks below |s| will not\n    // contribute to any final answer at a superset\
    \ of s.\n    for (Size s = 0; s < m; ++s) {\n        const Size i = s * stride;\n\
    \        const int p = rank[s];\n        for (int r = std::min(n, 2 * p); r >=\
    \ p; --r) {\n            F sum(0);\n            for (int j = r - p; j <= p; ++j)\
    \ sum += a[i + j] * b[i + r - j];\n            a[i + r] = sum;\n        }\n  \
    \  }\n    blocks([&](Size s, Size t) {\n        const Size i = s * stride, j =\
    \ t * stride;\n        for (int r = rank[t]; r <= std::min(n, 2 * int(rank[s]));\
    \ ++r)\n            a[j + r] -= a[i + r];\n    });\n\n    std::vector<F> result(m,\
    \ F(0));\n    for (Size s = 0; s < m; ++s) result[s] = a[s * stride + rank[s]];\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 5 \"daily/fps/SetSeries.hpp\"\
    \n\nnamespace eez::daily::fps998::sets {\nusing ntt998::mint;\nusing ntt998::usize;\n\
    \ninline usize variables(const Series& f) {\n    if (!std::has_single_bit(f.size()))\
    \ throw std::invalid_argument(\"expected 2^n entries\");\n    return std::bit_width(f.size())-1;\n\
    }\ninline Series mul(const Series& f,const Series& g) {\n    variables(f);\n \
    \   return subset_convolution<mint>(f,g);\n}\n\nnamespace detail {\n// At width\
    \ h, rows[j] holds the j-th derivative of the outer function\n// evaluated on\
    \ the first h masks. Adjoining a square-zero variable z uses\n// G^(j)(a+zb)=G^(j)(a)+zb*G^(j+1)(a).\
    \ Increasing j preserves row j+1.\ninline Series evaluate(const Series& f,const\
    \ Series& derivatives) {\n    const usize n=variables(f);\n    if (derivatives.size()!=n+1)\
    \ throw std::invalid_argument(\"derivative count\");\n    std::vector<Series>\
    \ rows;\n    for (mint c:derivatives) rows.push_back({c});\n    for (usize h=1;\
    \ h<f.size(); h*=2) {\n        Series b(f.begin()+h,f.begin()+2*h);\n        for\
    \ (usize j=0; j+1<rows.size(); ++j) {\n            auto top=mul(b,rows[j+1]);\n\
    \            rows[j].insert(rows[j].end(),top.begin(),top.end());\n        }\n\
    \        rows.pop_back();\n    }\n    return std::move(rows.front());\n}\n\n//\
    \ Transpose with respect to the initial derivatives. Reversing mask order\n//\
    \ complements all bits and turns subset correlation into subset convolution.\n\
    inline Series transpose(const Series& f,const Series& w) {\n    variables(f);\n\
    \    if (f.size()!=w.size()) throw std::invalid_argument(\"set weights length\"\
    );\n    std::vector<Series> rows{w};\n    for (usize h=f.size()/2; h; h/=2) {\n\
    \        Series b(f.begin()+h,f.begin()+2*h);\n        rows.emplace_back(h);\n\
    \        for (usize j=rows.size()-1; j>0; --j) {\n            auto& r=rows[j-1];\n\
    \            Series high(r.rbegin(),r.rbegin()+h);\n            r.resize(h);\n\
    \            rows[j]+=mul(b,high).rev();\n        }\n    }\n    Series result;\n\
    \    for (const auto& row:rows) result.push_back(row[0]);\n    return result;\n\
    }\ninline void zero(const Series& f) {\n    variables(f);\n    if (f[0]!=0) throw\
    \ std::invalid_argument(\"expected zero empty-set weight\");\n}\n} // namespace\
    \ detail\n\ninline Series partitions(const Series& block,const Series& by_count)\
    \ {\n    detail::zero(block);\n    return detail::evaluate(block,by_count);\n\
    }\ninline Series partition_projection(const Series& block,const Series& reward)\
    \ {\n    detail::zero(block);\n    return detail::transpose(block,reward);\n}\n\
    inline Series partition_profile(const Series& block) {\n    detail::zero(block);\n\
    \    Series w(block.size());\n    w.back()=1;\n    return detail::transpose(block,w);\n\
    }\ninline Series exp(const Series& f) {\n    detail::zero(f);\n    // Every derivative\
    \ is the same. Keep just one row.\n    Series r{1};\n    for (usize h=1; h<f.size();\
    \ h*=2) {\n        auto top=mul(r,Series(f.begin()+h,f.begin()+2*h));\n      \
    \  r.insert(r.end(),top.begin(),top.end());\n    }\n    return r;\n}\ninline Series\
    \ log(const Series& f) {\n    const usize n=variables(f);\n    if (f[0]!=1) throw\
    \ std::invalid_argument(\"expected empty-set weight one\");\n    Series d(n+1);\n\
    \    if (n) d[1]=1;\n    for (usize i=2; i<=n; ++i) d[i]=-d[i-1]*(i-1);\n    return\
    \ detail::evaluate(f,d);\n}\ninline Series inv(const Series& f) {\n    const usize\
    \ n=variables(f);\n    Series d(n+1);\n    d[0]=f[0].inv();\n    for (usize i=1;\
    \ i<=n; ++i) d[i]=-d[i-1]*i*d[0];\n    return detail::evaluate(f,d);\n}\ninline\
    \ Series pow(const Series& f,std::uint64_t k) {\n    usize n=variables(f);\n \
    \   Series d(n+1);\n    mint falling=1;\n    for (usize j=0; j<=n && j<=k; ++j)\
    \ {\n        d[j]=falling*f[0].pow(k-j);\n        falling*=mint(k-j);\n    }\n\
    \    return detail::evaluate(f,d);\n}\ninline Series compose(const Series& polynomial,const\
    \ Series& f) {\n    const usize n=variables(f);\n    Series d=f[0]==0 ? polynomial.pre(n+1)\
    \ : polynomial.shift(f[0]).pre(n+1);\n    mint fact=1;\n    for (usize j=1; j<=n;\
    \ ++j) d[j]*=(fact*=j);\n    return detail::evaluate(f,d);\n}\ninline Series power_projection(const\
    \ Series& f,const Series& reward,usize count) {\n    auto p=detail::transpose(f,reward);\n\
    \    if (count>ntt998::max_size/2) throw std::length_error(\"projection count\"\
    );\n    if (!count) return {};\n    if (f[0]==0) {\n        mint fact=1;\n   \
    \     for (usize j=1; j<p.size(); ++j) p[j]*=(fact*=j);\n        return p.pre(count);\n\
    \    }\n    // For the k-th power, d[j]=k!/(k-j)! * f[0]^(k-j).\n    Series tail(count,1);\n\
    \    for (usize j=1; j<count; ++j) tail[j]=tail[j-1]*j;\n    mint t=tail.back().inv();\n\
    \    for (usize j=count-1; j>0; --j) { tail[j]=t; t*=j; }\n    auto r=p.mul(tail.scale(f[0]),count);\n\
    \    mint fact=1;\n    for (usize j=1; j<count; ++j) r[j]*=(fact*=j);\n    return\
    \ r;\n}\n} // namespace eez::daily::fps998::sets\n#line 3 \"tests/daily_fps_enumeration.cpp\"\
    \n#include <cassert>\n#include <random>\nusing namespace eez::daily::fps998;\n\
    using P=Series;\nstatic P slow_mul(const P& a,const P& b) {\n    P c(a.size());\n\
    \    for (usize s=0; s<a.size(); ++s) {\n        c[s]=a[0]*b[s];\n        for\
    \ (usize t=s; t; t=(t-1)&s) c[s]+=a[t]*b[s^t];\n    }\n    return c;\n}\nstatic\
    \ mint dot(const P& a,const P& b) {\n    mint r=0;\n    for (usize i=0; i<a.size();\
    \ ++i) r+=a[i]*b[i];\n    return r;\n}\nstatic void subsets() {\n    std::mt19937\
    \ rng(900145);\n    for (usize n=0; n<=9; ++n) {\n        usize len=usize(1)<<n;\n\
    \        P a(len),b(len),poly(18),w(n+1);\n        for (auto* f:{&a,&b,&poly,&w})\
    \ for (mint& x:*f) x=rng();\n        a[0]=0;\n        std::vector<P> dp(len,P(n+1));\n\
    \        dp[0][0]=1;\n        P z(len),proj(n+1);\n        for (usize s=0; s<len;\
    \ ++s) {\n            for (usize t=s; t; t=(t-1)&s) if (t&(s&-s))\n          \
    \      for (usize j=1; j<=n; ++j) dp[s][j]+=a[t]*dp[s^t][j-1];\n            z[s]=dot(dp[s],w);\n\
    \            proj+=dp[s]*b[s];\n        }\n        assert(sets::partitions(a,w)==z);\n\
    \        assert(sets::partition_projection(a,b)==proj);\n        assert(sets::partition_profile(a)==dp.back());\n\
    \        assert(sets::log(sets::exp(a))==a);\n        assert(sets::mul(a,b)==slow_mul(a,b));\n\
    \        for (int c:{0,7}) {\n            a[0]=c;\n            P unit(len);\n\
    \            unit[0]=1;\n            if (c) assert(slow_mul(a,sets::inv(a))==unit);\n\
    \            auto p=unit;\n            P sum(len),r;\n            for (usize k=0;\
    \ k<poly.size(); ++k) {\n                r.push_back(dot(p,b));\n            \
    \    sum+=p*poly[k];\n                if (k==0 || k==4 || k==12) assert(sets::pow(a,k)==p);\n\
    \                p=slow_mul(p,a);\n            }\n            assert(sets::compose(poly,a)==sum);\n\
    \            assert(sets::power_projection(a,b,poly.size())==r);\n        }\n\
    \    }\n    try { sets::inv({1,2,3}); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    try { sets::exp({1}); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n}\nstatic void labeled() {\n    assert(labeled_dags(7)==P({1,1,3,25,543,29281,3781503,1138779265}));\n\
    \    assert(connected_graphs(6)==P({0,1,1,4,38,728,26704}));\n    assert(connected_graphs(4,0)==P({0,1,0,0,0}));\n\
    \    assert(connected_graphs(3,2)[3]==20);\n    P weights(101,1);\n    weights[0]=0;\n\
    \    assert(assemblies(weights)==bell_numbers(100));\n    assert(components(assemblies(weights))==weights);\n\
    \    auto perm=permutations_by_cycle_weight(weights);\n    auto maps=functional_graphs(100,weights);\n\
    \    auto graphs=assemblies(connected_graphs(100));\n    mint fact=1;\n    for\
    \ (usize i=0; i<=100; ++i) {\n        if (i) fact*=i;\n        assert(perm[i]==fact);\n\
    \        assert(maps[i]==mint(i).pow(i));\n        assert(graphs[i]==mint(2).pow(i*(i+1)/2-i));\n\
    \        if (i>=2) {\n            assert(degree_weighted_trees(i,weights)==mint(i).pow(i-2));\n\
    \            assert(trees_by_leaves(i).eval(1)==mint(i).pow(i-2));\n         \
    \   if (i>=3) assert(trees_by_leaves(i)[2]*2==fact);\n        }\n    }\n    for\
    \ (usize n:{0,1,2,7,15,63,95}) assert(assembly_profile(weights,n)==stirling_second_row(n));\n\
    \    assert(permutations_by_cycle_weight({0,0,1,1,1,1})==P({1,0,1,2,9,44}));\n\
    \    assert(functional_graphs(4,{0,1})==P({1,1,3,16,125}));\n    assert(trees_by_leaves(1)==P({1,0}));\n\
    \    assert(trees_by_leaves(4)==P({0,0,12,4,0}));\n    assert(degree_weighted_trees(6,{0,1,1})==360);\n\
    }\nint main() {\n    subsets();\n    labeled();\n}\n"
  code: "#include \"../daily/fps/LabeledStructures.hpp\"\n#include \"../daily/fps/SetSeries.hpp\"\
    \n#include <cassert>\n#include <random>\nusing namespace eez::daily::fps998;\n\
    using P=Series;\nstatic P slow_mul(const P& a,const P& b) {\n    P c(a.size());\n\
    \    for (usize s=0; s<a.size(); ++s) {\n        c[s]=a[0]*b[s];\n        for\
    \ (usize t=s; t; t=(t-1)&s) c[s]+=a[t]*b[s^t];\n    }\n    return c;\n}\nstatic\
    \ mint dot(const P& a,const P& b) {\n    mint r=0;\n    for (usize i=0; i<a.size();\
    \ ++i) r+=a[i]*b[i];\n    return r;\n}\nstatic void subsets() {\n    std::mt19937\
    \ rng(900145);\n    for (usize n=0; n<=9; ++n) {\n        usize len=usize(1)<<n;\n\
    \        P a(len),b(len),poly(18),w(n+1);\n        for (auto* f:{&a,&b,&poly,&w})\
    \ for (mint& x:*f) x=rng();\n        a[0]=0;\n        std::vector<P> dp(len,P(n+1));\n\
    \        dp[0][0]=1;\n        P z(len),proj(n+1);\n        for (usize s=0; s<len;\
    \ ++s) {\n            for (usize t=s; t; t=(t-1)&s) if (t&(s&-s))\n          \
    \      for (usize j=1; j<=n; ++j) dp[s][j]+=a[t]*dp[s^t][j-1];\n            z[s]=dot(dp[s],w);\n\
    \            proj+=dp[s]*b[s];\n        }\n        assert(sets::partitions(a,w)==z);\n\
    \        assert(sets::partition_projection(a,b)==proj);\n        assert(sets::partition_profile(a)==dp.back());\n\
    \        assert(sets::log(sets::exp(a))==a);\n        assert(sets::mul(a,b)==slow_mul(a,b));\n\
    \        for (int c:{0,7}) {\n            a[0]=c;\n            P unit(len);\n\
    \            unit[0]=1;\n            if (c) assert(slow_mul(a,sets::inv(a))==unit);\n\
    \            auto p=unit;\n            P sum(len),r;\n            for (usize k=0;\
    \ k<poly.size(); ++k) {\n                r.push_back(dot(p,b));\n            \
    \    sum+=p*poly[k];\n                if (k==0 || k==4 || k==12) assert(sets::pow(a,k)==p);\n\
    \                p=slow_mul(p,a);\n            }\n            assert(sets::compose(poly,a)==sum);\n\
    \            assert(sets::power_projection(a,b,poly.size())==r);\n        }\n\
    \    }\n    try { sets::inv({1,2,3}); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    try { sets::exp({1}); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n}\nstatic void labeled() {\n    assert(labeled_dags(7)==P({1,1,3,25,543,29281,3781503,1138779265}));\n\
    \    assert(connected_graphs(6)==P({0,1,1,4,38,728,26704}));\n    assert(connected_graphs(4,0)==P({0,1,0,0,0}));\n\
    \    assert(connected_graphs(3,2)[3]==20);\n    P weights(101,1);\n    weights[0]=0;\n\
    \    assert(assemblies(weights)==bell_numbers(100));\n    assert(components(assemblies(weights))==weights);\n\
    \    auto perm=permutations_by_cycle_weight(weights);\n    auto maps=functional_graphs(100,weights);\n\
    \    auto graphs=assemblies(connected_graphs(100));\n    mint fact=1;\n    for\
    \ (usize i=0; i<=100; ++i) {\n        if (i) fact*=i;\n        assert(perm[i]==fact);\n\
    \        assert(maps[i]==mint(i).pow(i));\n        assert(graphs[i]==mint(2).pow(i*(i+1)/2-i));\n\
    \        if (i>=2) {\n            assert(degree_weighted_trees(i,weights)==mint(i).pow(i-2));\n\
    \            assert(trees_by_leaves(i).eval(1)==mint(i).pow(i-2));\n         \
    \   if (i>=3) assert(trees_by_leaves(i)[2]*2==fact);\n        }\n    }\n    for\
    \ (usize n:{0,1,2,7,15,63,95}) assert(assembly_profile(weights,n)==stirling_second_row(n));\n\
    \    assert(permutations_by_cycle_weight({0,0,1,1,1,1})==P({1,0,1,2,9,44}));\n\
    \    assert(functional_graphs(4,{0,1})==P({1,1,3,16,125}));\n    assert(trees_by_leaves(1)==P({1,0}));\n\
    \    assert(trees_by_leaves(4)==P({0,0,12,4,0}));\n    assert(degree_weighted_trees(6,{0,1,1})==360);\n\
    }\nint main() {\n    subsets();\n    labeled();\n}\n"
  dependsOn:
  - daily/fps/LabeledStructures.hpp
  - daily/fps/CountingSeries.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/fps/SeriesComposition.hpp
  - daily/fps/SetSeries.hpp
  - daily/convolution/subset_convolution.hpp
  isVerificationFile: false
  path: tests/daily_fps_enumeration.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fps_enumeration.cpp
layout: document
redirect_from:
- /library/tests/daily_fps_enumeration.cpp
- /library/tests/daily_fps_enumeration.cpp.html
title: tests/daily_fps_enumeration.cpp
---
