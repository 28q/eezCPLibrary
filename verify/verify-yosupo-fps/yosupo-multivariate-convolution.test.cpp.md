---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/BoxSeries.hpp
    title: "\u591A\u5909\u6570 FPS \u306E\u5909\u6570\u5225\u6253\u3061\u5207\u308A\
      \u4ED8\u304D\u7A4D\u30FB\u9006\u5143\u30FB\u8EE2\u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/multivariate_convolution
    links:
    - https://judge.yosupo.jp/problem/multivariate_convolution
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/multivariate_convolution\"\
    \n#line 2 \"fast/fps/BoxSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/BoxSeries.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Mixed-radix\
    \ truncation modulo x_i^shape[i]. The first axis varies fastest.\n// Transform(v,\
    \ false) turns cyclic convolution into pointwise product;\n// Transform(v, true)\
    \ is its normalized inverse. Exact commutative ring.\ntemplate<class F, class\
    \ Transform>\nclass BoxSeries {\n    using Vec = std::vector<F>;\n    using Shape\
    \ = std::vector<int>;\n    Shape shape_;\n    int n_ = 1;\n    Transform transform_;\n\
    \n    void check(const Vec& a) const {\n        if (a.size() != std::size_t(n_))\
    \ throw std::invalid_argument(\"box volume mismatch\");\n    }\n    void run(Vec&\
    \ a, bool inverse) {\n        const auto n = a.size();\n        transform_(a,\
    \ inverse);\n        if (a.size() != n) throw std::invalid_argument(\"transform\
    \ resized vector\");\n    }\n\n    // For i+j=s < volume, chi(s)-chi(i)-chi(j)\
    \ counts carries\n    // across the k-1 internal radix boundaries, modulo k.\n\
    \    Vec product(const Shape& shape, const Vec& a, const Vec& b, int n) {\n  \
    \      if (n == 1) return {a[0]*b[0]};\n        const int k = int(shape.size());\n\
    \        const int length = int(std::bit_ceil(unsigned(2*n-1)));\n        std::vector<unsigned\
    \ char> chi(n, 0);\n        int stride = 1;\n        for (int t = 1; t < k; ++t)\
    \ {\n            stride *= shape[t-1];\n            for (int block = 1, i = stride;\
    \ i < n; ++block, i += stride) {\n                const int delta = block % k;\n\
    \                for (int j = i; j < i+stride; ++j) {\n                    int\
    \ c = chi[j] + delta;\n                    chi[j] = static_cast<unsigned char>(c\
    \ < k ? c : c-k);\n                }\n            }\n        }\n        std::vector<Vec>\
    \ x(k, Vec(length, F(0))), y(k, Vec(length, F(0)));\n        for (int i = 0; i\
    \ < n; ++i) x[chi[i]][i] = a[i], y[chi[i]][i] = b[i];\n        for (int c = 0;\
    \ c < k; ++c) {\n            run(x[c], false);\n            run(y[c], false);\n\
    \        }\n        // Form the cyclic product in the carry coordinate at each\
    \ frequency.\n        Vec z(k, F(0));\n        for (int f = 0; f < length; ++f)\
    \ {\n            std::fill(z.begin(), z.end(), F(0));\n            for (int i\
    \ = 0; i < k; ++i) {\n                const F u = x[i][f];\n                for\
    \ (int j = 0; j < k-i; ++j) z[i+j] = z[i+j] + u*y[j][f];\n                for\
    \ (int j = k-i; j < k; ++j) z[i+j-k] = z[i+j-k] + u*y[j][f];\n            }\n\
    \            for (int i = 0; i < k; ++i) x[i][f] = z[i];\n        }\n        for\
    \ (auto& row : x) run(row, true);\n        Vec out;\n        out.reserve(n);\n\
    \        for (int i = 0; i < n; ++i) out.push_back(x[chi[i]][i]);\n        return\
    \ out;\n    }\n\n    // Lift along the last axis over the smaller quotient ring.\n\
    \    // If a*g = 1 + X^h r, extend by appending -g*r mod X^(d-h).\n    Vec invert(Shape\
    \ shape, const Vec& a, const F& unit, int n) {\n        if (n == 1) return {unit};\n\
    \        const int d = shape.back(), h = (d+1)/2, slice = n/d;\n        const\
    \ int low = h*slice;\n        Shape half = shape;\n        if (h == 1) half.pop_back();\n\
    \        else half.back() = h;\n        Vec g = invert(std::move(half), a, unit,\
    \ low);\n        g.resize(n, F(0));\n        Vec r = product(shape, a, g, n);\n\
    \        r.erase(r.begin(), r.begin()+low);\n        if (d-h == 1) shape.pop_back();\n\
    \        else shape.back() = d-h;\n        Vec extra = product(shape, g, r, n-low);\n\
    \        for (int i = low; i < n; ++i) g[i] = F(0) - extra[i-low];\n        return\
    \ g;\n    }\n\npublic:\n    BoxSeries(const Shape& dimensions, Transform transform)\n\
    \        : transform_(std::move(transform)) {\n        for (int d : dimensions)\
    \ {\n            if (d <= 0) throw std::invalid_argument(\"nonpositive radix\"\
    );\n            if (d > (1 << 29)/n_) throw std::length_error(\"box volume\");\n\
    \            if (d != 1) shape_.push_back(d);\n            n_ *= d;\n        }\n\
    \    }\n    int size() const { return n_; }\n\n    Vec multiply(const Vec& a,\
    \ const Vec& b) {\n        check(a); check(b);\n        return product(shape_,\
    \ a, b, n_);\n    }\n    Vec transpose(const Vec& a, const Vec& weights) {\n \
    \       check(a); check(weights);\n        Vec out = product(shape_, a, Vec(weights.rbegin(),\
    \ weights.rend()), n_);\n        std::reverse(out.begin(), out.end());\n     \
    \   return out;\n    }\n    Vec inverse(const Vec& a, const F& inv_constant) {\n\
    \        check(a);\n        if (!(a[0]*inv_constant == F(1))) throw std::invalid_argument(\"\
    invalid inverse\");\n        return invert(shape_, a, inv_constant, n_);\n   \
    \ }\n};\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#line\
    \ 5 \"daily/convolution/ntt998.hpp\"\n#include <concepts>\n#line 7 \"daily/convolution/ntt998.hpp\"\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ k;if(!(std::cin>>k))return 0;\n namespace ntt=eez::daily::ntt998;using F=ntt::mint;\n\
    \ auto tr=[](std::vector<F>& v,bool inv){if(inv)ntt::detail::transform<true>(v);else\
    \ ntt::detail::transform<false>(v);};\n std::vector<int> d(k);for(int& i:d)std::cin>>i;\n\
    \ eez::fast::BoxSeries<F,decltype(tr)> f(d,tr);int n=f.size();\n std::vector<F>\
    \ a(n),b(n);for(auto* q:{&a,&b})for(auto& x:*q){int v;std::cin>>v;x=v;}\n auto\
    \ c=f.multiply(a,b);for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<c[i].val();}std::cout<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/multivariate_convolution\"\
    \n#include \"../../fast/fps/BoxSeries.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ k;if(!(std::cin>>k))return 0;\n namespace ntt=eez::daily::ntt998;using F=ntt::mint;\n\
    \ auto tr=[](std::vector<F>& v,bool inv){if(inv)ntt::detail::transform<true>(v);else\
    \ ntt::detail::transform<false>(v);};\n std::vector<int> d(k);for(int& i:d)std::cin>>i;\n\
    \ eez::fast::BoxSeries<F,decltype(tr)> f(d,tr);int n=f.size();\n std::vector<F>\
    \ a(n),b(n);for(auto* q:{&a,&b})for(auto& x:*q){int v;std::cin>>v;x=v;}\n auto\
    \ c=f.multiply(a,b);for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<c[i].val();}std::cout<<'\\\
    n';\n}\n"
  dependsOn:
  - fast/fps/BoxSeries.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp
---
