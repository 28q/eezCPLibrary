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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/RecurrenceWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/RecurrenceWindow.hpp.html\n\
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
    \    return out;\n}\n}\n#line 3 \"tests/recurrence_window.cpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::daily::ntt998;\nusing F=mint;using V=std::vector<F>;\n\
    F dot(const V&a,const V&b){F z=0;for(size_t i=0;i<a.size();++i)z+=a[i]*b[i];return\
    \ z;}\nF power(F x,__uint128_t p){F a=1;for(;p;p>>=1,x*=x)if(p&1)a*=x;return a;}\n\
    V direct(const V& c,const V& a,int k,int m){\n V r=a;int d=c.size();\n for(int\
    \ i=d;i<k+m;++i){F v=0;for(int j=0;j<d;++j)v+=c[j]*r[i-j-1];r.push_back(v);}\n\
    \ return {r.begin()+k,r.begin()+k+m};\n}\nV kit(const V& c,const V&a,std::uint64_t\
    \ k,int m){\n const int d=c.size();V p(d),x(d);\n p[0]=1;if(d==1)x[0]=c[0];else\
    \ x[1]=1;\n auto mul=[&](const V& y,const V& z){\n  V r(2*d-1);for(int i=0;i<d;++i)for(int\
    \ j=0;j<d;++j)r[i+j]+=y[i]*z[j];\n  for(int i=2*d-2;i>=d;--i)for(int j=0;j<d;++j)r[i-j-1]+=r[i]*c[j];\n\
    \  r.resize(d);return r;\n };\n for(;k;k>>=1,x=mul(x,x))if(k&1)p=mul(p,x);\n V\
    \ z;\n for(int i=0;i<m;++i){\n  z.push_back(dot(p,a));\n  auto h=p.back();\n \
    \ for(int j=d-1;j>0;--j)p[j]=p[j-1]+h*c[d-1-j];\n  p[0]=h*c.back();\n }\n return\
    \ z;\n}\n\nint main(){\n std::mt19937 rng(541302);\n auto tr=[](V&v,bool inv){if(inv)detail::transform<true>(v);else\
    \ detail::transform<false>(v);};\n for(int tc=0;tc<800;++tc){\n  int d=1+rng()%29,m=rng()%45;\n\
    \  std::uint64_t k=tc%3==0?UINT64_MAX-rng()%12:tc%3==1?rng()%15:rng()%510;\n \
    \ V c(d),w(m);\n  for(auto&v:c)v=rng()%7;\n  for(auto&v:w)v=rng()%998244353;\n\
    \  if(tc%10==0)std::fill(c.begin(),c.end(),F(0));\n  eez::fast::RecurrenceWindow<F,decltype(tr)>\
    \ plan(c,k,m,tr);\n  auto dual=plan.transpose(w);\n  for(int i=0;i<3;++i){\n \
    \  V a(d);for(auto&v:a)v=rng()%998244353;\n   auto out=plan.apply(a);assert(out==kit(c,a,k,m));\n\
    \   if(k<512)assert(out==direct(c,a,int(k),m));\n   assert(dot(out,w)==dot(a,dual));\n\
    \  }\n }\n eez::fast::RecurrenceWindow<F,decltype(tr)> one({F(3)},UINT64_MAX,100,tr);\n\
    \ auto a=one.apply({F(7)});\n for(int i=0;i<100;++i)assert(a[i]==F(7)*power(F(3),__uint128_t(UINT64_MAX)+i));\n\
    \ int bad=0;\n try{(void)one.apply({});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)one.transpose(V(99));}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)eez::fast::RecurrenceWindow<F,decltype(tr)>({},1,1,tr);}catch(const\
    \ std::invalid_argument&){++bad;}\n auto broken=[](V&v,bool){v.clear();};\n try{(void)eez::fast::RecurrenceWindow<F,decltype(broken)>({1},200,10,broken);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n assert(bad==4);\n}\n"
  code: "#include \"../fast/fps/RecurrenceWindow.hpp\"\n#include \"../daily/convolution/ntt998.hpp\"\
    \n#include <cassert>\n#include <random>\nusing namespace eez::daily::ntt998;\n\
    using F=mint;using V=std::vector<F>;\nF dot(const V&a,const V&b){F z=0;for(size_t\
    \ i=0;i<a.size();++i)z+=a[i]*b[i];return z;}\nF power(F x,__uint128_t p){F a=1;for(;p;p>>=1,x*=x)if(p&1)a*=x;return\
    \ a;}\nV direct(const V& c,const V& a,int k,int m){\n V r=a;int d=c.size();\n\
    \ for(int i=d;i<k+m;++i){F v=0;for(int j=0;j<d;++j)v+=c[j]*r[i-j-1];r.push_back(v);}\n\
    \ return {r.begin()+k,r.begin()+k+m};\n}\nV kit(const V& c,const V&a,std::uint64_t\
    \ k,int m){\n const int d=c.size();V p(d),x(d);\n p[0]=1;if(d==1)x[0]=c[0];else\
    \ x[1]=1;\n auto mul=[&](const V& y,const V& z){\n  V r(2*d-1);for(int i=0;i<d;++i)for(int\
    \ j=0;j<d;++j)r[i+j]+=y[i]*z[j];\n  for(int i=2*d-2;i>=d;--i)for(int j=0;j<d;++j)r[i-j-1]+=r[i]*c[j];\n\
    \  r.resize(d);return r;\n };\n for(;k;k>>=1,x=mul(x,x))if(k&1)p=mul(p,x);\n V\
    \ z;\n for(int i=0;i<m;++i){\n  z.push_back(dot(p,a));\n  auto h=p.back();\n \
    \ for(int j=d-1;j>0;--j)p[j]=p[j-1]+h*c[d-1-j];\n  p[0]=h*c.back();\n }\n return\
    \ z;\n}\n\nint main(){\n std::mt19937 rng(541302);\n auto tr=[](V&v,bool inv){if(inv)detail::transform<true>(v);else\
    \ detail::transform<false>(v);};\n for(int tc=0;tc<800;++tc){\n  int d=1+rng()%29,m=rng()%45;\n\
    \  std::uint64_t k=tc%3==0?UINT64_MAX-rng()%12:tc%3==1?rng()%15:rng()%510;\n \
    \ V c(d),w(m);\n  for(auto&v:c)v=rng()%7;\n  for(auto&v:w)v=rng()%998244353;\n\
    \  if(tc%10==0)std::fill(c.begin(),c.end(),F(0));\n  eez::fast::RecurrenceWindow<F,decltype(tr)>\
    \ plan(c,k,m,tr);\n  auto dual=plan.transpose(w);\n  for(int i=0;i<3;++i){\n \
    \  V a(d);for(auto&v:a)v=rng()%998244353;\n   auto out=plan.apply(a);assert(out==kit(c,a,k,m));\n\
    \   if(k<512)assert(out==direct(c,a,int(k),m));\n   assert(dot(out,w)==dot(a,dual));\n\
    \  }\n }\n eez::fast::RecurrenceWindow<F,decltype(tr)> one({F(3)},UINT64_MAX,100,tr);\n\
    \ auto a=one.apply({F(7)});\n for(int i=0;i<100;++i)assert(a[i]==F(7)*power(F(3),__uint128_t(UINT64_MAX)+i));\n\
    \ int bad=0;\n try{(void)one.apply({});}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)one.transpose(V(99));}catch(const std::invalid_argument&){++bad;}\n\
    \ try{(void)eez::fast::RecurrenceWindow<F,decltype(tr)>({},1,1,tr);}catch(const\
    \ std::invalid_argument&){++bad;}\n auto broken=[](V&v,bool){v.clear();};\n try{(void)eez::fast::RecurrenceWindow<F,decltype(broken)>({1},200,10,broken);}\n\
    \ catch(const std::invalid_argument&){++bad;}\n assert(bad==4);\n}\n"
  dependsOn:
  - fast/fps/RecurrenceWindow.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/recurrence_window.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/recurrence_window.cpp
layout: document
redirect_from:
- /library/tests/recurrence_window.cpp
- /library/tests/recurrence_window.cpp.html
title: tests/recurrence_window.cpp
---
