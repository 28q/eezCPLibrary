---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/NewtonBasisPlan.hpp
    title: "\u5358\u9805\u5F0F\u57FA\u5E95\u3068 Newton \u57FA\u5E95\u306E\u76F8\u4E92\
      \u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis
    links:
    - https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/newton_basis_plan.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis\"\
    \n#include <iostream>\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/fps/NewtonBasisPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/NewtonBasisPlan.hpp.html\n\
    #line 7 \"daily/fps/NewtonBasisPlan.hpp\"\n#include <utility>\n#line 9 \"daily/fps/NewtonBasisPlan.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T,class Convolve>\nclass NewtonBasisPlan\
    \ {\n    using Poly=std::vector<T>;\n    using Span=std::span<const T>;\n    using\
    \ S=std::size_t;\n    static constexpr S cutoff=32;\n    S n_;\n    T zero_,one_;\n\
    \    [[no_unique_address]] Convolve convolve_;\n    std::vector<Poly> product_;\n\
    \n    Poly multiply(Span a,Span b)const{\n        if(a.empty()||b.empty())return\
    \ {};\n        const S lim=Poly().max_size();\n        if(b.size()>lim || a.size()>lim-(b.size()-1))\n\
    \            throw std::length_error(\"Newton basis product too large\");\n  \
    \      const S size=a.size()+b.size()-1;\n        if(std::min(a.size(),b.size())>cutoff){\n\
    \            Poly r=convolve_(a,b);\n            if(r.size()!=size)throw std::length_error(\"\
    incorrect Newton basis convolution length\");\n            return r;\n       \
    \ }\n        Poly r(size,zero_);\n        for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j)\n\
    \            r[i+j]=r[i+j]+a[i]*b[j];\n        return r;\n    }\n    void build(S\
    \ v,Span nodes){\n        if(nodes.size()==1){product_[v]={zero_-nodes[0],one_};return;}\n\
    \        const S m=nodes.size()/2;\n        build(2*v,nodes.first(m));build(2*v+1,nodes.subspan(m));\n\
    \        product_[v]=multiply(product_[2*v],product_[2*v+1]);\n    }\n    Poly\
    \ reciprocal(Span f,S size)const{\n        Poly h{one_};\n        while(h.size()<size){\n\
    \            const S k=h.size()+std::min(h.size(),size-h.size());\n          \
    \  auto r=multiply(h,f.first(std::min(k,f.size())));\n            r.resize(k,zero_);\n\
    \            for(T& x:r)x=zero_-x;\n            r[0]=r[0]+one_+one_;\n       \
    \     h=multiply(h,r);\n            h.resize(k,zero_);\n        }\n        return\
    \ h;\n    }\n    std::pair<Poly,Poly> divide(Span f,Span g)const{\n        const\
    \ S m=g.size()-1,n=f.size()-m;\n        if(std::min(m,n)<=cutoff){\n         \
    \   Poly a(f.begin(),f.end()),q(n,zero_);\n            for(S i=n;i--!=0;){\n \
    \               q[i]=a[i+m];\n                for(S j=0;j<m;++j)a[i+j]=a[i+j]-q[i]*g[j];\n\
    \            }\n            a.resize(m,zero_);\n            return {std::move(a),std::move(q)};\n\
    \        }\n        const Poly reversed_g(g.rbegin(),g.rbegin()+std::min(n,g.size()));\n\
    \        const Poly reversed_f(f.rbegin(),f.rbegin()+n);\n        auto q=multiply(reversed_f,reciprocal(reversed_g,n));\n\
    \        q.resize(n,zero_);std::reverse(q.begin(),q.end());\n        auto a=multiply(q,g.first(m));a.resize(m,zero_);\n\
    \        for(S i=0;i<m;++i)a[i]=f[i]-a[i];\n        return {std::move(a),std::move(q)};\n\
    \    }\n    void split(S v,Span f,S offset,Poly& out)const{\n        if(f.size()==1){out[offset]=f[0];return;}\n\
    \        auto [a,b]=divide(f,product_[2*v]);\n        split(2*v,a,offset,out);split(2*v+1,b,offset+a.size(),out);\n\
    \    }\n    Poly join(S v,Span f)const{\n        if(f.size()==1)return {f[0]};\n\
    \        const S m=f.size()/2;\n        auto a=join(2*v,f.first(m));\n       \
    \ auto b=multiply(product_[2*v],join(2*v+1,f.subspan(m)));\n        for(S i=0;i<m;++i)b[i]=b[i]+a[i];\n\
    \        return b;\n    }\n    Poly padded(Span f)const{\n        if(f.size()>n_)throw\
    \ std::invalid_argument(\"Newton basis input too long\");\n        Poly out(f.begin(),f.end());\n\
    \        out.resize(n_,zero_);\n        return out;\n    }\npublic:\n    NewtonBasisPlan(Span\
    \ nodes,T zero,T one,Convolve convolve,S max_nodes=4'000'000)\n        :n_(nodes.size()),zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve)){\n\
    \        if(n_>max_nodes || n_>product_.max_size()/4 || n_>=Poly().max_size())\n\
    \            throw std::length_error(\"Newton basis node budget exceeded\");\n\
    \        if(n_){product_.resize(4*n_);build(1,nodes);}\n    }\n    S size()const{return\
    \ n_;}\n    Poly to_newton(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        Poly out(n_,zero_);\n        if(n_)split(1,f,0,out);\n        return\
    \ out;\n    }\n    Poly to_monomial(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        return n_?join(1,f):Poly{};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 5 \"verify/verify-yosupo-fps/newton_basis_plan.test.cpp\"\nint main(){\n\
    \    using namespace eez::daily;\n    using ntt998::mint;\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n;\n    if(!(std::cin>>n)||n<0)return 1;\n    std::vector<mint> a(n),nodes(n);\n\
    \    for(auto* v:{&a,&nodes})for(auto& x:*v){int y;if(!(std::cin>>y))return 1;x=y;}\n\
    \    const NewtonBasisPlan<mint,decltype(&ntt998::convolution)> plan(nodes,0,1,ntt998::convolution);\n\
    \    const auto out=plan.to_newton(a);\n    for(int i=0;i<n;++i){\n        if(i)std::cout<<'\
    \ ';\n        std::cout<<out[i].val();\n    }\n    std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis\"\
    \n#include <iostream>\n#include \"../../daily/convolution/ntt998.hpp\"\n#include\
    \ \"../../daily/fps/NewtonBasisPlan.hpp\"\nint main(){\n    using namespace eez::daily;\n\
    \    using ntt998::mint;\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n;\n    if(!(std::cin>>n)||n<0)return 1;\n    std::vector<mint> a(n),nodes(n);\n\
    \    for(auto* v:{&a,&nodes})for(auto& x:*v){int y;if(!(std::cin>>y))return 1;x=y;}\n\
    \    const NewtonBasisPlan<mint,decltype(&ntt998::convolution)> plan(nodes,0,1,ntt998::convolution);\n\
    \    const auto out=plan.to_newton(a);\n    for(int i=0;i<n;++i){\n        if(i)std::cout<<'\
    \ ';\n        std::cout<<out[i].val();\n    }\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/fps/NewtonBasisPlan.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/newton_basis_plan.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/newton_basis_plan.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/newton_basis_plan.test.cpp
- /verify/verify/verify-yosupo-fps/newton_basis_plan.test.cpp.html
title: verify/verify-yosupo-fps/newton_basis_plan.test.cpp
---
