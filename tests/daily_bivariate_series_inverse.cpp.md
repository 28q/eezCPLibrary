---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/BivariateSeriesInverse.hpp
    title: "2 \u5909\u6570\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/BivariateSeriesInverse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/BivariateSeriesInverse.hpp.html\n\
    #line 2 \"daily/fps/FormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html\n\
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
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 6 \"daily/fps/BivariateSeriesInverse.hpp\"\
    \n#include <limits>\n#line 10 \"daily/fps/BivariateSeriesInverse.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Return 1/f modulo (x^height,y^width). Input and output use\
    \ row-major x then y.\ntemplate<class Field,class Convolution>\nstd::vector<Field>\
    \ bivariate_series_inverse(std::span<const Field> f,std::size_t height,\n    \
    \                                         std::size_t width,Convolution&& convolution)\
    \ {\n    using V=std::vector<Field>;\n    const auto max=std::numeric_limits<std::size_t>::max();\n\
    \    if (width&&height>max/width) throw std::length_error(\"bivariate series size\"\
    );\n    if (f.size()!=height*width) throw std::invalid_argument(\"bivariate series\
    \ shape\");\n    if (f.empty()) return {};\n    const bool transpose=width>height;\n\
    \    V transposed;\n    if (transpose) {\n        transposed.resize(f.size());\n\
    \        for (std::size_t i=0;i<height;++i)\n            for (std::size_t j=0;j<width;++j)\
    \ transposed[j*height+i]=f[i*width+j];\n        f=transposed;\n        std::swap(height,width);\n\
    \    }\n    if (width>max/2+1) throw std::length_error(\"bivariate packing stride\"\
    );\n    const auto stride=width+(width-1);\n    if (height-1>(max-width)/stride)\
    \ throw std::length_error(\"bivariate packed size\");\n    const auto packed_size=[&](std::size_t\
    \ rows) { return (rows-1)*stride+width; };\n    auto convolve=[&](std::span<const\
    \ Field> a,std::span<const Field> b) {\n        if (!a.empty()&&a.size()-1>max-b.size())\
    \ throw std::length_error(\"bivariate convolution size\");\n        return convolution(a,b);\n\
    \    };\n    FormalPowerSeries<Field,decltype(convolve)> univariate(convolve);\n\
    \    if (width==1) return univariate.inverse(f,height);\n    V g=univariate.inverse(f.first(width),width);\n\
    \    const auto pack=[&](std::span<const Field> a,std::size_t rows) {\n      \
    \  V packed(packed_size(rows));\n        for (std::size_t i=0;i<rows;++i)\n  \
    \          std::copy_n(a.data()+i*width,width,packed.data()+i*stride);\n     \
    \   return packed;\n    };\n    for (std::size_t ready=1;ready<height;) {\n  \
    \      const auto count=std::min(ready,height-ready),next=ready+count;\n     \
    \   const auto b=pack(g,ready);\n        V error(packed_size(count));\n      \
    \  {\n            auto product=convolve(pack(f,next),b);\n            product.resize(packed_size(next),Field{});\n\
    \            for (std::size_t i=0;i<count;++i)\n                for (std::size_t\
    \ j=0;j<width;++j)\n                    error[i*stride+j]=Field{}-product[(ready+i)*stride+j];\n\
    \        }\n        auto append=convolve(b,error);\n        append.resize(packed_size(count),Field{});\n\
    \        g.resize(next*width);\n        for (std::size_t i=0;i<count;++i)\n  \
    \          std::copy_n(append.data()+i*stride,width,g.data()+(ready+i)*width);\n\
    \        ready=next;\n    }\n    if (!transpose) return g;\n    for (std::size_t\
    \ i=0;i<height;++i)\n        for (std::size_t j=0;j<width;++j) transposed[j*height+i]=g[i*width+j];\n\
    \    return transposed;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#line\
    \ 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n#line\
    \ 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\nusing\
    \ u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"tests/daily_bivariate_series_inverse.cpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n\nusing namespace\
    \ eez::daily;\n\ntemplate<class F>\nstd::vector<F> slow_conv(std::span<const F>\
    \ a,std::span<const F> b) {\n    if (a.empty()||b.empty()) return {};\n    std::vector<F>\
    \ out(a.size()+b.size()-1);\n    for (std::size_t i=0;i<a.size();++i)\n      \
    \  for (std::size_t j=0;j<b.size();++j) out[i+j]+=a[i]*b[j];\n    return out;\n\
    }\n\ntemplate<unsigned mod>\nvoid cases(std::mt19937& rng,unsigned count) {\n\
    \    using F=ModInt<mod>;\n    for (unsigned z=0;z<count;++z) {\n        const\
    \ auto n=1+rng()%13,m=1+rng()%13;\n        std::vector<F> f(n*m),g(n*m);\n   \
    \     for (auto& v:f) v=rng()%mod;\n        do { f[0]=1+rng()%(mod-1); } while\
    \ (std::gcd(f[0].value(),mod)!=1);\n        const auto reciprocal=f[0].inv();\n\
    \        for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<m;++j) {\n     \
    \       F sum=(i==0&&j==0)?F{1}:F{};\n            for (std::size_t p=0;p<=i;++p)\
    \ for (std::size_t q=0;q<=j;++q)\n                if (p||q) sum-=f[p*m+q]*g[(i-p)*m+j-q];\n\
    \            g[i*m+j]=sum*reciprocal;\n        }\n        assert(bivariate_series_inverse<F>(f,n,m,slow_conv<F>)==g);\n\
    \    }\n}\n\nint main() {\n    std::mt19937 rng(844378);\n    cases<2>(rng,580);\n\
    \    cases<12>(rng,420);\n    cases<998244353>(rng,1100);\n    using F=ntt998::mint;\n\
    \    for (const auto& [n,m]:{std::pair{543U,432U},std::pair{7U,8000U},std::pair{9000U,2U}})\
    \ {\n        std::vector<F> f(n*m),expect(n*m);\n        f[0]=1;f[1]=-1;f[m]=-1;\n\
    \        // 1/(1-x-y): independent binomial recursion in the rectangle.\n    \
    \    for (unsigned i=0;i<n;++i) for (unsigned j=0;j<m;++j)\n            expect[i*m+j]=i||j?(i?expect[(i-1)*m+j]:F{})+(j?expect[i*m+j-1]:F{}):F{1};\n\
    \        assert(bivariate_series_inverse<F>(f,n,m,ntt998::convolution)==expect);\n\
    \    }\n    assert(bivariate_series_inverse<F>({},0,1,ntt998::convolution).empty());\n\
    \    try { (void)bivariate_series_inverse<F>({},1,1,ntt998::convolution);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)bivariate_series_inverse<F>(std::vector<F>{0,1},1,2,ntt998::convolution);assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n    try {\n        using R=ModInt<12>;\n\
    \        (void)bivariate_series_inverse<R>(std::vector<R>{2},1,1,slow_conv<R>);\n\
    \        assert(false);\n    } catch (const std::domain_error&) {}\n    try {\
    \ (void)bivariate_series_inverse<F>({},std::size_t(-1),2,ntt998::convolution);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n}\n"
  code: "#include \"../daily/fps/BivariateSeriesInverse.hpp\"\n#include \"../daily/convolution/ntt998.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <cassert>\n#include <numeric>\n\
    #include <random>\n\nusing namespace eez::daily;\n\ntemplate<class F>\nstd::vector<F>\
    \ slow_conv(std::span<const F> a,std::span<const F> b) {\n    if (a.empty()||b.empty())\
    \ return {};\n    std::vector<F> out(a.size()+b.size()-1);\n    for (std::size_t\
    \ i=0;i<a.size();++i)\n        for (std::size_t j=0;j<b.size();++j) out[i+j]+=a[i]*b[j];\n\
    \    return out;\n}\n\ntemplate<unsigned mod>\nvoid cases(std::mt19937& rng,unsigned\
    \ count) {\n    using F=ModInt<mod>;\n    for (unsigned z=0;z<count;++z) {\n \
    \       const auto n=1+rng()%13,m=1+rng()%13;\n        std::vector<F> f(n*m),g(n*m);\n\
    \        for (auto& v:f) v=rng()%mod;\n        do { f[0]=1+rng()%(mod-1); } while\
    \ (std::gcd(f[0].value(),mod)!=1);\n        const auto reciprocal=f[0].inv();\n\
    \        for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<m;++j) {\n     \
    \       F sum=(i==0&&j==0)?F{1}:F{};\n            for (std::size_t p=0;p<=i;++p)\
    \ for (std::size_t q=0;q<=j;++q)\n                if (p||q) sum-=f[p*m+q]*g[(i-p)*m+j-q];\n\
    \            g[i*m+j]=sum*reciprocal;\n        }\n        assert(bivariate_series_inverse<F>(f,n,m,slow_conv<F>)==g);\n\
    \    }\n}\n\nint main() {\n    std::mt19937 rng(844378);\n    cases<2>(rng,580);\n\
    \    cases<12>(rng,420);\n    cases<998244353>(rng,1100);\n    using F=ntt998::mint;\n\
    \    for (const auto& [n,m]:{std::pair{543U,432U},std::pair{7U,8000U},std::pair{9000U,2U}})\
    \ {\n        std::vector<F> f(n*m),expect(n*m);\n        f[0]=1;f[1]=-1;f[m]=-1;\n\
    \        // 1/(1-x-y): independent binomial recursion in the rectangle.\n    \
    \    for (unsigned i=0;i<n;++i) for (unsigned j=0;j<m;++j)\n            expect[i*m+j]=i||j?(i?expect[(i-1)*m+j]:F{})+(j?expect[i*m+j-1]:F{}):F{1};\n\
    \        assert(bivariate_series_inverse<F>(f,n,m,ntt998::convolution)==expect);\n\
    \    }\n    assert(bivariate_series_inverse<F>({},0,1,ntt998::convolution).empty());\n\
    \    try { (void)bivariate_series_inverse<F>({},1,1,ntt998::convolution);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)bivariate_series_inverse<F>(std::vector<F>{0,1},1,2,ntt998::convolution);assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n    try {\n        using R=ModInt<12>;\n\
    \        (void)bivariate_series_inverse<R>(std::vector<R>{2},1,1,slow_conv<R>);\n\
    \        assert(false);\n    } catch (const std::domain_error&) {}\n    try {\
    \ (void)bivariate_series_inverse<F>({},std::size_t(-1),2,ntt998::convolution);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/fps/BivariateSeriesInverse.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_bivariate_series_inverse.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_bivariate_series_inverse.cpp
layout: document
redirect_from:
- /library/tests/daily_bivariate_series_inverse.cpp
- /library/tests/daily_bivariate_series_inverse.cpp.html
title: tests/daily_bivariate_series_inverse.cpp
---
