---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/convolution/ResidueProduct.hpp
    title: "\u7D20\u6570\u51AA\u3092\u6CD5\u3068\u3059\u308B\u4E57\u6CD5\u7573\u307F\
      \u8FBC\u307F\u30FB\u8EE2\u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/mul_mod2n_convolution
    links:
    - https://judge.yosupo.jp/problem/mul_mod2n_convolution
  bundledCode: "#line 1 \"verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/mul_mod2n_convolution\"\n\
    #define POW2\n#line 2 \"fast/convolution/ResidueProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/ResidueProduct.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Convolution on the multiplicative monoid of Z / p^k Z (including zero).\n\
    // Coefficients need a commutative semiring, F(0), and an ordinary linear\n//\
    \ convolution callback. No division or subtraction is used here.\nclass ResidueProduct\
    \ {\n    using I = std::int64_t;\n    template<class F> using Row = std::vector<F>;\n\
    \    template<class F> using Level = std::vector<Row<F>>;\n    template<class\
    \ F> using Triangle = std::vector<std::vector<Level<F>>>;\n\n    int p_, k_, n_\
    \ = 1;\n    // Coordinates at valuation t: (sign, exponent in a cyclic subgroup).\n\
    \    std::vector<Level<int>> ids_;\n\n    static int power(I x, int e, int m)\
    \ {\n        I a = 1;\n        for (; e; e /= 2, x = x*x%m) if (e&1) a = a*x%m;\n\
    \        return int(a);\n    }\n    int generator() const {\n        if (p_ ==\
    \ 2) return 5;\n        int t = p_-1;\n        std::vector<int> primes;\n    \
    \    for (int d = 2; I(d)*d <= t; ++d) if (!(t%d)) {\n            primes.push_back(d);\n\
    \            do t /= d; while (!(t%d));\n        }\n        if (t > 1) primes.push_back(t);\n\
    \        for (int g = 2; ; ++g) {\n            bool ok = true;\n            for\
    \ (int d : primes) if (power(g,(p_-1)/d,p_) == 1) {\n                ok = false;\n\
    \                break;\n            }\n            if (ok) return k_ > 1 && power(g,p_-1,p_*p_)\
    \ == 1 ? g+p_ : g;\n        }\n    }\n\n    template<class F>\n    Level<F> collect(const\
    \ Row<F>& a, int t) const {\n        Level<F> y;\n        for (const auto& group\
    \ : ids_[t]) {\n            auto& b = y.emplace_back();\n            b.reserve(group.size());\n\
    \            for (int i : group) b.push_back(a[i]);\n        }\n        return\
    \ y;\n    }\n    template<class F>\n    Level<F> zeros(int t) const {\n      \
    \  return Level<F>(ids_[t].size(),Row<F>(ids_[t][0].size(),F(0)));\n    }\n\n\
    \    // Projection onto the next smaller unit group. The transpose copies\n  \
    \  // a coefficient to all its lifts, with no division by the fiber size.\n  \
    \  template<class F>\n    static void transfer(Level<F>& large, Level<F>& small,\
    \ bool adjoint) {\n        for (std::size_t s = 0; s < large.size(); ++s) {\n\
    \            auto& a = large[s];\n            auto& b = small[s % small.size()];\n\
    \            std::size_t j = 0;\n            for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n                if (adjoint) a[i] = a[i] + b[j];\n                else\
    \ b[j] = b[j] + a[i];\n                if (++j == b.size()) j = 0;\n         \
    \   }\n        }\n    }\n\n    template<class F>\n    Triangle<F> project(const\
    \ Row<F>& a, bool empty) const {\n        Triangle<F> z(k_);\n        for (int\
    \ t = 0; t < k_; ++t) {\n            z[t].reserve(t+1);\n            for (int\
    \ i = 0; i < t; ++i) {\n                z[t].push_back(zeros<F>(t));\n       \
    \         if (!empty) transfer(z[t-1][i],z[t][i],false);\n            }\n    \
    \        z[t].push_back(empty ? zeros<F>(t) : collect(a,t));\n        }\n    \
    \    return z;\n    }\n\n    template<class F>\n    std::vector<F> suffix(const\
    \ Triangle<F>& layers, const Row<F>& input) const {\n        std::vector<F> sum(k_+1,F(0));\n\
    \        sum[k_] = input[0];\n        for (int i = k_-1; i >= 0; --i) {\n    \
    \        sum[i] = sum[i+1];\n            for (const auto& row : layers[i][i])\n\
    \                for (const auto& v : row) sum[i] = sum[i]+v;\n        }\n   \
    \     return sum;\n    }\n\n    template<class F, class Conv>\n    static void\
    \ accumulate(const Level<F>& a, const Level<F>& b, Level<F>& c, Conv& conv) {\n\
    \        const std::size_t d = c[0].size();\n        for (std::size_t i = 0; i\
    \ < c.size(); ++i)\n            for (std::size_t j = 0; j < c.size(); ++j) {\n\
    \                auto v = conv(a[i],b[j]);\n                if (v.size() != 2*d-1)\
    \ throw std::invalid_argument(\"linear convolution length\");\n              \
    \  auto& row = c[i^j];\n                for (std::size_t e = 0; e < d; ++e) row[e]\
    \ = row[e]+v[e];\n                for (std::size_t e = d; e < v.size(); ++e) row[e-d]\
    \ = row[e-d]+v[e];\n            }\n    }\n\n    template<class F, class Conv>\n\
    \    Row<F> run(const Row<F>& a, const Row<F>& b, Conv& conv, bool adjoint) const\
    \ {\n        if (a.size() != std::size_t(n_) || b.size() != a.size())\n      \
    \      throw std::invalid_argument(\"residue array size\");\n        auto x =\
    \ project(a,false), y = project(b,adjoint);\n        auto sums = suffix(x,a);\n\
    \        Row<F> out(n_,F(0));\n        out[0] = sums[0]*b[0];\n        for (int\
    \ t = k_-1; t >= 0; --t) {\n            Level<F> c = adjoint ? collect(b,t) :\
    \ zeros<F>(t);\n            for (int i = 0; i <= t; ++i) {\n                int\
    \ j = t-i;\n                if (!adjoint) accumulate(x[t][i],y[t][j],c,conv);\n\
    \                else {\n                    // Inversion fixes the sign and negates\
    \ the exponent.\n                    for (auto& row : x[t][i]) std::reverse(row.begin()+1,row.end());\n\
    \                    accumulate(x[t][i],c,y[t][j],conv);\n                   \
    \ if (j < t) transfer(y[t-1][j],y[t][j],true);\n                }\n          \
    \  }\n            const auto& values = adjoint ? y[t][t] : c;\n            for\
    \ (std::size_t s = 0; s < values.size(); ++s)\n                for (std::size_t\
    \ e = 0; e < values[s].size(); ++e) {\n                    int id = ids_[t][s][e];\n\
    \                    out[id] = values[s][e];\n                    if (adjoint)\
    \ out[id] = out[id]+sums[k_-t]*b[0];\n                    else out[0] = out[0]+sums[k_-t]*b[id];\n\
    \                }\n        }\n        return out;\n    }\n\npublic:\n    ResidueProduct(int\
    \ prime, int exponent) : p_(prime), k_(exponent) {\n        if (p_ < 2 || k_ <\
    \ 0) throw std::invalid_argument(\"prime power\");\n        for (int d = 2; I(d)*d\
    \ <= p_; ++d)\n            if (!(p_%d)) throw std::invalid_argument(\"composite\
    \ base\");\n        for (int i = 0; i < k_; ++i) {\n            if (I(n_)*p_ >\
    \ INT_MAX/4) throw std::length_error(\"residue modulus\");\n            n_ *=\
    \ p_;\n        }\n        if (!k_) return;\n        int g = generator();\n   \
    \     for (int m = n_; m > 1; m /= p_) {\n            int signs = p_ == 2 && m\
    \ >= 4 ? 2 : 1;\n            int d = (m-m/p_)/signs, scale = n_/m;\n         \
    \   auto& layer = ids_.emplace_back(signs,Row<int>(d));\n            I x = 1;\n\
    \            for (int i = 0; i < d; ++i) {\n                layer[0][i] = int(x)*scale;\n\
    \                if (signs == 2) layer[1][i] = n_-layer[0][i];\n             \
    \   x = x*g%m;\n            }\n        }\n    }\n    int size() const { return\
    \ n_; }\n\n    // out[k] = sum_{ij = k mod n} a[i] b[j].\n    template<class F,\
    \ class Conv>\n    Row<F> multiply(const Row<F>& a, const Row<F>& b, Conv conv)\
    \ const {\n        return run(a,b,conv,false);\n    }\n    // out[j] = sum_i fixed[i]\
    \ weights[ij mod n].\n    template<class F, class Conv>\n    Row<F> transpose(const\
    \ Row<F>& fixed, const Row<F>& weights, Conv conv) const {\n        return run(fixed,weights,conv,true);\n\
    \    }\n};\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#line\
    \ 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n#line\
    \ 8 \"daily/convolution/ntt998.hpp\"\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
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
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp\"\
    \n#include <iostream>\nint main(){std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ d;if(!(std::cin>>d))return 0;\n#ifdef POW2\n eez::fast::ResidueProduct f(2,d);\n\
    #else\n eez::fast::ResidueProduct f(d,1);\n#endif\n namespace ntt=eez::daily::ntt998;int\
    \ n=f.size();std::vector<ntt::mint>a(n),b(n);\n for(auto* x:{&a,&b})for(auto&\
    \ y:*x){int v;std::cin>>v;y=v;}\n auto z=f.multiply(a,b,[](const auto& a,const\
    \ auto& b){return ntt::convolution(a,b);});for(int i=0;i<n;++i){if(i)std::cout<<'\
    \ ';std::cout<<z[i].val();}std::cout<<'\\n';}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/mul_mod2n_convolution\"\
    \n#define POW2\n#include \"../../fast/convolution/ResidueProduct.hpp\"\n#include\
    \ \"../../daily/convolution/ntt998.hpp\"\n#include <iostream>\nint main(){std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ d;if(!(std::cin>>d))return 0;\n#ifdef POW2\n eez::fast::ResidueProduct f(2,d);\n\
    #else\n eez::fast::ResidueProduct f(d,1);\n#endif\n namespace ntt=eez::daily::ntt998;int\
    \ n=f.size();std::vector<ntt::mint>a(n),b(n);\n for(auto* x:{&a,&b})for(auto&\
    \ y:*x){int v;std::cin>>v;y=v;}\n auto z=f.multiply(a,b,[](const auto& a,const\
    \ auto& b){return ntt::convolution(a,b);});for(int i=0;i<n;++i){if(i)std::cout<<'\
    \ ';std::cout<<z[i].val();}std::cout<<'\\n';}\n"
  dependsOn:
  - fast/convolution/ResidueProduct.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp
- /verify/verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp.html
title: verify/verify-yosupo-convolution/yosupo-mul-mod2n-convolution.test.cpp
---
