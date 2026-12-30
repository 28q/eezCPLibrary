---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/CompositionPlan.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u5408\u6210\u30FB\u51AA\u5C04\
      \u5F71\u30FB\u5408\u6210\u9006\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large
    links:
    - https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large\"\
    \n#line 2 \"fast/fps/CompositionPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/CompositionPlan.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nnamespace composition_detail {\ntemplate<class F,class\
    \ Conv>\nstd::vector<F> product(Conv& conv,const std::vector<F>& a,const std::vector<F>&\
    \ b) {\n    auto p = conv(a,b);\n    if (p.size() != a.size()+b.size()-1)\n  \
    \      throw std::invalid_argument(\"CompositionPlan product length\");\n    return\
    \ p;\n}\n} // namespace composition_detail\n\n// Composition with a fixed inner\
    \ g, and its exact transpose. The ring may\n// have positive characteristic or\
    \ zero divisors. g(0) must be zero.\ntemplate<class F,class Conv>\nclass CompositionPlan\
    \ {\n    static_assert(!std::is_same_v<F,bool>, \"use a ring type\");\n    using\
    \ Vec = std::vector<F>;\n    Conv conv_;\n    int n_, N_;\n    // At height h,\
    \ store Q = 1 + y*q with deg_x q < h and deg_y q < N/h.\n    // The coefficient\
    \ of x^i y^j in q lives at j*h+i.\n    std::vector<Vec> levels_;\n\n    Vec product(const\
    \ Vec& a,const Vec& b) {\n        return composition_detail::product(conv_,a,b);\n\
    \    }\n    // Split f(x,y) = e(x^2,y) + x*o(x^2,y). The y stride h prevents\n\
    \    // interference between coefficient rows in all products below.\n    Vec\
    \ parity(const Vec& f,int h,int bit) const {\n        Vec a(N_-h/2,F(0));\n  \
    \      for (int b=0; b<N_; b+=h)\n            for (int j=0; j<h/2; ++j) a[b+j]\
    \ = f[b+2*j+bit];\n        return a;\n    }\n    Vec reduce(const Vec& q,int h)\
    \ {\n        Vec e = parity(q,h,0), o = parity(q,h,1);\n        Vec a = product(e,e),\
    \ b = product(o,o);\n        Vec z(N_,F(0));\n        // (Q(x)Q(-x)-1)/y = 2e\
    \ + y(e^2-x^2 o^2).\n        for (int i=0; i<N_; i+=h/2) for (int j=0; j<h/2;\
    \ ++j) {\n            if (2*i<N_) z[i+j] = e[2*i+j]+e[2*i+j];\n            if\
    \ (i) {\n                int t = 2*i-h+j;\n                z[i+j] = z[i+j]+a[t];\n\
    \                if (j) z[i+j] = z[i+j]-b[t-1];\n            }\n        }\n  \
    \      return z;\n    }\n    Vec descend(const Vec& p,const Vec& q,int h) {\n\
    \        auto pe = parity(p,h,0), po = parity(p,h,1);\n        auto a = product(po,parity(q,h,0));\n\
    \        auto b = product(pe,parity(q,h,1));\n        Vec z(N_,F(0));\n      \
    \  // The odd part of P(x)Q(-x) is po + y(po*e - pe*o).\n        for (int i=0;\
    \ i<N_; i+=h/2) for (int j=0; j<h/2; ++j) {\n            if (2*i<N_) z[i+j] =\
    \ po[2*i+j];\n            if (i) {\n                int t = 2*i-h+j;\n       \
    \         z[i+j] = z[i+j]+a[t]-b[t];\n            }\n        }\n        return\
    \ z;\n    }\n    Vec ascend(const Vec& w,const Vec& q,int h) {\n        // Transpose\
    \ the product part: drop y^0, reverse the remaining\n        // weights in both\
    \ coordinates and convolve with the same kernels.\n        Vec rev(2*N_-h-h/2,F(0));\n\
    \        for (int i=h/2; i<N_; i+=h/2)\n            for (int j=0; j<h/2; ++j)\
    \ rev[2*N_-2*i-h/2-1-j] = w[i+j];\n        auto a = product(rev,parity(q,h,0));\n\
    \        auto b = product(rev,parity(q,h,1));\n        Vec z(N_,F(0));\n     \
    \   for (int i=0; i<N_; i+=h) for (int j=0; j<h/2; ++j) {\n            int t =\
    \ 2*N_-h-h/2-1-i-j;\n            z[i+2*j] = F(0)-b[t];\n            z[i+2*j+1]\
    \ = w[i/2+j]+a[t];\n        }\n        return z;\n    }\n\npublic:\n    CompositionPlan(const\
    \ Vec& inner, Conv convolution) : conv_(std::move(convolution)) {\n        if\
    \ (inner.size()>INT_MAX/8) throw std::length_error(\"CompositionPlan size\");\n\
    \        n_ = int(inner.size());\n        N_ = int(std::bit_ceil(unsigned(n_)));\n\
    \        if (n_ && !(inner[0] == F(0))) throw std::invalid_argument(\"CompositionPlan\
    \ constant\");\n        if (N_ == 1) return;\n        Vec q(N_,F(0));\n      \
    \  for (int i=0; i<n_; ++i) q[i] = F(0)-inner[i];\n        levels_.push_back(std::move(q));\n\
    \        for (int h=N_; h>2; h/=2) levels_.push_back(reduce(levels_.back(),h));\n\
    \    }\n    int size() const { return n_; }\n\n    // Output k is the dot product\
    \ of weight with g^k mod x^n.\n    Vec project(const Vec& weight) {\n        if\
    \ (weight.size()!=std::size_t(n_)) throw std::invalid_argument(\"CompositionPlan\
    \ weight\");\n        Vec p(N_,F(0));\n        std::reverse_copy(weight.begin(),weight.end(),p.end()-n_);\n\
    \        int h = N_;\n        for (const auto& q : levels_) {\n            p =\
    \ descend(p,q,h);\n            h /= 2;\n        }\n        return Vec(p.begin(),p.begin()+n_);\n\
    \    }\n    Vec compose(const Vec& outer) {\n        if (outer.size()!=std::size_t(n_))\
    \ throw std::invalid_argument(\"CompositionPlan outer\");\n        auto w = outer;\n\
    \        w.resize(N_,F(0));\n        int h = 1;\n        for (auto it=levels_.rbegin();\
    \ it!=levels_.rend(); ++it) {\n            h *= 2;\n            w = ascend(w,*it,h);\n\
    \        }\n        return Vec(w.rbegin(),w.rbegin()+n_);\n    }\n};\n\ntemplate<class\
    \ F,class Conv>\nCompositionPlan(const std::vector<F>&,Conv) -> CompositionPlan<F,Conv>;\n\
    \n// The caller supplies the inverse of f[1]. No division by a coefficient\n//\
    \ index, and no restriction on the characteristic, is needed.\ntemplate<class\
    \ F,class Conv>\nstd::vector<F> revert_series(const std::vector<F>& f, F inverse_linear,\
    \ Conv convolution) {\n    using Vec = std::vector<F>;\n    if (f.size()<2 ||\
    \ !(f[0] == F(0)) || !(f[1]*inverse_linear == F(1)))\n        throw std::invalid_argument(\"\
    revert_series linear term\");\n    if (f.size()>INT_MAX/8) throw std::length_error(\"\
    revert_series size\");\n    int n = int(f.size());\n    Vec g{F(0),inverse_linear};\n\
    \    for (int m=2; m<n; m*=2) {\n        int t = std::min(2*m,n);\n        g.resize(t,F(0));\n\
    \        Vec h = CompositionPlan(g,convolution).compose(Vec(f.begin(),f.begin()+t));\n\
    \        // H = f(g)-x = lambda*x^m + ... . By the chain rule, modulo x^m,\n \
    \       // 1/f'(g) = g'*(1-m*lambda*x^(m-1)). Keep that last correction.\n   \
    \     Vec dg;\n        dg.reserve(m-1);\n        for (int i=1; i<m; ++i) dg.push_back(g[i]*F(i));\n\
    \        Vec d = composition_detail::product(convolution,Vec(h.begin()+m,h.end()),dg);\n\
    \        for (int i=m; i<t && i-m<int(d.size()); ++i) g[i] = F(0)-d[i-m];\n  \
    \      if (t == 2*m) g[t-1] = g[t-1]+F(m)*h[m]*h[m]*g[1];\n    }\n    return g;\n\
    }\n\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 5 \"daily/convolution/ntt998.hpp\"\n#include <concepts>\n#line 7 \"daily/convolution/ntt998.hpp\"\
    \n#include <cstdint>\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n;if(!(std::cin>>n))return 0;namespace ntt=eez::daily::ntt998;\n auto read=[&](){std::vector<ntt::mint>\
    \ x(n);for(auto& i:x){int z;std::cin>>z;i=z;}return x;};\n auto cv=[](const auto&\
    \ x,const auto& y){return ntt::convolution(x,y);};\n auto a=read();\n auto z=eez::fast::revert_series(a,a[1].inv(),cv);\n\
    \ for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<z[i].val();}std::cout<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large\"\
    \n#include \"../../fast/fps/CompositionPlan.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n;if(!(std::cin>>n))return 0;namespace ntt=eez::daily::ntt998;\n auto read=[&](){std::vector<ntt::mint>\
    \ x(n);for(auto& i:x){int z;std::cin>>z;i=z;}return x;};\n auto cv=[](const auto&\
    \ x,const auto& y){return ntt::convolution(x,y);};\n auto a=read();\n auto z=eez::fast::revert_series(a,a[1].inv(),cv);\n\
    \ for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<z[i].val();}std::cout<<'\\\
    n';\n}\n"
  dependsOn:
  - fast/fps/CompositionPlan.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp
---
