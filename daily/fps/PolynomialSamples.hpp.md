---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/ConsecutiveSampleShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\uFF08\u8A55\
      \u4FA1\u5024\uFF09\u306E\u5E73\u884C\u79FB\u52D5"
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
  - icon: ':heavy_check_mark:'
    path: daily/fps/GeometricPolynomial.hpp
    title: "\u7B49\u6BD4\u6570\u5217\u4E0A\u306E\u591A\u70B9\u8A55\u4FA1\u3068\u591A\
      \u9805\u5F0F\u88DC\u9593"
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
  - icon: ':warning:'
    path: daily/math/BatchInverse.hpp
    title: "\u9006\u5143\u306E\u4E00\u62EC\u8A08\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':warning:'
    path: daily/math/LagrangeInterpolation.hpp
    title: "\u30E9\u30B0\u30E9\u30F3\u30B8\u30E5\u88DC\u9593\u30FB\u9023\u7D9A\u70B9\
      \u4E0A\u306E\u591A\u9805\u5F0F\u8A55\u4FA1"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_fps_steps.cpp
    title: tests/daily_fps_steps.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/PolynomialSamples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialSamples.hpp
  bundledCode: "#line 2 \"daily/fps/PolynomialSamples.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialSamples.hpp.html\n\
    #line 2 \"daily/fps/ConsecutiveSampleShift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Given\
    \ f(0),...,f(n-1) for deg f<n over a field, find f(c),...,f(c+m-1).\ntemplate<class\
    \ T,class Convolution,class Inverse>\nstd::vector<T> consecutive_sample_shift(std::span<const\
    \ T> y,const T& c,std::size_t m,\n    const T& zero,const T& one,Convolution conv,Inverse\
    \ inv) {\n    const auto n=y.size();\n    if(!m||!n)return std::vector<T>(m,zero);\n\
    \    if(n==1)return std::vector<T>(m,y[0]);\n    if(n>std::numeric_limits<std::size_t>::max()-m)\n\
    \        throw std::length_error(\"sample-shift length overflows\");\n    T factorial=one,idx=one;\n\
    \    for(std::size_t i=1;i<n;++i){\n        factorial=factorial*idx;\n       \
    \ idx=idx+one;\n    }\n    if(factorial==zero)throw std::invalid_argument(\"sample\
    \ points must be distinct\");\n    std::vector<T> invfact(n,one);\n    invfact.back()=inv(factorial);\n\
    \    idx=idx-one;\n    const T start=c-idx;\n    for(std::size_t i=n-1;i>0;--i){invfact[i-1]=invfact[i]*idx;idx=idx-one;}\n\
    \    std::vector<T> weights(n,zero);\n    for(std::size_t i=0;i<n;++i){\n    \
    \    const auto j=n-1-i;\n        weights[i]=y[i]*invfact[i]*invfact[j];\n   \
    \     if(j&1)weights[i]=zero-weights[i];\n    }\n    const auto width=n+m-1;\n\
    \    std::vector<T> terms(width,zero),reciprocal(width,zero);\n    T product=one,t=start;\n\
    \    for(std::size_t i=0;i<width;++i){\n        terms[i]=t;reciprocal[i]=product;\n\
    \        if(!(t==zero))product=product*t;\n        t=t+one;\n    }\n    product=inv(product);\n\
    \    for(std::size_t i=width;i-- >0;){\n        if(terms[i]==zero)reciprocal[i]=zero;\n\
    \        else {\n            reciprocal[i]=reciprocal[i]*product;\n          \
    \  product=product*terms[i];\n        }\n    }\n    auto sum=conv(weights,reciprocal);\n\
    \    std::vector<T> values(m,zero);\n    product=one;\n    std::size_t zeros=0,zero_position=0;\n\
    \    const auto enter=[&](std::size_t i){\n        if(terms[i]==zero){++zeros;zero_position=i;}\n\
    \        else product=product*terms[i];\n    };\n    for(std::size_t i=0;i<n;++i)enter(i);\n\
    \    for(std::size_t j=0;j<m;++j){\n        const auto i=n-1+j;\n        if(zeros)values[j]=y[i-zero_position];\n\
    \        else if(i<sum.size())values[j]=sum[i]*product;\n        if(j+1<m){\n\
    \            if(terms[j]==zero)--zeros;\n            else product=product*reciprocal[j];\n\
    \            enter(i+1);\n        }\n    }\n    return values;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/fps/CountingSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/CountingSeries.hpp.html\n\
    #line 2 \"daily/fps/FPS.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FPS.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    }\n} // namespace eez::daily::fps998\n#line 2 \"daily/fps/GeometricPolynomial.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/GeometricPolynomial.hpp.html\n\
    #line 9 \"daily/fps/GeometricPolynomial.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ geometric_polynomial_detail {\nusing Size = std::size_t;\n\ntemplate<class T,\
    \ class Inverse>\nT unit(const T& x, Inverse& inverse) {\n    const auto r = inverse(x);\n\
    \    if (!r) throw std::invalid_argument(\"geometric polynomial needs an invertible\
    \ coefficient\");\n    return *r;\n}\n\ninline Size sum_minus_one(Size a, Size\
    \ b) {\n    if (a > std::numeric_limits<Size>::max() - (b - 1))\n        throw\
    \ std::length_error(\"geometric polynomial convolution is too large\");\n    return\
    \ a + (b - 1);\n}\n\ntemplate<class T, class Convolve>\nstd::vector<T> checked_convolution(std::span<const\
    \ T> a, std::span<const T> b,\n                                   Convolve& convolve)\
    \ {\n    const Size size = sum_minus_one(a.size(), b.size());\n    std::vector<T>\
    \ result = convolve(a, b);\n    if (result.size() != size) throw std::invalid_argument(\"\
    wrong geometric convolution length\");\n    return result;\n}\n\ntemplate<class\
    \ T>\nT horner(std::span<const T> f, const T& x, T zero) {\n    for (Size i =\
    \ f.size(); i-- > 0;) zero = zero * x + f[i];\n    return zero;\n}\n\n// T(i+j)\
    \ - T(i) - T(j) = ij, with T(i)=i(i-1)/2.\ntemplate<class T, class Convolve>\n\
    std::vector<T> chirp(std::span<const T> f, const T& a, const T& r, const T& inv_r,\n\
    \                     Size count, const T& zero, const T& one, Convolve& convolve)\
    \ {\n    const Size n = f.size();\n    const Size len = sum_minus_one(n, count);\n\
    \    (void)sum_minus_one(n, len);\n    std::vector<T> x(n, zero), y(len, zero);\n\
    \    T p = one, step = a;\n    for (Size i = 0; i < n; ++i) {\n        x[n - 1\
    \ - i] = f[i] * p;\n        p = p * step;\n        step = step * inv_r;\n    }\n\
    \    p = step = one;\n    for (Size i = 0; i < len; ++i) {\n        y[i] = p;\n\
    \        p = p * step;\n        step = step * r;\n    }\n    const auto c = checked_convolution<T>(x,\
    \ y, convolve);\n    std::vector<T> out(count, zero);\n    p = step = one;\n \
    \   for (Size j = 0; j < count; ++j) {\n        out[j] = c[n - 1 + j] * p;\n \
    \       p = p * step;\n        step = step * inv_r;\n    }\n    return out;\n\
    }\n} // namespace geometric_polynomial_detail\n\ntemplate<class T, class Convolve,\
    \ class Inverse>\nstd::vector<T> geometric_evaluate(std::span<const T> f, const\
    \ T& a, const T& r,\n                                  std::size_t count, const\
    \ T& zero, const T& one,\n                                  Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    if\
    \ (!count) return {};\n    if (f.empty()) return std::vector<T>(count, zero);\n\
    \    if (f.size() == 1 || a == zero) return std::vector<T>(count, f[0]);\n   \
    \ if (r == one || count == 1) return std::vector<T>(count, horner(f, a, zero));\n\
    \    if (r == zero) {\n        std::vector<T> result(count, f[0]);\n        result[0]\
    \ = horner(f, a, zero);\n        return result;\n    }\n    const T inv_r = unit(r,\
    \ inverse);\n    return chirp(f, a, r, inv_r, count, zero, one, convolve);\n}\n\
    \ntemplate<class T, class Convolve, class Inverse>\nstd::vector<T> geometric_interpolate(std::span<const\
    \ T> values, const T& a, const T& r,\n                                     const\
    \ T& zero, const T& one,\n                                     Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    const\
    \ Size n = values.size();\n    if (!n) return {};\n    if (n == 1) return {values[0]};\n\
    \    const T inv_a = unit(a, inverse);\n    if (r == zero) {\n        if (n !=\
    \ 2) throw std::invalid_argument(\"geometric interpolation repeats the zero point\"\
    );\n        return {values[1], (values[0] - values[1]) * inv_a};\n    }\n    const\
    \ T inv_r = unit(r, inverse);\n    const Size nt = sum_minus_one(n, 2);\n    const\
    \ Size twice = sum_minus_one(n, n);\n    (void)sum_minus_one(n, twice);\n    std::vector<T>\
    \ d(nt, one), inv_d(n, one), triangular(nt, one), factors(nt, one);\n    T p =\
    \ r, step = one;\n    for (Size j = 1; j <= n; ++j) {\n        factors[j] = one\
    \ - p;\n        d[j] = d[j - 1] * factors[j];\n        triangular[j] = triangular[j\
    \ - 1] * step;\n        p = p * r;\n        step = step * r;\n    }\n    // D[n]\
    \ may vanish even when all interpolation points are distinct.\n    inv_d[n - 1]\
    \ = unit(d[n - 1], inverse);\n    for (Size j = n - 1; j > 0; --j) inv_d[j - 1]\
    \ = inv_d[j] * factors[j];\n\n    // P = product_j (X - r^j); only nonconstant\
    \ coefficients are needed.\n    std::vector<T> poly(n, one);\n    for (Size k\
    \ = 1; k < n; ++k) {\n        const T c = triangular[n - k] * d[n] * inv_d[k]\
    \ * inv_d[n - k];\n        poly[k - 1] = (n - k) % 2 ? zero - c : c;\n    }\n\
    \    std::vector<T> w(n, zero);\n    p = step = one;\n    for (Size j = 0; j <\
    \ n - 2; ++j) step = step * inv_r;\n    for (Size i = 0; i < n; ++i) {\n     \
    \   const T c = values[i] * p * inv_d[i] * inv_d[n - 1 - i];\n        w[i] = i\
    \ % 2 ? zero - c : c;\n        p = p * step;\n        step = step * r;\n    }\n\
    \    auto s = chirp<T>(w, one, r, inv_r, n, zero, one, convolve);\n    std::reverse(s.begin(),\
    \ s.end());\n    const auto c = checked_convolution<T>(poly, s, convolve);\n \
    \   p = one;\n    for (Size k = 0; k < n; ++k) {\n        w[k] = c[n - 1 + k]\
    \ * p;\n        p = p * inv_a;\n    }\n    return w;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/fps/PolynomialTools.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialTools.hpp.html\n\
    #line 4 \"daily/fps/PolynomialTools.hpp\"\n\nnamespace eez::daily::fps998 {\n\
    using ntt998::mint;\nusing ntt998::usize;\n\nstruct PolynomialBezout { Series\
    \ gcd,x,y; };\n\nnamespace euclid_detail {\nstruct Matrix {\n    Series a{1},b{},c{},d{1};\n\
    \n    // Left multiplication by the Euclidean step [0 1; 1 -q].\n    void step(const\
    \ Series& q) {\n        a-=q*c;\n        b-=q*d;\n        a.trim();\n        b.trim();\n\
    \        a.swap(c);\n        b.swap(d);\n    }\n    void apply(Series& f,Series&\
    \ g) const {\n        auto u=a*f+b*g,v=c*f+d*g;\n        u.trim();\n        v.trim();\n\
    \        f=std::move(u);\n        g=std::move(v);\n    }\n    Matrix operator*(const\
    \ Matrix& r) const {\n        Matrix m{a*r.a+b*r.c,a*r.b+b*r.d,c*r.a+d*r.c,c*r.b+d*r.d};\n\
    \        m.a.trim();\n        m.b.trim();\n        m.c.trim();\n        m.d.trim();\n\
    \        return m;\n    }\n};\n\n// Preconditions: deg f > deg g. Stop at the\
    \ first pair with deg g < k,\n// where k=ceil(deg(f_initial)/2). Only high coefficients\
    \ determine the\n// early quotients, so recurse on truncated polynomials and lift\
    \ the matrix.\ninline Matrix half(Series f,Series g) {\n    const usize k=f.size()/2;\n\
    \    if (g.size()<=k) return {};\n    if (f.size()<=64) {\n        Matrix m;\n\
    \        while (g.size()>k) {\n            auto [q,r]=f.divmod(g);\n         \
    \   m.step(q);\n            f=std::move(g);\n            g=std::move(r);\n   \
    \     }\n        return m;\n    }\n    auto m=half(f>>k,g>>k);\n    m.apply(f,g);\n\
    \    if (g.size()<=k) return m;\n    auto [q,r]=f.divmod(g);\n    m.step(q);\n\
    \    if (r.size()<=k) return m;\n    // The shifted degree of g is twice the remaining\
    \ degree drop.\n    const usize shift=2*k-(g.size()-1);\n    return half(g>>shift,r>>shift)*m;\n\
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
    #line 2 \"daily/math/LagrangeInterpolation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LagrangeInterpolation.hpp.html\n\
    \n#line 2 \"daily/math/BatchInverse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BatchInverse.hpp.html\n\
    \n#line 6 \"daily/math/BatchInverse.hpp\"\n\nnamespace eez::daily {\n\nnamespace\
    \ batch_inverse_detail {\ntemplate<class T>\nT inverse_of(const T& x) {\n    if\
    \ constexpr (requires { x.inv(); }) return x.inv();\n    else return T{1} / x;\n\
    }\n}  // namespace batch_inverse_detail\n\n// Entries equal to zero stay zero.\
    \ The other entries must be units.\ntemplate<class Seq>\nauto batch_inverse(const\
    \ Seq& a) {\n    using T = typename Seq::value_type;\n    const std::size_t n\
    \ = a.size();\n    std::vector<T> out(n);\n    T product{1};\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (a[i] == T{}) continue;\n        out[i] = product;\n\
    \        product = product * a[i];\n    }\n    product = batch_inverse_detail::inverse_of(product);\n\
    \    for (std::size_t i = n; i > 0; --i) {\n        const auto j = i - 1;\n  \
    \      if (a[j] == T{}) continue;\n        out[j] = out[j] * product;\n      \
    \  product = product * a[j];\n    }\n    return out;\n}\n\n}  // namespace eez::daily\n\
    #line 9 \"daily/math/LagrangeInterpolation.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass LagrangeInterpolation {\n    std::vector<T> x_, weighted_;\n\
    public:\n    LagrangeInterpolation(std::vector<T> x, std::vector<T> y)\n     \
    \   : x_(std::move(x)), weighted_(std::move(y)) {\n        const auto n = x_.size();\n\
    \        if (weighted_.size() != n) throw std::invalid_argument(\"sample size\
    \ mismatch\");\n        std::vector<T> denom(n, T{1});\n        for (std::size_t\
    \ i = 0; i < n; ++i) {\n            for (std::size_t j = 0; j < i; ++j) {\n  \
    \              const T d = x_[i] - x_[j];\n                if (d == T{}) throw\
    \ std::invalid_argument(\"duplicate interpolation nodes\");\n                denom[i]\
    \ = denom[i] * d;\n                denom[j] = denom[j] * (T{} - d);\n        \
    \    }\n        }\n        const auto inv = batch_inverse(denom);\n        for\
    \ (std::size_t i = 0; i < n; ++i) weighted_[i] = weighted_[i] * inv[i];\n    }\n\
    \n    T eval(T x) const {\n        const auto n = x_.size();\n        std::vector<T>\
    \ prefix(n, T{1});\n        for (std::size_t i = 1; i < n; ++i) prefix[i] = prefix[i\
    \ - 1] * (x - x_[i - 1]);\n        T y{}, suffix{1};\n        for (std::size_t\
    \ i = n; i > 0; --i) {\n            const auto j = i - 1;\n            y = y +\
    \ weighted_[j] * prefix[j] * suffix;\n            suffix = suffix * (x - x_[j]);\n\
    \        }\n        return y;\n    }\n};\n\n// Samples at 0, 1, ..., n-1 in an\
    \ exact field.\ntemplate<class Seq>\nauto lagrange_consecutive(const Seq& y, typename\
    \ Seq::value_type x) {\n    using T = typename Seq::value_type;\n    const std::size_t\
    \ n = y.size();\n    if (!n) return T{};\n    std::vector<T> prefix(n, T{1}),\
    \ inv_fact(n, T{1});\n    T fact{1};\n    for (std::size_t i = 1; i < n; ++i)\
    \ {\n        fact = fact * static_cast<T>(i);\n        prefix[i] = prefix[i -\
    \ 1] * (x - static_cast<T>(i - 1));\n    }\n    if (fact == T{}) throw std::invalid_argument(\"\
    consecutive interpolation nodes repeat\");\n    inv_fact.back() = batch_inverse_detail::inverse_of(fact);\n\
    \    for (std::size_t i = n - 1; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * static_cast<T>(i);\n\
    \    T result{}, suffix{1};\n    for (std::size_t i = n; i > 0; --i) {\n     \
    \   const auto j = i - 1, k = n - i;\n        const T term = y[j] * prefix[j]\
    \ * suffix * inv_fact[j] * inv_fact[k];\n        result = k & 1 ? result - term\
    \ : result + term;\n        suffix = suffix * (x - static_cast<T>(j));\n    }\n\
    \    return result;\n}\n\n}  // namespace eez::daily\n#line 8 \"daily/fps/PolynomialSamples.hpp\"\
    \n\nnamespace eez::daily::fps998 {\n\n// y[i] = f(i), deg f < y.size(). An empty\
    \ table represents f=0.\ninline Series shift_samples(const Series& y,mint start,usize\
    \ count) {\n    return consecutive_sample_shift<mint>(y,start,count,0,1,ntt998::convolution,\n\
    \                                           [](mint v){ return v.inv(); });\n\
    }\n// Here f is a polynomial in the ordinary monomial basis.\ninline Series evaluate_geometric(const\
    \ Series& f,mint first,mint ratio,usize count) {\n    return geometric_evaluate<mint>(f,first,ratio,count,0,1,ntt998::convolution,\n\
    \                                    [](mint v){ return std::optional{v.inv()};\
    \ });\n}\ninline Series interpolate_geometric(const Series& y,mint first,mint\
    \ ratio) {\n    return geometric_interpolate<mint>(y,first,ratio,0,1,ntt998::convolution,\n\
    \                                       [](mint v){ return std::optional{v.inv()};\
    \ });\n}\n\n// Coefficients in the basis binom(x,k), i.e. forward differences\
    \ at 0.\ninline Series forward_differences(const Series& y) {\n    if (y.empty())\
    \ return {};\n    auto b=counting_detail::factorial(y.size()-1,true).scale(-1);\n\
    \    return from_egf(to_egf(y).mul(b,y.size()));\n}\ninline Series from_differences(const\
    \ Series& delta,usize count) {\n    if (!count) return {};\n    auto b=counting_detail::factorial(count-1,true);\n\
    \    return from_egf(to_egf(delta.pre(std::min(count,delta.size()))).mul(b,count));\n\
    }\n\ninline Fraction sample_generating_function(const Series& y) {\n    const\
    \ auto n=y.size();\n    if (n>=ntt998::max_size/2) throw std::length_error(\"\
    sample series length\");\n    auto q=Series{1,-1}.pow(n,n+1);\n    return {y.mul(q,n),std::move(q)};\n\
    }\n\n// Samples of h(t)=sum_{i=0}^t f(i) g(t-i). Its degree is < |a|+|b|.\ninline\
    \ Series convolve_samples(const Series& a,const Series& b) {\n    if (a.empty()\
    \ || b.empty()) return {};\n    const usize n=a.size()+b.size();\n    auto x=a,y=b;\n\
    \    auto u=shift_samples(a,a.size(),b.size());\n    auto v=shift_samples(b,b.size(),a.size());\n\
    \    x.insert(x.end(),u.begin(),u.end());\n    y.insert(y.end(),v.begin(),v.end());\n\
    \    return x.mul(y,n);\n}\n\nclass SampleSum {\n    Series q;\n    mint r;\n\
    \    mint endpoint(std::uint64_t k) const {\n        return r.pow(k)*lagrange_consecutive(q,mint(k));\n\
    \    }\npublic:\n    explicit SampleSum(const Series& y,mint ratio=1) : r(ratio)\
    \ {\n        const usize n=y.size();\n        if (!n) return;\n        if (n>=ntt998::max_size/2)\
    \ throw std::length_error(\"sample sum length\");\n        if (r==0) { q={-y[0]};\
    \ return; }\n        q.resize(n+1);\n        mint p=1;\n        for (usize i=0;\
    \ i<n; ++i) {\n            q[i+1]=q[i]+p*y[i];\n            p*=r;\n        }\n\
    \        if (r==1) return;\n        // S(i)=r^i Q(i)-Q(0), deg Q<n. Enforcing\
    \ Delta^n Q(0)=0\n        // gives sum binom(n,i)(-r)^(n-i) (S(i)+Q(0)) = 0.\n\
    \        auto b=counting_detail::factorial(n,true);\n        mint sum=0,weight=0,t=1;\n\
    \        for (usize i=0; i<=n; ++i) {\n            const auto c=t*b[i]*b[n-i];\n\
    \            sum+=c*q[n-i];\n            weight+=c;\n            t*=-r;\n    \
    \    }\n        mint offset=-sum*weight.inv(),inv=r.inv();\n        q.resize(n);\n\
    \        p=1;\n        for (auto& x:q) { x=(x+offset)*p; p*=inv; }\n    }\n  \
    \  mint sum(std::uint64_t l,std::uint64_t end) const {\n        if (l>end) throw\
    \ std::invalid_argument(\"reversed range\");\n        return endpoint(end)-endpoint(l);\n\
    \    }\n    mint prefix(std::uint64_t n) const { return sum(0,n); }\n    Series\
    \ prefixes(std::uint64_t start,usize count) const {\n        auto v=shift_samples(q,mint(start),count);\n\
    \        auto p=r.pow(start);\n        for (auto& x:v) { x=x*p-q.coeff(0); p*=r;\
    \ }\n        return v;\n    }\n};\n} // namespace eez::daily::fps998\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialSamples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PolynomialSamples.hpp.html\n#include\
    \ \"ConsecutiveSampleShift.hpp\"\n#include \"CountingSeries.hpp\"\n#include \"\
    GeometricPolynomial.hpp\"\n#include \"PolynomialTools.hpp\"\n#include \"../math/LagrangeInterpolation.hpp\"\
    \n\nnamespace eez::daily::fps998 {\n\n// y[i] = f(i), deg f < y.size(). An empty\
    \ table represents f=0.\ninline Series shift_samples(const Series& y,mint start,usize\
    \ count) {\n    return consecutive_sample_shift<mint>(y,start,count,0,1,ntt998::convolution,\n\
    \                                           [](mint v){ return v.inv(); });\n\
    }\n// Here f is a polynomial in the ordinary monomial basis.\ninline Series evaluate_geometric(const\
    \ Series& f,mint first,mint ratio,usize count) {\n    return geometric_evaluate<mint>(f,first,ratio,count,0,1,ntt998::convolution,\n\
    \                                    [](mint v){ return std::optional{v.inv()};\
    \ });\n}\ninline Series interpolate_geometric(const Series& y,mint first,mint\
    \ ratio) {\n    return geometric_interpolate<mint>(y,first,ratio,0,1,ntt998::convolution,\n\
    \                                       [](mint v){ return std::optional{v.inv()};\
    \ });\n}\n\n// Coefficients in the basis binom(x,k), i.e. forward differences\
    \ at 0.\ninline Series forward_differences(const Series& y) {\n    if (y.empty())\
    \ return {};\n    auto b=counting_detail::factorial(y.size()-1,true).scale(-1);\n\
    \    return from_egf(to_egf(y).mul(b,y.size()));\n}\ninline Series from_differences(const\
    \ Series& delta,usize count) {\n    if (!count) return {};\n    auto b=counting_detail::factorial(count-1,true);\n\
    \    return from_egf(to_egf(delta.pre(std::min(count,delta.size()))).mul(b,count));\n\
    }\n\ninline Fraction sample_generating_function(const Series& y) {\n    const\
    \ auto n=y.size();\n    if (n>=ntt998::max_size/2) throw std::length_error(\"\
    sample series length\");\n    auto q=Series{1,-1}.pow(n,n+1);\n    return {y.mul(q,n),std::move(q)};\n\
    }\n\n// Samples of h(t)=sum_{i=0}^t f(i) g(t-i). Its degree is < |a|+|b|.\ninline\
    \ Series convolve_samples(const Series& a,const Series& b) {\n    if (a.empty()\
    \ || b.empty()) return {};\n    const usize n=a.size()+b.size();\n    auto x=a,y=b;\n\
    \    auto u=shift_samples(a,a.size(),b.size());\n    auto v=shift_samples(b,b.size(),a.size());\n\
    \    x.insert(x.end(),u.begin(),u.end());\n    y.insert(y.end(),v.begin(),v.end());\n\
    \    return x.mul(y,n);\n}\n\nclass SampleSum {\n    Series q;\n    mint r;\n\
    \    mint endpoint(std::uint64_t k) const {\n        return r.pow(k)*lagrange_consecutive(q,mint(k));\n\
    \    }\npublic:\n    explicit SampleSum(const Series& y,mint ratio=1) : r(ratio)\
    \ {\n        const usize n=y.size();\n        if (!n) return;\n        if (n>=ntt998::max_size/2)\
    \ throw std::length_error(\"sample sum length\");\n        if (r==0) { q={-y[0]};\
    \ return; }\n        q.resize(n+1);\n        mint p=1;\n        for (usize i=0;\
    \ i<n; ++i) {\n            q[i+1]=q[i]+p*y[i];\n            p*=r;\n        }\n\
    \        if (r==1) return;\n        // S(i)=r^i Q(i)-Q(0), deg Q<n. Enforcing\
    \ Delta^n Q(0)=0\n        // gives sum binom(n,i)(-r)^(n-i) (S(i)+Q(0)) = 0.\n\
    \        auto b=counting_detail::factorial(n,true);\n        mint sum=0,weight=0,t=1;\n\
    \        for (usize i=0; i<=n; ++i) {\n            const auto c=t*b[i]*b[n-i];\n\
    \            sum+=c*q[n-i];\n            weight+=c;\n            t*=-r;\n    \
    \    }\n        mint offset=-sum*weight.inv(),inv=r.inv();\n        q.resize(n);\n\
    \        p=1;\n        for (auto& x:q) { x=(x+offset)*p; p*=inv; }\n    }\n  \
    \  mint sum(std::uint64_t l,std::uint64_t end) const {\n        if (l>end) throw\
    \ std::invalid_argument(\"reversed range\");\n        return endpoint(end)-endpoint(l);\n\
    \    }\n    mint prefix(std::uint64_t n) const { return sum(0,n); }\n    Series\
    \ prefixes(std::uint64_t start,usize count) const {\n        auto v=shift_samples(q,mint(start),count);\n\
    \        auto p=r.pow(start);\n        for (auto& x:v) { x=x*p-q.coeff(0); p*=r;\
    \ }\n        return v;\n    }\n};\n} // namespace eez::daily::fps998\n"
  dependsOn:
  - daily/fps/ConsecutiveSampleShift.hpp
  - daily/fps/CountingSeries.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/fps/GeometricPolynomial.hpp
  - daily/fps/PolynomialTools.hpp
  - daily/math/LagrangeInterpolation.hpp
  - daily/math/BatchInverse.hpp
  isVerificationFile: false
  path: daily/fps/PolynomialSamples.hpp
  requiredBy:
  - tests/daily_fps_steps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/PolynomialSamples.hpp
layout: document
title: "\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\u304B\u3089\u306E\u7B49\u6BD4\u91CD\u307F\
  \u4ED8\u304D\u533A\u9593\u548C\u30FB\u524D\u9032\u5DEE\u5206\u30FB\u96E2\u6563\u7573\
  \u307F\u8FBC\u307F"
---

## 問題

次数 N 未満の多項式 f について、係数が分からず $f(0),\ldots,f(N-1)$ だけが与えられる。
巨大な位置での値や等比重み付きの和を、単項式の係数に変換せずに計算する。空の表は零多項式。

## API

- `shift_samples(y,c,m)` は $f(c),\ldots,f(c+m-1)$ を返す。元の点と重なってもよい。
- `forward_differences(y)` は $f(x)=\sum_k d_k\binom{x}{k}$ の d を求める。
  `from_differences(d,m)` は先頭 m 個のサンプルを復元する。
- `sample_generating_function(y)` は無限列 $f(0),f(1),\dots$ の母関数の分子・分母を返す。
- `convolve_samples(a,b)` は 2 枚の表から $h(t)=\sum_{i=0}^t f(i)g(t-i)$ の表を作る。
  両方が非空なら長さは入力長の和。片方が空なら空列。
- `SampleSum plan(y,r=1)` の `plan.sum(l,end)` は半開区間で $\sum_{l\le i<end} r^i f(i)$ を返す。
  `prefix(k)` は区間 [0,k)、`prefixes(start,m)` は prefix の値を start から m 項。
  公比 0 では $0^0=1$。start は 64 bit 非負整数で、列挙中にその上限を超えてもよい。
- 等比点用の `evaluate_geometric(f,a,r,m)` は通常の係数列 f から $f(ar^i)$ を m 項求める。
  `interpolate_geometric(y,a,r)` は相異なる等比点での値から通常の係数列を復元する。

公比が 0, 1 以外なら、部分和 S は $S(i)=r^i Q(i)-Q(0)$ と書ける。
Q の N 階差が 0 になる条件で Q(0) を定めれば、Q の表は線形時間で作れる。

## 計算量

`SampleSum` の構築は $O(N)$、単一区間の照会は最大端点を R として $O(N+\log R)$ 時間。
連続照会と他の変換は入出力の合計長 L に対して $O(L\log L)$ 時間、$O(L)$ 領域。
`SampleSum` と母関数化では $N<2^{22}$。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/PolynomialSamples.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Series y{0,1,4};
    assert(forward_differences(y)==Series({0,1,2}));
    assert(shift_samples(y,5,3)==Series({25,36,49}));
    SampleSum s(y,2);
    assert(s.sum(1,4)==90);
}
~~~
