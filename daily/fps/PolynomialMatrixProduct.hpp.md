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
    path: daily/fps/MatrixSeries.hpp
    title: "\u884C\u5217\u4FC2\u6570 FPS \u306E\u7A4D\u30FB\u9006\u884C\u5217\u30FB\
      \u9023\u7ACB\u65B9\u7A0B\u5F0F\u30FB\u51AA"
  - icon: ':warning:'
    path: daily/fps/PointPlan.hpp
    title: "\u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593\u30FB\u8EE2\u7F6E Vandermonde\u30FB\
      Cauchy \u884C\u5217"
  - icon: ':heavy_check_mark:'
    path: daily/fps/PolynomialPointTree.hpp
    title: "\u591A\u9805\u5F0F\u306E\u7A4D\u6728\uFF08Product Tree\uFF09\u306B\u3088\
      \u308B\u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593"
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
    - https://28q.github.io/eezCPLibrary/daily/fps/PolynomialMatrixProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialMatrixProduct.hpp
  bundledCode: "#line 2 \"daily/fps/PolynomialMatrixProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialMatrixProduct.hpp.html\n\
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
    \ eez::daily\n#line 2 \"daily/fps/MatrixSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/MatrixSeries.hpp.html\n\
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
    \ }\n} // namespace eez::daily\n#line 4 \"daily/fps/MatrixSeries.hpp\"\n\nnamespace\
    \ eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\nusing SeriesMatrix=std::vector<std::vector<Series>>;\n\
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
    #line 2 \"daily/fps/PointPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PointPlan.hpp.html\n\
    #line 2 \"daily/fps/PolynomialPointTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html\n\
    // Product tree for multipoint evaluation and interpolation.\n#line 10 \"daily/fps/PolynomialPointTree.hpp\"\
    \n\nnamespace eez::daily {\nnamespace polynomial_point_tree_detail {\n\ninline\
    \ constexpr std::size_t direct_pair_cutoff = 32;\n\ntemplate<class T>\nT difference_product_naive(std::span<const\
    \ T> a, T result) {\n    for (std::size_t i = 0; i < a.size(); ++i)\n        for\
    \ (std::size_t j = i + 1; j < a.size(); ++j)\n            result = result * (a[i]\
    \ - a[j]);\n    return result;\n}\n\n} // namespace polynomial_point_tree_detail\n\
    \ntemplate<class T, class Convolve>\nclass PolynomialPointTree {\n    using Poly\
    \ = std::vector<T>;\n    using Span = std::span<const T>;\n    using Size = std::size_t;\n\
    \    static constexpr Size cutoff = 32;\n\n    Poly points_;\n    T zero_, one_;\n\
    \    Convolve convolve_;\n    std::vector<Poly> tree_;\n\n    Poly multiply(Span\
    \ a, Span b) const {\n        if (a.empty() || b.empty()) return {};\n       \
    \ if (std::min(a.size(), b.size()) > cutoff) {\n            Poly c = convolve_(a,\
    \ b);\n            if (c.size() != a.size() + b.size() - 1)\n                throw\
    \ std::length_error(\"invalid point-tree convolution length\");\n            return\
    \ c;\n        }\n        Poly c(a.size() + b.size() - 1, zero_);\n        for\
    \ (Size i = 0; i < a.size(); ++i)\n            for (Size j = 0; j < b.size();\
    \ ++j)\n                c[i + j] = c[i + j] + a[i] * b[j];\n        return c;\n\
    \    }\n\n    void build(Size v, Size l, Size r) {\n        if (r - l == 1) {\n\
    \            tree_[v] = {zero_ - points_[l], one_};\n            return;\n   \
    \     }\n        const Size m = l + (r - l) / 2;\n        build(2 * v, l, m);\n\
    \        build(2 * v + 1, m, r);\n        tree_[v] = multiply(tree_[2 * v], tree_[2\
    \ * v + 1]);\n    }\n\n    Poly remainder(Span f, Span g) const {\n        if\
    \ (f.size() < g.size()) return Poly(f.begin(), f.end());\n        const Size d\
    \ = g.size() - 1, qn = f.size() - d;\n        if (std::min(d, qn) <= cutoff) {\n\
    \            Poly a(f.begin(), f.end());\n            for (Size k = qn; k-- >\
    \ 0;)\n                for (Size j = 0; j < d; ++j)\n                    a[k +\
    \ j] = a[k + j] - a[k + d] * g[j];\n            a.resize(d, zero_);\n        \
    \    return a;\n        }\n\n        // Reverse the monic divisor, then compute\
    \ its reciprocal modulo X^qn.\n        const Size gn = std::min(g.size(), qn);\n\
    \        Poly rev(g.rbegin(), g.rbegin() + gn), h{one_};\n        while (h.size()\
    \ < qn) {\n            const Size k = h.size() + std::min(h.size(), qn - h.size());\n\
    \            Poly e = multiply(Span(rev).first(std::min(k, gn)), h);\n       \
    \     e.resize(k, zero_);\n            for (T& x : e) x = zero_ - x;\n       \
    \     e[0] = e[0] + one_ + one_;\n            h = multiply(h, e);\n          \
    \  h.resize(k, zero_);\n        }\n        Poly top(f.rbegin(), f.rbegin() + qn);\n\
    \        Poly q = multiply(top, h);\n        q.resize(qn, zero_);\n        std::reverse(q.begin(),\
    \ q.end());\n        Poly a = multiply(q, g.first(d));\n        a.resize(d, zero_);\n\
    \        for (Size i = 0; i < d; ++i) a[i] = f[i] - a[i];\n        return a;\n\
    \    }\n\n    void evaluate_at(Size v, Size l, Size r, Span f, Poly& out) const\
    \ {\n        if (r - l <= cutoff) {\n            for (Size i = l; i < r; ++i)\
    \ {\n                T acc = zero_;\n                for (Size j = f.size(); j--\
    \ > 0;) acc = acc * points_[i] + f[j];\n                out[i] = acc;\n      \
    \      }\n            return;\n        }\n        const Size m = l + (r - l) /\
    \ 2;\n        evaluate_at(2 * v, l, m, remainder(f, tree_[2 * v]), out);\n   \
    \     evaluate_at(2 * v + 1, m, r, remainder(f, tree_[2 * v + 1]), out);\n   \
    \ }\n\n    T difference_product_at(Size v, Size l, Size r, Poly& values) const\
    \ {\n        if (r - l <= polynomial_point_tree_detail::direct_pair_cutoff)\n\
    \            return polynomial_point_tree_detail::difference_product_naive(Span(points_).subspan(l,\
    \ r - l), one_);\n        const Size m = l + (r - l) / 2;\n        T left = difference_product_at(2\
    \ * v, l, m, values);\n        if (left == zero_) return zero_;\n        T right\
    \ = difference_product_at(2 * v + 1, m, r, values);\n        T result = left *\
    \ right;\n        if (result == zero_) return zero_;\n        // At each left\
    \ point, the right product contributes all cross pairs.\n        evaluate_at(2\
    \ * v, l, m, remainder(tree_[2 * v + 1], tree_[2 * v]), values);\n        for\
    \ (Size i = l; i < m; ++i) result = result * values[i];\n        return result;\n\
    \    }\n\n    Poly recover(Size v, Size l, Size r, Span weights) const {\n   \
    \     if (r - l == 1) return Poly{weights[l]};\n        const Size m = l + (r\
    \ - l) / 2;\n        Poly a = multiply(recover(2 * v, l, m, weights), tree_[2\
    \ * v + 1]);\n        Poly b = multiply(recover(2 * v + 1, m, r, weights), tree_[2\
    \ * v]);\n        for (Size i = 0; i < a.size(); ++i) a[i] = a[i] + b[i];\n  \
    \      return a;\n    }\n\npublic:\n    PolynomialPointTree(Span points, T zero,\
    \ T one, Convolve convolve)\n        : points_(points.begin(), points.end()),\
    \ zero_(std::move(zero)),\n          one_(std::move(one)), convolve_(std::move(convolve))\
    \ {\n        if (points_.size() > tree_.max_size() / 4)\n            throw std::length_error(\"\
    too many polynomial points\");\n        if (!points_.empty()) {\n            tree_.resize(4\
    \ * points_.size());\n            build(1, 0, points_.size());\n        }\n  \
    \  }\n\n    Size size() const { return points_.size(); }\n\n    Poly product()\
    \ const { return size() ? tree_[1] : Poly{one_}; }\n\n    // Ordered product of\
    \ (points[i] - points[j]) over i < j.\n    T difference_product() const {\n  \
    \      if (size() < 2) return one_;\n        Poly values(size(), zero_);\n   \
    \     return difference_product_at(1, 0, size(), values);\n    }\n\n    // sum_i\
    \ w[i] product_{j!=i} (X - points[j]), including repeated points.\n    Poly weighted_sum(Span\
    \ w) const {\n        if (w.size() != size()) throw std::invalid_argument(\"wrong\
    \ number of weights\");\n        return size() ? recover(1, 0, size(), w) : Poly{};\n\
    \    }\n\n    Poly evaluate(Span coefficients) const {\n        Poly out(size(),\
    \ zero_);\n        if (size() <= cutoff) {\n            if (size()) evaluate_at(1,\
    \ 0, size(), coefficients, out);\n        } else {\n            evaluate_at(1,\
    \ 0, size(), remainder(coefficients, tree_[1]), out);\n        }\n        return\
    \ out;\n    }\n\n    template<class Inverse>\n    Poly interpolate(Span values,\
    \ Inverse inverse) const {\n        if (values.size() != size()) throw std::invalid_argument(\"\
    wrong number of values\");\n        if (!size()) return {};\n        Poly derivative(size(),\
    \ zero_), prefix(size() + 1, one_);\n        T i = one_;\n        for (Size j\
    \ = 1; j <= size(); ++j, i = i + one_)\n            derivative[j - 1] = tree_[1][j]\
    \ * i;\n        Poly weights = evaluate(derivative);\n        for (Size j = 0;\
    \ j < size(); ++j) {\n            if (weights[j] == zero_) throw std::invalid_argument(\"\
    interpolation needs distinct points\");\n            prefix[j + 1] = prefix[j]\
    \ * weights[j];\n        }\n        T inv = inverse(prefix.back());\n        for\
    \ (Size j = size(); j-- > 0;) {\n            T next = inv * weights[j];\n    \
    \        weights[j] = values[j] * prefix[j] * inv;\n            inv = next;\n\
    \        }\n        return recover(1, 0, size(), weights);\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 5 \"daily/fps/PointPlan.hpp\"\n\nnamespace eez::daily::fps998\
    \ {\nusing ntt998::mint;\nusing ntt998::usize;\n\n// V[i,j] = x[i]^j. One product\
    \ tree supports V, V^T and both inverse maps.\nclass PointPlan {\n    PolynomialPointTree<mint,decltype(&ntt998::convolution)>\
    \ tree;\n\n    static Series divide(Series f,const Series& g) {\n        Series\
    \ pref(g.size()+1,1);\n        for (usize i=0; i<g.size(); ++i) pref[i+1]=pref[i]*g[i];\n\
    \        if (!pref.back().val()) throw std::invalid_argument(\"singular point\
    \ system\");\n        mint z=pref.back().inv();\n        for (usize i=g.size();\
    \ i--;) {\n            f[i]*=pref[i]*z;\n            z*=g[i];\n        }\n   \
    \     return f;\n    }\npublic:\n    explicit PointPlan(const Series& x) : tree(x,0,1,ntt998::convolution)\
    \ {}\n    usize size() const { return tree.size(); }\n    Series product() const\
    \ { return tree.product(); }\n    Series evaluate(const Series& f) const { return\
    \ tree.evaluate(f); }\n    Series interpolate(const Series& y) const {\n     \
    \   return tree.interpolate(y,[](mint t){ return t.inv(); });\n    }\n    Series\
    \ transpose(const Series& w,usize n) const {\n        // sum w_i/(1-x_i t) = rev(weighted_sum)\
    \ / rev(product).\n        if (w.size()!=size()) throw std::invalid_argument(\"\
    wrong number of weights\");\n        if (!n || !size()) return Series(n);\n  \
    \      return Series(tree.weighted_sum(w)).rev().div(product().rev(),n);\n   \
    \ }\n    Series interpolate_transpose(const Series& w) const {\n        if (w.size()!=size())\
    \ throw std::invalid_argument(\"wrong number of moments\");\n        if (!size())\
    \ return {};\n        auto p=product();\n        // [t^k] h(t) = sum_i w_i p_{k+i+1}.\
    \ Then h(x_j) is the\n        // pairing with p(X)/(X-x_j), before scaling by\
    \ p'(x_j).\n        auto h=p.rev().mul(w,size()).rev();\n        return divide(evaluate(h),evaluate(p.diff()));\n\
    \    }\n\n    // C[i,j] = 1 / (x[i]-y[j]), with x the points of this plan.\n \
    \   Series cauchy_apply(const PointPlan& y,const Series& w) const {\n        return\
    \ divide(evaluate(y.tree.weighted_sum(w)),evaluate(y.product()));\n    }\n   \
    \ Series cauchy_solve(const PointPlan& y,const Series& rhs) const {\n        if\
    \ (size()!=y.size() || size()!=rhs.size())\n            throw std::invalid_argument(\"\
    expected square Cauchy system\");\n        auto q=y.product(),values=evaluate(q);\n\
    \        for (usize i=0; i<size(); ++i) {\n            if (!values[i].val()) throw\
    \ std::invalid_argument(\"coincident Cauchy points\");\n            values[i]*=rhs[i];\n\
    \        }\n        // Interpolate the numerator of sum_j w_j/(X-y_j), then take\
    \ residues.\n        auto p=interpolate(values);\n        return divide(y.evaluate(p),y.evaluate(q.diff()));\n\
    \    }\n};\n\ninline Series multipoint_eval(const Series& f,const Series& x) {\n\
    \    return PointPlan(x).evaluate(f);\n}\ninline Series interpolate(const Series&\
    \ x,const Series& y) {\n    return PointPlan(x).interpolate(y);\n}\ninline Series\
    \ from_roots(const Series& x) { return PointPlan(x).product(); }\n} // namespace\
    \ eez::daily::fps998\n#line 6 \"daily/fps/PolynomialMatrixProduct.hpp\"\n\nnamespace\
    \ eez::daily::fps998 {\nnamespace matrix_product_detail {\nusing Mat=std::vector<Series>;\n\
    inline Mat identity(usize d) {\n    Mat r(d,Series(d));\n    for (usize i=0; i<d;\
    \ ++i) r[i][i]=1;\n    return r;\n}\ninline Mat multiply(const Mat& a,const Mat&\
    \ b) {\n    const usize d=a.size();\n    Mat r(d,Series(d));\n    for (usize i=0;\
    \ i<d; ++i) for (usize k=0; k<d; ++k) if (a[i][k]!=0)\n        for (usize j=0;\
    \ j<d; ++j) r[i][j]+=a[i][k]*b[k][j];\n    return r;\n}\ninline Mat power(Mat\
    \ a,std::uint64_t n) {\n    auto r=identity(a.size());\n    for (; n; n>>=1) {\n\
    \        if (n&1) r=multiply(a,r);\n        if (n>1) a=multiply(a,a);\n    }\n\
    \    return r;\n}\ninline Mat evaluate(const SeriesMatrix& a,mint t) {\n    Mat\
    \ r(a.size(),Series(a.size()));\n    for (usize i=0; i<a.size(); ++i)\n      \
    \  for (usize j=0; j<a.size(); ++j) r[i][j]=a[i][j].eval(t);\n    return r;\n\
    }\ninline Series shift(std::span<const mint> y,mint offset,usize count) {\n  \
    \  return consecutive_sample_shift<mint>(y,offset,count,0,1,ntt998::convolution,\n\
    \                                          [](mint t){ return t.inv(); });\n}\n\
    \ninline Mat prefix(const SeriesMatrix& a,usize deg,usize n,mint first,mint step)\
    \ {\n    const usize d=a.size();\n    Mat r=identity(d);\n    if (n<=32) {\n \
    \       for (usize j=0; j<n; ++j) r=multiply(evaluate(a,first+step*j),r);\n  \
    \      return r;\n    }\n    // B*deg samples suffice to cover all whole blocks.\n\
    \    usize b=1;\n    while (b<=(n-1)/deg/b) b*=2;\n    if (deg>(ntt998::max_size/2-1)/b)\
    \ throw std::length_error(\"matrix product block\");\n    const usize count=b==1\
    \ ? n : deg+1;\n    Series points(count);\n    for (usize i=0; i<count; ++i) points[i]=first+step*b*i;\n\
    \    SeriesMatrix tab(d,std::vector<Series>(d));\n    if (deg>32) {\n        PointPlan\
    \ plan(points);\n        for (usize i=0; i<d; ++i) for (usize j=0; j<d; ++j)\n\
    \            tab[i][j]=plan.evaluate(a[i][j]);\n    } else {\n        for (usize\
    \ i=0; i<d; ++i) for (usize j=0; j<d; ++j)\n            for (auto t:points) tab[i][j].push_back(a[i][j].eval(t));\n\
    \    }\n    // tab[i][j][t] samples a k-step block starting at index B*t.\n  \
    \  // Doubling needs the next block, shifted by k/B in sample coordinates.\n \
    \   const auto inv_b=mint(b).inv();\n    for (usize k=1; k<b; k*=2) {\n      \
    \  const usize len=2*k*deg+1;\n        SeriesMatrix next(d,std::vector<Series>(d,Series(len)));\n\
    \        for (auto& row:tab) for (auto& v:row) {\n            auto tail=shift(v,mint(v.size()),len-v.size());\n\
    \            v.insert(v.end(),tail.begin(),tail.end());\n        }\n        for\
    \ (usize i=0; i<d; ++i) for (usize h=0; h<d; ++h) {\n            const auto old=std::span<const\
    \ mint>(tab[i][h]).first(k*deg+1);\n            const auto left=shift(old,mint(k)*inv_b,len);\n\
    \            for (usize j=0; j<d; ++j) for (usize t=0; t<len; ++t)\n         \
    \       next[i][j][t]+=left[t]*tab[h][j][t];\n        }\n        tab=std::move(next);\n\
    \    }\n    Mat block(d,Series(d));\n    for (usize t=0; t<n/b; ++t) {\n     \
    \   for (usize i=0; i<d; ++i) for (usize j=0; j<d; ++j) block[i][j]=tab[i][j][t];\n\
    \        r=multiply(block,r);\n    }\n    for (usize i=n/b*b; i<n; ++i) r=multiply(evaluate(a,first+step*i),r);\n\
    \    return r;\n}\n} // namespace matrix_product_detail\n\n// Column-vector convention:\
    \ the earliest transition acts on the right.\ninline std::vector<Series> polynomial_matrix_product(const\
    \ SeriesMatrix& a,std::uint64_t n,\n                                         \
    \            mint first=0,mint step=1) {\n    namespace mp=matrix_product_detail;\n\
    \    if (matrix_series_detail::columns(a)!=a.size()) throw std::invalid_argument(\"\
    square matrix required\");\n    if (!n) return mp::identity(a.size());\n    usize\
    \ len=0;\n    for (const auto& row:a) for (const auto& f:row) len=std::max(len,f.size());\n\
    \    if (step==0 || len<=1) return mp::power(mp::evaluate(a,first),n);\n    constexpr\
    \ auto p=ntt998::mod;\n    auto r=mp::prefix(a,len-1,n%p,first,step);\n    if\
    \ (n>=p) r=mp::multiply(r,mp::power(mp::prefix(a,len-1,p,first,step),n/p));\n\
    \    return r;\n}\n\n// denominator(i) * u[i+r] = sum_j c[j](i)*u[i+r-1-j].\n\
    inline mint polynomial_recurrence(const Series& init,const std::vector<Series>&\
    \ c,\n                                  std::uint64_t n,const Series& denominator={1})\
    \ {\n    const auto r=init.size();\n    if (!r || c.size()!=r) throw std::invalid_argument(\"\
    recurrence order\");\n    if (n<r) return init[n];\n    const bool unit=denominator==Series{1};\n\
    \    const usize d=r+!unit;\n    SeriesMatrix a(d,std::vector<Series>(d));\n \
    \   for (usize i=0; i<r; ++i) a[0][i]=c[i];\n    for (usize i=1; i<r; ++i) a[i][i-1]=denominator;\n\
    \    if (!unit) a[r][r]=denominator;\n    auto m=polynomial_matrix_product(a,n-r+1);\n\
    \    mint v=0;\n    for (usize i=0; i<r; ++i) v+=m[0][i]*init[r-1-i];\n    if\
    \ (!unit) v*=m[r][r].inv();\n    return v;\n}\n} // namespace eez::daily::fps998\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialMatrixProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PolynomialMatrixProduct.hpp.html\n\
    #include \"ConsecutiveSampleShift.hpp\"\n#include \"MatrixSeries.hpp\"\n#include\
    \ \"PointPlan.hpp\"\n\nnamespace eez::daily::fps998 {\nnamespace matrix_product_detail\
    \ {\nusing Mat=std::vector<Series>;\ninline Mat identity(usize d) {\n    Mat r(d,Series(d));\n\
    \    for (usize i=0; i<d; ++i) r[i][i]=1;\n    return r;\n}\ninline Mat multiply(const\
    \ Mat& a,const Mat& b) {\n    const usize d=a.size();\n    Mat r(d,Series(d));\n\
    \    for (usize i=0; i<d; ++i) for (usize k=0; k<d; ++k) if (a[i][k]!=0)\n   \
    \     for (usize j=0; j<d; ++j) r[i][j]+=a[i][k]*b[k][j];\n    return r;\n}\n\
    inline Mat power(Mat a,std::uint64_t n) {\n    auto r=identity(a.size());\n  \
    \  for (; n; n>>=1) {\n        if (n&1) r=multiply(a,r);\n        if (n>1) a=multiply(a,a);\n\
    \    }\n    return r;\n}\ninline Mat evaluate(const SeriesMatrix& a,mint t) {\n\
    \    Mat r(a.size(),Series(a.size()));\n    for (usize i=0; i<a.size(); ++i)\n\
    \        for (usize j=0; j<a.size(); ++j) r[i][j]=a[i][j].eval(t);\n    return\
    \ r;\n}\ninline Series shift(std::span<const mint> y,mint offset,usize count)\
    \ {\n    return consecutive_sample_shift<mint>(y,offset,count,0,1,ntt998::convolution,\n\
    \                                          [](mint t){ return t.inv(); });\n}\n\
    \ninline Mat prefix(const SeriesMatrix& a,usize deg,usize n,mint first,mint step)\
    \ {\n    const usize d=a.size();\n    Mat r=identity(d);\n    if (n<=32) {\n \
    \       for (usize j=0; j<n; ++j) r=multiply(evaluate(a,first+step*j),r);\n  \
    \      return r;\n    }\n    // B*deg samples suffice to cover all whole blocks.\n\
    \    usize b=1;\n    while (b<=(n-1)/deg/b) b*=2;\n    if (deg>(ntt998::max_size/2-1)/b)\
    \ throw std::length_error(\"matrix product block\");\n    const usize count=b==1\
    \ ? n : deg+1;\n    Series points(count);\n    for (usize i=0; i<count; ++i) points[i]=first+step*b*i;\n\
    \    SeriesMatrix tab(d,std::vector<Series>(d));\n    if (deg>32) {\n        PointPlan\
    \ plan(points);\n        for (usize i=0; i<d; ++i) for (usize j=0; j<d; ++j)\n\
    \            tab[i][j]=plan.evaluate(a[i][j]);\n    } else {\n        for (usize\
    \ i=0; i<d; ++i) for (usize j=0; j<d; ++j)\n            for (auto t:points) tab[i][j].push_back(a[i][j].eval(t));\n\
    \    }\n    // tab[i][j][t] samples a k-step block starting at index B*t.\n  \
    \  // Doubling needs the next block, shifted by k/B in sample coordinates.\n \
    \   const auto inv_b=mint(b).inv();\n    for (usize k=1; k<b; k*=2) {\n      \
    \  const usize len=2*k*deg+1;\n        SeriesMatrix next(d,std::vector<Series>(d,Series(len)));\n\
    \        for (auto& row:tab) for (auto& v:row) {\n            auto tail=shift(v,mint(v.size()),len-v.size());\n\
    \            v.insert(v.end(),tail.begin(),tail.end());\n        }\n        for\
    \ (usize i=0; i<d; ++i) for (usize h=0; h<d; ++h) {\n            const auto old=std::span<const\
    \ mint>(tab[i][h]).first(k*deg+1);\n            const auto left=shift(old,mint(k)*inv_b,len);\n\
    \            for (usize j=0; j<d; ++j) for (usize t=0; t<len; ++t)\n         \
    \       next[i][j][t]+=left[t]*tab[h][j][t];\n        }\n        tab=std::move(next);\n\
    \    }\n    Mat block(d,Series(d));\n    for (usize t=0; t<n/b; ++t) {\n     \
    \   for (usize i=0; i<d; ++i) for (usize j=0; j<d; ++j) block[i][j]=tab[i][j][t];\n\
    \        r=multiply(block,r);\n    }\n    for (usize i=n/b*b; i<n; ++i) r=multiply(evaluate(a,first+step*i),r);\n\
    \    return r;\n}\n} // namespace matrix_product_detail\n\n// Column-vector convention:\
    \ the earliest transition acts on the right.\ninline std::vector<Series> polynomial_matrix_product(const\
    \ SeriesMatrix& a,std::uint64_t n,\n                                         \
    \            mint first=0,mint step=1) {\n    namespace mp=matrix_product_detail;\n\
    \    if (matrix_series_detail::columns(a)!=a.size()) throw std::invalid_argument(\"\
    square matrix required\");\n    if (!n) return mp::identity(a.size());\n    usize\
    \ len=0;\n    for (const auto& row:a) for (const auto& f:row) len=std::max(len,f.size());\n\
    \    if (step==0 || len<=1) return mp::power(mp::evaluate(a,first),n);\n    constexpr\
    \ auto p=ntt998::mod;\n    auto r=mp::prefix(a,len-1,n%p,first,step);\n    if\
    \ (n>=p) r=mp::multiply(r,mp::power(mp::prefix(a,len-1,p,first,step),n/p));\n\
    \    return r;\n}\n\n// denominator(i) * u[i+r] = sum_j c[j](i)*u[i+r-1-j].\n\
    inline mint polynomial_recurrence(const Series& init,const std::vector<Series>&\
    \ c,\n                                  std::uint64_t n,const Series& denominator={1})\
    \ {\n    const auto r=init.size();\n    if (!r || c.size()!=r) throw std::invalid_argument(\"\
    recurrence order\");\n    if (n<r) return init[n];\n    const bool unit=denominator==Series{1};\n\
    \    const usize d=r+!unit;\n    SeriesMatrix a(d,std::vector<Series>(d));\n \
    \   for (usize i=0; i<r; ++i) a[0][i]=c[i];\n    for (usize i=1; i<r; ++i) a[i][i-1]=denominator;\n\
    \    if (!unit) a[r][r]=denominator;\n    auto m=polynomial_matrix_product(a,n-r+1);\n\
    \    mint v=0;\n    for (usize i=0; i<r; ++i) v+=m[0][i]*init[r-1-i];\n    if\
    \ (!unit) v*=m[r][r].inv();\n    return v;\n}\n} // namespace eez::daily::fps998\n"
  dependsOn:
  - daily/fps/ConsecutiveSampleShift.hpp
  - daily/fps/MatrixSeries.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/fps/PointPlan.hpp
  - daily/fps/PolynomialPointTree.hpp
  isVerificationFile: false
  path: daily/fps/PolynomialMatrixProduct.hpp
  requiredBy:
  - tests/daily_fps_steps.cpp
  timestamp: '2026-12-22 03:04:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/PolynomialMatrixProduct.hpp
layout: document
title: "\u591A\u9805\u5F0F\u4FC2\u6570\u306E\u7DDA\u5F62\u6F38\u5316\u5F0F\u30FB\u591A\
  \u9805\u5F0F\u884C\u5217\u306E\u9023\u7D9A\u7A4D"
---

## 問題

遷移がステップ番号 i の多項式で与えられる DP の遠い項を求める。
連続する区間の行列積をブロック化し、先頭位置をずらしたときの積を補間する。

## API

- `polynomial_matrix_product(A,n,first=0,step=1)` は正方の `SeriesMatrix` を受け取り、
  $A(first+(n-1)step)\cdots A(first+step)A(first)$ を `std::vector<Series>` の各行に返す。
  列ベクトルに作用させる順で、最初の遷移が右端。空積は単位行列。行列は非空で、各成分の多項式は低次順。
- `polynomial_recurrence(init,c,n,denominator={1})` は、長さ r の初期値列から $u_n$ を返す。
  係数列 c の長さも r。i は 0 から始め、分母 d として
  $d(i)u_{i+r}=\sum_{j=0}^{r-1}c_j(i)u_{i+r-1-j}$ を使う。
  途中の分母に 0 があれば `std::domain_error`。n は 64 bit 非負整数。

## 計算量

行列サイズを h、最大係数長から 1 を引いた値を D とする。
定数行列なら $O(h^3\log n)$ 時間。その他は法 $p=998244353$ ごとの周期と余りに分ける。
長さ $N\le p$ の区間で、$DB^2\ge N$ となる最小の 2 冪 B を採用する。
$L=DB+1$ として、時間 $O(h^2 L\log^2 L+h^3 L)$、領域 $O(h^2 L+L\log L)$。
周期の累乗には別途 $O(h^3\log n)$ 時間を使う。D が小さければ L はおよそ $\sqrt{ND}$。
ブロック計算には $L\le 2^{22}$ が必要。短い区間は直接積を取る。漸化式は h=r、分母を追跡する場合は h=r+1。

## 使用例

~~~cpp
#include "daily/fps/PolynomialMatrixProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    // (i+2) C[i+1] = (4i+2) C[i]
    std::vector<Series> c{Series{2,4}};
    assert(polynomial_recurrence({1},c,5,{2,1})==42);
    SeriesMatrix a(1,std::vector<Series>(1,Series{1,1}));
    assert(polynomial_matrix_product(a,6)[0][0]==720);
}
~~~
