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
  - icon: ':heavy_check_mark:'
    path: daily/math/PartialBellPolynomials.hpp
    title: "\u90E8\u5206 Bell \u591A\u9805\u5F0F\uFF08\u30D6\u30ED\u30C3\u30AF\u6570\
      \u30FB\u30B5\u30A4\u30BA\u5225\u91CD\u307F\u4ED8\u304D\u96C6\u5408\u5206\u5272\
      \uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k
    links:
    - https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k\"\
    \n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/math/PartialBellPolynomials.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/PartialBellPolynomials.hpp.html\n\
    #line 2 \"daily/fps/FormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html\n\
    #line 6 \"daily/fps/FormalPowerSeries.hpp\"\n#include <optional>\n#line 9 \"daily/fps/FormalPowerSeries.hpp\"\
    \n#include <utility>\n#line 11 \"daily/fps/FormalPowerSeries.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Convolution accepts two spans and returns their ordinary\
    \ product.\ntemplate<class F,class Convolution>\nclass FormalPowerSeries {\npublic:\n\
    \    using Poly=std::vector<F>;\nprivate:\n    Convolution conv_;\n    static\
    \ std::size_t grow(std::size_t m,std::size_t n) { return m+std::min(m,n-m); }\n\
    \n    static F inv_unit(F a) {\n        if(a==F{0}) throw std::domain_error(\"\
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
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 7 \"daily/math/PartialBellPolynomials.hpp\"\
    \n#include <limits>\n#line 11 \"daily/math/PartialBellPolynomials.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// table[m][k] counts weighted partitions of m labels into exactly\
    \ k blocks.\n// weights[j-1] is the multiplicative weight for a block of size\
    \ j.\ntemplate<class T>\nstd::vector<std::vector<T>> partial_bell_polynomials(std::span<const\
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
    \ namespace eez::daily\n#line 5 \"verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n,k;\n    if(!(std::cin>>n>>k)) return 0;\n    namespace ntt=eez::daily::ntt998;\n\
    \    eez::daily::FormalPowerSeries<ntt::mint,decltype(&ntt::convolution)> fps(&ntt::convolution);\n\
    \    const std::vector<ntt::mint> weights(n,ntt::mint(1));\n    const auto ans=eez::daily::partial_bell_column<ntt::mint>(weights,n,k,fps);\n\
    \    for(auto i=k;i<=n;++i) std::cout<<ans[i].val()<<(i==n?'\\n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k\"\
    \n#include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/math/PartialBellPolynomials.hpp\"\
    \n#include <cstddef>\n#include <iostream>\n#include <vector>\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n,k;\n    if(!(std::cin>>n>>k)) return 0;\n    namespace ntt=eez::daily::ntt998;\n\
    \    eez::daily::FormalPowerSeries<ntt::mint,decltype(&ntt::convolution)> fps(&ntt::convolution);\n\
    \    const std::vector<ntt::mint> weights(n,ntt::mint(1));\n    const auto ans=eez::daily::partial_bell_column<ntt::mint>(weights,n,k,fps);\n\
    \    for(auto i=k;i<=n;++i) std::cout<<ans[i].val()<<(i==n?'\\n':' ');\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/math/PartialBellPolynomials.hpp
  - daily/fps/FormalPowerSeries.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp.html
title: verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp
---
