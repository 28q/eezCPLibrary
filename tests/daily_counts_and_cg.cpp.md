---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/linear-algebra/PreconditionedConjugateGradient.hpp
    title: "\u524D\u51E6\u7406\u4ED8\u304D\u5171\u5F79\u52FE\u914D\u6CD5"
  - icon: ':warning:'
    path: daily/linear-algebra/SemiringPowerSums.hpp
    title: "\u534A\u74B0\u4E0A\u306E\u51AA\u548C\u3068\u9577\u3055\u3067\u91CD\u307F\
      \u4ED8\u3051\u3057\u305F\u51AA\u548C"
  - icon: ':warning:'
    path: daily/math/EulerianNumbers.hpp
    title: "\u4E0B\u964D\u6570\u3054\u3068\u306E\u9806\u5217\u6570 (Eulerian \u6570\
      )"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/PartialBellPolynomials.hpp
    title: "\u90E8\u5206 Bell \u591A\u9805\u5F0F\uFF08\u30D6\u30ED\u30C3\u30AF\u6570\
      \u30FB\u30B5\u30A4\u30BA\u5225\u91CD\u307F\u4ED8\u304D\u96C6\u5408\u5206\u5272\
      \uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/linear-algebra/PreconditionedConjugateGradient.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PreconditionedConjugateGradient.hpp.html\n\
    #line 4 \"daily/linear-algebra/PreconditionedConjugateGradient.hpp\"\n#include\
    \ <cmath>\n#line 6 \"daily/linear-algebra/PreconditionedConjugateGradient.hpp\"\
    \n#include <limits>\n#line 9 \"daily/linear-algebra/PreconditionedConjugateGradient.hpp\"\
    \n#include <utility>\n#line 11 \"daily/linear-algebra/PreconditionedConjugateGradient.hpp\"\
    \n\nnamespace eez::daily {\nenum class ConjugateGradientStatus { Converged, IterationLimit,\
    \ Breakdown };\nstruct ConjugateGradientOptions {\n    long double relative_tolerance=1e-10L,absolute_tolerance=0;\n\
    \    std::size_t max_iterations=1000,residual_refresh=64;\n};\nstruct ConjugateGradientResult\
    \ {\n    std::vector<long double> x;\n    long double residual_norm;\n    std::size_t\
    \ iterations;\n    ConjugateGradientStatus status;\n};\n\n// A and the inverse\
    \ preconditioner must both be symmetric positive definite.\ntemplate<class Apply,class\
    \ ApplyInverse>\nConjugateGradientResult preconditioned_conjugate_gradient(\n\
    \    Apply apply,ApplyInverse precondition,std::span<const long double> b,\n \
    \   ConjugateGradientOptions options={},std::span<const long double> initial={})\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    using S=ConjugateGradientStatus;\n\
    \    const auto n=b.size();\n    if((!initial.empty() && initial.size()!=n) ||\n\
    \        !(options.relative_tolerance>=0 && options.relative_tolerance<1) ||\n\
    \        !(options.absolute_tolerance>=0 && std::isfinite(options.absolute_tolerance)))\n\
    \        throw std::invalid_argument(\"invalid conjugate gradient options\");\n\
    \    const auto finite=[](std::span<const R> v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    if(!finite(b) || !finite(initial))\
    \ throw std::invalid_argument(\"nonfinite conjugate gradient input\");\n    const\
    \ auto norm=[](std::span<const R> v) {\n        R s=0;\n        for(auto x:v)\
    \ s=std::hypot(s,x);\n        return s;\n    };\n    const auto dot=[](std::span<const\
    \ R> a,std::span<const R> c) {\n        R s=0;\n        for(std::size_t i=0;i<a.size();++i)\
    \ s=std::fma(a[i],c[i],s);\n        return s;\n    };\n    V x(n,0),r(n),p(n),next(n);\n\
    \    if(!initial.empty()) std::copy(initial.begin(),initial.end(),x.begin());\n\
    \    if(!n) return {std::move(x),0,0,S::Converged};\n    const auto target=options.absolute_tolerance+options.relative_tolerance*norm(b);\n\
    \    std::size_t completed=0;\n    R residual=std::numeric_limits<R>::infinity();\n\
    \    const auto refresh=[&] {\n        const auto ax=apply(std::span<const R>(x));\n\
    \        if(ax.size()!=n) throw std::invalid_argument(\"CG matrix callback size\"\
    );\n        for(std::size_t i=0;i<n;++i) r[i]=b[i]-ax[i];\n        residual=finite(r)?norm(r):std::numeric_limits<R>::infinity();\n\
    \        return std::isfinite(residual);\n    };\n    if(!std::isfinite(target)\
    \ || !refresh()) return {std::move(x),residual,0,S::Breakdown};\n    R previous_rho=0;\n\
    \    bool restart=true;\n    while(residual>target && completed<options.max_iterations)\
    \ {\n        const auto z=precondition(std::span<const R>(r));\n        if(z.size()!=n)\
    \ throw std::invalid_argument(\"CG preconditioner callback size\");\n        const\
    \ auto rho=dot(r,z);\n        if(!(rho>0 && std::isfinite(rho))) break;\n    \
    \    const auto beta=restart?R{0}:rho/previous_rho;\n        if(!std::isfinite(beta))\
    \ break;\n        for(std::size_t i=0;i<n;++i) p[i]=restart?z[i]:z[i]+beta*p[i];\n\
    \        if(!finite(p)) break;\n        const auto ap=apply(std::span<const R>(p));\n\
    \        if(ap.size()!=n) throw std::invalid_argument(\"CG matrix callback size\"\
    );\n        const auto denom=dot(p,ap);\n        if(!(denom>0 && std::isfinite(denom)))\
    \ break;\n        const auto alpha=rho/denom;\n        if(!(alpha>0 && std::isfinite(alpha)))\
    \ break;\n        for(std::size_t i=0;i<n;++i) next[i]=std::fma(alpha,p[i],x[i]);\n\
    \        if(!finite(next)) break;\n        for(std::size_t i=0;i<n;++i) r[i]=std::fma(-alpha,ap[i],r[i]);\n\
    \        x.swap(next);++completed;\n        if(!finite(r)) break;\n        residual=norm(r);\n\
    \        restart=residual<=target || (options.residual_refresh && completed%options.residual_refresh==0);\n\
    \        if(restart && !refresh()) break;\n        previous_rho=rho;\n    }\n\
    \    if(!refresh()) return {std::move(x),residual,completed,S::Breakdown};\n \
    \   const auto status=residual<=target?S::Converged:\n        completed==options.max_iterations?S::IterationLimit:S::Breakdown;\n\
    \    return {std::move(x),residual,completed,status};\n}\n\ntemplate<class Apply>\n\
    ConjugateGradientResult conjugate_gradient(Apply apply,std::span<const long double>\
    \ b,\n    ConjugateGradientOptions options={},std::span<const long double> initial={})\
    \ {\n    return preconditioned_conjugate_gradient(std::move(apply),\n        [](std::span<const\
    \ long double> x) { return x; },b,options,initial);\n}\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/linear-algebra/SemiringPowerSums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SemiringPowerSums.hpp.html\n\
    #line 5 \"daily/linear-algebra/SemiringPowerSums.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct SemiringPowerSums {\n    T power,sum,index_sum;\n\
    };\n\n// Computes A^n, sum A^i and sum i*A^i for 0<=i<n. scale(x,k) means k-fold\
    \ addition.\ntemplate<class T,class Add,class Multiply,class Scale>\nSemiringPowerSums<T>\
    \ semiring_power_sums(const T& base,std::uint64_t n,const T& one,const T& zero,\n\
    \                                        Add add,Multiply multiply,Scale scale)\
    \ {\n    using S=SemiringPowerSums<T>;\n    const auto append=[&](const S& a,const\
    \ S& b,std::uint64_t length_a) {\n        return S{multiply(a.power,b.power),\n\
    \                 add(a.sum,multiply(a.power,b.sum)),\n                 add(a.index_sum,multiply(a.power,add(b.index_sum,scale(b.sum,length_a))))};\n\
    \    };\n    S out{one,zero,zero},block{base,one,zero};\n    std::uint64_t done=0,width=1;\n\
    \    while(n) {\n        if(n&1) { out=append(out,block,done);done+=width; }\n\
    \        n>>=1;\n        if(n) { block=append(block,block,width);width*=2; }\n\
    \    }\n    return out;\n}\n\ntemplate<class T,class Add,class Multiply>\nSemiringPowerSums<T>\
    \ semiring_power_sums(const T& base,std::uint64_t n,const T& one,const T& zero,\n\
    \                                        Add add,Multiply multiply) {\n    auto\
    \ scale=[&](T x,std::uint64_t k) {\n        T result=zero;\n        while(k) {\n\
    \            if(k&1) result=add(result,x);\n            k>>=1;\n            if(k)\
    \ x=add(x,x);\n        }\n        return result;\n    };\n    return semiring_power_sums(base,n,one,zero,add,multiply,scale);\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/EulerianNumbers.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/EulerianNumbers.hpp.html\n#line\
    \ 7 \"daily/math/EulerianNumbers.hpp\"\n\nnamespace eez::daily {\n\n// Entry k\
    \ counts permutations of n elements with exactly k descents.\ntemplate<class T>\n\
    std::vector<T> eulerian_numbers(std::size_t n) {\n    if(!n) return {T{1}};\n\
    \    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    Eulerian row too large\");\n    std::vector<T> a(n,T{0});\n    a[0]=T{1};\n  \
    \  for(std::size_t i=2;i<=n;++i)\n        for(auto k=i;k-- >1;)\n            a[k]=static_cast<T>(k+1)*a[k]+static_cast<T>(i-k)*a[k-1];\n\
    \    return a;\n}\n\n// A(n,k) is coefficient k+1 of (1-x)^(n+1) * sum_{j>=0}\
    \ j^n*x^j.\ntemplate<class F,class Multiply>\nstd::vector<F> eulerian_numbers_fast(std::size_t\
    \ n,Multiply multiply) {\n    if(!n) return {F{1}};\n    if(n>std::numeric_limits<std::size_t>::max()-2)\
    \ throw std::length_error(\"Eulerian row too large\");\n    const auto inv=[](F\
    \ x) {\n        if(x==F{0}) throw std::domain_error(\"Eulerian factorial is not\
    \ a unit\");\n        const F y=[&] {\n            if constexpr(requires { x.inv();\
    \ }) return x.inv();\n            else return F{1}/x;\n        }();\n        if(!(x*y==F{1}))\
    \ throw std::domain_error(\"Eulerian factorial is not a unit\");\n        return\
    \ y;\n    };\n    std::vector<F> fac(n+2,F{1}),ifac(n+2),a(n+1),b(n+1);\n    for(std::size_t\
    \ i=1;i<fac.size();++i) fac[i]=fac[i-1]*static_cast<F>(i);\n    ifac.back()=inv(fac.back());\n\
    \    for(auto i=n+1;i>0;--i) ifac[i-1]=ifac[i]*static_cast<F>(i);\n    for(std::size_t\
    \ i=0;i<=n;++i) {\n        const auto choose=fac.back()*ifac[i]*ifac[n+1-i];\n\
    \        a[i]=i%2?F{0}-choose:choose;\n        F x=static_cast<F>(i),r{1};\n \
    \       for(auto k=n;k;) {\n            if(k&1) r=r*x;\n            k>>=1;\n \
    \           if(k) x=x*x;\n        }\n        b[i]=r;\n    }\n    auto z=multiply(a,b);\n\
    \    z.resize(n+1,F{0});\n    std::vector<F> out(z.begin()+1,z.end());\n    return\
    \ out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PartialBellPolynomials.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PartialBellPolynomials.hpp.html\n\
    #line 2 \"daily/fps/FormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html\n\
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
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 11 \"daily/math/PartialBellPolynomials.hpp\"\
    \n\nnamespace eez::daily {\n\n// table[m][k] counts weighted partitions of m labels\
    \ into exactly k blocks.\n// weights[j-1] is the multiplicative weight for a block\
    \ of size j.\ntemplate<class T>\nstd::vector<std::vector<T>> partial_bell_polynomials(std::span<const\
    \ T> weights,\n    std::size_t n,std::size_t max_blocks) {\n    if(n==std::numeric_limits<std::size_t>::max()\
    \ ||\n       max_blocks==std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"Bell table too large\");\n    std::vector<std::vector<T>>\
    \ out(n+1,std::vector<T>(max_blocks+1,T{0}));\n    out[0][0]=T{1};\n    if(!max_blocks\
    \ || !n || weights.empty()) return out;\n    const auto cap=weights.size()<n?weights.size():n;\n\
    \    std::vector<T> choose(cap,T{0});\n    choose[0]=T{1};\n    for(std::size_t\
    \ m=1;m<=n;++m) {\n        const auto jm=m<cap?m:cap,km=m<max_blocks?m:max_blocks;\n\
    \        for(std::size_t j=1;j<=jm;++j) {\n            const auto w=choose[j-1]*weights[j-1];\n\
    \            const auto lim=km<m-j+1?km:m-j+1;\n            for(std::size_t k=1;k<=lim;++k)\n\
    \                out[m][k]=out[m][k]+w*out[m-j][k-1];\n        }\n        const\
    \ auto next=m<cap?m:cap-1;\n        for(auto j=next;j>0;--j) choose[j]=choose[j]+choose[j-1];\n\
    \    }\n    return out;\n}\n// Coefficients for sizes 0..n and exactly k blocks\
    \ via (sum w[j]*x^j/j!)^k / k!.\ntemplate<class F,class Conv>\nstd::vector<F>\
    \ partial_bell_column(std::span<const F> weights,std::size_t n,std::size_t k,\n\
    \                                  FormalPowerSeries<F,Conv>& fps) {\n    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    Bell column too large\");\n    if(!k || k>n || weights.empty()) {\n        std::vector<F>\
    \ out(n+1,F{0});\n        if(!k) out[0]=F{1};\n        return out;\n    }\n  \
    \  std::vector<F> inv_factorial(n+1,F{1});\n    F fact{1};\n    for(std::size_t\
    \ j=1;j<=n;++j) fact=fact*static_cast<F>(j);\n    inv_factorial[n]=fps.inverse(std::vector<F>{fact},1)[0];\n\
    \    for(auto j=n;j>0;--j) inv_factorial[j-1]=inv_factorial[j]*static_cast<F>(j);\n\
    \    std::vector<F> egf(std::min(weights.size(),n)+1,F{0});\n    for(std::size_t\
    \ j=1;j<egf.size();++j) egf[j]=weights[j-1]*inv_factorial[j];\n    auto out=fps.power(egf,static_cast<std::uint64_t>(k),n+1);\n\
    \    fact=F{1};\n    for(std::size_t j=0;j<=n;++j) {\n        if(j) fact=fact*static_cast<F>(j);\n\
    \        out[j]=out[j]*fact*inv_factorial[k];\n    }\n    return out;\n}\n}  //\
    \ namespace eez::daily\n#line 8 \"tests/daily_counts_and_cg.cpp\"\n#include <array>\n\
    #include <cassert>\n#line 14 \"tests/daily_counts_and_cg.cpp\"\n#include <numeric>\n\
    #include <random>\n#line 18 \"tests/daily_counts_and_cg.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing F=ModInt<101>;\nusing U=std::uint64_t;\nusing R=long double;\n\
    using V=std::vector<R>;\n\nint main() {\n    std::mt19937_64 rng(500919);\n  \
    \  for(std::size_t n=0;n<=9;++n) {\n        std::vector<std::size_t> p(n);\n \
    \       std::iota(p.begin(),p.end(),0);\n        std::vector<U> want(n?n:1);\n\
    \        do {\n            std::size_t k=0;\n            for(std::size_t i=1;i<n;++i)\
    \ k+=p[i-1]>p[i];\n            ++want[k];\n        } while(std::next_permutation(p.begin(),p.end()));\n\
    \        assert(eulerian_numbers<U>(n)==want);\n    }\n    const auto naive=[](const\
    \ auto& a,const auto& b) {\n        std::vector<F> c(a.size()+b.size()-1);\n \
    \       for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\
    \ c[i+j]+=a[i]*b[j];\n        return c;\n    };\n    for(std::size_t n=0;n<=99;++n)\
    \ assert(eulerian_numbers_fast<F>(n,naive)==eulerian_numbers<F>(n));\n    bool\
    \ bad=false;\n    try { (void)eulerian_numbers_fast<F>(100,naive); }\n    catch(const\
    \ std::domain_error&) { bad=true; }\n    assert(bad);\n    {\n        constexpr\
    \ std::size_t n=100000;\n        using N=ntt998::mint;\n        const auto a=eulerian_numbers_fast<N>(n,ntt998::convolution);\n\
    \        N sum=0,fact=1;\n        for(std::size_t i=0;i<n;++i) {\n           \
    \ assert(a[i]==a[n-i-1]);\n            sum+=a[i];\n            fact*=N(i+1);\n\
    \        }\n        assert(sum==fact && a.front()==N(1) && a.back()==N(1));\n\
    \        assert(a[1]==N(2).pow(n)-N(n+1));\n    }\n\n    const auto conv=[](std::span<const\
    \ F> a,std::span<const F> b) {\n        std::vector<F> c(a.size()+b.size()-1);\n\
    \        for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\
    \ c[i+j]+=a[i]*b[j];\n        return c;\n    };\n    FormalPowerSeries<F,decltype(conv)>\
    \ fps(conv);\n    for(int it=0;it<500;++it) {\n        const std::size_t n=rng()%9,kmax=rng()%11;\n\
    \        std::vector<F> w(rng()%9);\n        for(auto& x:w) x=F(rng()%7);\n  \
    \      const auto got=partial_bell_polynomials<F>(w,n,kmax);\n        for(std::size_t\
    \ m=0;m<=n;++m) {\n            std::vector<F> want(kmax+1);\n            std::vector<std::size_t>\
    \ sizes;\n            const auto dfs=[&](auto&& self,std::size_t label)->void\
    \ {\n                if(label==m) {\n                    if(sizes.size()>kmax)\
    \ return;\n                    F product=1;\n                    for(auto s:sizes)\
    \ product*=s<=w.size()?w[s-1]:F(0);\n                    want[sizes.size()]+=product;\n\
    \                    return;\n                }\n                for(std::size_t\
    \ j=0;j<sizes.size();++j) {\n                    ++sizes[j];self(self,label+1);--sizes[j];\n\
    \                }\n                sizes.push_back(1);self(self,label+1);sizes.pop_back();\n\
    \            };\n            dfs(dfs,0);\n            assert(got[m]==want);\n\
    \        }\n        for(std::size_t k=0;k<=kmax;++k) {\n            const auto\
    \ column=partial_bell_column<F>(w,n,k,fps);\n            for(std::size_t m=0;m<=n;++m)\
    \ assert(column[m]==got[m][k]);\n        }\n    }\n    {\n        const std::vector<U>\
    \ weight(10,1);\n        const auto got=partial_bell_polynomials<U>(weight,10,10);\n\
    \        constexpr std::array<U,11> bell{1,1,2,5,15,52,203,877,4140,21147,115975};\n\
    \        for(std::size_t i=0;i<bell.size();++i)\n            assert(std::accumulate(got[i].begin(),got[i].end(),U{0})==bell[i]);\n\
    \    }\n\n    using Matrix=std::array<U,4>;\n    const auto plus=[](Matrix a,const\
    \ Matrix& b) {\n        for(std::size_t i=0;i<a.size();++i) a[i]+=b[i];\n    \
    \    return a;\n    };\n    const auto times=[](const Matrix& a,const Matrix&\
    \ b) {\n        Matrix out{};\n        for(std::size_t i=0;i<2;++i) for(std::size_t\
    \ j=0;j<2;++j)\n            for(std::size_t k=0;k<2;++k) out[i*2+j]+=a[i*2+k]*b[k*2+j];\n\
    \        return out;\n    };\n    const auto scale=[](Matrix a,U k) {\n      \
    \  for(auto& x:a) x*=k;\n        return a;\n    };\n    const Matrix one{1,0,0,1},zero{};\n\
    \    for(int t=0;t<1300;++t) {\n        const Matrix a{rng(),rng(),rng(),rng()};\n\
    \        const auto n=rng()%140;\n        auto power=one,sum=zero,moment=zero;\n\
    \        for(U i=0;i<n;++i) {\n            sum=plus(sum,power);moment=plus(moment,scale(power,i));\n\
    \            power=times(power,a);\n        }\n        const auto fast=semiring_power_sums(a,n,one,zero,plus,times,scale);\n\
    \        const auto generic=semiring_power_sums(a,n,one,zero,plus,times);\n  \
    \      assert(fast.power==power && fast.sum==sum && fast.index_sum==moment);\n\
    \        assert(generic.power==power && generic.sum==sum && generic.index_sum==moment);\n\
    \    }\n    {\n        constexpr U n=std::numeric_limits<U>::max();\n        const\
    \ auto s=semiring_power_sums(one,n,one,zero,plus,times,scale);\n        assert(s.power==one\
    \ && s.sum==scale(one,n) && s.index_sum==scale(one,n*((n-1)/2)));\n    }\n\n \
    \   using Status=ConjugateGradientStatus;\n    for(int it=0;it<750;++it) {\n \
    \       const std::size_t n=1+rng()%16;\n        std::vector<V> a(n,V(n));\n \
    \       for(std::size_t i=0;i<n;++i)\n            for(std::size_t j=0;j<i;++j)\
    \ a[i][j]=a[j][i]=R(int(rng()%9)-4);\n        for(std::size_t i=0;i<n;++i) {\n\
    \            a[i][i]=R(1+rng()%4);\n            for(std::size_t j=0;j<n;++j) if(i!=j)\
    \ a[i][i]+=std::abs(a[i][j]);\n        }\n        V x(n),initial(n);\n       \
    \ for(auto& v:x) v=R(int(rng()%15)-8);\n        for(auto& v:initial) v=R(int(rng()%13)-5);\n\
    \        const auto apply=[&](std::span<const R> y) {\n            V out(n);\n\
    \            for(std::size_t i=0;i<n;++i) out[i]=std::inner_product(a[i].begin(),a[i].end(),y.begin(),R{0});\n\
    \            return out;\n        };\n        const auto precond=[&](std::span<const\
    \ R> y) {\n            V out(n);\n            for(std::size_t i=0;i<n;++i) out[i]=y[i]/a[i][i];\n\
    \            return out;\n        };\n        const auto rhs=apply(x);\n     \
    \   ConjugateGradientOptions opt;\n        opt.relative_tolerance=1e-12L;opt.residual_refresh=7;\n\
    \        const auto got=preconditioned_conjugate_gradient(apply,precond,rhs,opt,initial);\n\
    \        assert(got.status==Status::Converged);\n        for(std::size_t i=0;i<n;++i)\
    \ assert(std::abs(got.x[i]-x[i])<1e-8L);\n        const auto rr=apply(got.x);\n\
    \        R actual=0;\n        for(std::size_t i=0;i<n;++i) actual=std::hypot(actual,rr[i]-rhs[i]);\n\
    \        assert(actual==got.residual_norm);\n    }\n    {\n        const std::size_t\
    \ n=100000;\n        const auto apply=[](std::span<const R> x) {\n           \
    \ V y(x.size());\n            for(std::size_t i=0;i<x.size();++i) y[i]=x[i]*(i+1);\n\
    \            return y;\n        };\n        const auto pre=[](std::span<const\
    \ R> x) {\n            V y(x.size());\n            for(std::size_t i=0;i<x.size();++i)\
    \ y[i]=x[i]/(i+1);\n            return y;\n        };\n        V exact(n,3);\n\
    \        const auto got=preconditioned_conjugate_gradient(apply,pre,apply(exact));\n\
    \        assert(got.status==Status::Converged && got.iterations==1 && got.x==exact);\n\
    \        const auto negative=[](std::span<const R> x) { return V{-x[0]}; };\n\
    \        assert(conjugate_gradient(negative,V{1}).status==Status::Breakdown);\n\
    \        ConjugateGradientOptions opt;\n        opt.max_iterations=0;\n      \
    \  assert(conjugate_gradient(apply,V{1},opt).status==Status::IterationLimit);\n\
    \        assert(conjugate_gradient(apply,V{0},opt).status==Status::Converged);\n\
    \    }\n}\n"
  code: "#include \"../daily/convolution/ntt998.hpp\"\n#include \"../daily/linear-algebra/PreconditionedConjugateGradient.hpp\"\
    \n#include \"../daily/linear-algebra/SemiringPowerSums.hpp\"\n#include \"../daily/math/EulerianNumbers.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/PartialBellPolynomials.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cmath>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <span>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using F=ModInt<101>;\nusing U=std::uint64_t;\nusing R=long double;\nusing V=std::vector<R>;\n\
    \nint main() {\n    std::mt19937_64 rng(500919);\n    for(std::size_t n=0;n<=9;++n)\
    \ {\n        std::vector<std::size_t> p(n);\n        std::iota(p.begin(),p.end(),0);\n\
    \        std::vector<U> want(n?n:1);\n        do {\n            std::size_t k=0;\n\
    \            for(std::size_t i=1;i<n;++i) k+=p[i-1]>p[i];\n            ++want[k];\n\
    \        } while(std::next_permutation(p.begin(),p.end()));\n        assert(eulerian_numbers<U>(n)==want);\n\
    \    }\n    const auto naive=[](const auto& a,const auto& b) {\n        std::vector<F>\
    \ c(a.size()+b.size()-1);\n        for(std::size_t i=0;i<a.size();++i) for(std::size_t\
    \ j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n    };\n    for(std::size_t\
    \ n=0;n<=99;++n) assert(eulerian_numbers_fast<F>(n,naive)==eulerian_numbers<F>(n));\n\
    \    bool bad=false;\n    try { (void)eulerian_numbers_fast<F>(100,naive); }\n\
    \    catch(const std::domain_error&) { bad=true; }\n    assert(bad);\n    {\n\
    \        constexpr std::size_t n=100000;\n        using N=ntt998::mint;\n    \
    \    const auto a=eulerian_numbers_fast<N>(n,ntt998::convolution);\n        N\
    \ sum=0,fact=1;\n        for(std::size_t i=0;i<n;++i) {\n            assert(a[i]==a[n-i-1]);\n\
    \            sum+=a[i];\n            fact*=N(i+1);\n        }\n        assert(sum==fact\
    \ && a.front()==N(1) && a.back()==N(1));\n        assert(a[1]==N(2).pow(n)-N(n+1));\n\
    \    }\n\n    const auto conv=[](std::span<const F> a,std::span<const F> b) {\n\
    \        std::vector<F> c(a.size()+b.size()-1);\n        for(std::size_t i=0;i<a.size();++i)\
    \ for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n\
    \    };\n    FormalPowerSeries<F,decltype(conv)> fps(conv);\n    for(int it=0;it<500;++it)\
    \ {\n        const std::size_t n=rng()%9,kmax=rng()%11;\n        std::vector<F>\
    \ w(rng()%9);\n        for(auto& x:w) x=F(rng()%7);\n        const auto got=partial_bell_polynomials<F>(w,n,kmax);\n\
    \        for(std::size_t m=0;m<=n;++m) {\n            std::vector<F> want(kmax+1);\n\
    \            std::vector<std::size_t> sizes;\n            const auto dfs=[&](auto&&\
    \ self,std::size_t label)->void {\n                if(label==m) {\n          \
    \          if(sizes.size()>kmax) return;\n                    F product=1;\n \
    \                   for(auto s:sizes) product*=s<=w.size()?w[s-1]:F(0);\n    \
    \                want[sizes.size()]+=product;\n                    return;\n \
    \               }\n                for(std::size_t j=0;j<sizes.size();++j) {\n\
    \                    ++sizes[j];self(self,label+1);--sizes[j];\n             \
    \   }\n                sizes.push_back(1);self(self,label+1);sizes.pop_back();\n\
    \            };\n            dfs(dfs,0);\n            assert(got[m]==want);\n\
    \        }\n        for(std::size_t k=0;k<=kmax;++k) {\n            const auto\
    \ column=partial_bell_column<F>(w,n,k,fps);\n            for(std::size_t m=0;m<=n;++m)\
    \ assert(column[m]==got[m][k]);\n        }\n    }\n    {\n        const std::vector<U>\
    \ weight(10,1);\n        const auto got=partial_bell_polynomials<U>(weight,10,10);\n\
    \        constexpr std::array<U,11> bell{1,1,2,5,15,52,203,877,4140,21147,115975};\n\
    \        for(std::size_t i=0;i<bell.size();++i)\n            assert(std::accumulate(got[i].begin(),got[i].end(),U{0})==bell[i]);\n\
    \    }\n\n    using Matrix=std::array<U,4>;\n    const auto plus=[](Matrix a,const\
    \ Matrix& b) {\n        for(std::size_t i=0;i<a.size();++i) a[i]+=b[i];\n    \
    \    return a;\n    };\n    const auto times=[](const Matrix& a,const Matrix&\
    \ b) {\n        Matrix out{};\n        for(std::size_t i=0;i<2;++i) for(std::size_t\
    \ j=0;j<2;++j)\n            for(std::size_t k=0;k<2;++k) out[i*2+j]+=a[i*2+k]*b[k*2+j];\n\
    \        return out;\n    };\n    const auto scale=[](Matrix a,U k) {\n      \
    \  for(auto& x:a) x*=k;\n        return a;\n    };\n    const Matrix one{1,0,0,1},zero{};\n\
    \    for(int t=0;t<1300;++t) {\n        const Matrix a{rng(),rng(),rng(),rng()};\n\
    \        const auto n=rng()%140;\n        auto power=one,sum=zero,moment=zero;\n\
    \        for(U i=0;i<n;++i) {\n            sum=plus(sum,power);moment=plus(moment,scale(power,i));\n\
    \            power=times(power,a);\n        }\n        const auto fast=semiring_power_sums(a,n,one,zero,plus,times,scale);\n\
    \        const auto generic=semiring_power_sums(a,n,one,zero,plus,times);\n  \
    \      assert(fast.power==power && fast.sum==sum && fast.index_sum==moment);\n\
    \        assert(generic.power==power && generic.sum==sum && generic.index_sum==moment);\n\
    \    }\n    {\n        constexpr U n=std::numeric_limits<U>::max();\n        const\
    \ auto s=semiring_power_sums(one,n,one,zero,plus,times,scale);\n        assert(s.power==one\
    \ && s.sum==scale(one,n) && s.index_sum==scale(one,n*((n-1)/2)));\n    }\n\n \
    \   using Status=ConjugateGradientStatus;\n    for(int it=0;it<750;++it) {\n \
    \       const std::size_t n=1+rng()%16;\n        std::vector<V> a(n,V(n));\n \
    \       for(std::size_t i=0;i<n;++i)\n            for(std::size_t j=0;j<i;++j)\
    \ a[i][j]=a[j][i]=R(int(rng()%9)-4);\n        for(std::size_t i=0;i<n;++i) {\n\
    \            a[i][i]=R(1+rng()%4);\n            for(std::size_t j=0;j<n;++j) if(i!=j)\
    \ a[i][i]+=std::abs(a[i][j]);\n        }\n        V x(n),initial(n);\n       \
    \ for(auto& v:x) v=R(int(rng()%15)-8);\n        for(auto& v:initial) v=R(int(rng()%13)-5);\n\
    \        const auto apply=[&](std::span<const R> y) {\n            V out(n);\n\
    \            for(std::size_t i=0;i<n;++i) out[i]=std::inner_product(a[i].begin(),a[i].end(),y.begin(),R{0});\n\
    \            return out;\n        };\n        const auto precond=[&](std::span<const\
    \ R> y) {\n            V out(n);\n            for(std::size_t i=0;i<n;++i) out[i]=y[i]/a[i][i];\n\
    \            return out;\n        };\n        const auto rhs=apply(x);\n     \
    \   ConjugateGradientOptions opt;\n        opt.relative_tolerance=1e-12L;opt.residual_refresh=7;\n\
    \        const auto got=preconditioned_conjugate_gradient(apply,precond,rhs,opt,initial);\n\
    \        assert(got.status==Status::Converged);\n        for(std::size_t i=0;i<n;++i)\
    \ assert(std::abs(got.x[i]-x[i])<1e-8L);\n        const auto rr=apply(got.x);\n\
    \        R actual=0;\n        for(std::size_t i=0;i<n;++i) actual=std::hypot(actual,rr[i]-rhs[i]);\n\
    \        assert(actual==got.residual_norm);\n    }\n    {\n        const std::size_t\
    \ n=100000;\n        const auto apply=[](std::span<const R> x) {\n           \
    \ V y(x.size());\n            for(std::size_t i=0;i<x.size();++i) y[i]=x[i]*(i+1);\n\
    \            return y;\n        };\n        const auto pre=[](std::span<const\
    \ R> x) {\n            V y(x.size());\n            for(std::size_t i=0;i<x.size();++i)\
    \ y[i]=x[i]/(i+1);\n            return y;\n        };\n        V exact(n,3);\n\
    \        const auto got=preconditioned_conjugate_gradient(apply,pre,apply(exact));\n\
    \        assert(got.status==Status::Converged && got.iterations==1 && got.x==exact);\n\
    \        const auto negative=[](std::span<const R> x) { return V{-x[0]}; };\n\
    \        assert(conjugate_gradient(negative,V{1}).status==Status::Breakdown);\n\
    \        ConjugateGradientOptions opt;\n        opt.max_iterations=0;\n      \
    \  assert(conjugate_gradient(apply,V{1},opt).status==Status::IterationLimit);\n\
    \        assert(conjugate_gradient(apply,V{0},opt).status==Status::Converged);\n\
    \    }\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/linear-algebra/PreconditionedConjugateGradient.hpp
  - daily/linear-algebra/SemiringPowerSums.hpp
  - daily/math/EulerianNumbers.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/PartialBellPolynomials.hpp
  - daily/fps/FormalPowerSeries.hpp
  isVerificationFile: false
  path: tests/daily_counts_and_cg.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_counts_and_cg.cpp
layout: document
redirect_from:
- /library/tests/daily_counts_and_cg.cpp
- /library/tests/daily_counts_and_cg.cpp.html
title: tests/daily_counts_and_cg.cpp
---
