---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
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
    path: daily/fps/GeometricMoments.hpp
    title: "\u7B49\u5DEE\u6570\u5217\u306E\u7D2F\u4E57\u548C\u30FB\u6307\u6570\u91CD\
      \u307F\u4ED8\u304D\u591A\u9805\u5F0F\u306E\u533A\u9593\u548C\u3068\u5DEE\u5206\
      \u9006\u6F14\u7B97"
  - icon: ':warning:'
    path: daily/fps/ProductTree.hpp
    title: "\u5168\u56E0\u5B50\u306E\u9664\u5916\u7A4D\u306E\u6307\u5B9A\u4FC2\u6570\
      \u30FB\u591A\u9805\u5F0F\u7A4D\u306E\u4FC2\u6570\u306B\u95A2\u3059\u308B\u504F\
      \u5FAE\u5206"
  - icon: ':heavy_check_mark:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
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
  bundledCode: "#line 2 \"daily/fps/GeometricMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/GeometricMoments.hpp.html\n\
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
    }\n} // namespace eez::daily::fps998\n#line 4 \"daily/fps/GeometricMoments.hpp\"\
    \n\nnamespace eez::daily::fps998 {\nnamespace moments_detail {\ninline Series\
    \ exponential(mint a,usize n) {\n    if (!n) return {};\n    return counting_detail::factorial(n-1,true).scale(a);\n\
    }\n// Apply sum kernel[i] D^i to a polynomial with D=d/dx.\ninline Series differential(const\
    \ Series& f,const Series& kernel) {\n    const usize n=f.size();\n    return to_egf(from_egf(f).rev().mul(kernel,n).rev());\n\
    }\ninline Series geometric_egf(std::uint64_t count,usize n,mint r,mint step) {\n\
    \    if (!n || !count) return Series(n);\n    if (step==0) {\n        mint total=r==1\
    \ ? mint(count) : (1-r.pow(count))*(1-r).inv();\n        return Series{total}.pre(n);\n\
    \    }\n    // Sum r^i exp(i*step*x). When r=1 both numerator and denominator\n\
    \    // have zero constant term; cancel x before dividing.\n    const usize shift=r==1;\n\
    \    auto p=Series{1}-exponential(step*mint(count),n+shift)*r.pow(count);\n  \
    \  auto q=Series{1}-exponential(step,n+shift)*r;\n    return (p>>shift).div(q>>shift,n);\n\
    }\n} // namespace moments_detail\n\n// All moments sum_{i=0}^{count-1} ratio^i\
    \ (first+i*step)^k for k=0..degree.\ninline Series geometric_moments(std::uint64_t\
    \ count,usize degree,mint ratio=1,\n                                mint first=0,mint\
    \ step=1) {\n    if (degree>=ntt998::max_size/2-1) throw std::length_error(\"\
    moment degree\");\n    usize n=degree+1;\n    auto egf=moments_detail::geometric_egf(count,n,ratio,step);\n\
    \    if (first!=0) egf=egf.mul(moments_detail::exponential(first,n),n);\n    return\
    \ from_egf(std::move(egf));\n}\n\n// The complete polynomial sum_i ratio^i f(x+i*step).\n\
    inline Series sum_translates(const Series& f,std::uint64_t count,mint ratio=1,mint\
    \ step=1) {\n    const auto kernel=moments_detail::geometric_egf(count,f.size(),ratio,step);\n\
    \    return moments_detail::differential(f,kernel);\n}\n\n// Solve ratio*g(x+step)-g(x)=f(x),\
    \ choosing g(0)=0 if ratio=1.\n// The shift operator exp(step*D) makes the inverse\
    \ a differential series.\ninline Series antidifference(const Series& f,mint step=1,mint\
    \ ratio=1) {\n    const usize drop=ratio==1;\n    if (drop && step==0) throw std::invalid_argument(\"\
    zero difference operator\");\n    auto symbol=moments_detail::exponential(step,f.size()+drop)*ratio-Series{1};\n\
    \    auto p=moments_detail::differential(f,(symbol>>drop).inv(f.size()));\n  \
    \  return drop ? p.integral() : p;\n}\n\n// Preprocessing O(M(d)), two evaluations\
    \ per range, including huge indices.\nclass GeometricPolynomialSum {\n    Series\
    \ g;\n    mint ratio,first,step;\n    mint endpoint(std::uint64_t i) const { return\
    \ ratio.pow(i)*g.eval(first+mint(i)*step); }\npublic:\n    explicit GeometricPolynomialSum(const\
    \ Series& f,mint ratio_=1,mint first_=0,mint step_=1)\n        : ratio(ratio_),first(first_),step(step_)\
    \ {\n        if (step==0) {\n            g=antidifference({f.eval(first)},1,ratio);\n\
    \            first=0;\n            step=1;\n        } else g=antidifference(f,step,ratio);\n\
    \    }\n    mint sum(std::uint64_t l,std::uint64_t r) const {\n        if (r<l)\
    \ throw std::invalid_argument(\"reversed range\");\n        return endpoint(r)-endpoint(l);\n\
    \    }\n    mint prefix(std::uint64_t n) const { return sum(0,n); }\n};\n} //\
    \ namespace eez::daily::fps998\n#line 2 \"daily/fps/ProductTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ProductTree.hpp.html\n\
    #line 4 \"daily/fps/ProductTree.hpp\"\n#include <limits>\n\nnamespace eez::daily::fps998\
    \ {\nusing ntt998::mint;\nusing ntt998::usize;\n\n// Reverse differentiation of\
    \ a balanced product tree. No polynomial division:\n// zero factors, zero constants\
    \ and non-coprime factors are all allowed.\nclass ProductTree {\n    usize count,limit;\n\
    \    std::vector<Series> tree;\n\n    void build(usize node,usize l,usize r,std::span<const\
    \ Series> input) {\n        if (r-l==1) {\n            const auto length=std::min(limit,std::max(usize(1),input[l].size()));\n\
    \            tree[node]=input[l].pre(length);\n            return;\n        }\n\
    \        const usize mid=l+(r-l)/2;\n        build(node*2,l,mid,input);\n    \
    \    build(node*2+1,mid,r,input);\n        tree[node]=tree[node*2]*tree[node*2+1];\n\
    \        if (tree[node].size()>limit) tree[node].resize(limit);\n    }\n    void\
    \ visit(usize node,usize l,usize r,const Series& weight,std::vector<Series>& out)\
    \ const {\n        if (r-l==1) {\n            out[l]=weight.pre(tree[node].size());\n\
    \            return;\n        }\n        const usize mid=l+(r-l)/2;\n        const\
    \ Series rev=weight.rev();\n        auto pull=[&](usize child) {\n           \
    \ // grad[i] = sum_j weight[i+j] * sibling[j].\n            const auto len=std::min(tree[child].size(),weight.size());\n\
    \            auto z=rev.mul(tree[child^1],weight.size());\n            return\
    \ Series(z.rbegin(),z.rbegin()+len);\n        };\n        visit(node*2,l,mid,pull(node*2),out);\n\
    \        visit(node*2+1,mid,r,pull(node*2+1),out);\n    }\npublic:\n    explicit\
    \ ProductTree(std::span<const Series> factors,\n                         usize\
    \ precision=std::numeric_limits<usize>::max())\n        : count(factors.size()),limit(precision)\
    \ {\n        if (count>tree.max_size()/4) throw std::length_error(\"product tree\
    \ size\");\n        tree.resize(count ? count*4 : 2);\n        if (count) build(1,0,count,factors);\n\
    \        else if (limit) tree[1]={1};\n    }\n    const Series& product() const\
    \ { return tree[1]; }\n\n    // The i-th row is the derivative w.r.t. the stored\
    \ coefficients of factor i.\n    std::vector<Series> pullback(const Series& reward)\
    \ const {\n        std::vector<Series> result(count);\n        if (count) visit(1,0,count,reward.pre(std::min(product().size(),reward.size())),result);\n\
    \        return result;\n    }\n    Series except_coefficient(usize k) const {\n\
    \        Series ans(count);\n        if (k>=product().size()) return ans;\n  \
    \      Series w(k+1);\n        w[k]=1;\n        auto rows=pullback(w);\n     \
    \   for (usize i=0; i<count; ++i) ans[i]=rows[i][0];\n        return ans;\n  \
    \  }\n};\n} // namespace eez::daily::fps998\n#line 3 \"tests/daily_fps_moments.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily::fps998;\n\
    using U=std::uint64_t;\nusing P=Series;\nstatic std::mt19937 rng(4101);\nstatic\
    \ void moments() {\n    for (int it=0; it<110; ++it) {\n        const int count=rng()%40,d=rng()%95;\n\
    \        mint r=it%4==0 ? 0 : it%4==1 ? 1 : rng();\n        mint a=rng(),b=it%7==0\
    \ ? 0 : rng();\n        P f(d+1),expected(d+1);\n        for (auto& x:f) x=rng();\n\
    \        GeometricPolynomialSum plan(f,r,a,b);\n        auto g=sum_translates(f,count,r,b);\n\
    \        mint sum=0,partial=0,z=1;\n        for (int i=0; i<count; ++i,z*=r) {\n\
    \            auto x=a+b*i;\n            mint term=z*f.eval(x);\n            sum+=term;\n\
    \            if (i>=count/2) partial+=term;\n            mint t=z;\n         \
    \   for (int k=0; k<=d; ++k,t*=x) expected[k]+=t;\n        }\n        assert(geometric_moments(count,d,r,a,b)==expected);\n\
    \        assert(g.eval(a)==sum && plan.prefix(count)==sum);\n        assert(plan.sum(count/2,count)==partial);\n\
    \        if (b!=0 || r!=1) {\n            auto h=antidifference(f,b,r);\n    \
    \        auto residual=h.shift(b)*r-h-f;\n            residual.trim();\n     \
    \       assert(residual.empty());\n        }\n    }\n    const U last=~U(0);\n\
    \    auto m=geometric_moments(last,2);\n    mint n=last;\n    assert(m[0]==n &&\
    \ m[1]*2==n*(n-1) && m[2]*6==n*(n-1)*(2*n-1));\n    assert(geometric_moments(998244353,31)==P(32));\n\
    \    assert(GeometricPolynomialSum({1,2},0,3,0).prefix(last)==7);\n    assert(GeometricPolynomialSum({},1).sum(4,8)==0);\n\
    \    try { antidifference({1},0,1); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n}\n\nstatic P product(const P& a,const P& b,usize len) {\n    P z(len);\n\
    \    for (usize i=0; i<a.size() && i<len; ++i)\n        for (usize j=0; j<b.size()\
    \ && i+j<len; ++j) z[i+j]+=a[i]*b[j];\n    return z;\n}\nstatic void products()\
    \ {\n    for (int it=0; it<125; ++it) {\n        usize count=rng()%21,len=rng()%106;\n\
    \        std::vector<P> factors(count);\n        for (auto& f:factors) {\n   \
    \         f.resize(1+rng()%13);\n            for (auto& x:f) x=rng()%13;\n   \
    \     }\n        if (it%5==0 && count) factors[0].clear();\n        if (it%9==0\
    \ && count) factors.back()={0};\n        ProductTree plan(factors,len);\n    \
    \    P reward(rng()%135);\n        for (auto& x:reward) x=rng();\n        auto\
    \ grad=plan.pullback(reward);\n        auto degree=rng()%120;\n        auto except=plan.except_coefficient(degree);\n\
    \        for (usize i=0; i<=count; ++i) {\n            auto u=P{1}.pre(len);\n\
    \            for (usize j=0; j<count; ++j) if (j!=i) u=product(u,factors[j],len);\n\
    \            if (i==count) {\n                assert(plan.product().pre(len)==u);\n\
    \                break;\n            }\n            assert(except[i]==u.coeff(degree));\n\
    \            usize size=std::min(len,std::max(usize(1),factors[i].size()));\n\
    \            assert(grad[i].size()==size);\n            for (usize j=0; j<size;\
    \ ++j) {\n                mint expected=0;\n                for (usize k=j; k<len;\
    \ ++k) expected+=reward.coeff(k)*u[k-j];\n                assert(expected==grad[i][j]);\n\
    \            }\n        }\n    }\n}\nint main() {\n    moments();\n    products();\n\
    }\n"
  code: "#include \"../daily/fps/GeometricMoments.hpp\"\n#include \"../daily/fps/ProductTree.hpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily::fps998;\n\
    using U=std::uint64_t;\nusing P=Series;\nstatic std::mt19937 rng(4101);\nstatic\
    \ void moments() {\n    for (int it=0; it<110; ++it) {\n        const int count=rng()%40,d=rng()%95;\n\
    \        mint r=it%4==0 ? 0 : it%4==1 ? 1 : rng();\n        mint a=rng(),b=it%7==0\
    \ ? 0 : rng();\n        P f(d+1),expected(d+1);\n        for (auto& x:f) x=rng();\n\
    \        GeometricPolynomialSum plan(f,r,a,b);\n        auto g=sum_translates(f,count,r,b);\n\
    \        mint sum=0,partial=0,z=1;\n        for (int i=0; i<count; ++i,z*=r) {\n\
    \            auto x=a+b*i;\n            mint term=z*f.eval(x);\n            sum+=term;\n\
    \            if (i>=count/2) partial+=term;\n            mint t=z;\n         \
    \   for (int k=0; k<=d; ++k,t*=x) expected[k]+=t;\n        }\n        assert(geometric_moments(count,d,r,a,b)==expected);\n\
    \        assert(g.eval(a)==sum && plan.prefix(count)==sum);\n        assert(plan.sum(count/2,count)==partial);\n\
    \        if (b!=0 || r!=1) {\n            auto h=antidifference(f,b,r);\n    \
    \        auto residual=h.shift(b)*r-h-f;\n            residual.trim();\n     \
    \       assert(residual.empty());\n        }\n    }\n    const U last=~U(0);\n\
    \    auto m=geometric_moments(last,2);\n    mint n=last;\n    assert(m[0]==n &&\
    \ m[1]*2==n*(n-1) && m[2]*6==n*(n-1)*(2*n-1));\n    assert(geometric_moments(998244353,31)==P(32));\n\
    \    assert(GeometricPolynomialSum({1,2},0,3,0).prefix(last)==7);\n    assert(GeometricPolynomialSum({},1).sum(4,8)==0);\n\
    \    try { antidifference({1},0,1); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n}\n\nstatic P product(const P& a,const P& b,usize len) {\n    P z(len);\n\
    \    for (usize i=0; i<a.size() && i<len; ++i)\n        for (usize j=0; j<b.size()\
    \ && i+j<len; ++j) z[i+j]+=a[i]*b[j];\n    return z;\n}\nstatic void products()\
    \ {\n    for (int it=0; it<125; ++it) {\n        usize count=rng()%21,len=rng()%106;\n\
    \        std::vector<P> factors(count);\n        for (auto& f:factors) {\n   \
    \         f.resize(1+rng()%13);\n            for (auto& x:f) x=rng()%13;\n   \
    \     }\n        if (it%5==0 && count) factors[0].clear();\n        if (it%9==0\
    \ && count) factors.back()={0};\n        ProductTree plan(factors,len);\n    \
    \    P reward(rng()%135);\n        for (auto& x:reward) x=rng();\n        auto\
    \ grad=plan.pullback(reward);\n        auto degree=rng()%120;\n        auto except=plan.except_coefficient(degree);\n\
    \        for (usize i=0; i<=count; ++i) {\n            auto u=P{1}.pre(len);\n\
    \            for (usize j=0; j<count; ++j) if (j!=i) u=product(u,factors[j],len);\n\
    \            if (i==count) {\n                assert(plan.product().pre(len)==u);\n\
    \                break;\n            }\n            assert(except[i]==u.coeff(degree));\n\
    \            usize size=std::min(len,std::max(usize(1),factors[i].size()));\n\
    \            assert(grad[i].size()==size);\n            for (usize j=0; j<size;\
    \ ++j) {\n                mint expected=0;\n                for (usize k=j; k<len;\
    \ ++k) expected+=reward.coeff(k)*u[k-j];\n                assert(expected==grad[i][j]);\n\
    \            }\n        }\n    }\n}\nint main() {\n    moments();\n    products();\n\
    }\n"
  dependsOn:
  - daily/fps/GeometricMoments.hpp
  - daily/fps/CountingSeries.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/fps/ProductTree.hpp
  isVerificationFile: false
  path: tests/daily_fps_moments.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fps_moments.cpp
layout: document
redirect_from:
- /library/tests/daily_fps_moments.cpp
- /library/tests/daily_fps_moments.cpp.html
title: tests/daily_fps_moments.cpp
---
