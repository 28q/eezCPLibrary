---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/RecurrenceWindow.hpp
    title: "\u7DDA\u5F62\u6F38\u5316\u5F0F\u306E\u9023\u7D9A\u9805\uFF08\u4EFB\u610F\
      \u958B\u59CB\u6DFB\u5B57\uFF09\u3068\u8EE2\u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence
    links:
    - https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence\"\
    \n#line 2 \"fast/fps/RecurrenceWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/RecurrenceWindow.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Reuse a fixed linear recurrence and window for many initial vectors,\n\
    // or obtain a linear statistic of that window in the initial basis.\n// The caller\
    \ provides a cyclic transform and its normalized inverse.\ntemplate<class F, class\
    \ Transform>\nclass RecurrenceWindow {\n    using Vec = std::vector<F>;\n    int\
    \ d_, m_;\n    Transform transform_;\n    Vec q_, window_;\n\n    void run(Vec&\
    \ v, bool inverse) {\n        auto n = v.size();\n        transform_(v,inverse);\n\
    \        if (v.size() != n) throw std::invalid_argument(\"transform resized vector\"\
    );\n    }\n    static int length(int n) { return int(std::bit_ceil(unsigned(n)));\
    \ }\n\n    // Take coefficients [l,l+n) by cyclic convolution; higher folded\n\
    \    // coefficients, if any, land strictly below l.\n    Vec middle(Vec a, Vec\
    \ b, int l, int n) {\n        int len = length(std::max({l+n,int(a.size()),int(b.size()),int(a.size()+b.size())-1-l}));\n\
    \        a.resize(len,F(0)); b.resize(len,F(0));\n        run(a,false);\n    \
    \    run(b,false);\n        for (int j = 0; j < len; ++j) a[j] = a[j]*b[j];\n\
    \        run(a,true);\n        return Vec(a.begin()+l,a.begin()+l+n);\n    }\n\
    \    Vec reciprocal(const Vec& q,int n) {\n        Vec z{F(1)};\n        while\
    \ (int(z.size()) < n) {\n            int h = int(z.size()), extra = std::min(h,n-h);\n\
    \            Vec p(q.begin(),q.begin()+std::min(h+extra,int(q.size())));\n   \
    \         Vec error = middle(std::move(p),z,h,extra);\n            Vec tail =\
    \ middle(Vec(z.begin(),z.begin()+extra),std::move(error),0,extra);\n         \
    \   for (const auto& e : tail) z.push_back(F(0)-e);\n        }\n        return\
    \ z;\n    }\n\n    // Return cnt terms of 1/q starting at lo, with coefficients\
    \ of\n    // negative degree defined to be zero. No computation of lo+cnt.\n \
    \   Vec extract(const Vec& q,__int128_t lo,int cnt) {\n        if (lo <= 0) {\n\
    \            int pad = int(-lo);\n            auto z = reciprocal(q,cnt-pad);\n\
    \            z.insert(z.begin(),pad,F(0));\n            return z;\n        }\n\
    \        // 1/Q(x) = Q(-x) / R(x^2), R(x^2) = Q(x)Q(-x).\n        const auto sub\
    \ = lo > d_ ? (lo-d_+1)/2 : 0;\n        const int bias = int(lo-2*sub);\n    \
    \    const int take = (cnt+bias+1)/2;\n        int len = length(std::max(2*d_+1,cnt+d_));\n\
    \        Vec neg = q;\n        for (int j = 1; j <= d_; j += 2) neg[j] = F(0)-neg[j];\n\
    \        neg.resize(len,F(0));\n        run(neg,false);\n        Vec next;\n \
    \       {\n            Vec f = q;\n            f.resize(len,F(0));\n         \
    \   run(f,false);\n            for (int j = 0; j < len; ++j) f[j] = f[j]*neg[j];\n\
    \            run(f,true);\n            next.reserve(d_+1);\n            for (int\
    \ j = 0; j <= d_; ++j) next.push_back(f[2*j]);\n        }\n        auto half =\
    \ extract(next,sub,take);\n        Vec up(len,F(0));\n        for (int i = 0;\
    \ i < take; ++i) up[2*i] = half[i];\n        run(up,false);\n        for (int\
    \ j = 0; j < len; ++j) up[j] = up[j]*neg[j];\n        run(up,true);\n        //\
    \ The product degree is < cnt+bias+d_; len >= cnt+d_.\n        return Vec(up.begin()+bias,up.begin()+bias+cnt);\n\
    \    }\n\npublic:\n    RecurrenceWindow(const Vec& coeff, std::uint64_t start,\
    \ int count, Transform transform)\n        : d_(0), m_(count), transform_(std::move(transform))\
    \ {\n        if (coeff.empty() || count < 0) throw std::invalid_argument(\"invalid\
    \ recurrence\");\n        if (coeff.size() > INT_MAX/8 || count > INT_MAX/8)\n\
    \            throw std::length_error(\"recurrence window size\");\n        d_\
    \ = int(coeff.size());\n        q_.reserve(d_+1);\n        q_.push_back(F(1));\n\
    \        for (const auto& c : coeff) q_.push_back(F(0)-c);\n        if (m_) window_\
    \ = extract(q_,__int128_t(start)-d_+1,d_+m_-1);\n    }\n\n    Vec apply(const\
    \ Vec& initial) {\n        if (initial.size() != std::size_t(d_))\n          \
    \  throw std::invalid_argument(\"initial size\");\n        if (!m_) return {};\n\
    \        Vec p = middle(initial,q_,0,d_);\n        return middle(std::move(p),window_,d_-1,m_);\n\
    \    }\n\n    Vec transpose(const Vec& weights) {\n        if (weights.size()\
    \ != std::size_t(m_)) throw std::invalid_argument(\"weights size\");\n       \
    \ if (!m_) return Vec(d_,F(0));\n        // Reversed gradient w.r.t. p, then reversed\
    \ initial gradient.\n        Vec v = middle(Vec(weights.rbegin(),weights.rend()),window_,m_-1,d_);\n\
    \        Vec x = middle(std::move(v),q_,0,d_);\n        std::reverse(x.begin(),x.end());\n\
    \        return x;\n    }\n};\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#line\
    \ 5 \"daily/convolution/ntt998.hpp\"\n#include <concepts>\n#include <cstddef>\n\
    #line 8 \"daily/convolution/ntt998.hpp\"\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ d,m;std::uint64_t k;if(!(std::cin>>d>>k>>m))return 0;\n namespace ntt=eez::daily::ntt998;using\
    \ F=ntt::mint;std::vector<F> a(d),c(d);for(auto* p:{&a,&c})for(auto& x:*p){int\
    \ i;std::cin>>i;x=i;}\n auto tr=[](std::vector<F>& x,bool inv){if(inv)ntt::detail::transform<true>(x);else\
    \ ntt::detail::transform<false>(x);};\n eez::fast::RecurrenceWindow<F,decltype(tr)>\
    \ v(c,k,m,tr);auto answer=v.apply(a);for(int i=0;i<m;++i){if(i)std::cout<<' ';std::cout<<answer[i].val();}std::cout<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence\"\
    \n#include \"../../fast/fps/RecurrenceWindow.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ d,m;std::uint64_t k;if(!(std::cin>>d>>k>>m))return 0;\n namespace ntt=eez::daily::ntt998;using\
    \ F=ntt::mint;std::vector<F> a(d),c(d);for(auto* p:{&a,&c})for(auto& x:*p){int\
    \ i;std::cin>>i;x=i;}\n auto tr=[](std::vector<F>& x,bool inv){if(inv)ntt::detail::transform<true>(x);else\
    \ ntt::detail::transform<false>(x);};\n eez::fast::RecurrenceWindow<F,decltype(tr)>\
    \ v(c,k,m,tr);auto answer=v.apply(a);for(int i=0;i<m;++i){if(i)std::cout<<' ';std::cout<<answer[i].val();}std::cout<<'\\\
    n';\n}\n"
  dependsOn:
  - fast/fps/RecurrenceWindow.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp
---
