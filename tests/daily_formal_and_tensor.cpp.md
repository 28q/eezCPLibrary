---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/fps/ImplicitAlgebraicSeries.hpp
    title: "\u4EE3\u6570\u65B9\u7A0B\u5F0F\u3092\u6E80\u305F\u3059\u5F62\u5F0F\u7684\
      \u51AA\u7D1A\u6570"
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
  - icon: ':warning:'
    path: daily/math/PerfectPowerPairs.hpp
    title: "\u7A4D\u304C\u5B8C\u5168\u51AA\u306B\u306A\u308B\u7B26\u53F7\u4ED8\u304D\
      \u6574\u6570\u306E\u7D44\u6570"
  - icon: ':warning:'
    path: daily/math/TensorGridInterpolation.hpp
    title: "\u76F4\u7A4D\u683C\u5B50\u304B\u3089\u306E\u591A\u5909\u6570\u88DC\u9593\
      \u3068\u52FE\u914D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/FormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Convolution accepts two spans and returns their\
    \ ordinary product.\ntemplate<class F,class Convolution>\nclass FormalPowerSeries\
    \ {\npublic:\n    using Poly=std::vector<F>;\nprivate:\n    Convolution conv_;\n\
    \    static std::size_t grow(std::size_t m,std::size_t n) { return m+std::min(m,n-m);\
    \ }\n\n    static F inv_unit(F a) {\n        if(a==F{0}) throw std::domain_error(\"\
    zero FPS denominator\");\n        const F inv=[&] {\n            if constexpr(requires\
    \ { a.inv(); }) return a.inv();\n            else return F{1}/a;\n        }();\n\
    \        if(!(a*inv==F{1})) throw std::domain_error(\"FPS denominator is not a\
    \ unit\");\n        return inv;\n    }\n\n    static F scalar_power(F a,std::uint64_t\
    \ k) {\n        F r{1};\n        while(k) {\n            if(k&1) r=r*a;\n    \
    \        k>>=1;\n            if(k) a=a*a;\n        }\n        return r;\n    }\n\
    \n    static Poly integer_inverses(std::size_t n) {\n        Poly r(n,F{1});\n\
    \        if(n<=1) return r;\n        for(std::size_t i=1;i<n;++i) r[i]=r[i-1]*static_cast<F>(i);\n\
    \        auto inv=inv_unit(r.back());\n        for(auto i=n-1;i>0;--i) {\n   \
    \         r[i]=r[i-1]*inv;\n            inv=inv*static_cast<F>(i);\n        }\n\
    \        return r;\n    }\n\n    Poly log_with(std::span<const F> a,std::span<const\
    \ F> divisions,std::size_t n) {\n        Poly result(n,F{0});\n        if(n<=1)\
    \ return result;\n        Poly derivative(std::min(n,a.size())-1,F{0});\n    \
    \    for(std::size_t i=1;i<=derivative.size();++i) derivative[i-1]=a[i]*static_cast<F>(i);\n\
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
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/fps/ImplicitAlgebraicSeries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/ImplicitAlgebraicSeries.hpp.html\n\
    #line 8 \"daily/fps/ImplicitAlgebraicSeries.hpp\"\n\nnamespace eez::daily {\n\n\
    // Find y(x) with y(0)=constant and sum_j coeff[j](x)*y(x)^j=0.\n// The derivative\
    \ with respect to y at (0,constant) must be a unit.\ntemplate<class F,class Conv>\n\
    std::vector<F> implicit_algebraic_series(\n    FormalPowerSeries<F,Conv>& ops,const\
    \ std::vector<std::vector<F>>& coeff,F constant,\n    std::size_t n) {\n    using\
    \ Poly=std::vector<F>;\n    if(!n) return {};\n    F value{0}, derivative{0};\n\
    \    for(auto j=coeff.size();j-- >0;) {\n        derivative=derivative*constant+value;\n\
    \        value=value*constant+(coeff[j].empty()?F{0}:coeff[j][0]);\n    }\n  \
    \  if(!(value==F{0})) throw std::invalid_argument(\"specified constant is not\
    \ a root\");\n    (void)ops.inverse(Poly{derivative},1);\n    Poly y{constant};\n\
    \    while(y.size()<n) {\n        const auto m=y.size()+std::min(y.size(),n-y.size());\n\
    \        Poly f,d;\n        for(auto j=coeff.size();j-- >0;) {\n            d=ops.multiply(d,y,m);\n\
    \            for(std::size_t i=0;i<f.size();++i) d[i]=d[i]+f[i];\n           \
    \ f=ops.multiply(f,y,m);\n            for(std::size_t i=0;i<std::min(m,coeff[j].size());++i)\
    \ f[i]=f[i]+coeff[j][i];\n        }\n        const auto correction=ops.multiply(f,ops.inverse(d,m),m);\n\
    \        y.resize(m,F{0});\n        for(std::size_t i=0;i<m;++i) y[i]=y[i]-correction[i];\n\
    \    }\n    return y;\n}\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2\
    \ \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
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
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PerfectPowerPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PerfectPowerPairs.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #line 4 \"daily/math/Factor64.hpp\"\n#include <array>\n#include <bit>\n#line 8\
    \ \"daily/math/Factor64.hpp\"\n#include <numeric>\n#line 11 \"daily/math/Factor64.hpp\"\
    \n\nnamespace eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\n\
    inline constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31,\
    \ 37};\ninline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U\
    \ a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U\
    \ pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n\
    \        if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U&\
    \ s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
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
    \    return result;\n}\n} // namespace eez::daily\n#line 7 \"daily/math/PerfectPowerPairs.hpp\"\
    \n#include <map>\n#line 12 \"daily/math/PerfectPowerPairs.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Counts i<j whose product is a kth power of a signed integer, including\
    \ zero.\ninline std::uint64_t perfect_power_pairs(std::span<const std::int64_t>\
    \ a,unsigned k) {\n    using U=std::uint64_t;\n    using Key=std::vector<std::pair<U,unsigned>>;\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n    if(!k)\
    \ throw std::invalid_argument(\"perfect power exponent zero\");\n    std::map<U,std::pair<Key,Key>>\
    \ cache;\n    std::map<std::pair<bool,Key>,U> seen;\n    U count=0,zeroes=0,prior=0;\n\
    \    const auto add=[&](U x) {\n        if(x>std::numeric_limits<U>::max()-count)\
    \ throw std::overflow_error(\"perfect power pair count overflows\");\n       \
    \ count+=x;\n    };\n    for(const auto x:a) {\n        if(k==1 || !x) { add(prior);++zeroes;\
    \ }\n        else {\n            add(zeroes);\n            const bool sign=(x<0\
    \ && k%2==0);\n            const U m=x<0?U{0}-static_cast<U>(x):static_cast<U>(x);\n\
    \            if(k<=126 || m==1) {\n                const auto [it,fresh]=cache.try_emplace(m);\n\
    \                if(fresh && m>1) {\n                    const auto p=factorize_64(m);\n\
    \                    for(std::size_t i=0;i<p.size();) {\n                    \
    \    auto j=i+1;\n                        while(j<p.size() && p[j]==p[i]) ++j;\n\
    \                        const auto r=static_cast<unsigned>(j-i)%k;\n        \
    \                if(r) { it->second.first.push_back({p[i],r});it->second.second.push_back({p[i],k-r});\
    \ }\n                        i=j;\n                    }\n                }\n\
    \                const auto other=seen.find({sign,it->second.second});\n     \
    \           if(other!=seen.end()) add(other->second);\n                ++seen[{sign,it->second.first}];\n\
    \            }\n        }\n        ++prior;\n    }\n    return count;\n}\n}  //\
    \ namespace eez::daily\n#line 2 \"daily/math/TensorGridInterpolation.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/TensorGridInterpolation.hpp.html\n\
    #line 9 \"daily/math/TensorGridInterpolation.hpp\"\n\nnamespace eez::daily {\n\
    \ntemplate<class F>\nclass TensorGridInterpolation {\n    std::vector<std::vector<F>>\
    \ nodes_,weight_;\n    std::vector<F> grid_;\n\n    static F unit_inverse(F x)\
    \ {\n        if(x==F{0}) throw std::invalid_argument(\"duplicate tensor interpolation\
    \ node\");\n        const F u=[&] {\n            if constexpr(requires { x.inv();\
    \ }) return x.inv();\n            else return F{1}/x;\n        }();\n        if(!(x*u==F{1}))\
    \ throw std::invalid_argument(\"nonunit tensor node difference\");\n        return\
    \ u;\n    }\n\npublic:\n    struct ValueGradient { F value; std::vector<F> gradient;\
    \ };\n\n    TensorGridInterpolation(std::vector<std::vector<F>> nodes,std::vector<F>\
    \ grid)\n        : nodes_(std::move(nodes)),weight_(nodes_.size()),grid_(std::move(grid))\
    \ {\n        std::size_t volume=1;\n        for(const auto& x:nodes_) {\n    \
    \        if(x.empty()) throw std::invalid_argument(\"empty interpolation axis\"\
    );\n            if(x.size()>std::numeric_limits<std::size_t>::max()/volume)\n\
    \                throw std::length_error(\"tensor volume overflows\");\n     \
    \       volume*=x.size();\n        }\n        if(volume!=grid_.size()) throw std::invalid_argument(\"\
    tensor volume mismatch\");\n        for(std::size_t axis=0;axis<nodes_.size();++axis)\
    \ {\n            const auto& x=nodes_[axis];\n            auto& w=weight_[axis];\n\
    \            w.resize(x.size());\n            for(std::size_t i=0;i<x.size();++i)\
    \ {\n                F den{1};\n                for(std::size_t j=0;j<x.size();++j)\
    \ if(i!=j) den=den*(x[i]-x[j]);\n                w[i]=unit_inverse(den);\n   \
    \         }\n        }\n    }\n\n    ValueGradient evaluate(std::span<const F>\
    \ point) const {\n        const auto d=nodes_.size();\n        if(d!=point.size())\
    \ throw std::invalid_argument(\"tensor query dimension mismatch\");\n        std::vector<std::vector<F>>\
    \ val(d),deriv(d);\n        for(std::size_t a=0;a<d;++a) {\n            const\
    \ auto n=nodes_[a].size();\n            val[a].resize(n);deriv[a].resize(n);\n\
    \            std::vector<F> pref(n+1,F{1}),diff(n+1,F{0});\n            for(std::size_t\
    \ i=0;i<n;++i) {\n                const auto t=point[a]-nodes_[a][i];\n      \
    \          pref[i+1]=pref[i]*t;\n                diff[i+1]=diff[i]*t+pref[i];\n\
    \            }\n            F tail{1},dtail{0};\n            for(auto i=n;i--\
    \ >0;) {\n                const auto w=weight_[a][i],t=point[a]-nodes_[a][i];\n\
    \                val[a][i]=pref[i]*tail*w;\n                deriv[a][i]=(diff[i]*tail+pref[i]*dtail)*w;\n\
    \                dtail=dtail*t+tail;\n                tail=tail*t;\n         \
    \   }\n        }\n        ValueGradient out{F{0},std::vector<F>(d,F{0})};\n  \
    \      std::vector<std::size_t> idx(d);\n        std::vector<F> left(d+1,F{1});\n\
    \        for(std::size_t i=0;i<grid_.size();++i) {\n            auto q=i;\n  \
    \          for(auto a=d;a-- >0;) { idx[a]=q%nodes_[a].size();q/=nodes_[a].size();\
    \ }\n            for(std::size_t a=0;a<d;++a) left[a+1]=left[a]*val[a][idx[a]];\n\
    \            out.value=out.value+grid_[i]*left.back();\n            F right=grid_[i];\n\
    \            for(auto a=d;a-- >0;) {\n                out.gradient[a]=out.gradient[a]+left[a]*deriv[a][idx[a]]*right;\n\
    \                right=right*val[a][idx[a]];\n            }\n        }\n     \
    \   return out;\n    }\n};\n}  // namespace eez::daily\n#line 7 \"tests/daily_formal_and_tensor.cpp\"\
    \n#include <cassert>\n#line 12 \"tests/daily_formal_and_tensor.cpp\"\n#include\
    \ <random>\n#line 15 \"tests/daily_formal_and_tensor.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing F=ModInt<101>;\nusing P=std::vector<F>;\n\ntemplate<class\
    \ T>\nstd::vector<T> brute_product(std::span<const T> a,std::span<const T> b,std::size_t\
    \ n) {\n    std::vector<T> c(n,T{0});\n    for(std::size_t i=0;i<std::min(a.size(),n);++i)\n\
    \        for(std::size_t j=0;j<std::min(b.size(),n-i);++j) c[i+j]+=a[i]*b[j];\n\
    \    return c;\n}\n\nbool is_power(std::int64_t x,unsigned k) {\n    if(x==0)\
    \ return true;\n    if(x<0 && k%2==0) return false;\n    auto a=static_cast<std::uint64_t>(x<0?-x:x);\n\
    \    if(k==1 || a==1) return true;\n    for(std::uint64_t b=2;b<=a/b;++b) {\n\
    \        auto p=std::uint64_t{1};\n        for(unsigned i=0;i<k;++i) {\n     \
    \       if(p>a/b) { p=0;break; }\n            p*=b;\n        }\n        if(p==a)\
    \ return true;\n    }\n    return false;\n}\n\nint main() {\n    auto conv=[](std::span<const\
    \ F> a,std::span<const F> b) {\n        return brute_product(a,b,a.size()+b.size()-1);\n\
    \    };\n    auto sqrt=[](F x)->std::optional<F> {\n        for(unsigned i=0;i<101;++i)\
    \ if(F(i)*F(i)==x) return F(i);\n        return std::nullopt;\n    };\n    FormalPowerSeries<F,decltype(conv)>\
    \ fps(conv);\n    std::mt19937 rng(77178);\n    for(int it=0;it<700;++it) {\n\
    \        const std::size_t n=1+rng()%42;\n        P a(n),g(n),inverse(n);\n  \
    \      for(auto& x:a) x=F(rng()%101);\n        a[0]=0;g[0]=1;\n        for(std::size_t\
    \ i=1;i<n;++i) {\n            for(std::size_t j=1;j<=i;++j) g[i]+=F(j)*a[j]*g[i-j];\n\
    \            g[i]/=F(i);\n        }\n        assert(fps.exponential(a,n)==g);\n\
    \        assert(fps.logarithm(g,n)==a);\n        a[0]=1+rng()%100;\n        inverse[0]=a[0].inv();\n\
    \        for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<=i;++j)\
    \ inverse[i]-=a[j]*inverse[i-j];\n            inverse[i]*=inverse[0];\n      \
    \  }\n        assert(fps.inverse(a,n)==inverse);\n        const auto zero=std::min<std::size_t>(n,rng()%5);\n\
    \        std::fill_n(a.begin(),zero,F{0});\n        const auto k=rng()%13;\n \
    \       P want{1};want.resize(n);\n        for(unsigned j=0;j<k;++j) want=brute_product<F>(want,a,n);\n\
    \        assert(fps.power(a,k,n)==want);\n        if(zero) assert(fps.power(a,std::numeric_limits<std::uint64_t>::max(),n)==P(n));\n\
    \        const auto sq=brute_product<F>(a,a,n);\n        const auto r=fps.square_root(sq,n,sqrt);\n\
    \        assert(r && brute_product<F>(*r,*r,n)==sq);\n    }\n    assert(!fps.square_root(P{0,1},2,sqrt));\n\
    \    assert(!fps.square_root(P{2},1,sqrt));\n    assert(fps.square_root(P{},3,sqrt).value()==P(3,F(0)));\n\
    \    assert(fps.power(P{},0,3)==P({1,0,0}));\n    {\n        using R=ModInt<8>;\n\
    \        auto mult=[](std::span<const R> a,std::span<const R> b) {\n         \
    \   return brute_product(a,b,a.size()+b.size()-1);\n        };\n        FormalPowerSeries<R,decltype(mult)>\
    \ r(mult);\n        const std::vector<R> a{3,7,2,4,1,5};\n        auto expected=brute_product<R>(a,r.inverse(a,a.size()),a.size());\n\
    \        assert(expected==std::vector<R>({1,0,0,0,0,0}));\n        bool rejected=false;\n\
    \        try { (void)r.logarithm(std::vector<R>{1,1},5); }\n        catch(const\
    \ std::domain_error&) { rejected=true; }\n        assert(rejected);\n        const\
    \ std::vector<std::vector<R>> f{{0,1},{1},{1}};\n        const auto y=implicit_algebraic_series(r,f,R{0},30);\n\
    \        const auto sq=brute_product<R>(y,y,30);\n        for(std::size_t i=0;i<y.size();++i)\
    \ assert(sq[i]+y[i]+R(i==1)==R(0));\n    }\n    for(int it=0;it<450;++it) {\n\
    \        const std::size_t n=1+rng()%23,d=1+rng()%5;\n        P y(n);\n      \
    \  for(auto& x:y) x=F(rng()%101);\n        std::vector<P> f(d+1,P(n));\n     \
    \   F dc=0;\n        for(std::size_t j=1;j<=d;++j) {\n            for(auto& x:f[j])\
    \ x=F(rng()%101);\n            dc+=F(j)*f[j][0]*y[0].pow(j-1);\n        }\n  \
    \      if(dc==F(0)) f[1][0]+=1;\n        P yi{1};\n        for(std::size_t j=1;j<=d;++j)\
    \ {\n            yi=brute_product<F>(yi,y,n);\n            const auto t=brute_product<F>(f[j],yi,n);\n\
    \            for(std::size_t i=0;i<n;++i) f[0][i]-=t[i];\n        }\n        assert(implicit_algebraic_series(fps,f,y[0],n)==y);\n\
    \    }\n\n    for(int it=0;it<400;++it) {\n        const std::size_t d=rng()%5;\n\
    \        std::vector<P> axes(d);\n        std::size_t volume=1;\n        for(auto&\
    \ axis:axes) {\n            axis.resize(1+rng()%4);\n            const auto b=rng()%101;\n\
    \            for(std::size_t i=0;i<axis.size();++i) axis[i]=F(b+i*17);\n     \
    \       volume*=axis.size();\n        }\n        P coefficient(volume),grid(volume);\n\
    \        for(auto& x:coefficient) x=F(rng()%101);\n        const auto point_at=[&](std::size_t\
    \ i) {\n            P pt(d);\n            for(auto a=d;a-- >0;) { pt[a]=axes[a][i%axes[a].size()];i/=axes[a].size();\
    \ }\n            return pt;\n        };\n        const auto truth=[&](const P&\
    \ x,std::size_t derivative) {\n            F ans=0;\n            for(std::size_t\
    \ i=0;i<volume;++i) {\n                auto q=i;\n                F product=coefficient[i];\n\
    \                for(auto j=d;j-- >0;) {\n                    const auto e=q%axes[j].size();\n\
    \                    q/=axes[j].size();\n                    if(j==derivative)\
    \ product=e?product*F(e)*x[j].pow(e-1):F(0);\n                    else product*=x[j].pow(e);\n\
    \                }\n                ans+=product;\n            }\n           \
    \ return ans;\n        };\n        for(std::size_t i=0;i<volume;++i) grid[i]=truth(point_at(i),d);\n\
    \        const TensorGridInterpolation<F> t(axes,grid);\n        for(auto i:{0U,1U,2U,3U,4U})\
    \ {\n            auto pt=point_at(rng()%volume);\n            if(i && d) pt[rng()%d]=F(rng()%101);\n\
    \            const auto vg=t.evaluate(pt);\n            assert(vg.value==truth(pt,d));\n\
    \            for(std::size_t j=0;j<d;++j) assert(vg.gradient[j]==truth(pt,j));\n\
    \        }\n    }\n\n    for(int it=0;it<1300;++it) {\n        std::vector<std::int64_t>\
    \ a(rng()%32);\n        for(auto& x:a) x=static_cast<int>(rng()%81)-40;\n    \
    \    for(unsigned k=1;k<=9;++k) {\n            std::uint64_t count=0;\n      \
    \      for(std::size_t i=0;i<a.size();++i)\n                for(std::size_t j=0;j<i;++j)\
    \ count+=is_power(a[i]*a[j],k);\n            assert(perfect_power_pairs(a,k)==count);\n\
    \        }\n    }\n    {\n        const auto min=std::numeric_limits<std::int64_t>::min();\n\
    \        const std::vector<std::int64_t> a{min,min,2,-2,0,1,-1};\n        assert(perfect_power_pairs(a,126)==7);\n\
    \        assert(perfect_power_pairs(a,127)==7);\n        assert(perfect_power_pairs(a,128)==6);\n\
    \        const std::vector<std::int64_t> b{min,-2,2};\n        assert(perfect_power_pairs(b,64)==1);\n\
    \    }\n}\n"
  code: "#include \"../daily/fps/FormalPowerSeries.hpp\"\n#include \"../daily/fps/ImplicitAlgebraicSeries.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/PerfectPowerPairs.hpp\"\
    \n#include \"../daily/math/TensorGridInterpolation.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <random>\n#include <span>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing F=ModInt<101>;\nusing P=std::vector<F>;\n\n\
    template<class T>\nstd::vector<T> brute_product(std::span<const T> a,std::span<const\
    \ T> b,std::size_t n) {\n    std::vector<T> c(n,T{0});\n    for(std::size_t i=0;i<std::min(a.size(),n);++i)\n\
    \        for(std::size_t j=0;j<std::min(b.size(),n-i);++j) c[i+j]+=a[i]*b[j];\n\
    \    return c;\n}\n\nbool is_power(std::int64_t x,unsigned k) {\n    if(x==0)\
    \ return true;\n    if(x<0 && k%2==0) return false;\n    auto a=static_cast<std::uint64_t>(x<0?-x:x);\n\
    \    if(k==1 || a==1) return true;\n    for(std::uint64_t b=2;b<=a/b;++b) {\n\
    \        auto p=std::uint64_t{1};\n        for(unsigned i=0;i<k;++i) {\n     \
    \       if(p>a/b) { p=0;break; }\n            p*=b;\n        }\n        if(p==a)\
    \ return true;\n    }\n    return false;\n}\n\nint main() {\n    auto conv=[](std::span<const\
    \ F> a,std::span<const F> b) {\n        return brute_product(a,b,a.size()+b.size()-1);\n\
    \    };\n    auto sqrt=[](F x)->std::optional<F> {\n        for(unsigned i=0;i<101;++i)\
    \ if(F(i)*F(i)==x) return F(i);\n        return std::nullopt;\n    };\n    FormalPowerSeries<F,decltype(conv)>\
    \ fps(conv);\n    std::mt19937 rng(77178);\n    for(int it=0;it<700;++it) {\n\
    \        const std::size_t n=1+rng()%42;\n        P a(n),g(n),inverse(n);\n  \
    \      for(auto& x:a) x=F(rng()%101);\n        a[0]=0;g[0]=1;\n        for(std::size_t\
    \ i=1;i<n;++i) {\n            for(std::size_t j=1;j<=i;++j) g[i]+=F(j)*a[j]*g[i-j];\n\
    \            g[i]/=F(i);\n        }\n        assert(fps.exponential(a,n)==g);\n\
    \        assert(fps.logarithm(g,n)==a);\n        a[0]=1+rng()%100;\n        inverse[0]=a[0].inv();\n\
    \        for(std::size_t i=1;i<n;++i) {\n            for(std::size_t j=1;j<=i;++j)\
    \ inverse[i]-=a[j]*inverse[i-j];\n            inverse[i]*=inverse[0];\n      \
    \  }\n        assert(fps.inverse(a,n)==inverse);\n        const auto zero=std::min<std::size_t>(n,rng()%5);\n\
    \        std::fill_n(a.begin(),zero,F{0});\n        const auto k=rng()%13;\n \
    \       P want{1};want.resize(n);\n        for(unsigned j=0;j<k;++j) want=brute_product<F>(want,a,n);\n\
    \        assert(fps.power(a,k,n)==want);\n        if(zero) assert(fps.power(a,std::numeric_limits<std::uint64_t>::max(),n)==P(n));\n\
    \        const auto sq=brute_product<F>(a,a,n);\n        const auto r=fps.square_root(sq,n,sqrt);\n\
    \        assert(r && brute_product<F>(*r,*r,n)==sq);\n    }\n    assert(!fps.square_root(P{0,1},2,sqrt));\n\
    \    assert(!fps.square_root(P{2},1,sqrt));\n    assert(fps.square_root(P{},3,sqrt).value()==P(3,F(0)));\n\
    \    assert(fps.power(P{},0,3)==P({1,0,0}));\n    {\n        using R=ModInt<8>;\n\
    \        auto mult=[](std::span<const R> a,std::span<const R> b) {\n         \
    \   return brute_product(a,b,a.size()+b.size()-1);\n        };\n        FormalPowerSeries<R,decltype(mult)>\
    \ r(mult);\n        const std::vector<R> a{3,7,2,4,1,5};\n        auto expected=brute_product<R>(a,r.inverse(a,a.size()),a.size());\n\
    \        assert(expected==std::vector<R>({1,0,0,0,0,0}));\n        bool rejected=false;\n\
    \        try { (void)r.logarithm(std::vector<R>{1,1},5); }\n        catch(const\
    \ std::domain_error&) { rejected=true; }\n        assert(rejected);\n        const\
    \ std::vector<std::vector<R>> f{{0,1},{1},{1}};\n        const auto y=implicit_algebraic_series(r,f,R{0},30);\n\
    \        const auto sq=brute_product<R>(y,y,30);\n        for(std::size_t i=0;i<y.size();++i)\
    \ assert(sq[i]+y[i]+R(i==1)==R(0));\n    }\n    for(int it=0;it<450;++it) {\n\
    \        const std::size_t n=1+rng()%23,d=1+rng()%5;\n        P y(n);\n      \
    \  for(auto& x:y) x=F(rng()%101);\n        std::vector<P> f(d+1,P(n));\n     \
    \   F dc=0;\n        for(std::size_t j=1;j<=d;++j) {\n            for(auto& x:f[j])\
    \ x=F(rng()%101);\n            dc+=F(j)*f[j][0]*y[0].pow(j-1);\n        }\n  \
    \      if(dc==F(0)) f[1][0]+=1;\n        P yi{1};\n        for(std::size_t j=1;j<=d;++j)\
    \ {\n            yi=brute_product<F>(yi,y,n);\n            const auto t=brute_product<F>(f[j],yi,n);\n\
    \            for(std::size_t i=0;i<n;++i) f[0][i]-=t[i];\n        }\n        assert(implicit_algebraic_series(fps,f,y[0],n)==y);\n\
    \    }\n\n    for(int it=0;it<400;++it) {\n        const std::size_t d=rng()%5;\n\
    \        std::vector<P> axes(d);\n        std::size_t volume=1;\n        for(auto&\
    \ axis:axes) {\n            axis.resize(1+rng()%4);\n            const auto b=rng()%101;\n\
    \            for(std::size_t i=0;i<axis.size();++i) axis[i]=F(b+i*17);\n     \
    \       volume*=axis.size();\n        }\n        P coefficient(volume),grid(volume);\n\
    \        for(auto& x:coefficient) x=F(rng()%101);\n        const auto point_at=[&](std::size_t\
    \ i) {\n            P pt(d);\n            for(auto a=d;a-- >0;) { pt[a]=axes[a][i%axes[a].size()];i/=axes[a].size();\
    \ }\n            return pt;\n        };\n        const auto truth=[&](const P&\
    \ x,std::size_t derivative) {\n            F ans=0;\n            for(std::size_t\
    \ i=0;i<volume;++i) {\n                auto q=i;\n                F product=coefficient[i];\n\
    \                for(auto j=d;j-- >0;) {\n                    const auto e=q%axes[j].size();\n\
    \                    q/=axes[j].size();\n                    if(j==derivative)\
    \ product=e?product*F(e)*x[j].pow(e-1):F(0);\n                    else product*=x[j].pow(e);\n\
    \                }\n                ans+=product;\n            }\n           \
    \ return ans;\n        };\n        for(std::size_t i=0;i<volume;++i) grid[i]=truth(point_at(i),d);\n\
    \        const TensorGridInterpolation<F> t(axes,grid);\n        for(auto i:{0U,1U,2U,3U,4U})\
    \ {\n            auto pt=point_at(rng()%volume);\n            if(i && d) pt[rng()%d]=F(rng()%101);\n\
    \            const auto vg=t.evaluate(pt);\n            assert(vg.value==truth(pt,d));\n\
    \            for(std::size_t j=0;j<d;++j) assert(vg.gradient[j]==truth(pt,j));\n\
    \        }\n    }\n\n    for(int it=0;it<1300;++it) {\n        std::vector<std::int64_t>\
    \ a(rng()%32);\n        for(auto& x:a) x=static_cast<int>(rng()%81)-40;\n    \
    \    for(unsigned k=1;k<=9;++k) {\n            std::uint64_t count=0;\n      \
    \      for(std::size_t i=0;i<a.size();++i)\n                for(std::size_t j=0;j<i;++j)\
    \ count+=is_power(a[i]*a[j],k);\n            assert(perfect_power_pairs(a,k)==count);\n\
    \        }\n    }\n    {\n        const auto min=std::numeric_limits<std::int64_t>::min();\n\
    \        const std::vector<std::int64_t> a{min,min,2,-2,0,1,-1};\n        assert(perfect_power_pairs(a,126)==7);\n\
    \        assert(perfect_power_pairs(a,127)==7);\n        assert(perfect_power_pairs(a,128)==6);\n\
    \        const std::vector<std::int64_t> b{min,-2,2};\n        assert(perfect_power_pairs(b,64)==1);\n\
    \    }\n}\n"
  dependsOn:
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/ImplicitAlgebraicSeries.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/PerfectPowerPairs.hpp
  - daily/math/Factor64.hpp
  - daily/math/TensorGridInterpolation.hpp
  isVerificationFile: false
  path: tests/daily_formal_and_tensor.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_formal_and_tensor.cpp
layout: document
redirect_from:
- /library/tests/daily_formal_and_tensor.cpp
- /library/tests/daily_formal_and_tensor.cpp.html
title: tests/daily_formal_and_tensor.cpp
---
