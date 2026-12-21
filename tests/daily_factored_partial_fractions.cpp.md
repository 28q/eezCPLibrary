---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/FPS.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5FAE\u7A4D\u5206\u30FB\u5DE8\u5927\u6307\u6570\u30FB\u591A\u9805\u5F0F\u9664\
      \u7B97"
  - icon: ':warning:'
    path: daily/fps/FactoredPartialFractions.hpp
    title: "\u591A\u9805\u5F0F\u3079\u304D\u306E\u90E8\u5206\u5206\u6570\u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/fps/PolynomialTools.hpp
    title: "\u591A\u9805\u5F0F\u306E Half-GCD\u30FB\u5408\u540C\u5F0F\u3068 CRT\u30FB\
      \u5270\u4F59\u74B0\u306E\u51AA\u30FB\u6709\u7406\u6BCD\u95A2\u6570\u306E\u9023\
      \u7D9A\u9805\u3068\u7D2F\u4E57\u548C"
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
  bundledCode: "#line 2 \"daily/fps/FactoredPartialFractions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FactoredPartialFractions.hpp.html\n\
    #line 2 \"daily/fps/PolynomialTools.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialTools.hpp.html\n\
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
    \ }\n} // namespace eez::daily\n#line 4 \"daily/fps/PolynomialTools.hpp\"\n\n\
    namespace eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\n\n\
    struct PolynomialBezout { Series gcd,x,y; };\n\nnamespace euclid_detail {\nstruct\
    \ Matrix {\n    Series a{1},b{},c{},d{1};\n\n    // Left multiplication by the\
    \ Euclidean step [0 1; 1 -q].\n    void step(const Series& q) {\n        a-=q*c;\n\
    \        b-=q*d;\n        a.trim();\n        b.trim();\n        a.swap(c);\n \
    \       b.swap(d);\n    }\n    void apply(Series& f,Series& g) const {\n     \
    \   auto u=a*f+b*g,v=c*f+d*g;\n        u.trim();\n        v.trim();\n        f=std::move(u);\n\
    \        g=std::move(v);\n    }\n    Matrix operator*(const Matrix& r) const {\n\
    \        Matrix m{a*r.a+b*r.c,a*r.b+b*r.d,c*r.a+d*r.c,c*r.b+d*r.d};\n        m.a.trim();\n\
    \        m.b.trim();\n        m.c.trim();\n        m.d.trim();\n        return\
    \ m;\n    }\n};\n\n// Preconditions: deg f > deg g. Stop at the first pair with\
    \ deg g < k,\n// where k=ceil(deg(f_initial)/2). Only high coefficients determine\
    \ the\n// early quotients, so recurse on truncated polynomials and lift the matrix.\n\
    inline Matrix half(Series f,Series g) {\n    const usize k=f.size()/2;\n    if\
    \ (g.size()<=k) return {};\n    if (f.size()<=64) {\n        Matrix m;\n     \
    \   while (g.size()>k) {\n            auto [q,r]=f.divmod(g);\n            m.step(q);\n\
    \            f=std::move(g);\n            g=std::move(r);\n        }\n       \
    \ return m;\n    }\n    auto m=half(f>>k,g>>k);\n    m.apply(f,g);\n    if (g.size()<=k)\
    \ return m;\n    auto [q,r]=f.divmod(g);\n    m.step(q);\n    if (r.size()<=k)\
    \ return m;\n    // The shifted degree of g is twice the remaining degree drop.\n\
    \    const usize shift=2*k-(g.size()-1);\n    return half(g>>shift,r>>shift)*m;\n\
    }\n\ntemplate<bool extended>\nPolynomialBezout run(Series a,Series b) {\n    a.trim();\n\
    \    b.trim();\n    Matrix m;\n    while (!b.empty()) {\n        if (a.size()>64\
    \ && a.size()>b.size() && b.size()>a.size()/2) {\n            auto h=half(a,b);\n\
    \            h.apply(a,b);\n            if constexpr (extended) m=h*m;\n     \
    \       if (b.empty()) break;\n        }\n        auto [q,r]=a.divmod(b);\n  \
    \      if constexpr (extended) m.step(q);\n        a=std::move(b);\n        b=std::move(r);\n\
    \    }\n    if (a.empty()) return {};\n    const mint s=a.back().inv();\n    a*=s;\n\
    \    if constexpr (extended) return {std::move(a),m.a*s,m.b*s};\n    return {std::move(a),{},{}};\n\
    }\n} // namespace euclid_detail\n\ninline PolynomialBezout extgcd(Series a,Series\
    \ b) {\n    return euclid_detail::run<true>(std::move(a),std::move(b));\n}\ninline\
    \ Series gcd(Series a,Series b) {\n    return euclid_detail::run<false>(std::move(a),std::move(b)).gcd;\n\
    }\ninline std::optional<Series> inv_mod(Series a,Series m) {\n    m.trim();\n\
    \    if (m.empty()) throw std::invalid_argument(\"zero polynomial modulus\");\n\
    \    if (m.size()==1) return Series{};\n    auto r=extgcd(std::move(a),m);\n \
    \   if (r.gcd.size()!=1) return std::nullopt;\n    return r.x%m;\n}\nstruct PolynomialCongruence\
    \ { Series residue,modulus; };\n\n// All solutions of a*x = b mod m, represented\
    \ modulo the monic m/gcd(a,m).\ninline std::optional<PolynomialCongruence> solve_congruence(Series\
    \ a,Series b,Series m) {\n    m.trim();\n    if (m.empty()) throw std::invalid_argument(\"\
    zero polynomial modulus\");\n    const mint scale=m.back().inv();\n    auto [g,u,v]=extgcd(std::move(a),m);\n\
    \    auto [rhs,r]=b.divmod(g);\n    if (!r.empty()) return std::nullopt;\n   \
    \ auto mod=m.divmod(g).first*scale;\n    return PolynomialCongruence{(rhs*u)%mod,std::move(mod)};\n\
    }\n\ninline std::optional<PolynomialCongruence>\npolynomial_crt(std::span<const\
    \ PolynomialCongruence> equations) {\n    if (equations.empty()) return PolynomialCongruence{{},{1}};\n\
    \    if (equations.size()==1) {\n        auto [r,m]=equations[0];\n        m.trim();\n\
    \        if (m.empty()) throw std::invalid_argument(\"zero polynomial modulus\"\
    );\n        m/=m.back();\n        return PolynomialCongruence{r%m,std::move(m)};\n\
    \    }\n    const auto mid=equations.size()/2;\n    auto a=polynomial_crt(equations.first(mid));\n\
    \    auto b=polynomial_crt(equations.subspan(mid));\n    if (!a || !b) return\
    \ std::nullopt;\n    auto t=solve_congruence(a->modulus,b->residue-a->residue,std::move(b->modulus));\n\
    \    if (!t) return std::nullopt;\n    // deg(t.residue)<deg(t.modulus), so the\
    \ result is already reduced.\n    return PolynomialCongruence{a->residue+a->modulus*t->residue,a->modulus*t->modulus};\n\
    }\n\ninline Series pow_mod(Series a,std::uint64_t k,Series m) {\n    m.trim();\n\
    \    if (m.empty()) throw std::invalid_argument(\"zero polynomial modulus\");\n\
    \    if (m.size()==1) return {};\n    if (!k) return {1};\n    const usize d=m.size()-1;\n\
    \    if (a.size()>d) a=a%m;\n    const auto rec=m.rev().inv(d);\n    // Products\
    \ of reduced inputs have degree <2d. Reuse the reversed inverse.\n    auto reduce=[&](Series\
    \ f) {\n        if (f.size()>d) {\n            auto q=f.rev().mul(rec,f.size()-d).rev();\n\
    \            f-=q*m;\n            f.resize(d);\n        }\n        f.trim();\n\
    \        return f;\n    };\n    Series r{1};\n    for (; k; k>>=1) {\n       \
    \ if (k&1) r=reduce(r*a);\n        if (k>1) a=reduce(a*a);\n    }\n    return\
    \ r;\n}\n\n// A single recurrence jump gives a linear combination of d consecutive\n\
    // coefficients. Sliding this functional over the initial prefix gives the window.\n\
    inline Series rational_window(Series p,Series q,std::uint64_t start,usize count)\
    \ {\n    if (q.coeff(0)==0) throw std::invalid_argument(\"denominator constant\"\
    );\n    if (!count) return {};\n    if (count>ntt998::max_size/2) throw std::length_error(\"\
    window length\");\n    q.trim();\n    p.trim();\n    Series ans(count);\n    if\
    \ (p.size()>=q.size()) {\n        auto [poly,rem]=p.divmod(q);\n        if (start<poly.size())\n\
    \            std::copy_n(poly.begin()+start,std::min(count,poly.size()-usize(start)),ans.begin());\n\
    \        p=std::move(rem);\n    }\n    if (p.empty()) return ans;\n    const usize\
    \ d=q.size()-1;\n    if (d>ntt998::max_size/2-count+1) throw std::length_error(\"\
    window order\");\n    Series shift=pow_mod({0,1},start,q.rev());\n    if (shift.empty())\
    \ return ans;\n    auto t=p.div(q,count+shift.size()-1)*shift.rev();\n    for\
    \ (usize i=0; i<count; ++i) ans[i]+=t[i+shift.size()-1];\n    return ans;\n}\n\
    \n// Sum P_i/Q_i by a balanced tree. No cancellation is performed.\nusing Fraction=std::pair<Series,Series>;\n\
    inline Fraction sum_rational(std::span<const Fraction> a) {\n    if (a.empty())\
    \ return {{},{1}};\n    if (a.size()==1) {\n        if (std::all_of(a[0].second.begin(),a[0].second.end(),[](mint\
    \ x){return x==0;}))\n            throw std::invalid_argument(\"zero rational\
    \ denominator\");\n        return a[0];\n    }\n    auto [p,q]=sum_rational(a.first(a.size()/2));\n\
    \    auto [r,s]=sum_rational(a.subspan(a.size()/2));\n    return {p*s+r*q,q*s};\n\
    }\n\n// [x^k] sum_i 1/(1-a_i*x) = sum_i a_i^k, including k=0.\ninline Series power_sums(std::span<const\
    \ mint> a,usize degree) {\n    if (degree>=ntt998::max_size/2) throw std::length_error(\"\
    power sum degree\");\n    if (a.empty()) return Series(degree+1);\n    auto product=[&](auto&\
    \ self,std::span<const mint> v)->Series {\n        if (v.size()==1) return {1,-v[0]};\n\
    \        auto h=v.size()/2;\n        auto p=self(self,v.first(h))*self(self,v.subspan(h));\n\
    \        if (p.size()>degree+1) p.resize(degree+1);\n        return p;\n    };\n\
    \    auto f=product(product,a);\n    Series r=-(f.log(degree+1).diff()<<1);\n\
    \    r[0]=mint(a.size());\n    return r;\n}\n} // namespace eez::daily::fps998\n\
    #line 5 \"daily/fps/FactoredPartialFractions.hpp\"\n\nnamespace eez::daily::fps998\
    \ {\n\n// P / product_i B_i^e_i = polynomial + sum_i sum_{j=1}^{e_i} numerators[i][j-1]/B_i^j.\n\
    // B_i may be nonmonic or nonsquarefree; distinct B_i must be pairwise coprime.\n\
    class FactoredPartialFractionPlan {\npublic:\n    struct Factor { Series base;\
    \ usize order; };\n    struct Expansion { Series polynomial; std::vector<std::vector<Series>>\
    \ numerators; };\n    static constexpr usize max_degree = ntt998::max_size / 4\
    \ - 1;\n\nprivate:\n    struct Leaf {\n        usize order, degree;\n        std::vector<Series>\
    \ powers; // powers[b] = B^(2^b)\n        Series outside_inverse;\n    };\n  \
    \  std::vector<Leaf> leaves_;\n    std::vector<Series> products_{Series{},Series{1}};\n\
    \n    static Series rem(const Series& f,const Series& q) {\n        return f.size()<q.size()\
    \ ? f : f%q;\n    }\n    void build(usize v,usize l,usize r) {\n        if (r-l==1)\
    \ {\n            const auto& a=leaves_[l];\n            Series q{1};\n       \
    \     for (usize k=a.order;k;k&=k-1) q*=a.powers[std::countr_zero(k)];\n     \
    \       products_[v]=std::move(q);\n            return;\n        }\n        const\
    \ usize m=l+(r-l)/2;\n        build(2*v,l,m); build(2*v+1,m,r);\n        products_[v]=products_[2*v]*products_[2*v+1];\n\
    \    }\n    void cofactors(usize v,usize l,usize r,const Series& outside) {\n\
    \        if (r-l==1) {\n            auto inv=inv_mod(outside,products_[v]);\n\
    \            if (!inv) throw std::invalid_argument(\"partial fraction bases not\
    \ coprime\");\n            leaves_[l].outside_inverse=std::move(*inv);\n     \
    \       return;\n        }\n        const usize m=l+(r-l)/2;\n        for (usize\
    \ bit=0;bit<2;++bit) {\n            const usize u=2*v+bit;\n            const\
    \ auto& q=products_[u];\n            const auto t=rem(rem(outside,q)*rem(products_[u^1],q),q);\n\
    \            cofactors(u,bit?m:l,bit?r:m,t);\n        }\n    }\n    // f mod B^len,\
    \ coefficient of B^t goes to the pole order (order-t).\n    static void digits(const\
    \ Leaf& a,Series f,usize lo,usize len,std::vector<Series>& out) {\n        if\
    \ (f.empty()) return;\n        if (len==1 || f.size()<=a.degree) { out[a.order-1-lo]=std::move(f);\
    \ return; }\n        const usize h=std::bit_floor(len-1);\n        const auto&\
    \ q=a.powers[std::countr_zero(h)];\n        if (f.size()<q.size()) { digits(a,std::move(f),lo,h,out);\
    \ return; }\n        auto [high,low]=f.divmod(q);\n        digits(a,std::move(low),lo,h,out);\n\
    \        digits(a,std::move(high),lo+h,len-h,out);\n    }\n    void split(usize\
    \ v,usize l,usize r,const Series& f,Expansion& out) const {\n        if (r-l==1)\
    \ {\n            const auto& a=leaves_[l];\n            out.numerators[l].resize(a.order);\n\
    \            digits(a,rem(f*a.outside_inverse,products_[v]),0,a.order,out.numerators[l]);\n\
    \            return;\n        }\n        const usize m=l+(r-l)/2;\n        split(2*v,l,m,rem(f,products_[2*v]),out);\n\
    \        split(2*v+1,m,r,rem(f,products_[2*v+1]),out);\n    }\n\npublic:\n   \
    \ explicit FactoredPartialFractionPlan(std::span<const Factor> factors) {\n  \
    \      if (factors.size()>max_degree) throw std::length_error(\"partial fraction\
    \ factor count\");\n        usize total=0;\n        for (const auto& b:factors)\
    \ {\n            Series q=b.base;\n            q.trim();\n            if (q.size()<2\
    \ || !b.order) throw std::invalid_argument(\"invalid polynomial power\");\n  \
    \          const usize d=q.size()-1;\n            if (b.order>(max_degree-total)/d)\
    \ throw std::length_error(\"partial fraction degree\");\n            total+=d*b.order;\n\
    \            Leaf a{b.order,d,{std::move(q)},{}};\n            for (usize k=1;k<=b.order/2;k*=2)\
    \ {\n                auto t=a.powers.back()*a.powers.back();\n               \
    \ a.powers.push_back(std::move(t));\n            }\n            leaves_.push_back(std::move(a));\n\
    \        }\n        if (leaves_.empty()) return;\n        products_.resize(4*leaves_.size());\n\
    \        build(1,0,leaves_.size());\n        cofactors(1,0,leaves_.size(),Series{1});\n\
    \    }\n    const Series& denominator() const { return products_[1]; }\n    Expansion\
    \ decompose(Series p) const {\n        p.trim();\n        if (p.size()>max_degree+1)\
    \ throw std::length_error(\"partial fraction numerator degree\");\n        if\
    \ (leaves_.empty()) return {std::move(p),{}};\n        auto [poly,f]=p.divmod(denominator());\n\
    \        Expansion out{std::move(poly),std::vector<std::vector<Series>>(leaves_.size())};\n\
    \        split(1,0,leaves_.size(),f,out);\n        return out;\n    }\n};\n\n\
    } // namespace eez::daily::fps998\n#line 2 \"tests/daily_factored_partial_fractions.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <limits>\n#include <random>\n\
    \nusing namespace eez::daily::fps998;\nusing Plan=FactoredPartialFractionPlan;\n\
    \n// Oracle uses only direct coefficient multiplication and addition, never CRT\
    \ or division.\nstatic Series slow(const Series& a,const Series& b) {\n    if\
    \ (a.empty() || b.empty()) return {};\n    Series c(a.size()+b.size()-1);\n  \
    \  for (usize i=0;i<a.size();++i) for (usize j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n\
    \    c.trim();return c;\n}\nstatic Series power(Series a,usize k) {\n    Series\
    \ ans{1};while(k--) ans=slow(ans,a);return ans;\n}\ntemplate<class E,class Fn>\
    \ static void throws(Fn fn) {\n    try { fn(); } catch(const E&) {return;} assert(false);\n\
    }\nstatic void small() {\n    std::mt19937 rng(123875);\n    for (int rep=0;rep<420;++rep)\
    \ {\n        usize k=1+rng()%5;\n        std::vector<Plan::Factor> factors;\n\
    \        std::vector<Series> bases;\n        unsigned root=0;\n        for (usize\
    \ i=0;i<k;++i) {\n            Series b{1+rng()%17};\n            for (usize j=0,d=1+rng()%3;j<d;++j)\
    \ b=slow(b,Series{-mint(root+i),1});\n            root+=4;\n            // Factors\
    \ are pairwise coprime, but may have repeated roots themselves.\n            bases.push_back(b);\
    \ if (rep%2) b.resize(b.size()+2);\n            factors.push_back({b,1+rng()%5});\n\
    \        }\n        Plan plan(factors); Series den{1};\n        for (usize i=0;i<k;++i)\
    \ den=slow(den,power(bases[i],factors[i].order));\n        assert(plan.denominator()==den);\n\
    \        for (int take=0;take<3;++take) {\n            Series whole;\n       \
    \     for (usize j=0,n=rng()%6;j<n;++j) whole.push_back(rng()%11);\n         \
    \   whole.trim();\n            auto p=slow(whole,den);\n            std::vector<std::vector<Series>>\
    \ expect(k);\n            for (usize i=0;i<k;++i) {\n                Series co{1};\n\
    \                for (usize v=0;v<k;++v) if (v!=i) co=slow(co,power(bases[v],factors[v].order));\n\
    \                expect[i].resize(factors[i].order);\n                for (usize\
    \ j=factors[i].order;j>0;--j) {\n                    Series a(bases[i].size()-1);\n\
    \                    if (take) for (auto& x:a) x=mint(int(rng()%11)-5);\n    \
    \                a.trim(); expect[i][j-1]=a;\n                    p+=slow(a,co);\n\
    \                    co=slow(co,bases[i]);\n                }\n            }\n\
    \            p.resize(p.size()+2);\n            auto z=plan.decompose(p);\n  \
    \          assert(z.polynomial==whole && z.numerators==expect);\n        }\n \
    \   }\n}\nint main() {\n    small();\n    std::vector<Plan::Factor> fs;\n    Plan\
    \ id(fs); assert(id.denominator()==Series{1});\n    assert(id.decompose({3,0}).polynomial==Series{3}\
    \ && id.decompose({}).numerators.empty());\n    for (auto f:std::vector<Plan::Factor>{{{},1},{{8,0},2},{{1,2},0}})\
    \ {\n        fs={f};throws<std::invalid_argument>([&]{Plan x(fs);});\n    }\n\
    \    fs={{{1,1},2},{{1,2,1},3}};throws<std::invalid_argument>([&]{Plan x(fs);});\n\
    \    fs={{{0,1},std::numeric_limits<usize>::max()}};throws<std::length_error>([&]{Plan\
    \ x(fs);});\n    fs={{{1,0,1},3},{{0,1},2}};  // from the guide; bases need not\
    \ be linear\n    auto z=Plan(fs).decompose({0,0,1});\n    assert(z.numerators[0][2]==Series{1}\
    \ && z.numerators[1][0].empty());\n    // 1 / product (x-i): residue 1/(i! (-1)^(n-1-i)\
    \ (n-1-i)!).\n    constexpr usize n=4096;\n    fs.clear(); std::vector<mint> fact(n,1);\n\
    \    for (usize i=0;i<n;++i) {fs.push_back({{-mint(i),1},1}); if(i)fact[i]=fact[i-1]*i;}\n\
    \    auto a=Plan(fs).decompose({1});\n    for (usize i=0;i<n;++i) {\n        mint\
    \ sign=(n-1-i)%2 ? -1 : 1;\n        assert(a.numerators[i][0].size()==1);\n  \
    \      assert(a.numerators[i][0][0]*fact[i]*fact[n-1-i]==sign);\n    }\n    std::cout<<\"\
    1260 literal partial fractions; 4096 simple residues; empty/noncoprime/order guards\
    \ OK\\n\";\n}\n"
  code: "#include \"../daily/fps/FactoredPartialFractions.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily::fps998;\n\
    using Plan=FactoredPartialFractionPlan;\n\n// Oracle uses only direct coefficient\
    \ multiplication and addition, never CRT or division.\nstatic Series slow(const\
    \ Series& a,const Series& b) {\n    if (a.empty() || b.empty()) return {};\n \
    \   Series c(a.size()+b.size()-1);\n    for (usize i=0;i<a.size();++i) for (usize\
    \ j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n    c.trim();return c;\n}\nstatic Series\
    \ power(Series a,usize k) {\n    Series ans{1};while(k--) ans=slow(ans,a);return\
    \ ans;\n}\ntemplate<class E,class Fn> static void throws(Fn fn) {\n    try { fn();\
    \ } catch(const E&) {return;} assert(false);\n}\nstatic void small() {\n    std::mt19937\
    \ rng(123875);\n    for (int rep=0;rep<420;++rep) {\n        usize k=1+rng()%5;\n\
    \        std::vector<Plan::Factor> factors;\n        std::vector<Series> bases;\n\
    \        unsigned root=0;\n        for (usize i=0;i<k;++i) {\n            Series\
    \ b{1+rng()%17};\n            for (usize j=0,d=1+rng()%3;j<d;++j) b=slow(b,Series{-mint(root+i),1});\n\
    \            root+=4;\n            // Factors are pairwise coprime, but may have\
    \ repeated roots themselves.\n            bases.push_back(b); if (rep%2) b.resize(b.size()+2);\n\
    \            factors.push_back({b,1+rng()%5});\n        }\n        Plan plan(factors);\
    \ Series den{1};\n        for (usize i=0;i<k;++i) den=slow(den,power(bases[i],factors[i].order));\n\
    \        assert(plan.denominator()==den);\n        for (int take=0;take<3;++take)\
    \ {\n            Series whole;\n            for (usize j=0,n=rng()%6;j<n;++j)\
    \ whole.push_back(rng()%11);\n            whole.trim();\n            auto p=slow(whole,den);\n\
    \            std::vector<std::vector<Series>> expect(k);\n            for (usize\
    \ i=0;i<k;++i) {\n                Series co{1};\n                for (usize v=0;v<k;++v)\
    \ if (v!=i) co=slow(co,power(bases[v],factors[v].order));\n                expect[i].resize(factors[i].order);\n\
    \                for (usize j=factors[i].order;j>0;--j) {\n                  \
    \  Series a(bases[i].size()-1);\n                    if (take) for (auto& x:a)\
    \ x=mint(int(rng()%11)-5);\n                    a.trim(); expect[i][j-1]=a;\n\
    \                    p+=slow(a,co);\n                    co=slow(co,bases[i]);\n\
    \                }\n            }\n            p.resize(p.size()+2);\n       \
    \     auto z=plan.decompose(p);\n            assert(z.polynomial==whole && z.numerators==expect);\n\
    \        }\n    }\n}\nint main() {\n    small();\n    std::vector<Plan::Factor>\
    \ fs;\n    Plan id(fs); assert(id.denominator()==Series{1});\n    assert(id.decompose({3,0}).polynomial==Series{3}\
    \ && id.decompose({}).numerators.empty());\n    for (auto f:std::vector<Plan::Factor>{{{},1},{{8,0},2},{{1,2},0}})\
    \ {\n        fs={f};throws<std::invalid_argument>([&]{Plan x(fs);});\n    }\n\
    \    fs={{{1,1},2},{{1,2,1},3}};throws<std::invalid_argument>([&]{Plan x(fs);});\n\
    \    fs={{{0,1},std::numeric_limits<usize>::max()}};throws<std::length_error>([&]{Plan\
    \ x(fs);});\n    fs={{{1,0,1},3},{{0,1},2}};  // from the guide; bases need not\
    \ be linear\n    auto z=Plan(fs).decompose({0,0,1});\n    assert(z.numerators[0][2]==Series{1}\
    \ && z.numerators[1][0].empty());\n    // 1 / product (x-i): residue 1/(i! (-1)^(n-1-i)\
    \ (n-1-i)!).\n    constexpr usize n=4096;\n    fs.clear(); std::vector<mint> fact(n,1);\n\
    \    for (usize i=0;i<n;++i) {fs.push_back({{-mint(i),1},1}); if(i)fact[i]=fact[i-1]*i;}\n\
    \    auto a=Plan(fs).decompose({1});\n    for (usize i=0;i<n;++i) {\n        mint\
    \ sign=(n-1-i)%2 ? -1 : 1;\n        assert(a.numerators[i][0].size()==1);\n  \
    \      assert(a.numerators[i][0][0]*fact[i]*fact[n-1-i]==sign);\n    }\n    std::cout<<\"\
    1260 literal partial fractions; 4096 simple residues; empty/noncoprime/order guards\
    \ OK\\n\";\n}\n"
  dependsOn:
  - daily/fps/FactoredPartialFractions.hpp
  - daily/fps/PolynomialTools.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  isVerificationFile: false
  path: tests/daily_factored_partial_fractions.cpp
  requiredBy: []
  timestamp: '2026-12-21 21:15:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_factored_partial_fractions.cpp
layout: document
redirect_from:
- /library/tests/daily_factored_partial_fractions.cpp
- /library/tests/daily_factored_partial_fractions.cpp.html
title: tests/daily_factored_partial_fractions.cpp
---
