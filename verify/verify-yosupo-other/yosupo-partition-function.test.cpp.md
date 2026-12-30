---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/EulerProduct.hpp
    title: "\u6709\u9650 Euler \u7A4D\u306E\u4FC2\u6570\u30FB\u6307\u6570\u611F\u5EA6\
      \u30FB\u9078\u629E\u500B\u6570\u306E\u7DCF\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/partition_function
    links:
    - https://judge.yosupo.jp/problem/partition_function
  bundledCode: "#line 1 \"verify/verify-yosupo-other/yosupo-partition-function.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/partition_function\"\n#define\
    \ PARTITIONS\n#line 2 \"fast/fps/EulerProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/EulerProduct.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Capped Euler products G=product_i (1+z+...+z^cap)^multiplicity,\n//\
    \ z=x^weight, in an exact field with n! nonzero, modulo x^(n+1).\n// Conv computes\
    \ a full linear convolution of nonempty vectors.\ntemplate<class F,class Conv>\n\
    class EulerProduct {\npublic:\n    struct Factor { int weight; std::uint64_t cap;\
    \ F multiplicity; };\n    struct Response { F multiplicity, usage; };\n\nprivate:\n\
    \    using V=std::vector<F>;\n    int n_;\n    std::vector<Factor> factors_;\n\
    \    Conv conv_;\n    V inv_, g_;\n\n    static V inverses(int n) {\n        if\
    \ (n<0) throw std::invalid_argument(\"EulerProduct negative degree\");\n     \
    \   if (n>INT_MAX/4) throw std::length_error(\"EulerProduct degree\");\n     \
    \   V a(n+1,F(1));\n        for (int i=1;i<=n;++i) a[i]=a[i-1]*F(i);\n       \
    \ if (a[n]==F(0)) throw std::domain_error(\"EulerProduct characteristic\");\n\
    \        F x=a[n].inv();\n        for (int i=n;i>0;--i) {\n            a[i]=a[i-1]*x;\n\
    \            x=x*F(i);\n        }\n        return a;\n    }\n    static V product(const\
    \ V& a,const V& b,const Conv& conv) {\n        V c=conv(a,b);\n        if (c.size()!=a.size()+b.size()-1)\n\
    \            throw std::invalid_argument(\"EulerProduct convolution length\");\n\
    \        return c;\n    }\n    // Extend g*h=1 mod x^k to precision s<=2k.\n \
    \   static void extend(const V& g,V& h,int s,const Conv& conv) {\n        int\
    \ k=int(h.size());\n        V r=product(V(g.begin(),g.begin()+s),h,conv);\n  \
    \      V t=product(V(r.begin()+k,r.begin()+s),h,conv);\n        for (int i=0;i<s-k;++i)\
    \ h.push_back(F(0)-t[i]);\n    }\n    // Return 0 for a cutoff outside the truncation,\
    \ without overflowing cap+1.\n    int cutoff(const Factor& f) const {\n      \
    \  if (f.cap>=std::uint64_t(n_/f.weight)) return 0;\n        return f.weight*(int(f.cap)+1);\n\
    \    }\n    void build() {\n        V logd(n_+1,F(0));\n        for (const auto&\
    \ f : factors_) {\n            if (f.weight<=0) throw std::invalid_argument(\"\
    EulerProduct weight\");\n            if (f.weight>n_) continue;\n            int\
    \ b=cutoff(f);\n            logd[f.weight]=logd[f.weight]+f.multiplicity;\n  \
    \          if (b) logd[b]=logd[b]-f.multiplicity;\n        }\n        // Turn\
    \ unbounded exponents into x G'/G by a divisor sum.\n        for (int d=n_;d>0;--d)\
    \ {\n            F z=F(d)*logd[d];\n            logd[d]=z;\n            for (int\
    \ i=d+d;i<=n_;i+=d) logd[i]=logd[i]+z;\n        }\n        g_.assign(1,F(1));\n\
    \        V inverse(1,F(1));\n        for (int k=1;k<=n_;) {\n            int s=std::min(2*k,n_+1);\n\
    \            // Residual H*g-x*g' vanishes below k. Above k, g is\n          \
    \  // truncated, so the residual is exactly the tail of H*g.\n            V r=product(V(logd.begin(),logd.begin()+s),g_,conv_);\n\
    \            V delta=product(V(r.begin()+k,r.begin()+s),inverse,conv_);\n    \
    \        delta.resize(s-k,F(0));\n            for (int i=k;i<s;++i) delta[i-k]=delta[i-k]*inv_[i];\n\
    \            V tail=product(delta,g_,conv_);\n            g_.insert(g_.end(),tail.begin(),tail.begin()+(s-k));\n\
    \            if (s<=n_) extend(g_,inverse,s,conv_);\n            k=s;\n      \
    \  }\n    }\n\npublic:\n    EulerProduct(int n,std::vector<Factor> factors,Conv\
    \ conv)\n        : n_(n), factors_(std::move(factors)), conv_(std::move(conv)),\
    \ inv_(inverses(n)) {\n        build();\n    }\n\n    const V& coefficients()\
    \ const { return g_; }\n\n    // Derivatives of reward dot G w.r.t. each multiplicity\
    \ and each\n    // marking variable z -> t_i z evaluated at t_i=1, respectively.\n\
    \    std::vector<Response> pullback(const V& reward) const {\n        if (reward.size()!=g_.size())\
    \ throw std::invalid_argument(\"EulerProduct reward size\");\n        V corr=product(V(reward.rbegin(),reward.rend()),g_,conv_);\n\
    \        V count(n_+1,F(0)), log(n_+1,F(0));\n        for (int d=1;d<=n_;++d)\
    \ {\n            for (int j=1,i=d;i<=n_;i+=d,++j) {\n                const F&\
    \ z=corr[n_-i];\n                count[d]=count[d]+z;\n                log[d]=log[d]+z*inv_[j];\n\
    \            }\n        }\n        std::vector<Response> result;\n        result.reserve(factors_.size());\n\
    \        for (const auto& f : factors_) {\n            int w=f.weight;\n     \
    \       if (w>n_) {\n                result.push_back({F(0),F(0)});\n        \
    \        continue;\n            }\n            int b=cutoff(f);\n            result.push_back({log[w]-log[b],f.multiplicity*(count[w]-F(b/w)*count[b])});\n\
    \        }\n        return result;\n    }\n\n    // Normalized inverse transform:\
    \ G=product_d (1-x^d)^(-a[d]).\n    // Returns n+1 entries, including a[0]=0,\
    \ not the original capped list.\n    static V factorize(const V& g,const Conv&\
    \ conv) {\n        if (g.empty() || !(g[0]==F(1))) throw std::invalid_argument(\"\
    EulerProduct constant\");\n        if (g.size()-1>INT_MAX/4) throw std::length_error(\"\
    EulerProduct degree\");\n        int n=int(g.size())-1;\n        V inv=inverses(n);\n\
    \        V h(1,F(1));\n        for (int k=1;k<=n;k*=2) extend(g,h,std::min(2*k,n+1),conv);\n\
    \        V a=g;\n        for (int i=0;i<=n;++i) a[i]=a[i]*F(i);\n        a=product(a,h,conv);\n\
    \        a.resize(n+1,F(0));\n        for (int d=1;d<=n;++d) {\n            for\
    \ (int j=d+d;j<=n;j+=d) a[j]=a[j]-a[d];\n            a[d]=a[d]*inv[d];\n     \
    \   }\n        return a;\n    }\n};\n\n} // namespace eez::fast\n#line 2 \"daily/convolution/ntt998.hpp\"\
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
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-other/yosupo-partition-function.test.cpp\"\
    \n#include <iostream>\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ using Z=eez::daily::ntt998::mint;auto conv=[](const auto&x,const auto&y){return\
    \ eez::daily::ntt998::convolution(x,y);};using D=eez::fast::EulerProduct<Z,decltype(conv)>;\n\
    \ int n,t;std::cin>>n;std::vector<D::Factor> f;\n#ifdef PARTITIONS\n t=n;for(int\
    \ i=1;i<=t;++i)f.push_back({i,UINT64_MAX,Z(1)});int l=0;\n#else\n std::cin>>t;std::vector<int>w(t+1);for(int\
    \ i=0;i<n;++i){int x;std::cin>>x;if(x<=t)++w[x];}for(int i=1;i<=t;++i)if(w[i])f.push_back({i,1,Z(w[i])});int\
    \ l=1;\n#endif\n D d(t,std::move(f),conv);auto a=d.coefficients();for(int i=l;i<=t;++i)std::cout<<a[i].val()<<(i==t?'\\\
    n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/partition_function\"\n\
    #define PARTITIONS\n#include \"../../fast/fps/EulerProduct.hpp\"\n#include \"\
    ../../daily/convolution/ntt998.hpp\"\n#include <iostream>\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ using Z=eez::daily::ntt998::mint;auto conv=[](const auto&x,const auto&y){return\
    \ eez::daily::ntt998::convolution(x,y);};using D=eez::fast::EulerProduct<Z,decltype(conv)>;\n\
    \ int n,t;std::cin>>n;std::vector<D::Factor> f;\n#ifdef PARTITIONS\n t=n;for(int\
    \ i=1;i<=t;++i)f.push_back({i,UINT64_MAX,Z(1)});int l=0;\n#else\n std::cin>>t;std::vector<int>w(t+1);for(int\
    \ i=0;i<n;++i){int x;std::cin>>x;if(x<=t)++w[x];}for(int i=1;i<=t;++i)if(w[i])f.push_back({i,1,Z(w[i])});int\
    \ l=1;\n#endif\n D d(t,std::move(f),conv);auto a=d.coefficients();for(int i=l;i<=t;++i)std::cout<<a[i].val()<<(i==t?'\\\
    n':' ');\n}\n"
  dependsOn:
  - fast/fps/EulerProduct.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-other/yosupo-partition-function.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-other/yosupo-partition-function.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-other/yosupo-partition-function.test.cpp
- /verify/verify/verify-yosupo-other/yosupo-partition-function.test.cpp.html
title: verify/verify-yosupo-other/yosupo-partition-function.test.cpp
---
