---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/GeometricSum.hpp
    title: "\u6307\u6570\u91CD\u307F\u4ED8\u304D\u591A\u9805\u5F0F\u306E\u7D2F\u7A4D\
      \u548C\u30FB\u5DEE\u5206\u65B9\u7A0B\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit
    links:
    - https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit
  bundledCode: "#line 1 \"verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit\"\
    \n#define LIMIT\n#line 2 \"fast/fps/GeometricSum.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/GeometricSum.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Weighted discrete antiderivatives over an exact field, in sample or\n\
    // coefficient form. A table of m consecutive samples needs m! nonzero.\ntemplate<class\
    \ F>\nclass GeometricSum {\n    using V = std::vector<F>;\n    F ratio_, constant_\
    \ = F(0);\n    V partial_, weight_;\n\n    static F pow(F x,std::uint64_t k) {\n\
    \        F v(1);\n        for (;k;k>>=1,x=x*x) if (k&1) v=v*x;\n        return\
    \ v;\n    }\n    static F integer(std::uint64_t n) {\n        F v(0),b(1);\n \
    \       for (;n;n>>=1,b=b+b) if (n&1) v=v+b;\n        return v;\n    }\n    static\
    \ int size(std::size_t m) {\n        if (!m) throw std::invalid_argument(\"GeometricSum\
    \ samples\");\n        if (m>INT_MAX/2) throw std::length_error(\"GeometricSum\
    \ degree\");\n        return int(m);\n    }\n    static V invfact(int m,F& fact)\
    \ {\n        fact=F(1);\n        for (int i=1;i<=m;++i) fact=fact*F(i);\n    \
    \    if (fact==F(0)) throw std::domain_error(\"GeometricSum characteristic\");\n\
    \        V t(m+1,F(0));\n        t[m]=fact.inv();\n        for (int i=m;i>0;--i)\
    \ t[i-1]=t[i]*F(i);\n        return t;\n    }\n\npublic:\n    // f(0),...,f(m-1),\
    \ deg f < m. The scaled Lagrange table at 0,...,m\n    // interpolates ratio^(m-i)*(S(i)-constant),\
    \ even for zero ratio.\n    GeometricSum(F ratio,const V& samples):ratio_(ratio)\
    \ {\n        int m=size(samples.size());\n        F fact(1),mult(1);\n       \
    \ weight_=invfact(m,fact);\n        for (int i=0;i<=m/2;++i) {\n            F\
    \ w=weight_[i]*weight_[m-i];\n            weight_[i]=w;\n            weight_[m-i]=w;\n\
    \        }\n        partial_.assign(m+1,F(0));\n        for (int i=0;i<m;++i)\
    \ {\n            partial_[i+1]=partial_[i]+mult*samples[i];\n            mult=mult*ratio;\n\
    \        }\n        mult=F(1);\n        F acc(0);\n        for (int i=m;i>=0;--i)\
    \ {\n            F w=mult*weight_[i];\n            acc=acc+w*partial_[i];\n  \
    \          weight_[i]=w;\n            mult=mult*(F(0)-ratio);\n        }\n   \
    \     if (!(ratio==F(1))) constant_=fact*acc*pow(F(1)-ratio,m).inv();\n      \
    \  for (int i=0;i<=m;++i) weight_[i]=weight_[i]*(partial_[i]-constant_);\n   \
    \ }\n\n    // Power samples i^degree by a multiplicative linear sieve. 0^0=1.\n\
    \    static GeometricSum power(F r,int degree) {\n        if (degree<0) throw\
    \ std::invalid_argument(\"GeometricSum negative exponent\");\n        int m=size(std::size_t(degree)+1);\n\
    \        V samples(m,F(1));\n        if (degree) samples[0]=F(0);\n        {\n\
    \            std::vector<int> primes;\n            std::vector<unsigned char>\
    \ composite(m,0);\n            for (int i=2;i<m;++i) {\n                if (!composite[i])\
    \ {\n                    primes.push_back(i);\n                    samples[i]=pow(F(i),degree);\n\
    \                }\n                int top=(m-1)/i;\n                for (int\
    \ p : primes) {\n                    if (p>top) break;\n                    composite[i*p]=1;\n\
    \                    samples[i*p]=samples[i]*samples[p];\n                   \
    \ if (i%p==0) break;\n                }\n            }\n        }\n        return\
    \ GeometricSum(r,samples);\n    }\n\n    // Sum_{0<=i<n} ratio^i f(i). No divisions\
    \ depending on the query,\n    // including when n reduces to one of the sample\
    \ nodes.\n    F prefix(std::uint64_t n) const {\n        if (n<partial_.size())\
    \ return partial_[std::size_t(n)];\n        int m=int(partial_.size())-1;\n  \
    \      F x=integer(n), value(0), product(1);\n        for (int i=0;i<=m;++i) {\n\
    \            F t=x-F(i);\n            value=value*t+product*weight_[i];\n    \
    \        product=product*t;\n        }\n        return constant_+pow(ratio_,n-m)*value;\n\
    \    }\n    // Rational generating function evaluated at ratio (not convergence).\n\
    \    F limit() const {\n        if (ratio_==F(1)) throw std::domain_error(\"GeometricSum\
    \ ratio one\");\n        return constant_;\n    }\n\n    // Ascending coefficients\
    \ of g such that r*g(X+h)-g(X)=f(X).\n    // Return m+1 entries; normalize g(0)=0\
    \ for r=1. The convolution\n    // callback returns the full linear product of\
    \ nonempty vectors.\n    template<class Conv>\n    static V antidifference(F r,F\
    \ h,const V& coeff,Conv conv) {\n        int m=size(coeff.size());\n        bool\
    \ integrate=r==F(1);\n        if (integrate && h==F(0)) throw std::domain_error(\"\
    GeometricSum zero step\");\n        F fact(1);\n        V inv=invfact(m,fact);\n\
    \        V a(m,F(0)),b(m,F(0));\n        F power=integrate ? h : r;\n        fact=F(1);\n\
    \        for (int i=0;i<m;++i) {\n            // a is the symbol of r exp(h D)\
    \ - 1 (divided by D for r=1).\n            a[i]=power*inv[i+int(integrate)];\n\
    \            power=power*h;\n            b[m-1-i]=coeff[i]*fact;\n           \
    \ fact=fact*F(i+1);\n        }\n        if (!integrate) a[0]=a[0]-F(1);\n    \
    \    auto multiply=[&](const V& x,const V& y) {\n            V z=conv(x,y);\n\
    \            if (z.size()!=x.size()+y.size()-1)\n                throw std::invalid_argument(\"\
    GeometricSum convolution length\");\n            return z;\n        };\n     \
    \   V inverse(1,a[0].inv());\n        for (int k=1;k<m;) {\n            int s=std::min(2*k,m);\n\
    \            V error=multiply(V(a.begin(),a.begin()+s),inverse);\n           \
    \ // The first k coefficients of a*inverse are 1,0,...,0.\n            V tail=multiply(V(error.begin()+k,error.begin()+s),inverse);\n\
    \            for (int i=0;i<s-k;++i) inverse.push_back(F(0)-tail[i]);\n      \
    \      k=s;\n        }\n        b=multiply(inverse,b);\n        V answer(m+1,F(0));\n\
    \        for (int i=0;i<m;++i) {\n            int j=i+int(integrate);\n      \
    \      answer[j]=b[m-1-i]*inv[j];\n        }\n        return answer;\n    }\n\
    };\n\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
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
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp\"\
    \n#include <iostream>\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ using Z=eez::daily::ntt998::mint;using G=eez::fast::GeometricSum<Z>;\n#ifdef\
    \ POLY\n int n;std::cin>>n;std::vector<Z>a(n);for(auto&x:a){int k;std::cin>>k;x=Z(k);}\n\
    \ auto b=G::antidifference(Z(1),Z(1),a,[](const auto&x,const auto&y){return eez::daily::ntt998::convolution(x,y);});\n\
    \ for(int i=0;i<=n;++i)std::cout<<b[i].val()<<(i==n?'\\n':' ');\n#else\n int r,d;std::cin>>r>>d;\n\
    #ifdef LIMIT\n std::cout<<G::power(Z(r),d).limit().val()<<'\\n';\n#else\n uint64_t\
    \ n;std::cin>>n;std::cout<<G::power(Z(r),d).prefix(n).val()<<'\\n';\n#endif\n\
    #endif\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit\"\
    \n#define LIMIT\n#include \"../../fast/fps/GeometricSum.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ using Z=eez::daily::ntt998::mint;using G=eez::fast::GeometricSum<Z>;\n#ifdef\
    \ POLY\n int n;std::cin>>n;std::vector<Z>a(n);for(auto&x:a){int k;std::cin>>k;x=Z(k);}\n\
    \ auto b=G::antidifference(Z(1),Z(1),a,[](const auto&x,const auto&y){return eez::daily::ntt998::convolution(x,y);});\n\
    \ for(int i=0;i<=n;++i)std::cout<<b[i].val()<<(i==n?'\\n':' ');\n#else\n int r,d;std::cin>>r>>d;\n\
    #ifdef LIMIT\n std::cout<<G::power(Z(r),d).limit().val()<<'\\n';\n#else\n uint64_t\
    \ n;std::cin>>n;std::cout<<G::power(Z(r),d).prefix(n).val()<<'\\n';\n#endif\n\
    #endif\n}\n"
  dependsOn:
  - fast/fps/GeometricSum.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp
- /verify/verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp.html
title: verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp
---
