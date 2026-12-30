---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: fast/fps/CompositionPlan.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u5408\u6210\u30FB\u51AA\u5C04\
      \u5F71\u30FB\u5408\u6210\u9006\u5143"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multivariate_composition.cpp
    title: tests/multivariate_composition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/MultivariateComposition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/MultivariateComposition.hpp
  bundledCode: "#line 2 \"fast/fps/MultivariateComposition.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/MultivariateComposition.hpp.html\n\
    #include <bit>\n#line 2 \"fast/fps/CompositionPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/CompositionPlan.hpp.html\n\
    #include <algorithm>\n#line 5 \"fast/fps/CompositionPlan.hpp\"\n#include <climits>\n\
    #include <cstddef>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nnamespace composition_detail {\n\
    template<class F,class Conv>\nstd::vector<F> product(Conv& conv,const std::vector<F>&\
    \ a,const std::vector<F>& b) {\n    auto p = conv(a,b);\n    if (p.size() != a.size()+b.size()-1)\n\
    \        throw std::invalid_argument(\"CompositionPlan product length\");\n  \
    \  return p;\n}\n} // namespace composition_detail\n\n// Composition with a fixed\
    \ inner g, and its exact transpose. The ring may\n// have positive characteristic\
    \ or zero divisors. g(0) must be zero.\ntemplate<class F,class Conv>\nclass CompositionPlan\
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
    \    return out;\n}\n}\n#line 2 \"daily/fps/TaylorShift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/TaylorShift.hpp.html\n\
    #line 7 \"daily/fps/TaylorShift.hpp\"\n\nnamespace eez::daily {\n\n// ascending\
    \ coefficients of f(x+shift); convolution must return a full product\n// (it may\
    \ omit trailing zeros). inv is called once, at (n-1)!.\ntemplate<class T, class\
    \ Convolution, class Inverse>\nstd::vector<T> taylor_shift(std::span<const T>\
    \ f, const T& shift, const T& zero,\n                           const T& one,\
    \ Convolution conv, Inverse inv) {\n    const std::size_t n = f.size();\n    if\
    \ (n <= 1) return std::vector<T>(f.begin(), f.end());\n    std::vector<T> fact(n,\
    \ one), ifact(n, one), a(n, zero), b(n, zero);\n    T integer = one;\n    for\
    \ (std::size_t i=1; i<n; ++i) {\n        fact[i] = fact[i-1]*integer;\n      \
    \  integer = integer + one;\n    }\n    if (fact.back() == zero) throw std::invalid_argument(\"\
    Taylor shift requires invertible factorial\");\n    ifact.back() = inv(fact.back());\n\
    \    integer = integer - one;\n    for (std::size_t i=n-1; i>0; --i) {\n     \
    \   ifact[i-1] = ifact[i]*integer;\n        integer = integer - one;\n    }\n\
    \    T power = one;\n    for (std::size_t i=0; i<n; ++i) {\n        a[n-1-i] =\
    \ f[i]*fact[i];\n        b[i] = power*ifact[i];\n        power = power*shift;\n\
    \    }\n    auto ab = conv(a, b);\n    for (std::size_t i=0; i<n; ++i)\n     \
    \   a[i] = n-1-i < ab.size() ? ab[n-1-i]*ifact[i] : zero;\n    return a;\n}\n\n\
    } // namespace eez::daily\n#line 12 \"fast/fps/MultivariateComposition.hpp\"\n\
    #include <variant>\n#line 14 \"fast/fps/MultivariateComposition.hpp\"\n\nnamespace\
    \ eez::fast {\nnamespace multivariate_detail {\nnamespace ntt = eez::daily::ntt998;\n\
    using F = ntt::mint;\nusing Vec = std::vector<F>;\n\n// A coefficient in the quotient\
    \ ring of the remaining axes.\n// CompositionPlan constructs only the additive\
    \ identity via Row(0).\nstruct Row {\n    Vec v;\n    Row() = default;\n    explicit\
    \ Row(int) {}\n    bool operator==(const Row&) const = default;\n    friend Row\
    \ operator+(Row a, const Row& b) {\n        if (a.v.empty()) return b;\n     \
    \   for (int i = 0; i < int(b.v.size()); ++i) a.v[i] += b.v[i];\n        return\
    \ a;\n    }\n    friend Row operator-(Row a, const Row& b) {\n        if (a.v.empty())\
    \ a.v.resize(b.v.size());\n        for (int i = 0; i < int(b.v.size()); ++i) a.v[i]\
    \ -= b.v[i];\n        return a;\n    }\n};\n\n// Reuse the twiddle table across\
    \ all calls for the same inner polynomial.\n// DIF and DIT use the same roots;\
    \ reverse indices after the second DFT.\nstruct Transform {\n    Vec root{0,1};\n\
    \    void run(Vec& a, bool inverse) {\n        int n = int(a.size());\n      \
    \  while (int(root.size()) < n) {\n            int h = int(root.size());\n   \
    \         F w = F(3).pow((ntt::mod-1)/(2*h));\n            root.resize(2*h);\n\
    \            for (int i = h/2; i < h; ++i) {\n                root[2*i] = root[i];\n\
    \                root[2*i+1] = root[i]*w;\n            }\n        }\n        if\
    \ (!inverse) {\n            for (int h = n/2; h; h /= 2)\n                for\
    \ (int i = 0; i < n; i += 2*h)\n                    for (int j = 0; j < h; ++j)\
    \ {\n                        F x = a[i+j], y = a[i+j+h];\n                   \
    \     a[i+j] = x+y;\n                        a[i+j+h] = (x-y)*root[h+j];\n   \
    \                 }\n        } else {\n            for (int h = 1; h < n; h *=\
    \ 2)\n                for (int i = 0; i < n; i += 2*h)\n                    for\
    \ (int j = 0; j < h; ++j) {\n                        F x = a[i+j], y = a[i+j+h]*root[h+j];\n\
    \                        a[i+j] = x+y;\n                        a[i+j+h] = x-y;\n\
    \                    }\n            std::reverse(a.begin()+1,a.end());\n     \
    \       F scale = F(n).inv();\n            for (F& x : a) x *= scale;\n      \
    \  }\n    }\n};\n\nstruct RowProduct {\n    std::vector<int> tail;\n    int width;\n\
    \    Transform ntt_plan{};\n    using Rows = std::vector<Row>;\n    Rows operator()(const\
    \ Rows& a, const Rows& b) {\n        int len = int(a.size()+b.size()-1);\n   \
    \     Rows out(len);\n        auto used = [](const Rows& r) {\n            int\
    \ n = int(r.size());\n            while (n && r[n-1].v.empty()) --n;\n       \
    \     return n;\n        };\n        int na = used(a), nb = used(b);\n       \
    \ if (!na || !nb) return out;\n        // As in BoxSeries, colour by the sum of\
    \ quotients at radix boundaries.\n        // The last axis is a full product,\
    \ so only pad to the actual linear length.\n        const int k = int(tail.size())+1;\n\
    \        const int limit = (na+nb-1)*width;\n        const int n = int(std::bit_ceil(unsigned(limit+width-1)));\n\
    \        std::vector<unsigned char> colour(limit);\n        int stride = 1;\n\
    \        for (int d : tail) {\n            stride *= d;\n            for (int\
    \ i = stride, block = 1; i < limit; i += stride, ++block) {\n                int\
    \ delta = block%k;\n                for (int j = i; j < i+stride; ++j) {\n   \
    \                 int t = colour[j]+delta;\n                    colour[j] = static_cast<unsigned\
    \ char>(t < k ? t : t-k);\n                }\n            }\n        }\n     \
    \   auto pack = [&](const Rows& r, int size) {\n            std::vector<Vec> x(k,Vec(n));\n\
    \            for (int i = 0; i < size; ++i)\n                for (int j = 0; j\
    \ < int(r[i].v.size()); ++j) {\n                    int p = i*width+j;\n     \
    \               x[colour[p]][p] = r[i].v[j];\n                }\n            for\
    \ (auto& v : x) ntt_plan.run(v,false);\n            return x;\n        };\n  \
    \      auto x = pack(a,na);\n        std::vector<Vec> other;\n        if (&a !=\
    \ &b) other = pack(b,nb);\n        const auto& y = &a == &b ? x : other;\n   \
    \     for (int j = 0; j < limit/width; ++j) out[j].v.resize(width);\n        Vec\
    \ z(n);\n        for (int c = 0; c < k; ++c) {\n            std::fill(z.begin(),z.end(),F{});\n\
    \            for (int i = 0; i < k; ++i) {\n                const Vec& v = y[(c+k-i)%k];\n\
    \                for (int j = 0; j < n; ++j) z[j] += x[i][j]*v[j];\n         \
    \   }\n            ntt_plan.run(z,true);\n            for (int i = 0; i < limit;\
    \ ++i)\n                if (colour[i] == c) out[i/width].v[i%width] = z[i];\n\
    \        }\n        return out;\n    }\n};\n\nstruct ScalarProduct {\n    Transform\
    \ ntt_plan{};\n    Vec operator()(const Vec& a, const Vec& b) {\n        if (std::min(a.size(),b.size())\
    \ <= 24) return ntt::convolution(a,b);\n        int len = int(a.size()+b.size()-1);\n\
    \        int n = int(std::bit_ceil(unsigned(len)));\n        Vec x(a);\n     \
    \   x.resize(n);\n        ntt_plan.run(x,false);\n        if (&a == &b) {\n  \
    \          for (F& t : x) t *= t;\n        } else {\n            Vec y(b);\n \
    \           y.resize(n);\n            ntt_plan.run(y,false);\n            for\
    \ (int j = 0; j < n; ++j) x[j] *= y[j];\n        }\n        ntt_plan.run(x,true);\n\
    \        x.resize(len);\n        return x;\n    }\n};\n\n// Modulo x^3, substitution\
    \ of v*x+w*x^2 is triangular.\n// Avoid padding the length-three axis to a full\
    \ composition tree.\nstruct ShortPlan {\n    using Rows = std::vector<Row>;\n\
    \    RowProduct product;\n    Rows inner;\n    Row square;\n    ShortPlan(const\
    \ Rows& a, RowProduct prod) : product(std::move(prod)), inner(a) {\n        if\
    \ (a.size() == 3) {\n            Rows v{a[1]};\n            square = product(v,v)[0];\n\
    \        }\n    }\n    Row mul(const Row& x, const Row& y) { return product({x},{y})[0];\
    \ }\n    Rows compose(const Rows& a) {\n        Rows b{a[0],mul(a[1],inner[1])};\n\
    \        if (a.size() == 3) b.push_back(mul(a[1],inner[2])+mul(a[2],square));\n\
    \        return b;\n    }\n    Rows project(const Rows& a) {\n        Rows b{a[0],mul(a[1],inner[1])};\n\
    \        if (a.size() == 3) {\n            b[1] = b[1]+mul(a[2],inner[2]);\n \
    \           b.push_back(mul(a[2],square));\n        }\n        return b;\n   \
    \ }\n};\n\n// For the transpose, store the weights reflected in every remaining\
    \ axis.\n// Then multiplication by a ring element is self-adjoint under [top](a*b).\n\
    template<class T, class Product, class Plan = CompositionPlan<T,Product>>\nstruct\
    \ Axis {\n    int n, width, count;\n    Plan plan;\n    Axis(int d, int w, int\
    \ c, const std::vector<T>& inner, Product product)\n        : n(d), width(w),\
    \ count(c), plan(inner, std::move(product)) {}\n\n    template<bool transpose>\n\
    \    Vec step(const Vec& dp, const Vec& ifact) {\n        Vec next((transpose\
    \ ? count+n-1 : count*n)*width);\n        for (int u = 0; u < count; ++u) {\n\
    \            std::vector<T> a(n);\n            for (int j = 0; j < n; ++j) {\n\
    \                auto read = [&](int t) {\n                    if constexpr (transpose)\
    \ return dp[(u*width+t)*n+n-1-j];\n                    else return dp[(u+j)*width+t]*ifact[j];\n\
    \                };\n                if constexpr (std::is_same_v<T,F>) a[j] =\
    \ read(0);\n                else {\n                    a[j].v.resize(width);\n\
    \                    for (int t = 0; t < width; ++t) a[j].v[t] = read(t);\n  \
    \              }\n            }\n            auto b = transpose ? plan.project(a)\
    \ : plan.compose(a);\n            for (int j = 0; j < n; ++j) {\n            \
    \    auto write = [&](int t, F x) {\n                    if constexpr (transpose)\
    \ next[(u+j)*width+t] += x*ifact[j];\n                    else next[(u*width+t)*n+j]\
    \ = x;\n                };\n                if constexpr (std::is_same_v<T,F>)\
    \ write(0,b[j]);\n                else for (int t = 0; t < int(b[j].v.size());\
    \ ++t) write(t,b[j].v[t]);\n            }\n        }\n        return next;\n \
    \   }\n};\nusing ScalarAxis = Axis<F,ScalarProduct>;\nusing BoxAxis = Axis<Row,RowProduct>;\n\
    using ShortAxis = Axis<Row,RowProduct,ShortPlan>;\n} // namespace multivariate_detail\n\
    \n// First axis varies fastest. The inner constant is unrestricted.\nclass MultivariateCompositionPlan\
    \ {\npublic:\n    using mint = multivariate_detail::F;\n    using Vec = std::vector<mint>;\n\
    \    static constexpr int max_volume = 1 << 19;\n    static constexpr int max_terms\
    \ = 1 << 22;\nprivate:\n    using Stage = std::variant<multivariate_detail::ScalarAxis,\
    \ multivariate_detail::BoxAxis,\n                               multivariate_detail::ShortAxis>;\n\
    \    int volume_ = 1, terms_ = 1;\n    mint constant_;\n    std::vector<int> perm_;\n\
    \    std::vector<Stage> stages_;\n    Vec fact_, ifact_;\n\n    void factorials(int\
    \ size) {\n        if (int(fact_.size()) >= size) return;\n        fact_.resize(size);\n\
    \        ifact_.resize(size);\n        fact_[0] = 1;\n        for (int i = 1;\
    \ i < size; ++i) fact_[i] = fact_[i-1]*i;\n        ifact_.back() = fact_.back().inv();\n\
    \        for (int i = size-1; i > 0; --i) ifact_[i-1] = ifact_[i]*i;\n    }\n\n\
    public:\n    MultivariateCompositionPlan(const Vec& g, const std::vector<int>&\
    \ shape) {\n        using namespace multivariate_detail;\n        std::vector<std::pair<int,int>>\
    \ axes;\n        for (int d : shape) {\n            if (d < 1) throw std::invalid_argument(\"\
    nonpositive axis length\");\n            if (d > max_volume/volume_) throw std::length_error(\"\
    box volume\");\n            if (d > 1) axes.emplace_back(d,volume_);\n       \
    \     volume_ *= d;\n            terms_ += d-1;\n        }\n        if (g.size()\
    \ != std::size_t(volume_)) throw std::invalid_argument(\"inner size\");\n    \
    \    constant_ = g[0];\n        factorials(terms_);\n        std::sort(axes.begin(),axes.end());\n\
    \        std::vector<int> dims;\n        perm_.push_back(0);\n        for (auto\
    \ [d,stride] : axes) {\n            dims.push_back(d);\n            int m = int(perm_.size());\n\
    \            for (int j = 1; j < d; ++j)\n                for (int i = 0; i <\
    \ m; ++i) perm_.push_back(perm_[i]+j*stride);\n        }\n        int skip = 1,\
    \ count = 1;\n        for (int i = 0; i < int(dims.size()); ++i) {\n         \
    \   int n = dims[i], width = volume_/skip/n;\n            // g_i = G(0,...,0,x_i,...)\
    \ - G(0,...,0,0,...).\n            if (width == 1) {\n                Vec inner(n);\n\
    \                for (int j = 1; j < n; ++j) inner[j] = g[perm_[skip*j]];\n  \
    \              stages_.emplace_back(std::in_place_type<ScalarAxis>,\n        \
    \                             n,1,count,inner,ScalarProduct{});\n            }\
    \ else {\n                std::vector<Row> inner(n);\n                for (int\
    \ j = 1; j < n; ++j) {\n                    inner[j].v.resize(width);\n      \
    \              for (int t = 0; t < width; ++t)\n                        inner[j].v[t]\
    \ = g[perm_[skip*(j+n*t)]];\n                }\n                RowProduct prod{{dims.begin()+i+1,dims.end()},width};\n\
    \                if (n <= 3)\n                    stages_.emplace_back(std::in_place_type<ShortAxis>,\n\
    \                                         n,width,count,inner,std::move(prod));\n\
    \                else\n                    stages_.emplace_back(std::in_place_type<BoxAxis>,\n\
    \                                         n,width,count,inner,std::move(prod));\n\
    \            }\n            count += n-1;\n            skip *= n;\n        }\n\
    \    }\n    int size() const { return volume_; }\n    int terms() const { return\
    \ terms_; }\n\n    Vec compose(const Vec& f) {\n        Vec dp(terms_);\n    \
    \    if (constant_ == mint{}) {\n            std::copy_n(f.begin(),std::min(f.size(),dp.size()),dp.begin());\n\
    \        } else {\n            if (f.size() > max_terms) throw std::length_error(\"\
    Taylor shift length\");\n            dp = eez::daily::taylor_shift<mint>(f,constant_,0,1,\n\
    \                eez::daily::ntt998::convolution,[](mint x) { return x.inv();\
    \ });\n            dp.resize(terms_);\n        }\n        // dp[u] starts at f^(u)(g[0]).\
    \ Reintroduce axes from largest to smallest.\n        for (int u = 0; u < terms_;\
    \ ++u) dp[u] *= fact_[u];\n        for (auto it = stages_.rbegin(); it != stages_.rend();\
    \ ++it)\n            dp = std::visit([&](auto& a) { return a.template step<false>(dp,ifact_);\
    \ },*it);\n        Vec out(volume_);\n        for (int i = 0; i < volume_; ++i)\
    \ out[perm_[i]] = dp[i];\n        return out;\n    }\n\n    // out[j] = dot(weights,\
    \ g^j), including the effect of g[0].\n    Vec project(const Vec& weights, std::size_t\
    \ m) {\n        if (weights.size() != perm_.size()) throw std::invalid_argument(\"\
    weight size\");\n        if (m > max_terms) throw std::length_error(\"projection\
    \ length\");\n        if (!m) return {};\n        Vec dp(volume_);\n        for\
    \ (int i = 0; i < volume_; ++i) dp[volume_-1-i] = weights[perm_[i]];\n       \
    \ for (auto& stage : stages_)\n            dp = std::visit([&](auto& a) { return\
    \ a.template step<true>(dp,ifact_); },stage);\n        dp.resize(m);\n       \
    \ if (constant_ != mint{}) {\n            // Transpose Taylor shift: j! sum_i\
    \ dp[i] c^(j-i)/(j-i)!.\n            factorials(int(m));\n            Vec a(m);\n\
    \            mint power = 1;\n            for (std::size_t i = 0; i < m; ++i)\
    \ {\n                a[i] = power*ifact_[i];\n                power *= constant_;\n\
    \            }\n            dp = eez::daily::ntt998::convolution(dp,a);\n    \
    \        dp.resize(m);\n        }\n        for (int i = 0; i < int(m) && i < int(fact_.size());\
    \ ++i) dp[i] *= fact_[i];\n        return dp;\n    }\n};\n\ninline auto multivariate_compose(const\
    \ MultivariateCompositionPlan::Vec& f,\n                                 const\
    \ MultivariateCompositionPlan::Vec& g,\n                                 const\
    \ std::vector<int>& shape) {\n    return MultivariateCompositionPlan(g,shape).compose(f);\n\
    }\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/MultivariateComposition.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/MultivariateComposition.hpp.html\n\
    #include <bit>\n#include \"CompositionPlan.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include \"../../daily/fps/TaylorShift.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <type_traits>\n#include <stdexcept>\n#include <utility>\n\
    #include <variant>\n#include <vector>\n\nnamespace eez::fast {\nnamespace multivariate_detail\
    \ {\nnamespace ntt = eez::daily::ntt998;\nusing F = ntt::mint;\nusing Vec = std::vector<F>;\n\
    \n// A coefficient in the quotient ring of the remaining axes.\n// CompositionPlan\
    \ constructs only the additive identity via Row(0).\nstruct Row {\n    Vec v;\n\
    \    Row() = default;\n    explicit Row(int) {}\n    bool operator==(const Row&)\
    \ const = default;\n    friend Row operator+(Row a, const Row& b) {\n        if\
    \ (a.v.empty()) return b;\n        for (int i = 0; i < int(b.v.size()); ++i) a.v[i]\
    \ += b.v[i];\n        return a;\n    }\n    friend Row operator-(Row a, const\
    \ Row& b) {\n        if (a.v.empty()) a.v.resize(b.v.size());\n        for (int\
    \ i = 0; i < int(b.v.size()); ++i) a.v[i] -= b.v[i];\n        return a;\n    }\n\
    };\n\n// Reuse the twiddle table across all calls for the same inner polynomial.\n\
    // DIF and DIT use the same roots; reverse indices after the second DFT.\nstruct\
    \ Transform {\n    Vec root{0,1};\n    void run(Vec& a, bool inverse) {\n    \
    \    int n = int(a.size());\n        while (int(root.size()) < n) {\n        \
    \    int h = int(root.size());\n            F w = F(3).pow((ntt::mod-1)/(2*h));\n\
    \            root.resize(2*h);\n            for (int i = h/2; i < h; ++i) {\n\
    \                root[2*i] = root[i];\n                root[2*i+1] = root[i]*w;\n\
    \            }\n        }\n        if (!inverse) {\n            for (int h = n/2;\
    \ h; h /= 2)\n                for (int i = 0; i < n; i += 2*h)\n             \
    \       for (int j = 0; j < h; ++j) {\n                        F x = a[i+j], y\
    \ = a[i+j+h];\n                        a[i+j] = x+y;\n                       \
    \ a[i+j+h] = (x-y)*root[h+j];\n                    }\n        } else {\n     \
    \       for (int h = 1; h < n; h *= 2)\n                for (int i = 0; i < n;\
    \ i += 2*h)\n                    for (int j = 0; j < h; ++j) {\n             \
    \           F x = a[i+j], y = a[i+j+h]*root[h+j];\n                        a[i+j]\
    \ = x+y;\n                        a[i+j+h] = x-y;\n                    }\n   \
    \         std::reverse(a.begin()+1,a.end());\n            F scale = F(n).inv();\n\
    \            for (F& x : a) x *= scale;\n        }\n    }\n};\n\nstruct RowProduct\
    \ {\n    std::vector<int> tail;\n    int width;\n    Transform ntt_plan{};\n \
    \   using Rows = std::vector<Row>;\n    Rows operator()(const Rows& a, const Rows&\
    \ b) {\n        int len = int(a.size()+b.size()-1);\n        Rows out(len);\n\
    \        auto used = [](const Rows& r) {\n            int n = int(r.size());\n\
    \            while (n && r[n-1].v.empty()) --n;\n            return n;\n     \
    \   };\n        int na = used(a), nb = used(b);\n        if (!na || !nb) return\
    \ out;\n        // As in BoxSeries, colour by the sum of quotients at radix boundaries.\n\
    \        // The last axis is a full product, so only pad to the actual linear\
    \ length.\n        const int k = int(tail.size())+1;\n        const int limit\
    \ = (na+nb-1)*width;\n        const int n = int(std::bit_ceil(unsigned(limit+width-1)));\n\
    \        std::vector<unsigned char> colour(limit);\n        int stride = 1;\n\
    \        for (int d : tail) {\n            stride *= d;\n            for (int\
    \ i = stride, block = 1; i < limit; i += stride, ++block) {\n                int\
    \ delta = block%k;\n                for (int j = i; j < i+stride; ++j) {\n   \
    \                 int t = colour[j]+delta;\n                    colour[j] = static_cast<unsigned\
    \ char>(t < k ? t : t-k);\n                }\n            }\n        }\n     \
    \   auto pack = [&](const Rows& r, int size) {\n            std::vector<Vec> x(k,Vec(n));\n\
    \            for (int i = 0; i < size; ++i)\n                for (int j = 0; j\
    \ < int(r[i].v.size()); ++j) {\n                    int p = i*width+j;\n     \
    \               x[colour[p]][p] = r[i].v[j];\n                }\n            for\
    \ (auto& v : x) ntt_plan.run(v,false);\n            return x;\n        };\n  \
    \      auto x = pack(a,na);\n        std::vector<Vec> other;\n        if (&a !=\
    \ &b) other = pack(b,nb);\n        const auto& y = &a == &b ? x : other;\n   \
    \     for (int j = 0; j < limit/width; ++j) out[j].v.resize(width);\n        Vec\
    \ z(n);\n        for (int c = 0; c < k; ++c) {\n            std::fill(z.begin(),z.end(),F{});\n\
    \            for (int i = 0; i < k; ++i) {\n                const Vec& v = y[(c+k-i)%k];\n\
    \                for (int j = 0; j < n; ++j) z[j] += x[i][j]*v[j];\n         \
    \   }\n            ntt_plan.run(z,true);\n            for (int i = 0; i < limit;\
    \ ++i)\n                if (colour[i] == c) out[i/width].v[i%width] = z[i];\n\
    \        }\n        return out;\n    }\n};\n\nstruct ScalarProduct {\n    Transform\
    \ ntt_plan{};\n    Vec operator()(const Vec& a, const Vec& b) {\n        if (std::min(a.size(),b.size())\
    \ <= 24) return ntt::convolution(a,b);\n        int len = int(a.size()+b.size()-1);\n\
    \        int n = int(std::bit_ceil(unsigned(len)));\n        Vec x(a);\n     \
    \   x.resize(n);\n        ntt_plan.run(x,false);\n        if (&a == &b) {\n  \
    \          for (F& t : x) t *= t;\n        } else {\n            Vec y(b);\n \
    \           y.resize(n);\n            ntt_plan.run(y,false);\n            for\
    \ (int j = 0; j < n; ++j) x[j] *= y[j];\n        }\n        ntt_plan.run(x,true);\n\
    \        x.resize(len);\n        return x;\n    }\n};\n\n// Modulo x^3, substitution\
    \ of v*x+w*x^2 is triangular.\n// Avoid padding the length-three axis to a full\
    \ composition tree.\nstruct ShortPlan {\n    using Rows = std::vector<Row>;\n\
    \    RowProduct product;\n    Rows inner;\n    Row square;\n    ShortPlan(const\
    \ Rows& a, RowProduct prod) : product(std::move(prod)), inner(a) {\n        if\
    \ (a.size() == 3) {\n            Rows v{a[1]};\n            square = product(v,v)[0];\n\
    \        }\n    }\n    Row mul(const Row& x, const Row& y) { return product({x},{y})[0];\
    \ }\n    Rows compose(const Rows& a) {\n        Rows b{a[0],mul(a[1],inner[1])};\n\
    \        if (a.size() == 3) b.push_back(mul(a[1],inner[2])+mul(a[2],square));\n\
    \        return b;\n    }\n    Rows project(const Rows& a) {\n        Rows b{a[0],mul(a[1],inner[1])};\n\
    \        if (a.size() == 3) {\n            b[1] = b[1]+mul(a[2],inner[2]);\n \
    \           b.push_back(mul(a[2],square));\n        }\n        return b;\n   \
    \ }\n};\n\n// For the transpose, store the weights reflected in every remaining\
    \ axis.\n// Then multiplication by a ring element is self-adjoint under [top](a*b).\n\
    template<class T, class Product, class Plan = CompositionPlan<T,Product>>\nstruct\
    \ Axis {\n    int n, width, count;\n    Plan plan;\n    Axis(int d, int w, int\
    \ c, const std::vector<T>& inner, Product product)\n        : n(d), width(w),\
    \ count(c), plan(inner, std::move(product)) {}\n\n    template<bool transpose>\n\
    \    Vec step(const Vec& dp, const Vec& ifact) {\n        Vec next((transpose\
    \ ? count+n-1 : count*n)*width);\n        for (int u = 0; u < count; ++u) {\n\
    \            std::vector<T> a(n);\n            for (int j = 0; j < n; ++j) {\n\
    \                auto read = [&](int t) {\n                    if constexpr (transpose)\
    \ return dp[(u*width+t)*n+n-1-j];\n                    else return dp[(u+j)*width+t]*ifact[j];\n\
    \                };\n                if constexpr (std::is_same_v<T,F>) a[j] =\
    \ read(0);\n                else {\n                    a[j].v.resize(width);\n\
    \                    for (int t = 0; t < width; ++t) a[j].v[t] = read(t);\n  \
    \              }\n            }\n            auto b = transpose ? plan.project(a)\
    \ : plan.compose(a);\n            for (int j = 0; j < n; ++j) {\n            \
    \    auto write = [&](int t, F x) {\n                    if constexpr (transpose)\
    \ next[(u+j)*width+t] += x*ifact[j];\n                    else next[(u*width+t)*n+j]\
    \ = x;\n                };\n                if constexpr (std::is_same_v<T,F>)\
    \ write(0,b[j]);\n                else for (int t = 0; t < int(b[j].v.size());\
    \ ++t) write(t,b[j].v[t]);\n            }\n        }\n        return next;\n \
    \   }\n};\nusing ScalarAxis = Axis<F,ScalarProduct>;\nusing BoxAxis = Axis<Row,RowProduct>;\n\
    using ShortAxis = Axis<Row,RowProduct,ShortPlan>;\n} // namespace multivariate_detail\n\
    \n// First axis varies fastest. The inner constant is unrestricted.\nclass MultivariateCompositionPlan\
    \ {\npublic:\n    using mint = multivariate_detail::F;\n    using Vec = std::vector<mint>;\n\
    \    static constexpr int max_volume = 1 << 19;\n    static constexpr int max_terms\
    \ = 1 << 22;\nprivate:\n    using Stage = std::variant<multivariate_detail::ScalarAxis,\
    \ multivariate_detail::BoxAxis,\n                               multivariate_detail::ShortAxis>;\n\
    \    int volume_ = 1, terms_ = 1;\n    mint constant_;\n    std::vector<int> perm_;\n\
    \    std::vector<Stage> stages_;\n    Vec fact_, ifact_;\n\n    void factorials(int\
    \ size) {\n        if (int(fact_.size()) >= size) return;\n        fact_.resize(size);\n\
    \        ifact_.resize(size);\n        fact_[0] = 1;\n        for (int i = 1;\
    \ i < size; ++i) fact_[i] = fact_[i-1]*i;\n        ifact_.back() = fact_.back().inv();\n\
    \        for (int i = size-1; i > 0; --i) ifact_[i-1] = ifact_[i]*i;\n    }\n\n\
    public:\n    MultivariateCompositionPlan(const Vec& g, const std::vector<int>&\
    \ shape) {\n        using namespace multivariate_detail;\n        std::vector<std::pair<int,int>>\
    \ axes;\n        for (int d : shape) {\n            if (d < 1) throw std::invalid_argument(\"\
    nonpositive axis length\");\n            if (d > max_volume/volume_) throw std::length_error(\"\
    box volume\");\n            if (d > 1) axes.emplace_back(d,volume_);\n       \
    \     volume_ *= d;\n            terms_ += d-1;\n        }\n        if (g.size()\
    \ != std::size_t(volume_)) throw std::invalid_argument(\"inner size\");\n    \
    \    constant_ = g[0];\n        factorials(terms_);\n        std::sort(axes.begin(),axes.end());\n\
    \        std::vector<int> dims;\n        perm_.push_back(0);\n        for (auto\
    \ [d,stride] : axes) {\n            dims.push_back(d);\n            int m = int(perm_.size());\n\
    \            for (int j = 1; j < d; ++j)\n                for (int i = 0; i <\
    \ m; ++i) perm_.push_back(perm_[i]+j*stride);\n        }\n        int skip = 1,\
    \ count = 1;\n        for (int i = 0; i < int(dims.size()); ++i) {\n         \
    \   int n = dims[i], width = volume_/skip/n;\n            // g_i = G(0,...,0,x_i,...)\
    \ - G(0,...,0,0,...).\n            if (width == 1) {\n                Vec inner(n);\n\
    \                for (int j = 1; j < n; ++j) inner[j] = g[perm_[skip*j]];\n  \
    \              stages_.emplace_back(std::in_place_type<ScalarAxis>,\n        \
    \                             n,1,count,inner,ScalarProduct{});\n            }\
    \ else {\n                std::vector<Row> inner(n);\n                for (int\
    \ j = 1; j < n; ++j) {\n                    inner[j].v.resize(width);\n      \
    \              for (int t = 0; t < width; ++t)\n                        inner[j].v[t]\
    \ = g[perm_[skip*(j+n*t)]];\n                }\n                RowProduct prod{{dims.begin()+i+1,dims.end()},width};\n\
    \                if (n <= 3)\n                    stages_.emplace_back(std::in_place_type<ShortAxis>,\n\
    \                                         n,width,count,inner,std::move(prod));\n\
    \                else\n                    stages_.emplace_back(std::in_place_type<BoxAxis>,\n\
    \                                         n,width,count,inner,std::move(prod));\n\
    \            }\n            count += n-1;\n            skip *= n;\n        }\n\
    \    }\n    int size() const { return volume_; }\n    int terms() const { return\
    \ terms_; }\n\n    Vec compose(const Vec& f) {\n        Vec dp(terms_);\n    \
    \    if (constant_ == mint{}) {\n            std::copy_n(f.begin(),std::min(f.size(),dp.size()),dp.begin());\n\
    \        } else {\n            if (f.size() > max_terms) throw std::length_error(\"\
    Taylor shift length\");\n            dp = eez::daily::taylor_shift<mint>(f,constant_,0,1,\n\
    \                eez::daily::ntt998::convolution,[](mint x) { return x.inv();\
    \ });\n            dp.resize(terms_);\n        }\n        // dp[u] starts at f^(u)(g[0]).\
    \ Reintroduce axes from largest to smallest.\n        for (int u = 0; u < terms_;\
    \ ++u) dp[u] *= fact_[u];\n        for (auto it = stages_.rbegin(); it != stages_.rend();\
    \ ++it)\n            dp = std::visit([&](auto& a) { return a.template step<false>(dp,ifact_);\
    \ },*it);\n        Vec out(volume_);\n        for (int i = 0; i < volume_; ++i)\
    \ out[perm_[i]] = dp[i];\n        return out;\n    }\n\n    // out[j] = dot(weights,\
    \ g^j), including the effect of g[0].\n    Vec project(const Vec& weights, std::size_t\
    \ m) {\n        if (weights.size() != perm_.size()) throw std::invalid_argument(\"\
    weight size\");\n        if (m > max_terms) throw std::length_error(\"projection\
    \ length\");\n        if (!m) return {};\n        Vec dp(volume_);\n        for\
    \ (int i = 0; i < volume_; ++i) dp[volume_-1-i] = weights[perm_[i]];\n       \
    \ for (auto& stage : stages_)\n            dp = std::visit([&](auto& a) { return\
    \ a.template step<true>(dp,ifact_); },stage);\n        dp.resize(m);\n       \
    \ if (constant_ != mint{}) {\n            // Transpose Taylor shift: j! sum_i\
    \ dp[i] c^(j-i)/(j-i)!.\n            factorials(int(m));\n            Vec a(m);\n\
    \            mint power = 1;\n            for (std::size_t i = 0; i < m; ++i)\
    \ {\n                a[i] = power*ifact_[i];\n                power *= constant_;\n\
    \            }\n            dp = eez::daily::ntt998::convolution(dp,a);\n    \
    \        dp.resize(m);\n        }\n        for (int i = 0; i < int(m) && i < int(fact_.size());\
    \ ++i) dp[i] *= fact_[i];\n        return dp;\n    }\n};\n\ninline auto multivariate_compose(const\
    \ MultivariateCompositionPlan::Vec& f,\n                                 const\
    \ MultivariateCompositionPlan::Vec& g,\n                                 const\
    \ std::vector<int>& shape) {\n    return MultivariateCompositionPlan(g,shape).compose(f);\n\
    }\n} // namespace eez::fast\n"
  dependsOn:
  - fast/fps/CompositionPlan.hpp
  - daily/convolution/ntt998.hpp
  - daily/fps/TaylorShift.hpp
  isVerificationFile: false
  path: fast/fps/MultivariateComposition.hpp
  requiredBy:
  - tests/multivariate_composition.cpp
  timestamp: '2026-12-30 19:09:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/fps/MultivariateComposition.hpp
layout: document
title: "\u591A\u5909\u6570 FPS \u3078\u306E\u591A\u9805\u5F0F\u5408\u6210\u3068 Power\
  \ Projection"
---

1 変数多項式 $$F(t)$$ と多変数級数 $$G$$ に対して、
$$F(G)\bmod(x_0^{n_0},\ldots,x_{K-1}^{n_{K-1}})$$ の全係数を求める。
転置を使うと、重み付き係数和 $$\langle w,G^j\rangle$$ をまとめて計算できる。

## 使い方

例えば $$G=1+x+y$$ を $$F(t)=1+2t+3t^2$$ に代入し、$$x^2=y^2=0$$ とすると、
$$F(G)=6+8x+8y+6xy$$ となる。

```cpp
#include "fast/fps/MultivariateComposition.hpp"
#include <cassert>
int main() {
    using namespace eez::fast;
    using Vec = MultivariateCompositionPlan::Vec;
    Vec f{1,2,3}, g{1,1,1,0};
    auto h = multivariate_compose(f,g,{2,2});
    assert((h == Vec{6,8,8,6}));

    MultivariateCompositionPlan plan(g,{2,2});
    assert(plan.compose(f) == h);
    // [xy] G^j = j(j-1)
    assert((plan.project({0,0,0,1},5) == Vec{0,0,2,6,12}));
}
```

## API と制約

- C++20。名前空間は `eez::fast`。係数型は `eez::daily::ntt998::mint`（法 998244353）。
- `multivariate_compose(f,g,shape)` は合成を 1 回求める。外側の係数は昇冪順。空の多項式も可。
- `MultivariateCompositionPlan plan(g,shape)` は内側を固定する。軸長は正で順不同。$$N=\prod n_i\le 2^{19}$$。空の shape は定数 1 個を表す。
- `g`、重み、合成結果は長さ $$N$$。BoxSeries と同じく先頭の軸が最速で、添字は $$j_0+n_0(j_1+n_1(j_2+\cdots))$$。daily の MultivariateSeries は末尾の軸が最速なので注意。
- `plan.size()` は $$N$$、`plan.terms()` は $$D=1+\sum_i(n_i-1)$$。
- `plan.compose(f)` は前計算を再利用する。$$G(0)=0$$ なら先頭 $$D$$ 項だけを読む。定数項が非零なら外側全体を Taylor shift するので、移動前に打ち切らない。後者は長さ $$2^{22}$$ 以下。
- `plan.project(w,m)` は $$0\le j<m\le 2^{22}$$ について $$\sum_i w_i[G^j]_i$$ を返す。$$m=0$$ も可。
- 軸長・配列長の不整合は `std::invalid_argument`、上限超過は `std::length_error`。作業領域は軸数にも依存する。

## 計算方法

長さ 1 の軸を除き、軸長を昇順にする。先頭 $$i$$ 軸を 0 にした級数を $$G_i$$ とする。
$$P_i[u]=F^{(u)}(G_i)$$ を定数側から計算する。初期値は $$P_K[u]=u![t^u]F(t+G(0))$$。
軸 $$i$$ を戻すとき、$$H_i=G_i-G_{i+1}$$ の $$n_i$$ 乗は 0 なので、

$$
P_i[u]=\sum_{j=0}^{n_i-1} \frac{P_{i+1}[u+j]}{j!}H_i^j.
$$

右辺を残りの軸の打ち切り環上の 1 変数合成として CompositionPlan で処理する。
係数の積では、混合基数の各境界で添字を割った商の和を色にする。
添字の加算時に発生した繰り上がりの数だけ色がずれるので、同じ色の結果だけを残す。
合成用の軸は線形畳み込みの長さだけ確保する。

転置では重みを全軸で反転する。すると係数内積は積の最高次単項式の係数になり、
残りの軸での乗算には同じ積を使える。各段を逆順に転置し、最後に Taylor shift の転置を行う。

## 計算量

軸数を $$K$$、外側の長さまたは射影の出力長を $$M$$ とする。
構築は $$O(K+N\log^2 N)$$、合成・射影は各 $$O(N\log^2 N+M\log M)$$、
領域は $$O(N\log N+M)$$。$$G(0)=0$$ なら合成の $$M\log M$$ は不要で、射影では $$M$$ になる。

長さ 1 の軸を除いた後、段 $$i$$ で必要な導関数は $$c_i=1+\sum_{j<i}(n_j-1)$$ 個。
$$V_i=\prod_{j\ge i}n_j$$ とすると、段のコストは
$$O(c_i V_i(K-i)\log n_i\log N)$$。
昇順なので $$(K-i)\log n_i\le\log N$$。
さらに $$i\ge1$$ で $$c_iV_i\le i n_{i-1}V_i\le iN/2^{i-1}$$ だから全段の和は上記に収まる。

## 参考

- [zhoukangyang の解法（XMAS24C）](https://www.cnblogs.com/zkyJuruo/p/18809573)
- [nachia による導関数 DP の解説](https://scrapbox.io/nachia-cp/多変数FPS_in_多項式_O%28N%28log_N%29%5E2%29_時間（zhoukangyang_のブログより）)
- [Xmas Contest 2024 C — Compose Your Library](https://atcoder.jp/contests/xmascon24/tasks/xmascon24_c)
