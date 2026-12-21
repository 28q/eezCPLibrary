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
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/fps/MultivariateSeries.hpp
    title: "\u591A\u5909\u6570 FPS \u306E\u9577\u65B9\u5F62\u6253\u3061\u5207\u308A\
      \u7A4D\u30FB\u9006\u5143\u30FB\u5BFE\u6570\u30FB\u6307\u6570\u30FB\u6574\u6570\
      \u51AA"
  - icon: ':heavy_check_mark:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/fps/SparseBivariateSeries.hpp
    title: "\u758E\u306A2\u5909\u6570\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\
      \u5143\u30FB\u5BFE\u6570\u30FB\u6307\u6570\u30FB\u5358\u5143\u306E\u51AA\u3068\
      \u6839"
  - icon: ':heavy_check_mark:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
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
  bundledCode: "#line 2 \"daily/fps/SparseBivariateSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/SparseBivariateSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// A sparse\
    \ operand in F[x,y]/(x^h,y^w). Results are dense, [x^i y^j] at i*w+j.\ntemplate<class\
    \ F> class SparseBivariateSeries {\npublic:\n    using size_type=std::size_t;\n\
    \    using Poly=std::vector<F>;\n    struct Term { size_type x,y; F value; };\n\
    private:\n    size_type h,w;\n    std::vector<Term> tail;\n    F c=F(0);\n   \
    \ enum class Op { divide, log, exp, power };\n\n    static F inverse_of(F x) {\n\
    \        if (x==F(0)) throw std::domain_error(\"sparse bivariate FPS: nonunit\"\
    );\n        const F u=[&] { if constexpr(requires { x.inv(); }) return x.inv();\
    \ else return F(1)/x; }();\n        if (!(u*x==F(1))) throw std::domain_error(\"\
    sparse bivariate FPS: nonunit\");\n        return u;\n    }\n    static F scalar_power(F\
    \ x,std::uint64_t n) {\n        F v(1);\n        while (n) { if (n&1) v=v*x; n>>=1;\
    \ if (n) x=x*x; }\n        return v;\n    }\n    static Poly inverse_indices(size_type\
    \ n) {\n        Poly v(n,F(1));\n        for (size_type i=1;i<n;++i) v[i]=v[i-1]*F(i);\n\
    \        F r=inverse_of(v.back());\n        for (size_type i=n-1;i>0;--i) { v[i]=v[i-1]*r;\
    \ r=r*F(i); }\n        return v;\n    }\n\n    template<Op op> Poly solve(Poly\
    \ a,F alpha,F inv_c) const {\n        if (tail.empty()) {\n            if constexpr(op==Op::divide)\
    \ for (auto& x:a) x=x*inv_c;\n            return a;\n        }\n        Poly inv;\n\
    \        if constexpr(op!=Op::divide) inv=inverse_indices(std::max(h,w));\n  \
    \      for (size_type i=0;i<h;++i) for (size_type j=0;j<w;++j) {\n           \
    \ const size_type idx=i*w+j;\n            if constexpr(op!=Op::divide) if (!idx)\
    \ continue;\n            // Use x*d/dx for i>0; the x=0 row only needs y*d/dy.\n\
    \            const size_type d=i?i:j;\n            F sum(0);\n            for\
    \ (const auto& t:tail) {\n                if (t.x>i) break;\n                if\
    \ (t.y>j) continue;\n                F v=t.value*a[(i-t.x)*w+j-t.y];\n       \
    \         if constexpr(op==Op::divide) sum=sum-v;\n                else {\n  \
    \                  const auto u=i?t.x:t.y;\n                    if constexpr(op==Op::log)\
    \ sum=sum-F(d-u)*v;\n                    if constexpr(op==Op::exp) sum=sum+F(u)*v;\n\
    \                    if constexpr(op==Op::power) sum=sum+(alpha*F(u)-F(d-u))*v;\n\
    \                }\n            }\n            if constexpr(op==Op::divide) a[idx]=(a[idx]+sum)*inv_c;\n\
    \            if constexpr(op==Op::log) a[idx]=a[idx]+sum*inv[d];\n           \
    \ if constexpr(op==Op::exp) a[idx]=sum*inv[d];\n            if constexpr(op==Op::power)\
    \ a[idx]=sum*inv[d]*inv_c;\n        }\n        return a;\n    }\n    Poly constant(F\
    \ value) const {\n        Poly a(h*w,F(0)); if (!a.empty()) a[0]=value; return\
    \ a;\n    }\npublic:\n    SparseBivariateSeries(size_type height,size_type width,std::span<const\
    \ Term> terms)\n        : h(height),w(width),tail(terms.begin(),terms.end()) {\n\
    \        if (w && h>std::numeric_limits<size_type>::max()/w) throw std::length_error(\"\
    sparse bivariate FPS: shape\");\n        for (const auto& t:tail) if (t.x>=h ||\
    \ t.y>=w) throw std::invalid_argument(\"sparse bivariate FPS: term outside shape\"\
    );\n        const auto less=[](const Term& a,const Term& b) { return std::tie(a.x,a.y)<std::tie(b.x,b.y);\
    \ };\n        if (!std::is_sorted(tail.begin(),tail.end(),less)) std::sort(tail.begin(),tail.end(),less);\n\
    \        size_type n=0;\n        for (const auto& t:tail) {\n            if (!t.x\
    \ && !t.y) c=c+t.value;\n            else if (n && t.x==tail[n-1].x && t.y==tail[n-1].y)\
    \ tail[n-1].value=tail[n-1].value+t.value;\n            else tail[n++]=t;\n  \
    \      }\n        tail.resize(n);\n        std::erase_if(tail,[](const Term& t){return\
    \ t.value==F(0);});\n    }\n    // Dense numerator divided by this sparse denominator.\n\
    \    Poly divide(std::span<const F> numerator) const {\n        if (numerator.size()!=h*w)\
    \ throw std::invalid_argument(\"sparse bivariate FPS: numerator shape\");\n  \
    \      if (numerator.empty()) return {};\n        return solve<Op::divide>(Poly(numerator.begin(),numerator.end()),F(0),inverse_of(c));\n\
    \    }\n    Poly inverse() const {\n        if (!h||!w) return {};\n        return\
    \ solve<Op::divide>(constant(F(1)),F(0),inverse_of(c));\n    }\n    Poly log()\
    \ const {\n        if (!h||!w) return {};\n        if (!(c==F(1))) throw std::invalid_argument(\"\
    sparse bivariate FPS: log constant\");\n        Poly r=constant(F(0)); for (const\
    \ auto& t:tail) r[t.x*w+t.y]=t.value;\n        return solve<Op::log>(std::move(r),F(0),F(1));\n\
    \    }\n    Poly exp() const {\n        if (!h||!w) return {};\n        if (!(c==F(0)))\
    \ throw std::invalid_argument(\"sparse bivariate FPS: exp constant\");\n     \
    \   return solve<Op::exp>(constant(F(1)),F(0),F(1));\n    }\n    // Integer power\
    \ on a unit; k=0 also works for nonunits. INT64_MIN is supported.\n    Poly unit_power(std::int64_t\
    \ k) const {\n        if (!h||!w) return {};\n        if (!k) return constant(F(1));\n\
    \        const F u=inverse_of(c);\n        const auto n=k<0?std::uint64_t(-(k+1))+1:std::uint64_t(k);\n\
    \        return solve<Op::power>(constant(scalar_power(k<0?u:c,n)),F(k),u);\n\
    \    }\n    // Select the branch by supplying its constant coefficient. Not a\
    \ general nonunit root test.\n    std::optional<Poly> unit_root(std::uint64_t\
    \ k,F root_constant) const {\n        if (!k) throw std::invalid_argument(\"sparse\
    \ bivariate FPS: zeroth root\");\n        if (!h||!w) return Poly{};\n       \
    \ const F u=inverse_of(c),a=inverse_of(F(k));\n        if (!(scalar_power(root_constant,k)==c))\
    \ return std::nullopt;\n        return solve<Op::power>(constant(root_constant),a,u);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/fps/MultivariateSeries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/MultivariateSeries.hpp.html\n\
    #line 2 \"daily/fps/FPS.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FPS.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\n\
    using u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return result;\n}\n} // namespace eez::daily\n#line 13 \"daily/math/ModularSquareRoots.hpp\"\
    \n\nnamespace eez::daily {\nnamespace square_root_detail {\nusing U = std::uint64_t;\n\
    using W = __uint128_t;\n\ninline U mul(U a, U b, U m) { return static_cast<U>(W(a)\
    \ * b % m); }\ninline U sub(U a, U b, U m) { return a >= b ? a - b : m - (b -\
    \ a); }\ninline U power(U a, U n, U m) {\n    U result = 1;\n    for (; n; n >>=\
    \ 1, a = mul(a, a, m))\n        if (n & 1) result = mul(result, a, m);\n    return\
    \ result;\n}\n\n// p is already known to be prime.\ninline std::optional<U> prime_root(U\
    \ a, U p) {\n    if (p == 2 || a == 0) return a;\n    if (power(a, (p - 1) / 2,\
    \ p) != 1) return std::nullopt;\n    const int s = std::countr_zero(p - 1);\n\
    \    const U q = (p - 1) >> s;\n    U r = power(a, q / 2 + 1, p);\n    if (s ==\
    \ 1) return r;\n    U z = 2;\n    while (power(z, (p - 1) / 2, p) != p - 1) ++z;\n\
    \    U c = power(z, q, p), t = power(a, q, p);\n    int m = s;\n    while (t !=\
    \ 1) {\n        U tt = mul(t, t, p);\n        int i = 1;\n        while (tt !=\
    \ 1) { tt = mul(tt, tt, p); ++i; }\n        U b = c;\n        for (int j = i +\
    \ 1; j < m; ++j) b = mul(b, b, p);\n        c = mul(b, b, p);\n        r = mul(r,\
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
    \ }\n} // namespace eez::daily\n#line 4 \"daily/fps/MultivariateSeries.hpp\"\n\
    \nnamespace eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\n\n\
    // Quotient by (x_0^shape[0],...,x_(k-1)^shape[k-1]). Last index varies fastest.\n\
    // Packing in bases 2*shape[i]-1 prevents coordinate carries in an ordinary product.\n\
    class MultivariateSeries {\n    usize packed=1,limit=1;\n    std::vector<usize>\
    \ pos{0},degree{0};\n    Series reciprocal{0};\n    void check(const Series& a)\
    \ const {\n        if (a.size()!=size()) throw std::invalid_argument(\"box series\
    \ length\");\n    }\n    Series extend_inverse(const Series& f,const Series& g)\
    \ const {\n        auto correction=-mul(f,g);\n        correction[0]+=2;\n   \
    \     return mul(g,correction);\n    }\n    // D=sum x_i d/dx_i acts diagonally\
    \ by total degree.\n    Series logarithm(Series f,const Series& inverse) const\
    \ {\n        for (usize i=1; i<size(); ++i) f[i]*=degree[i];\n        f[0]=0;\n\
    \        auto r=mul(f,inverse);\n        for (usize i=1; i<size(); ++i) r[i]*=reciprocal[degree[i]];\n\
    \        return r;\n    }\npublic:\n    explicit MultivariateSeries(const std::vector<usize>&\
    \ shape) {\n        for (usize d:shape) {\n            if (!d || d>(ntt998::max_size/packed+1)/2)\n\
    \                throw std::length_error(\"invalid or excessive box series shape\"\
    );\n            if (d==1) continue;\n            packed*=2*d-1;\n            limit+=d-1;\n\
    \            const usize old=size();\n            pos.resize(old*d);\n       \
    \     degree.resize(old*d);\n            for (usize i=old; i--;) {\n         \
    \       const auto p=pos[i],t=degree[i];\n                for (usize j=0; j<d;\
    \ ++j) {\n                    pos[i*d+j]=p*(2*d-1)+j;\n                    degree[i*d+j]=t+j;\n\
    \                }\n            }\n        }\n        reciprocal.resize(limit);\n\
    \        if (limit>1) reciprocal[1]=1;\n        for (usize i=2; i<limit; ++i)\
    \ reciprocal[i]=-mint(ntt998::mod/i)*reciprocal[ntt998::mod%i];\n    }\n    usize\
    \ size() const { return pos.size(); }\n    Series mul(const Series& a,const Series&\
    \ b) const {\n        check(a);\n        check(b);\n        Series x(packed/2+1),y(packed/2+1);\n\
    \        for (usize i=0; i<size(); ++i) {\n            x[pos[i]]=a[i];\n     \
    \       y[pos[i]]=b[i];\n        }\n        auto z=x*y;\n        Series r(size());\n\
    \        for (usize i=0; i<size(); ++i) r[i]=z[pos[i]];\n        return r;\n \
    \   }\n    Series inv(const Series& f) const {\n        check(f);\n        Series\
    \ g(size());\n        g[0]=f[0].inv();\n        for (usize m=1; m<limit; m*=2)\
    \ g=extend_inverse(f,g);\n        return g;\n    }\n    Series log(const Series&\
    \ f) const {\n        check(f);\n        if (f[0]!=1) throw std::invalid_argument(\"\
    box log constant\");\n        return logarithm(f,inv(f));\n    }\n    Series exp(const\
    \ Series& f) const {\n        check(f);\n        if (f[0]!=0) throw std::invalid_argument(\"\
    box exp constant\");\n        Series g(size()),h(size());\n        g[0]=h[0]=1;\n\
    \        for (usize m=1; m<limit; m*=2) {\n            h=extend_inverse(g,h);\n\
    \            auto delta=f-logarithm(g,h);\n            delta[0]+=1;\n        \
    \    g=mul(g,delta);\n            // Correct through total degree 2m-1, including\
    \ the inverse for the next step.\n            if (2*m<limit) h=extend_inverse(g,h);\n\
    \        }\n        return g;\n    }\n    // Root of a unit with prescribed constant\
    \ term; no claim about nonunit roots.\n    std::optional<Series> unit_root(const\
    \ Series& f,std::uint64_t k,mint root_constant) const {\n        check(f);\n \
    \       if (!k) throw std::invalid_argument(\"box zeroth root\");\n        const\
    \ mint inv_c=f[0].inv(),inv_k=mint(k).inv();\n        if (root_constant.pow(k)!=f[0])\
    \ return std::nullopt;\n        if (k==1) return f;\n        return exp(log(f*inv_c)*inv_k)*root_constant;\n\
    \    }\n    std::optional<Series> unit_sqrt(const Series& f) const {\n       \
    \ check(f);\n        if (f[0]==0) throw std::domain_error(\"box square root needs\
    \ a unit\");\n        auto r=modular_sqrt_prime(f[0].val(),ntt998::mod);\n   \
    \     return r?unit_root(f,2,mint(*r)):std::nullopt;\n    }\n    Series pow(Series\
    \ f,std::uint64_t k) const {\n        check(f);\n        Series g(size());\n \
    \       g[0]=1;\n        if (f[0]==0 && k>=limit) return Series(size());\n   \
    \     for (; k; k>>=1) {\n            if (k&1) g=mul(g,f);\n            if (k>1)\
    \ f=mul(f,f);\n        }\n        return g;\n    }\n};\n} // namespace eez::daily::fps998\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 7 \"daily/math/ModInt.hpp\"\
    \n#include <istream>\n#include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P\
    \ >= 2);\n    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n\
    \    template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"tests/daily_sparse_bivariate_series.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#line 7 \"tests/daily_sparse_bivariate_series.cpp\"\
    \n#include <random>\n\nusing F=eez::daily::ntt998::mint;\nusing P=std::vector<F>;\n\
    using S=eez::daily::SparseBivariateSeries<F>;\n\nP mul(const P& a,const P& b,std::size_t\
    \ h,std::size_t w) {\n    P r(h*w);\n    for (std::size_t x=0;x<h;++x) for (std::size_t\
    \ y=0;y<w;++y)\n        for (std::size_t i=0;i+x<h;++i) for (std::size_t j=0;j+y<w;++j)\n\
    \            r[(i+x)*w+j+y]+=a[x*w+y]*b[i*w+j];\n    return r;\n}\ntemplate<class\
    \ Ex,class Fn> bool throws(Fn fn) { try {fn();} catch(const Ex&) {return true;}\
    \ return false; }\nint main() {\n    using eez::daily::fps998::MultivariateSeries;\n\
    \    std::mt19937_64 rng(73);\n    int trials=0;\n    for (std::size_t h=1;h<=6;++h)\
    \ for (std::size_t w=1;w<=6;++w) for (int t=0;t<10;++t) {\n        P a(h*w),one(h*w),num(h*w);\
    \ one[0]=1;\n        std::vector<S::Term> terms;\n        for (std::size_t i=1;i<h*w;++i)\
    \ if (rng()%3==0) {\n            a[i]=int(rng()%13)-6;\n            terms.push_back({i/w,i%w,a[i]-3});\
    \ terms.push_back({i/w,i%w,3});\n        }\n        std::shuffle(terms.begin(),terms.end(),rng);\n\
    \        terms.push_back({0,0,2}); terms.push_back({0,0,-2});\n        for (auto&\
    \ v:num) v=F(rng()%17);\n        S nil(h,w,terms);\n        P power=one,e=one,l(h*w);\n\
    \        F fact=1;\n        for (std::size_t k=1;k<=h+w-2;++k) {\n           \
    \ power=mul(power,a,h,w);\n            fact*=F(k);\n            const auto ef=fact.inv(),lf=(k%2?F(1):F(-1))*F(k).inv();\n\
    \            for (std::size_t j=0;j<h*w;++j) { e[j]+=power[j]*ef;l[j]+=power[j]*lf;\
    \ }\n        }\n        assert(nil.exp()==e);\n        terms.push_back({0,0,1});\n\
    \        assert(S(h,w,terms).log()==l);\n        terms.push_back({0,0,8}); a[0]=9;\n\
    \        S f(h,w,terms);\n        assert(mul(f.inverse(),a,h,w)==one); assert(mul(f.divide(num),a,h,w)==num);\n\
    \        const auto k=int(rng()%8);\n        power=one;\n        for (int z=0;z<k;++z)\
    \ power=mul(power,a,h,w);\n        assert(f.unit_power(k)==power);assert(mul(f.unit_power(-k),power,h,w)==one);\n\
    \        auto rt=f.unit_root(2,3); assert(rt && mul(*rt,*rt,h,w)==a && rt->at(0)==3);\n\
    \        assert(!f.unit_root(2,4));\n        // Dense and sparse agree on the\
    \ branch even when the selected constant root is negative.\n        MultivariateSeries\
    \ box({h,w});\n        auto dense=box.unit_root(a,2,-F(3)); auto neg=f.unit_root(2,-F(3));\n\
    \        assert(dense && neg && *dense==*neg);\n        auto automatic=box.unit_sqrt(a);\
    \ assert(automatic && mul(*automatic,*automatic,h,w)==a);\n        ++trials;\n\
    \    }\n    using G=eez::daily::ModInt<5>; using T=eez::daily::SparseBivariateSeries<G>;\n\
    \    std::vector<T::Term> xy{{1,0,1},{0,1,1}};\n    auto exp=T(5,5,xy).exp();\n\
    \    std::vector<G> fact(5,1);\n    for (int i=1;i<5;++i) fact[i]=fact[i-1]*G(i);\n\
    \    for (int i=0;i<5;++i) for (int j=0;j<5;++j) assert(exp[i*5+j]==(fact[i]*fact[j]).inv());\n\
    \    xy.push_back({0,0,1});\n    assert(throws<std::domain_error>([&]{T(6,5,xy).log();}));\n\
    \    assert(throws<std::domain_error>([&]{T(5,5,xy).unit_root(5,G(1));}));\n \
    \   assert(throws<std::invalid_argument>([&]{T(5,5,xy).exp();}));\n    assert(throws<std::invalid_argument>([&]{T(1,1,xy);}));\n\
    \    using R=eez::daily::ModInt<12>; using B=eez::daily::SparseBivariateSeries<R>;\n\
    \    const B q(1,4,std::vector<B::Term>{{0,0,5},{0,1,1}});\n    assert(q.inverse()==std::vector<R>({5,11,5,11}));\
    \ // No division by an index.\n    assert(throws<std::domain_error>([]{B(1,1,std::vector<B::Term>{{0,0,6}}).inverse();}));\n\
    \    S empty(0,7,{}); assert(empty.exp().empty() && empty.inverse().empty() &&\
    \ empty.unit_root(2,0)->empty());\n    assert(throws<std::invalid_argument>([&]{empty.unit_root(0,1);}));\n\
    \    assert(throws<std::invalid_argument>([&]{empty.divide(P(1));}));\n    assert(throws<std::length_error>([]{S\
    \ bad(std::numeric_limits<std::size_t>::max(),2,{});}));\n    eez::daily::fps998::MultivariateSeries\
    \ box({2,2});\n    assert(throws<std::domain_error>([&]{box.unit_sqrt({0,1,0,0});}));\n\
    \    assert(!box.unit_sqrt({3,0,0,0}));\n    const S scalar(2,3,std::vector<S::Term>{{0,0,4}});\n\
    \    assert(scalar.unit_power(std::numeric_limits<std::int64_t>::min())[0]==F(4).inv().pow(std::uint64_t(1)<<63));\n\
    \    {\n        constexpr int h=350,w=800;\n        const auto g=S(h,w,std::vector<S::Term>{{0,0,1},{1,0,-1},{0,1,-1}}).inverse();\n\
    \        for(int i=0;i<h;++i)for(int j=0;j<w;++j) {\n            F expect=(i||j)?F(0):F(1);\n\
    \            if(i)expect+=g[(i-1)*w+j];\n            if(j)expect+=g[i*w+j-1];\n\
    \            assert(g[i*w+j]==expect);\n        }\n    }\n    std::cout<<trials<<\"\
    \ dense-oracle rectangles; small-characteristic and domain cases; 280000 sparse\
    \ coefficients\\n\";\n}\n"
  code: "#include \"../daily/fps/SparseBivariateSeries.hpp\"\n#include \"../daily/fps/MultivariateSeries.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <limits>\n#include <random>\n\nusing F=eez::daily::ntt998::mint;\nusing\
    \ P=std::vector<F>;\nusing S=eez::daily::SparseBivariateSeries<F>;\n\nP mul(const\
    \ P& a,const P& b,std::size_t h,std::size_t w) {\n    P r(h*w);\n    for (std::size_t\
    \ x=0;x<h;++x) for (std::size_t y=0;y<w;++y)\n        for (std::size_t i=0;i+x<h;++i)\
    \ for (std::size_t j=0;j+y<w;++j)\n            r[(i+x)*w+j+y]+=a[x*w+y]*b[i*w+j];\n\
    \    return r;\n}\ntemplate<class Ex,class Fn> bool throws(Fn fn) { try {fn();}\
    \ catch(const Ex&) {return true;} return false; }\nint main() {\n    using eez::daily::fps998::MultivariateSeries;\n\
    \    std::mt19937_64 rng(73);\n    int trials=0;\n    for (std::size_t h=1;h<=6;++h)\
    \ for (std::size_t w=1;w<=6;++w) for (int t=0;t<10;++t) {\n        P a(h*w),one(h*w),num(h*w);\
    \ one[0]=1;\n        std::vector<S::Term> terms;\n        for (std::size_t i=1;i<h*w;++i)\
    \ if (rng()%3==0) {\n            a[i]=int(rng()%13)-6;\n            terms.push_back({i/w,i%w,a[i]-3});\
    \ terms.push_back({i/w,i%w,3});\n        }\n        std::shuffle(terms.begin(),terms.end(),rng);\n\
    \        terms.push_back({0,0,2}); terms.push_back({0,0,-2});\n        for (auto&\
    \ v:num) v=F(rng()%17);\n        S nil(h,w,terms);\n        P power=one,e=one,l(h*w);\n\
    \        F fact=1;\n        for (std::size_t k=1;k<=h+w-2;++k) {\n           \
    \ power=mul(power,a,h,w);\n            fact*=F(k);\n            const auto ef=fact.inv(),lf=(k%2?F(1):F(-1))*F(k).inv();\n\
    \            for (std::size_t j=0;j<h*w;++j) { e[j]+=power[j]*ef;l[j]+=power[j]*lf;\
    \ }\n        }\n        assert(nil.exp()==e);\n        terms.push_back({0,0,1});\n\
    \        assert(S(h,w,terms).log()==l);\n        terms.push_back({0,0,8}); a[0]=9;\n\
    \        S f(h,w,terms);\n        assert(mul(f.inverse(),a,h,w)==one); assert(mul(f.divide(num),a,h,w)==num);\n\
    \        const auto k=int(rng()%8);\n        power=one;\n        for (int z=0;z<k;++z)\
    \ power=mul(power,a,h,w);\n        assert(f.unit_power(k)==power);assert(mul(f.unit_power(-k),power,h,w)==one);\n\
    \        auto rt=f.unit_root(2,3); assert(rt && mul(*rt,*rt,h,w)==a && rt->at(0)==3);\n\
    \        assert(!f.unit_root(2,4));\n        // Dense and sparse agree on the\
    \ branch even when the selected constant root is negative.\n        MultivariateSeries\
    \ box({h,w});\n        auto dense=box.unit_root(a,2,-F(3)); auto neg=f.unit_root(2,-F(3));\n\
    \        assert(dense && neg && *dense==*neg);\n        auto automatic=box.unit_sqrt(a);\
    \ assert(automatic && mul(*automatic,*automatic,h,w)==a);\n        ++trials;\n\
    \    }\n    using G=eez::daily::ModInt<5>; using T=eez::daily::SparseBivariateSeries<G>;\n\
    \    std::vector<T::Term> xy{{1,0,1},{0,1,1}};\n    auto exp=T(5,5,xy).exp();\n\
    \    std::vector<G> fact(5,1);\n    for (int i=1;i<5;++i) fact[i]=fact[i-1]*G(i);\n\
    \    for (int i=0;i<5;++i) for (int j=0;j<5;++j) assert(exp[i*5+j]==(fact[i]*fact[j]).inv());\n\
    \    xy.push_back({0,0,1});\n    assert(throws<std::domain_error>([&]{T(6,5,xy).log();}));\n\
    \    assert(throws<std::domain_error>([&]{T(5,5,xy).unit_root(5,G(1));}));\n \
    \   assert(throws<std::invalid_argument>([&]{T(5,5,xy).exp();}));\n    assert(throws<std::invalid_argument>([&]{T(1,1,xy);}));\n\
    \    using R=eez::daily::ModInt<12>; using B=eez::daily::SparseBivariateSeries<R>;\n\
    \    const B q(1,4,std::vector<B::Term>{{0,0,5},{0,1,1}});\n    assert(q.inverse()==std::vector<R>({5,11,5,11}));\
    \ // No division by an index.\n    assert(throws<std::domain_error>([]{B(1,1,std::vector<B::Term>{{0,0,6}}).inverse();}));\n\
    \    S empty(0,7,{}); assert(empty.exp().empty() && empty.inverse().empty() &&\
    \ empty.unit_root(2,0)->empty());\n    assert(throws<std::invalid_argument>([&]{empty.unit_root(0,1);}));\n\
    \    assert(throws<std::invalid_argument>([&]{empty.divide(P(1));}));\n    assert(throws<std::length_error>([]{S\
    \ bad(std::numeric_limits<std::size_t>::max(),2,{});}));\n    eez::daily::fps998::MultivariateSeries\
    \ box({2,2});\n    assert(throws<std::domain_error>([&]{box.unit_sqrt({0,1,0,0});}));\n\
    \    assert(!box.unit_sqrt({3,0,0,0}));\n    const S scalar(2,3,std::vector<S::Term>{{0,0,4}});\n\
    \    assert(scalar.unit_power(std::numeric_limits<std::int64_t>::min())[0]==F(4).inv().pow(std::uint64_t(1)<<63));\n\
    \    {\n        constexpr int h=350,w=800;\n        const auto g=S(h,w,std::vector<S::Term>{{0,0,1},{1,0,-1},{0,1,-1}}).inverse();\n\
    \        for(int i=0;i<h;++i)for(int j=0;j<w;++j) {\n            F expect=(i||j)?F(0):F(1);\n\
    \            if(i)expect+=g[(i-1)*w+j];\n            if(j)expect+=g[i*w+j-1];\n\
    \            assert(g[i*w+j]==expect);\n        }\n    }\n    std::cout<<trials<<\"\
    \ dense-oracle rectangles; small-characteristic and domain cases; 280000 sparse\
    \ coefficients\\n\";\n}\n"
  dependsOn:
  - daily/fps/SparseBivariateSeries.hpp
  - daily/fps/MultivariateSeries.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_sparse_bivariate_series.cpp
  requiredBy: []
  timestamp: '2026-12-21 21:15:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sparse_bivariate_series.cpp
layout: document
redirect_from:
- /library/tests/daily_sparse_bivariate_series.cpp
- /library/tests/daily_sparse_bivariate_series.cpp.html
title: tests/daily_sparse_bivariate_series.cpp
---
