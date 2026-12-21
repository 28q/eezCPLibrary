---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/fps998.hpp
    title: "FPS \u9006\u5143\u3068\u7DDA\u5F62\u6F38\u5316\u5F0F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/math/BernoulliNumbers.hpp
    title: "Bernoulli \u6570\u3068\u7D2F\u4E57\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/bernoulli_number
    links:
    - https://judge.yosupo.jp/problem/bernoulli_number
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/bernoulli_number\"\n#line\
    \ 2 \"daily/fps/fps998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/fps998.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 4 \"daily/fps/fps998.hpp\"\n\nnamespace eez::daily::fps998\
    \ {\nusing ntt998::mint;\nusing ntt998::usize;\nusing ntt998::u64;\nusing poly\
    \ = std::vector<mint>;\ninline constexpr usize max_size = ntt998::max_size / 2;\n\
    \n// Return f^{-1} mod x^n. Coefficients beyond f.size() are zero.\ninline poly\
    \ inv(std::span<const mint> f, usize n) {\n    if (!n) return {};\n    if (n >\
    \ max_size) throw std::length_error(\"daily FPS inverse exceeds 2^22\");\n   \
    \ if (f.empty() || f[0] == mint{}) throw std::invalid_argument(\"nonzero constant\
    \ term required\");\n    poly g{f[0].inv()};\n    while (g.size() < n) {\n   \
    \     const auto next = std::min(n, g.size() * 2);\n        auto t = ntt998::convolution(f.first(std::min(next,\
    \ f.size())), g);\n        t.resize(next);\n        for (auto& x : t) x = -x;\n\
    \        t[0] += 2;\n        g = ntt998::convolution(g, t);\n        g.resize(next);\n\
    \    }\n    return g;\n}\ninline poly inv(std::span<const mint> f) { return inv(f,\
    \ f.size()); }\n\n// c[0] multiplies a[k-1], c[1] multiplies a[k-2], etc.\ninline\
    \ mint linear_recurrence(std::span<const mint> initial, std::span<const mint>\
    \ c, u64 k) {\n    const usize d = initial.size();\n    if (!d || c.size() !=\
    \ d) throw std::invalid_argument(\"initial and c must have the same positive length\"\
    );\n    if (k < d) return initial[static_cast<usize>(k)];\n    if (d >= max_size)\
    \ throw std::length_error(\"daily recurrence exceeds NTT limit\");\n    poly q(d+1);\n\
    \    q[0] = 1;\n    for (usize i = 0; i < d; ++i) q[i+1] = -c[i];\n    auto p\
    \ = ntt998::convolution(initial, q);\n    p.resize(d);\n    for (; k; k >>= 1)\
    \ {\n        auto neg = q;\n        for (usize i = 1; i < neg.size(); i += 2)\
    \ neg[i] = -neg[i];\n        auto a = ntt998::convolution(p, neg);\n        auto\
    \ b = ntt998::convolution(q, neg);\n        for (usize i = 0; i < d; ++i) p[i]\
    \ = a[2*i + (k & 1)];\n        for (usize i = 0; i <= d; ++i) q[i] = b[2*i];\n\
    \    }\n    return p[0]; // q[0] remains 1.\n}\n}\n#line 2 \"daily/math/BernoulliNumbers.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/BernoulliNumbers.hpp.html\n\
    #line 4 \"daily/math/BernoulliNumbers.hpp\"\n#include <limits>\n#line 7 \"daily/math/BernoulliNumbers.hpp\"\
    \n\nnamespace eez::daily {\n\nnamespace bernoulli_detail {\ntemplate<class F>\n\
    F divide(const F& x,const F& y) {\n    if constexpr(requires { x/y; }) return\
    \ x/y;\n    else return x*y.inv();\n}\n}  // namespace bernoulli_detail\n\n//\
    \ Inv inverts the provided ordinary power series through n coefficients.\ntemplate<class\
    \ F,class Inv>\nstd::vector<F> bernoulli_numbers(std::size_t n,Inv inv) {\n  \
    \  if(!n) return {};\n    if(n==std::numeric_limits<std::size_t>::max())\n   \
    \     throw std::length_error(\"Bernoulli coefficient count too large\");\n  \
    \  F fact{1};\n    for(std::size_t i=2;i<=n;++i) fact=fact*static_cast<F>(i);\n\
    \    if(fact==F{0}) throw std::invalid_argument(\"need invertible n!\");\n   \
    \ std::vector<F> f(n,F{0});\n    F inverse=bernoulli_detail::divide(F{1},fact);\n\
    \    for(auto i=n;i>0;--i) {\n        f[i-1]=inverse;\n        inverse=inverse*static_cast<F>(i);\n\
    \    }\n    auto a=inv(f,n);\n    if(a.size()!=n) throw std::invalid_argument(\"\
    FPS inverse returned wrong length\");\n    fact=F{1};\n    for(std::size_t i=1;i<n;++i)\
    \ {\n        fact=fact*static_cast<F>(i);\n        a[i]=a[i]*fact;\n    }\n  \
    \  return a;\n}\n\n// Faulhaber query sum_{i=0}^{n-1} i^k; B is an ordinary Bernoulli\
    \ table.\ntemplate<class F>\nF bernoulli_power_sum(F n,std::size_t k,const std::vector<F>&\
    \ b) {\n    if(k>=b.size()) throw std::invalid_argument(\"Bernoulli table too\
    \ short\");\n    F choose{1}, acc{0};\n    for(std::size_t i=0;i<=k;++i) {\n \
    \       acc=acc*n+choose*b[i];\n        if(i<k) {\n            const auto den=static_cast<F>(i+1);\n\
    \            if(den==F{0}) throw std::invalid_argument(\"nonunit Faulhaber denominator\"\
    );\n            choose=bernoulli_detail::divide(choose*static_cast<F>(k+1-i),den);\n\
    \        }\n    }\n    const auto den=static_cast<F>(k+1);\n    if(den==F{0})\
    \ throw std::invalid_argument(\"nonunit Faulhaber denominator\");\n    return\
    \ bernoulli_detail::divide(acc*n,den);\n}\n}  // namespace eez::daily\n#line 5\
    \ \"verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp\"\n#include <iostream>\n\
    \nint main() {\n    using namespace eez::daily;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    if (!(std::cin >> n)) return\
    \ 0;\n    const auto ans = bernoulli_numbers<fps998::mint>(n+1,[](const auto&\
    \ p,std::size_t m) {\n        return fps998::inv(p,m);\n    });\n    for(std::size_t\
    \ i=0;i<ans.size();++i) {\n        if(i) std::cout << ' ';\n        std::cout\
    \ << ans[i].val();\n    }\n    std::cout << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/bernoulli_number\"\n#include\
    \ \"../../daily/fps/fps998.hpp\"\n#include \"../../daily/math/BernoulliNumbers.hpp\"\
    \n#include <cstddef>\n#include <iostream>\n\nint main() {\n    using namespace\
    \ eez::daily;\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if (!(std::cin >> n)) return 0;\n    const auto ans =\
    \ bernoulli_numbers<fps998::mint>(n+1,[](const auto& p,std::size_t m) {\n    \
    \    return fps998::inv(p,m);\n    });\n    for(std::size_t i=0;i<ans.size();++i)\
    \ {\n        if(i) std::cout << ' ';\n        std::cout << ans[i].val();\n   \
    \ }\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/fps/fps998.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/BernoulliNumbers.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp.html
title: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
---
