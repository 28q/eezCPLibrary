---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/RelaxedConvolution.hpp
    title: "\u9010\u6B21\u5165\u529B\u304B\u3089\u7573\u307F\u8FBC\u307F\u3092\u4E00\
      \u4FC2\u6570\u305A\u3064\u6C42\u3081\u308B (RelaxedConvolution)"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/fps/DifferentialSeries.hpp
    title: "\u4E00\u968E\u5FAE\u5206\u65B9\u7A0B\u5F0F\u3068\u4E09\u89D2\u95A2\u6570\
      \u306E\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570"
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
    path: daily/fps/ImplicitSystem.hpp
    title: "\u9023\u7ACB\u975E\u7DDA\u5F62\u65B9\u7A0B\u5F0F\u3068\u9023\u7ACB\u5FAE\
      \u5206\u65B9\u7A0B\u5F0F\u3092\u81EA\u52D5\u5FAE\u5206\u3067\u89E3\u304F"
  - icon: ':warning:'
    path: daily/fps/MatrixSeries.hpp
    title: "\u884C\u5217\u4FC2\u6570 FPS \u306E\u7A4D\u30FB\u9006\u884C\u5217\u30FB\
      \u9023\u7ACB\u65B9\u7A0B\u5F0F\u30FB\u51AA"
  - icon: ':warning:'
    path: daily/fps/OnlineSeries.hpp
    title: "\u7247\u5074\u56FA\u5B9A\u306E\u9010\u6B21\u7573\u307F\u8FBC\u307F\u30FB\
      \u30AA\u30F3\u30E9\u30A4\u30F3\u9006\u5143\u3068\u6307\u6570\u30FB\u30B0\u30E9\
      \u30D5\u4E0A\u306E\u7573\u307F\u8FBC\u307F DP"
  - icon: ':heavy_check_mark:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':warning:'
    path: daily/fps/SeriesJet.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u524D\u9032\u30E2\u30FC\u30C9\
      \u81EA\u52D5\u5FAE\u5206\u30FB\u65B9\u5411\u5FAE\u5206"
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
  bundledCode: "#line 2 \"daily/fps/ImplicitSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ImplicitSystem.hpp.html\n\
    #line 2 \"daily/fps/SeriesJet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/SeriesJet.hpp.html\n\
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
    \ }\n} // namespace eez::daily\n#line 4 \"daily/fps/SeriesJet.hpp\"\n\nnamespace\
    \ eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\n\n// Forward-mode\
    \ AD over F[x]/(x^n). Each tangent is a full series.\n// An empty tangent array\
    \ represents a constant, compatible with any dimension.\nclass SeriesJet {\n \
    \   Series value_;\n    std::vector<Series> tangent_;\n\n    SeriesJet(Series\
    \ v,std::vector<Series> d)\n        : value_(std::move(v)),tangent_(std::move(d))\
    \ {}\n    static usize dimension(const SeriesJet& a,const SeriesJet& b) {\n  \
    \      if (a.size()!=b.size()) throw std::invalid_argument(\"different jet precisions\"\
    );\n        if (a.dim() && b.dim() && a.dim()!=b.dim())\n            throw std::invalid_argument(\"\
    different jet dimensions\");\n        return std::max(a.dim(),b.dim());\n    }\n\
    \    SeriesJet chain(Series value,const Series& slope) const {\n        std::vector<Series>\
    \ grad;\n        grad.reserve(dim());\n        for (const auto& d:tangent_) grad.push_back(d.mul(slope,size()));\n\
    \        return SeriesJet(std::move(value),std::move(grad));\n    }\npublic:\n\
    \    static SeriesJet constant(const Series& a,usize n) { return SeriesJet(a.pre(n),{});\
    \ }\n    static SeriesJet seed(Series value,std::vector<Series> directions) {\n\
    \        for (auto& v:directions) v.resize(value.size());\n        return SeriesJet(std::move(value),std::move(directions));\n\
    \    }\n    static SeriesJet variable(const Series& a,usize n,usize id=0,usize\
    \ count=1) {\n        if (id>=count) throw std::out_of_range(\"jet variable index\"\
    );\n        std::vector<Series> grad(count,Series(n));\n        if (n) grad[id][0]=1;\n\
    \        return SeriesJet(a.pre(n),std::move(grad));\n    }\n    usize size()\
    \ const { return value_.size(); }\n    usize dim() const { return tangent_.size();\
    \ }\n    const Series& value() const { return value_; }\n    Series partial(usize\
    \ id) const { return dim() ? tangent_.at(id) : Series(size()); }\n\n    friend\
    \ SeriesJet operator+(SeriesJet a,const SeriesJet& b) {\n        dimension(a,b);\n\
    \        a.value_+=b.value_;\n        if (!a.dim()) a.tangent_=b.tangent_;\n \
    \       else for (usize i=0; i<b.dim(); ++i) a.tangent_[i]+=b.tangent_[i];\n \
    \       return a;\n    }\n    friend SeriesJet operator*(const SeriesJet& a,const\
    \ SeriesJet& b) {\n        const usize n=a.size(),d=dimension(a,b);\n        std::vector<Series>\
    \ grad(d);\n        for (usize i=0; i<d; ++i) {\n            if (a.dim()) grad[i]=a.tangent_[i].mul(b.value_,n);\n\
    \            if (b.dim()) grad[i]+=b.tangent_[i].mul(a.value_,n);\n        }\n\
    \        return SeriesJet(a.value_.mul(b.value_,n),std::move(grad));\n    }\n\
    \    friend SeriesJet operator+(SeriesJet a,mint c) {\n        if (a.size()) a.value_[0]+=c;\n\
    \        return a;\n    }\n    friend SeriesJet operator+(mint c,SeriesJet a)\
    \ { return std::move(a)+c; }\n    friend SeriesJet operator*(SeriesJet a,mint\
    \ c) {\n        a.value_*=c;\n        for (auto& d:a.tangent_) d*=c;\n       \
    \ return a;\n    }\n    friend SeriesJet operator*(mint c,SeriesJet a) { return\
    \ std::move(a)*c; }\n    SeriesJet operator-() const { return *this*mint(-1);\
    \ }\n    friend SeriesJet operator-(SeriesJet a,const SeriesJet& b) { return std::move(a)+(-b);\
    \ }\n    friend SeriesJet operator-(SeriesJet a,mint c) { return std::move(a)+(-c);\
    \ }\n    friend SeriesJet operator-(mint c,const SeriesJet& a) { return (-a)+c;\
    \ }\n    friend SeriesJet operator/(const SeriesJet& a,const SeriesJet& b) { return\
    \ a*b.inv(); }\n    friend SeriesJet operator/(SeriesJet a,mint c) { return std::move(a)*c.inv();\
    \ }\n    friend SeriesJet operator/(mint c,const SeriesJet& b) { return b.inv()*c;\
    \ }\n\n    SeriesJet inv() const {\n        auto r=value_.inv(size());\n     \
    \   auto slope=-r.mul(r,size());\n        return chain(std::move(r),slope);\n\
    \    }\n    SeriesJet exp() const {\n        auto r=value_.exp(size());\n    \
    \    return chain(r,r);\n    }\n    SeriesJet log() const { return chain(value_.log(size()),value_.inv(size()));\
    \ }\n    SeriesJet pow(std::uint64_t k) const {\n        if (!k) return chain(Series{1}.pre(size()),{});\n\
    \        if (k==1) return *this;\n        auto p=value_.pow(k-1,size());\n   \
    \     return chain(p.mul(value_,size()),p*mint(k));\n    }\n};\n} // namespace\
    \ eez::daily::fps998\n#line 2 \"daily/fps/MatrixSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/MatrixSeries.hpp.html\n\
    #line 4 \"daily/fps/MatrixSeries.hpp\"\n\nnamespace eez::daily::fps998 {\nusing\
    \ ntt998::mint;\nusing ntt998::usize;\nusing SeriesMatrix=std::vector<std::vector<Series>>;\n\
    \nnamespace matrix_series_detail {\ninline usize columns(const SeriesMatrix& a)\
    \ {\n    if (a.empty() || a.front().empty()) throw std::invalid_argument(\"empty\
    \ series matrix\");\n    for (const auto& row:a)\n        if (row.size()!=a.front().size())\
    \ throw std::invalid_argument(\"ragged series matrix\");\n    return a.front().size();\n\
    }\ninline SeriesMatrix identity(usize d,usize n) {\n    SeriesMatrix a(d,std::vector<Series>(d,Series(n)));\n\
    \    if (n) for (usize i=0; i<d; ++i) a[i][i][0]=1;\n    return a;\n}\ninline\
    \ SeriesMatrix inverse_constant(const SeriesMatrix& a) {\n    const usize d=a.size();\n\
    \    std::vector<Series> b(d,Series(2*d));\n    for (usize i=0; i<d; ++i) {\n\
    \        for (usize j=0; j<d; ++j) b[i][j]=a[i][j].coeff(0);\n        b[i][d+i]=1;\n\
    \    }\n    for (usize i=0; i<d; ++i) {\n        usize p=i;\n        while (p<d\
    \ && b[p][i]==0) ++p;\n        if (p==d) throw std::domain_error(\"singular constant\
    \ matrix\");\n        b[i].swap(b[p]);\n        b[i]/=b[i][i];\n        for (usize\
    \ j=0; j<d; ++j) if (j!=i && b[j][i]!=0) b[j]-=b[i]*b[j][i];\n    }\n    auto\
    \ g=identity(d,1);\n    for (usize i=0; i<d; ++i)\n        for (usize j=0; j<d;\
    \ ++j) g[i][j][0]=b[i][j+d];\n    return g;\n}\n} // namespace matrix_series_detail\n\
    \ninline SeriesMatrix matrix_mul(const SeriesMatrix& a,const SeriesMatrix& b,usize\
    \ n) {\n    const usize h=matrix_series_detail::columns(a),w=matrix_series_detail::columns(b);\n\
    \    if (h!=b.size()) throw std::invalid_argument(\"incompatible matrix dimensions\"\
    );\n    SeriesMatrix r(a.size(),std::vector<Series>(w,Series(n)));\n    for (usize\
    \ i=0; i<a.size(); ++i)\n        for (usize k=0; k<h; ++k) if (!a[i][k].empty())\n\
    \            for (usize j=0; j<w; ++j) if (!b[k][j].empty())\n               \
    \ r[i][j]+=a[i][k].mul(b[k][j],n);\n    return r;\n}\n\ninline SeriesMatrix matrix_inv(const\
    \ SeriesMatrix& a,usize n) {\n    const usize d=a.size();\n    if (matrix_series_detail::columns(a)!=d)\
    \ throw std::invalid_argument(\"square matrix required\");\n    if (!n) return\
    \ matrix_series_detail::identity(d,0);\n    auto g=matrix_series_detail::inverse_constant(a);\n\
    \    // G <- G - G(AG-I). The error starts at degree m. Keep the factor order.\n\
    \    for (usize m=1; m<n;) {\n        const usize len=std::min(m,n-m);\n     \
    \   auto e=matrix_mul(a,g,m+len);\n        for (auto& row:e) for (auto& f:row)\
    \ f=f>>m;\n        auto high=matrix_mul(g,e,len);\n        for (usize i=0; i<d;\
    \ ++i)\n            for (usize j=0; j<d; ++j)\n                for (auto x:high[i][j])\
    \ g[i][j].push_back(-x);\n        m+=len;\n    }\n    return g;\n}\ninline SeriesMatrix\
    \ matrix_solve(const SeriesMatrix& a,const SeriesMatrix& b,usize n) {\n    return\
    \ matrix_mul(matrix_inv(a,n),b,n);\n}\ninline SeriesMatrix matrix_pow(SeriesMatrix\
    \ a,std::uint64_t k,usize n) {\n    if (matrix_series_detail::columns(a)!=a.size())\
    \ throw std::invalid_argument(\"square matrix required\");\n    auto r=matrix_series_detail::identity(a.size(),n);\n\
    \    for (; k; k>>=1) {\n        if (k&1) r=matrix_mul(r,a,n);\n        if (k>1)\
    \ a=matrix_mul(a,a,n);\n    }\n    return r;\n}\n} // namespace eez::daily::fps998\n\
    #line 2 \"daily/fps/OnlineSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/OnlineSeries.hpp.html\n\
    #line 2 \"daily/convolution/RelaxedConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/RelaxedConvolution.hpp.html\n\
    \n#line 5 \"daily/convolution/RelaxedConvolution.hpp\"\n#include <functional>\n\
    #line 10 \"daily/convolution/RelaxedConvolution.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Both input streams are extended together. Returns c_t = sum_i a_i*b_(t-i)\n\
    // on the push at timestamp t. The block backend must preserve operand order.\n\
    template<class T,class Convolution,class Add=std::plus<T>,class Multiply=std::multiplies<T>>\n\
    class RelaxedConvolution {\n    T zero;\n    [[no_unique_address]] Convolution\
    \ convolution;\n    [[no_unique_address]] Add add;\n    [[no_unique_address]]\
    \ Multiply mul;\n    std::vector<T> a,b,out;\n\n    void accumulate(std::size_t\
    \ i,const T& x) { out[i]=add(out[i],x); }\n\n    void schedule(std::size_t p,std::size_t\
    \ w,std::size_t x,std::size_t y) {\n        if(w<=32) {\n            for(std::size_t\
    \ i=0;i<w;++i)\n                for(std::size_t j=0;j<w;++j)\n               \
    \     accumulate(p+i+j,mul(a[x+i],b[y+j]));\n        } else {\n            auto\
    \ block=convolution(std::span<const T>(a).subspan(x,w),\n                    \
    \               std::span<const T>(b).subspan(y,w));\n            if(block.size()!=2*w-1)\n\
    \                throw std::length_error(\"invalid relaxed convolution block size\"\
    );\n            for(std::size_t j=0;j<block.size();++j) accumulate(p+j,block[j]);\n\
    \        }\n    }\n\npublic:\n    RelaxedConvolution(T identity,Convolution backend,Add\
    \ addition={},Multiply multiplication={})\n        : zero(std::move(identity)),convolution(std::move(backend)),\n\
    \          add(std::move(addition)),mul(std::move(multiplication)) {}\n\n    std::size_t\
    \ size() const { return a.size(); }\n\n    T push(const T& x,const T& y) {\n \
    \       a.push_back(x);\n        b.push_back(y);\n        const std::size_t p=a.size(),t=p-1;\n\
    \        if(out.size()<p) out.resize(p,zero);\n        accumulate(t,mul(a[0],b[t]));\n\
    \        if(t) accumulate(t,mul(a[t],b[0]));\n\n        // Assign positive index\
    \ pairs to the scale w <= min(i,j) < 2*w.\n        // Each later w-block completed\
    \ at p contributes starting at sum p.\n        for(std::size_t w=1;w<=p/2 && p%w==0;w*=2)\
    \ {\n            if(2*w-1>out.max_size()-p)\n                throw std::length_error(\"\
    relaxed convolution too large\");\n            const std::size_t end=p+(2*w-1);\n\
    \            if(out.size()<end) out.resize(end,zero);\n            schedule(p,w,w,p-w);\n\
    \            if(w!=p-w) schedule(p,w,p-w,w);\n        }\n        return out[t];\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/fps/OnlineSeries.hpp\"\
    \n\nnamespace eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\n\
    \n// Return [x^t] A(x)K(x) on receipt of a_t. K is known in advance.\nclass SemiRelaxedConvolution\
    \ {\n    std::vector<mint> k,a,c;\npublic:\n    explicit SemiRelaxedConvolution(std::vector<mint>\
    \ kernel) : k(std::move(kernel)) {\n        while (!k.empty() && k.back()==0)\
    \ k.pop_back();\n    }\n    usize size() const { return a.size(); }\n    mint\
    \ push(mint x) {\n        a.push_back(x);\n        const usize p=a.size();\n \
    \       if (k.empty()) return 0;\n        if (c.size()<p) c.resize(p);\n     \
    \   c[p-1]+=k[0]*x;\n        // Lag [w,2w) only needs to be scheduled after each\
    \ full w-block.\n        for (usize w=1; w<k.size() && p%w==0; w*=2) {\n     \
    \       const usize len=std::min(w,k.size()-w);\n            if (c.size()<p+w+len-1)\
    \ c.resize(p+w+len-1);\n            if (len<=16) {\n                for (usize\
    \ i=0; i<w; ++i)\n                    for (usize j=0; j<len; ++j) c[p+i+j]+=a[p-w+i]*k[w+j];\n\
    \            } else {\n                auto r=ntt998::convolution(std::span(a).last(w),std::span(k).subspan(w,len));\n\
    \                for (usize i=0; i<r.size(); ++i) c[p+i]+=r[i];\n            }\n\
    \        }\n        return c[p-1];\n    }\n};\n\nusing OnlineProduct=RelaxedConvolution<mint,decltype(&ntt998::convolution)>;\n\
    // Symmetric off-diagonal blocks contribute twice. Diagonal blocks are squared.\n\
    class OnlineSquare {\n    std::vector<mint> a,c;\npublic:\n    mint push(mint\
    \ x) {\n        a.push_back(x);\n        const usize p=a.size();\n        if (c.size()<p)\
    \ c.resize(p);\n        c[p-1]+=a[0]*x*(p==1 ? 1 : 2);\n        for (usize w=1;\
    \ w<=p/2 && p%w==0; w*=2) {\n            if (c.size()<p+2*w-1) c.resize(p+2*w-1);\n\
    \            const auto left=std::span(a).subspan(w,w),right=std::span(a).last(w);\n\
    \            const mint factor=(p==2*w ? 1 : 2);\n            if (w<=16) {\n \
    \               for (usize i=0; i<w; ++i)\n                    for (usize j=0;\
    \ j<w; ++j) c[p+i+j]+=left[i]*right[j]*factor;\n            } else {\n       \
    \         auto prod=ntt998::convolution(left,right);\n                for (usize\
    \ j=0; j<prod.size(); ++j) c[p+j]+=prod[j]*factor;\n            }\n        }\n\
    \        return c[p-1];\n    }\n};\n\nclass OnlineInverse {\n    OnlineProduct\
    \ product{0,ntt998::convolution};\n    mint constant,prev;\n    bool init=false;\n\
    public:\n    mint push(mint x) {\n        if (!init) {\n            constant=x.inv();\n\
    \            init=true;\n            return prev=constant;\n        }\n      \
    \  return prev=-constant*product.push(x,prev);\n    }\n};\nclass OnlineExp {\n\
    \    OnlineProduct product{0,ntt998::convolution};\n    mint prev=1;\n    std::vector<mint>\
    \ inv;\npublic:\n    mint push(mint x) {\n        usize t=inv.size();\n      \
    \  if (!t) {\n            if (x!=0) throw std::invalid_argument(\"online exp needs\
    \ zero constant\");\n            inv.push_back(0);\n            return 1;\n  \
    \      }\n        if (t>=ntt998::mod) throw std::length_error(\"online exp precision\"\
    );\n        inv.push_back(t==1 ? mint(1) : -mint(ntt998::mod/t)*inv[ntt998::mod%t]);\n\
    \        return prev=product.push(x*t,prev)*inv[t];\n    }\n};\n\n// dp[v][t]\
    \ = base[v][t] + sum_{u->v} sum_{d=1..t} k[d]*dp[u][t-d].\nclass ConvolutionDP\
    \ {\n    using Row=std::vector<mint>;\n    using Table=std::vector<Row>;\n   \
    \ struct Edge { usize u,v; Row k; };\n    usize len;\n    Table base;\n    std::vector<Edge>\
    \ edges;\n\n    void solve_range(Table& a,usize l,usize r) const {\n        if\
    \ (r-l<=1) return;\n        const usize m=l+(r-l)/2;\n        solve_range(a,l,m);\n\
    \        // Each pair (source time, destination time) crosses exactly one split.\n\
    \        for (const auto& [u,v,k]:edges) {\n            const usize h=std::min(r-l,k.size());\n\
    \            if (h<=1) continue;\n            const usize start=std::max(l,m-std::min(m,h-1));\n\
    \            if (std::min(m-start,h)<=24) {\n                for (usize i=start;\
    \ i<m; ++i)\n                    for (usize j=m; j<std::min(r,i+h); ++j) a[v][j]+=a[u][i]*k[j-i];\n\
    \            } else {\n                auto c=ntt998::convolution(std::span(a[u]).subspan(start,m-start),\n\
    \                                           std::span(k).first(h));\n        \
    \        for (usize j=m; j<r && j-start<c.size(); ++j) a[v][j]+=c[j-start];\n\
    \            }\n        }\n        solve_range(a,m,r);\n    }\npublic:\n    ConvolutionDP(usize\
    \ vertices,usize last_time) : len(last_time+1) {\n        if (!len || len>ntt998::max_size/2)\
    \ throw std::length_error(\"DP horizon\");\n        base.assign(vertices,Row(len));\n\
    \    }\n    void set(usize u,usize t,mint value) { base.at(u).at(t)=value; }\n\
    \    void add_edge(usize u,usize v,Row k) {\n        if (u>=base.size() || v>=base.size())\
    \ throw std::out_of_range(\"DP vertex\");\n        if (!k.empty() && k[0]!=0)\
    \ throw std::invalid_argument(\"zero-time transition\");\n        if (k.size()>len)\
    \ k.resize(len);\n        while (!k.empty() && k.back()==0) k.pop_back();\n  \
    \      if (!k.empty()) edges.push_back({u,v,std::move(k)});\n    }\n    Table\
    \ solve() const {\n        Table a=base;\n        solve_range(a,0,len);\n    \
    \    return a;\n    }\n};\n} // namespace eez::daily::fps998\n#line 2 \"daily/fps/DifferentialSeries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/DifferentialSeries.hpp.html\n\
    #line 4 \"daily/fps/DifferentialSeries.hpp\"\n\nnamespace eez::daily::fps998 {\n\
    using ntt998::mint;\nusing ntt998::usize;\n\n// y' = a y + b. The integrating\
    \ factor is 1/E where E=exp(integral a).\ninline Series linear_ode(const Series&\
    \ a,const Series& b,mint y0,usize n) {\n    if (!n) return {};\n    auto e=a.pre(n-1).integral().exp(n);\n\
    \    auto h=b.div(e,n-1).integral();\n    h[0]=y0;\n    return e.mul(h,n);\n}\n\
    \n// eval(y,m) returns F(x,y) and its partial derivative w.r.t. y, mod x^m.\n\
    // Replacing F(x,z) by F(x,y)+(z-y)F_y(x,y) doubles the known precision.\ntemplate<class\
    \ Eval>\nSeries solve_ode(Eval eval,mint y0,usize n) {\n    if (!n) return {};\n\
    \    Series y{y0};\n    while (y.size()<n) {\n        usize m=std::min(n-y.size(),y.size())+y.size()-1;\n\
    \        auto [f,fy]=eval(y.pre(m),m);\n        y=linear_ode(fy,f.pre(m)-fy.mul(y,m),y0,m+1);\n\
    \    }\n    return y;\n}\n\n// F = a + b*y + c*y^2, including y' = 1 + y^2 for\
    \ the tangent.\ninline Series riccati(const Series& a,const Series& b,const Series&\
    \ c,mint y0,usize n) {\n    return solve_ode([&](const Series& y,usize m) {\n\
    \        auto cy=c.mul(y,m);\n        auto f=a.pre(m)+(b.pre(m)+cy).mul(y,m);\n\
    \        return std::pair{std::move(f),b.pre(m)+cy*2};\n    },y0,n);\n}\n\ninline\
    \ std::pair<Series,Series> sincos(const Series& f,usize n) {\n    const auto i=mint(3).pow((ntt998::mod-1)/4);\n\
    \    auto e=(f.pre(n)*i).exp(n),r=e.inv(n);\n    const auto half=mint(2).inv();\n\
    \    return {(r-e)*(i*half),(e+r)*half};\n}\ninline Series tangent(const Series&\
    \ f,usize n) {\n    auto [s,c]=sincos(f,n);\n    return s.div(c,n);\n}\ninline\
    \ Series arctangent(const Series& f,usize n) {\n    if (!n) return {};\n    if\
    \ (f.coeff(0)!=0) throw std::invalid_argument(\"atan constant\");\n    return\
    \ f.pre(n).diff().div(Series{1}+f.mul(f,n-1),n-1).integral();\n}\ninline Series\
    \ arcsine(const Series& f,usize n) {\n    if (!n) return {};\n    if (f.coeff(0)!=0)\
    \ throw std::invalid_argument(\"asin constant\");\n    if (n==1) return {0};\n\
    \    auto root=(Series{1}-f.mul(f,n-1)).sqrt(n-1).value();\n    if (root[0]!=1)\
    \ root=-root;\n    return f.pre(n).diff().div(root,n-1).integral();\n}\n} // namespace\
    \ eez::daily::fps998\n#line 7 \"daily/fps/ImplicitSystem.hpp\"\n\nnamespace eez::daily::fps998\
    \ {\nusing SeriesVector=std::vector<Series>;\nusing JetVector=std::vector<SeriesJet>;\n\
    \nstruct SeriesJacobian {\n    SeriesVector values;\n    SeriesMatrix jacobian;\n\
    };\n\n// Differentiate only in y, treating x as a parameter. Rectangular systems\
    \ allowed.\ntemplate<class Func>\nSeriesJacobian series_jacobian(Func&& f,const\
    \ SeriesVector& y,usize n) {\n    JetVector vars;\n    for (usize i=0; i<y.size();\
    \ ++i) vars.push_back(SeriesJet::variable(y[i],n,i,y.size()));\n    const auto\
    \ x=SeriesJet::constant({0,1},n);\n    const auto result=f(x,std::as_const(vars));\n\
    \    SeriesJacobian out;\n    for (const auto& z:result) {\n        if (z.size()!=n\
    \ || (z.dim() && z.dim()!=y.size()))\n            throw std::invalid_argument(\"\
    Jacobian shape\");\n        out.values.push_back(z.value());\n        auto& row=out.jacobian.emplace_back();\n\
    \        for (usize j=0; j<y.size(); ++j) row.push_back(z.partial(j));\n    }\n\
    \    return out;\n}\n\n// Solve F(x,y)=0. At precision m the residual is divisible\
    \ by x^m,\n// so the linear solve needs only the next (at most m) coefficients.\n\
    template<class Func>\nSeriesVector implicit_system(Func&& f,const Series& initial,usize\
    \ n) {\n    const usize d=initial.size();\n    if (!d) throw std::invalid_argument(\"\
    empty implicit system\");\n    SeriesVector y(d,Series(n ? 1 : 0));\n    if (!n)\
    \ return y;\n    for (usize i=0; i<d; ++i) y[i][0]=initial[i];\n    for (usize\
    \ m=1;;) {\n        const usize len=std::min(m,n-m);\n        auto [res,jac]=series_jacobian(f,y,m+len);\n\
    \        if (res.size()!=d) throw std::invalid_argument(\"expected square implicit\
    \ system\");\n        for (const auto& v:res)\n            if (v[0]!=0) throw\
    \ std::invalid_argument(\"inconsistent initial value\");\n        if (!len) {\n\
    \            matrix_inv(jac,1);\n            break;\n        }\n        SeriesMatrix\
    \ rhs(d);\n        for (usize i=0; i<d; ++i) rhs[i].push_back(-(res[i]>>m));\n\
    \        const auto correction=matrix_solve(jac,rhs,len);\n        for (usize\
    \ i=0; i<d; ++i)\n            y[i].insert(y[i].end(),correction[i][0].begin(),correction[i][0].end());\n\
    \        m+=len;\n        if (m==n) break;\n    }\n    return y;\n}\n\ntemplate<class\
    \ Func>\nSeries implicit_series(Func&& f,mint y0,usize n) {\n    auto system=[&](const\
    \ SeriesJet& x,const JetVector& y){ return JetVector{f(x,y[0])}; };\n    return\
    \ implicit_system(system,{y0},n)[0];\n}\n\n// y'=A(x)y+b(x). Coefficient t+1 uses\
    \ only y[0..t]. Maintain one\n// semi-relaxed product for every nonzero entry\
    \ of A.\ninline SeriesVector linear_ode_system(const SeriesMatrix& a,const SeriesVector&\
    \ b,\n                                      const Series& initial,usize n) {\n\
    \    const usize d=initial.size();\n    if (!d || a.size()!=d || b.size()!=d)\n\
    \        throw std::invalid_argument(\"ODE system dimensions\");\n    if (n>ntt998::max_size/2)\
    \ throw std::length_error(\"ODE system precision\");\n    SeriesVector y(d,Series(n));\n\
    \    struct Edge { usize j; SemiRelaxedConvolution product; };\n    std::vector<std::vector<Edge>>\
    \ terms(d);\n    for (usize i=0; i<d; ++i) {\n        if (a[i].size()!=d) throw\
    \ std::invalid_argument(\"ODE matrix dimensions\");\n        if (!n) continue;\n\
    \        y[i][0]=initial[i];\n        for (usize j=0; j<d; ++j) {\n          \
    \  auto k=a[i][j].pre(std::min(n-1,a[i][j].size()));\n            k.trim();\n\
    \            if (!k.empty()) terms[i].push_back({j,SemiRelaxedConvolution(std::move(k))});\n\
    \        }\n    }\n    Series inv(n);\n    for (usize t=1; t<n; ++t) {\n     \
    \   inv[t]=t==1 ? mint(1) : -mint(ntt998::mod/t)*inv[ntt998::mod%t];\n       \
    \ for (usize i=0; i<d; ++i) {\n            mint v=b[i].coeff(t-1);\n         \
    \   for (auto& e:terms[i]) v+=e.product.push(y[e.j][t-1]);\n            y[i][t]=v*inv[t];\n\
    \        }\n    }\n    return y;\n}\n\n// y'=F(x,y). Linearize at the previous\
    \ approximation; the error squared\n// has order >=2m, so a linear initial-value\
    \ problem gives the next block.\ntemplate<class Func>\nSeriesVector ode_system(Func&&\
    \ f,const Series& initial,usize n) {\n    const usize d=initial.size();\n    if\
    \ (!d) throw std::invalid_argument(\"empty ODE system\");\n    SeriesVector y(d,Series(n\
    \ ? 1 : 0));\n    if (!n) return y;\n    for (usize i=0; i<d; ++i) y[i][0]=initial[i];\n\
    \    for (usize m=1; m<n;) {\n        const usize next=m+std::min(m,n-m);\n  \
    \      auto [b,a]=series_jacobian(f,y,next-1);\n        if (b.size()!=d) throw\
    \ std::invalid_argument(\"ODE output dimension\");\n        for (usize i=0; i<d;\
    \ ++i)\n            for (usize j=0; j<d; ++j) b[i]-=a[i][j].mul(y[j],next-1);\n\
    \        y=linear_ode_system(a,b,initial,next);\n        m=next;\n    }\n    return\
    \ y;\n}\n\ntemplate<class Func>\nSeries ode_auto(Func&& f,mint y0,usize n) {\n\
    \    return solve_ode([&](const Series& y,usize m) {\n        auto z=f(SeriesJet::constant({0,1},m),SeriesJet::variable(y,m));\n\
    \        return std::pair{z.value(),z.partial(0)};\n    },y0,n);\n}\n} // namespace\
    \ eez::daily::fps998\n#line 2 \"tests/daily_fps_system.cpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::daily::fps998;\nusing J=SeriesJet;\nusing\
    \ P=Series;\n\ntemplate<class F> void invalid(F f) {\n    try { f(); } catch (const\
    \ std::logic_error&) { return; }\n    assert(false);\n}\nstatic P product(const\
    \ P& a,const P& b,usize n) {\n    P r(n);\n    for (usize i=0; i<a.size() && i<n;\
    \ ++i)\n        for (usize j=0; j<b.size() && i+j<n; ++j) r[i+j]+=a[i]*b[j];\n\
    \    return r;\n}\nstatic void jets() {\n    constexpr usize n=101;\n    P a(n),b(n),c(n);\n\
    \    std::mt19937 rng(104399);\n    for (usize i=1; i<n; ++i) { a[i]=rng(); b[i]=rng();\
    \ c[i]=rng(); }\n    auto j=J::seed(a,{b,c});\n    auto g=(j.exp()+2*j.pow(3))/(1+j);\n\
    \    auto e=a.exp(n),den=(P{1}+a).inv(n),a2=product(a,a,n);\n    auto val=product(e+product(a,a2,n)*2,den,n);\n\
    \    auto slope=product(e+a2*6-val,den,n);\n    assert(g.value()==val);\n    assert(g.partial(0)==product(slope,b,n));\n\
    \    assert(g.partial(1)==product(slope,c,n));\n    assert(j.exp().log().partial(0)==b);\n\
    \    assert(j.pow(0).partial(1)==P(n));\n    assert((1/(1-j)).value()==(P{1}-a).inv(n));\n\
    \    auto [v,jac]=series_jacobian([](const J& x,const JetVector& y) {\n      \
    \  return JetVector{y[0]*y[1]+x,y[0].pow(2),x+3};\n    },{a,b},n);\n    assert(v[0]==product(a,b,n)+P({0,1}));\n\
    \    assert(jac[0][0]==b && jac[0][1]==a && jac[1][0]==a*2);\n    assert(jac[2][0]==P(n)\
    \ && jac[2][1]==P(n));\n    invalid([&]{ (void)(j+J::variable(a,n)); });\n   \
    \ invalid([&]{ (void)(j*J::constant(a,7)); });\n    invalid([&]{ (void)J::variable(a,3,1,1);\
    \ });\n}\nstatic void implicit() {\n    auto pair=[](const J& x,const JetVector&\
    \ y) {\n        return JetVector{y[1]-1-x*y[0]*y[1], y[0]-2-x*y[1].pow(2)};\n\
    \    };\n    auto cat=[](const J& x,const J& y){ return y-1-x*y*y; };\n    auto\
    \ rooted=[](const J& x,const J& y){ return y-x*y.exp(); };\n    for (usize n:{0,1,2,3,7,9,32,67,127,256,257})\
    \ {\n        auto s=implicit_system(pair,{2,1},n);\n        P a(n),b(n),c(n);\n\
    \        if (n) { a[0]=2;b[0]=c[0]=1; }\n        for (usize i=1; i<n; ++i)\n \
    \           for (usize j=0; j<i; ++j) {\n                a[i]+=b[j]*b[i-1-j];\n\
    \                b[i]+=a[j]*b[i-1-j];\n                c[i]+=c[j]*c[i-1-j];\n\
    \            }\n        assert(s[0]==a && s[1]==b);\n        assert(implicit_series(cat,1,n)==c);\n\
    \        auto tree=implicit_series(rooted,0,n);\n        mint fact=1;\n      \
    \  for (usize i=1; i<n; ++i) {\n            fact*=i;\n            assert(tree[i]*fact==mint(i).pow(i-1));\n\
    \        }\n    }\n    invalid([&]{ implicit_series(cat,0,1); });\n    invalid([&]{\
    \ implicit_series([](const J&,const J& y){return y*y;},0,5); });\n    invalid([&]{\
    \ implicit_system([](const J& x,const JetVector&){return JetVector{x};},{0,1},4);\
    \ });\n}\nstatic void ode() {\n    auto harmonic=[](const J&,const JetVector&\
    \ y){ return JetVector{y[1],-y[0]}; };\n    auto nonlinear=[](const J& x,const\
    \ JetVector& y) {\n        return JetVector{y[0]*y[1]+x,y[0].pow(2)+y[1].pow(2)+1};\n\
    \    };\n    for (usize n:{0,1,2,3,9,64,83,175}) {\n        auto z=ode_system(harmonic,{0,1},n);\n\
    \        auto [s,c]=sincos({0,1},n);\n        assert(z[0]==s && z[1]==c);\n  \
    \      auto y=ode_system(nonlinear,{2,1},n);\n        assert(ode_auto([](const\
    \ J&,const J& u){return u.exp();},0,n)==-P({1,-1}).log(n));\n        if (n) {\n\
    \            assert(y[0][0]==2 && y[1][0]==1);\n            assert(y[0].diff()==product(y[0],y[1],n-1)+P({0,1}).pre(n-1));\n\
    \            assert(y[1].diff()==product(y[0],y[0],n-1)+product(y[1],y[1],n-1)+P{1}.pre(n-1));\n\
    \        }\n    }\n    invalid([]{ linear_ode_system({},{{1}},{2},3); });\n}\n\
    int main() {\n    jets();\n    implicit();\n    ode();\n}\n"
  code: "#include \"../daily/fps/ImplicitSystem.hpp\"\n#include <cassert>\n#include\
    \ <random>\nusing namespace eez::daily::fps998;\nusing J=SeriesJet;\nusing P=Series;\n\
    \ntemplate<class F> void invalid(F f) {\n    try { f(); } catch (const std::logic_error&)\
    \ { return; }\n    assert(false);\n}\nstatic P product(const P& a,const P& b,usize\
    \ n) {\n    P r(n);\n    for (usize i=0; i<a.size() && i<n; ++i)\n        for\
    \ (usize j=0; j<b.size() && i+j<n; ++j) r[i+j]+=a[i]*b[j];\n    return r;\n}\n\
    static void jets() {\n    constexpr usize n=101;\n    P a(n),b(n),c(n);\n    std::mt19937\
    \ rng(104399);\n    for (usize i=1; i<n; ++i) { a[i]=rng(); b[i]=rng(); c[i]=rng();\
    \ }\n    auto j=J::seed(a,{b,c});\n    auto g=(j.exp()+2*j.pow(3))/(1+j);\n  \
    \  auto e=a.exp(n),den=(P{1}+a).inv(n),a2=product(a,a,n);\n    auto val=product(e+product(a,a2,n)*2,den,n);\n\
    \    auto slope=product(e+a2*6-val,den,n);\n    assert(g.value()==val);\n    assert(g.partial(0)==product(slope,b,n));\n\
    \    assert(g.partial(1)==product(slope,c,n));\n    assert(j.exp().log().partial(0)==b);\n\
    \    assert(j.pow(0).partial(1)==P(n));\n    assert((1/(1-j)).value()==(P{1}-a).inv(n));\n\
    \    auto [v,jac]=series_jacobian([](const J& x,const JetVector& y) {\n      \
    \  return JetVector{y[0]*y[1]+x,y[0].pow(2),x+3};\n    },{a,b},n);\n    assert(v[0]==product(a,b,n)+P({0,1}));\n\
    \    assert(jac[0][0]==b && jac[0][1]==a && jac[1][0]==a*2);\n    assert(jac[2][0]==P(n)\
    \ && jac[2][1]==P(n));\n    invalid([&]{ (void)(j+J::variable(a,n)); });\n   \
    \ invalid([&]{ (void)(j*J::constant(a,7)); });\n    invalid([&]{ (void)J::variable(a,3,1,1);\
    \ });\n}\nstatic void implicit() {\n    auto pair=[](const J& x,const JetVector&\
    \ y) {\n        return JetVector{y[1]-1-x*y[0]*y[1], y[0]-2-x*y[1].pow(2)};\n\
    \    };\n    auto cat=[](const J& x,const J& y){ return y-1-x*y*y; };\n    auto\
    \ rooted=[](const J& x,const J& y){ return y-x*y.exp(); };\n    for (usize n:{0,1,2,3,7,9,32,67,127,256,257})\
    \ {\n        auto s=implicit_system(pair,{2,1},n);\n        P a(n),b(n),c(n);\n\
    \        if (n) { a[0]=2;b[0]=c[0]=1; }\n        for (usize i=1; i<n; ++i)\n \
    \           for (usize j=0; j<i; ++j) {\n                a[i]+=b[j]*b[i-1-j];\n\
    \                b[i]+=a[j]*b[i-1-j];\n                c[i]+=c[j]*c[i-1-j];\n\
    \            }\n        assert(s[0]==a && s[1]==b);\n        assert(implicit_series(cat,1,n)==c);\n\
    \        auto tree=implicit_series(rooted,0,n);\n        mint fact=1;\n      \
    \  for (usize i=1; i<n; ++i) {\n            fact*=i;\n            assert(tree[i]*fact==mint(i).pow(i-1));\n\
    \        }\n    }\n    invalid([&]{ implicit_series(cat,0,1); });\n    invalid([&]{\
    \ implicit_series([](const J&,const J& y){return y*y;},0,5); });\n    invalid([&]{\
    \ implicit_system([](const J& x,const JetVector&){return JetVector{x};},{0,1},4);\
    \ });\n}\nstatic void ode() {\n    auto harmonic=[](const J&,const JetVector&\
    \ y){ return JetVector{y[1],-y[0]}; };\n    auto nonlinear=[](const J& x,const\
    \ JetVector& y) {\n        return JetVector{y[0]*y[1]+x,y[0].pow(2)+y[1].pow(2)+1};\n\
    \    };\n    for (usize n:{0,1,2,3,9,64,83,175}) {\n        auto z=ode_system(harmonic,{0,1},n);\n\
    \        auto [s,c]=sincos({0,1},n);\n        assert(z[0]==s && z[1]==c);\n  \
    \      auto y=ode_system(nonlinear,{2,1},n);\n        assert(ode_auto([](const\
    \ J&,const J& u){return u.exp();},0,n)==-P({1,-1}).log(n));\n        if (n) {\n\
    \            assert(y[0][0]==2 && y[1][0]==1);\n            assert(y[0].diff()==product(y[0],y[1],n-1)+P({0,1}).pre(n-1));\n\
    \            assert(y[1].diff()==product(y[0],y[0],n-1)+product(y[1],y[1],n-1)+P{1}.pre(n-1));\n\
    \        }\n    }\n    invalid([]{ linear_ode_system({},{{1}},{2},3); });\n}\n\
    int main() {\n    jets();\n    implicit();\n    ode();\n}\n"
  dependsOn:
  - daily/fps/ImplicitSystem.hpp
  - daily/fps/SeriesJet.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/fps/MatrixSeries.hpp
  - daily/fps/OnlineSeries.hpp
  - daily/convolution/RelaxedConvolution.hpp
  - daily/fps/DifferentialSeries.hpp
  isVerificationFile: false
  path: tests/daily_fps_system.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fps_system.cpp
layout: document
redirect_from:
- /library/tests/daily_fps_system.cpp
- /library/tests/daily_fps_system.cpp.html
title: tests/daily_fps_system.cpp
---
