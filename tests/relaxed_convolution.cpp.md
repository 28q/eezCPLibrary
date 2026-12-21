---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/RelaxedConvolution.hpp
    title: "\u9010\u6B21\u5165\u529B\u304B\u3089\u7573\u307F\u8FBC\u307F\u3092\u4E00\
      \u4FC2\u6570\u305A\u3064\u6C42\u3081\u308B (RelaxedConvolution)"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/RelaxedConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/RelaxedConvolution.hpp.html\n\
    \n#include <cstddef>\n#include <functional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Both input\
    \ streams are extended together. Returns c_t = sum_i a_i*b_(t-i)\n// on the push\
    \ at timestamp t. The block backend must preserve operand order.\ntemplate<class\
    \ T,class Convolution,class Add=std::plus<T>,class Multiply=std::multiplies<T>>\n\
    class RelaxedConvolution {\n    T zero;\n    [[no_unique_address]] Convolution\
    \ convolution;\n    [[no_unique_address]] Add add;\n    [[no_unique_address]]\
    \ Multiply mul;\n    std::vector<T> a,b,out;\n\n    void accumulate(std::size_t\
    \ i,const T& x) { out[i]=add(out[i],x); }\n\n    void schedule(std::size_t p,std::size_t\
    \ w,std::size_t x,std::size_t y) {\n        if(w<=32) {\n            for(std::size_t\
    \ i=0;i<w;++i)\n                for(std::size_t j=0;j<w;++j)\n               \
    \     accumulate(p+i+j,mul(a[x+i],b[y+j]));\n        } else {\n            auto\
    \ block=convolution(std::span<const T>(a).subspan(x,w),\n                    \
    \               std::span<const T>(b).subspan(y,w));\n            if(block.size()!=2*w-1)\n\
    \                throw std::length_error(\"invalid relaxed convolution block size\"\
    );\n            for(std::size_t j=0;j<block.size();++j) accumulate(p+j,block[j]);\n\
    \        }\n    }\n\npublic:\n    RelaxedConvolution(T identity,Convolution backend,Add\
    \ addition={},Multiply multiplication={})\n        : zero(std::move(identity)),convolution(std::move(backend)),\n\
    \          add(std::move(addition)),mul(std::move(multiplication)) {}\n\n    std::size_t\
    \ size() const { return a.size(); }\n\n    T push(const T& x,const T& y) {\n \
    \       a.push_back(x);\n        b.push_back(y);\n        const std::size_t p=a.size(),t=p-1;\n\
    \        if(out.size()<p) out.resize(p,zero);\n        accumulate(t,mul(a[0],b[t]));\n\
    \        if(t) accumulate(t,mul(a[t],b[0]));\n\n        // Assign positive index\
    \ pairs to the scale w <= min(i,j) < 2*w.\n        // Each later w-block completed\
    \ at p contributes starting at sum p.\n        for(std::size_t w=1;w<=p/2 && p%w==0;w*=2)\
    \ {\n            if(2*w-1>out.max_size()-p)\n                throw std::length_error(\"\
    relaxed convolution too large\");\n            const std::size_t end=p+(2*w-1);\n\
    \            if(out.size()<end) out.resize(end,zero);\n            schedule(p,w,w,p-w);\n\
    \            if(w!=p-w) schedule(p,w,p-w,w);\n        }\n        return out[t];\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#line 7 \"daily/convolution/ntt998.hpp\"\
    \n#include <cstdint>\n#line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998\
    \ {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return out;\n}\n}\n#line 3 \"tests/relaxed_convolution.cpp\"\n\n#include\
    \ <array>\n#include <cassert>\n#line 7 \"tests/relaxed_convolution.cpp\"\n#include\
    \ <random>\n\nusing eez::daily::RelaxedConvolution;\nnamespace ntt=eez::daily::ntt998;\n\
    using Mint=ntt::mint;\n\nstruct Matrix {\n    using W=std::uint64_t;\n    std::array<W,4>\
    \ a{};\n    friend Matrix operator+(Matrix x,Matrix y) {\n        for (int i=0;i<4;++i)\
    \ x.a[i]+=y.a[i];\n        return x;\n    }\n    friend Matrix operator*(Matrix\
    \ x,Matrix y) {\n        return Matrix{{x.a[0]*y.a[0]+x.a[1]*y.a[2],x.a[0]*y.a[1]+x.a[1]*y.a[3],\n\
    \                       x.a[2]*y.a[0]+x.a[3]*y.a[2],x.a[2]*y.a[1]+x.a[3]*y.a[3]}};\n\
    \    }\n    friend bool operator==(Matrix,Matrix)=default;\n};\ntemplate<class\
    \ T> static std::vector<T> slow(std::span<const T> a,std::span<const T> b) {\n\
    \    std::vector<T> x(a.size()+b.size()-1);\n    for(std::size_t i=0;i<a.size();++i)\
    \ for(std::size_t j=0;j<b.size();++j)\n        x[i+j]=x[i+j]+a[i]*b[j];\n    return\
    \ x;\n}\nint main() {\n    std::mt19937 rng(804791);\n    for(int n:{0,1,2,31,32,63,64,65,127,128,129,255,256,257,511,512,513,1000})\
    \ {\n        int calls=0;\n        RelaxedConvolution online(Mint{},[&](std::span<const\
    \ Mint> a,std::span<const Mint> b) {\n            assert(a.size()==b.size() &&\
    \ a.size()>=64);\n            ++calls; return ntt::convolution(a,b);\n       \
    \ });\n        std::vector<Mint> a,b;\n        Mint prev=0;\n        for(int i=0;i<n;++i)\
    \ {\n            a.emplace_back(prev*Mint(rng())+Mint(rng()));\n            b.emplace_back(prev+Mint(rng()));\n\
    \            Mint x=0;\n            for(int j=0;j<=i;++j) x+=a[j]*b[i-j];\n  \
    \          prev=online.push(a.back(),b.back());\n            assert(prev==x &&\
    \ online.size()==std::size_t(i+1));\n        }\n        assert((calls>0)==(n>=128));\n\
    \    }\n    int matrix_calls=0;\n    RelaxedConvolution matrix(Matrix{},[&](std::span<const\
    \ Matrix> a,std::span<const Matrix> b) {\n        ++matrix_calls;\n        return\
    \ slow(a,b);\n    });\n    std::vector<Matrix> a,b;\n    for(int t=0;t<520;++t)\
    \ {\n        Matrix x,y;\n        for(auto& v:x.a) v=rng()%31;\n        for(auto&\
    \ v:y.a) v=rng()%77;\n        a.push_back(x); b.push_back(y);\n        Matrix\
    \ c{};\n        for(int j=0;j<=t;++j) c=c+a[j]*b[t-j];\n        assert(matrix.push(x,y)==c);\n\
    \    }\n    assert(matrix_calls>=9);\n\n    // FPS exp, coefficient n of g is\
    \ fed back after c_(n-1) is known.\n    const std::size_t n=32771;\n    std::vector<Mint>\
    \ f(n),g(n),derivative(n-1),inv(n);\n    for(std::size_t i=1;i<n;++i) {\n    \
    \    f[i]=rng();\n        derivative[i-1]=Mint(i)*f[i];\n        inv[i]=Mint(i).inv();\n\
    \    }\n    g[0]=1;\n    RelaxedConvolution exp(Mint{},ntt::convolution);\n  \
    \  for(std::size_t i=1;i<n;++i) g[i]=exp.push(derivative[i-1],g[i-1])*inv[i];\n\
    \    auto product=ntt::convolution(derivative,g);\n    for(std::size_t i=1;i<n;++i)\
    \ assert(Mint(i)*g[i]==product[i-1]);\n\n    RelaxedConvolution bad(Mint{},[](std::span<const\
    \ Mint>,std::span<const Mint>) {\n        return std::vector<Mint>{};\n    });\n\
    \    bool rejected=false;\n    try { for(int i=0;i<128;++i) bad.push(1,1); }\n\
    \    catch(const std::length_error&) { rejected=true; }\n    assert(rejected);\n\
    }\n"
  code: "#include \"../daily/convolution/RelaxedConvolution.hpp\"\n#include \"../daily/convolution/ntt998.hpp\"\
    \n\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include <random>\n\
    \nusing eez::daily::RelaxedConvolution;\nnamespace ntt=eez::daily::ntt998;\nusing\
    \ Mint=ntt::mint;\n\nstruct Matrix {\n    using W=std::uint64_t;\n    std::array<W,4>\
    \ a{};\n    friend Matrix operator+(Matrix x,Matrix y) {\n        for (int i=0;i<4;++i)\
    \ x.a[i]+=y.a[i];\n        return x;\n    }\n    friend Matrix operator*(Matrix\
    \ x,Matrix y) {\n        return Matrix{{x.a[0]*y.a[0]+x.a[1]*y.a[2],x.a[0]*y.a[1]+x.a[1]*y.a[3],\n\
    \                       x.a[2]*y.a[0]+x.a[3]*y.a[2],x.a[2]*y.a[1]+x.a[3]*y.a[3]}};\n\
    \    }\n    friend bool operator==(Matrix,Matrix)=default;\n};\ntemplate<class\
    \ T> static std::vector<T> slow(std::span<const T> a,std::span<const T> b) {\n\
    \    std::vector<T> x(a.size()+b.size()-1);\n    for(std::size_t i=0;i<a.size();++i)\
    \ for(std::size_t j=0;j<b.size();++j)\n        x[i+j]=x[i+j]+a[i]*b[j];\n    return\
    \ x;\n}\nint main() {\n    std::mt19937 rng(804791);\n    for(int n:{0,1,2,31,32,63,64,65,127,128,129,255,256,257,511,512,513,1000})\
    \ {\n        int calls=0;\n        RelaxedConvolution online(Mint{},[&](std::span<const\
    \ Mint> a,std::span<const Mint> b) {\n            assert(a.size()==b.size() &&\
    \ a.size()>=64);\n            ++calls; return ntt::convolution(a,b);\n       \
    \ });\n        std::vector<Mint> a,b;\n        Mint prev=0;\n        for(int i=0;i<n;++i)\
    \ {\n            a.emplace_back(prev*Mint(rng())+Mint(rng()));\n            b.emplace_back(prev+Mint(rng()));\n\
    \            Mint x=0;\n            for(int j=0;j<=i;++j) x+=a[j]*b[i-j];\n  \
    \          prev=online.push(a.back(),b.back());\n            assert(prev==x &&\
    \ online.size()==std::size_t(i+1));\n        }\n        assert((calls>0)==(n>=128));\n\
    \    }\n    int matrix_calls=0;\n    RelaxedConvolution matrix(Matrix{},[&](std::span<const\
    \ Matrix> a,std::span<const Matrix> b) {\n        ++matrix_calls;\n        return\
    \ slow(a,b);\n    });\n    std::vector<Matrix> a,b;\n    for(int t=0;t<520;++t)\
    \ {\n        Matrix x,y;\n        for(auto& v:x.a) v=rng()%31;\n        for(auto&\
    \ v:y.a) v=rng()%77;\n        a.push_back(x); b.push_back(y);\n        Matrix\
    \ c{};\n        for(int j=0;j<=t;++j) c=c+a[j]*b[t-j];\n        assert(matrix.push(x,y)==c);\n\
    \    }\n    assert(matrix_calls>=9);\n\n    // FPS exp, coefficient n of g is\
    \ fed back after c_(n-1) is known.\n    const std::size_t n=32771;\n    std::vector<Mint>\
    \ f(n),g(n),derivative(n-1),inv(n);\n    for(std::size_t i=1;i<n;++i) {\n    \
    \    f[i]=rng();\n        derivative[i-1]=Mint(i)*f[i];\n        inv[i]=Mint(i).inv();\n\
    \    }\n    g[0]=1;\n    RelaxedConvolution exp(Mint{},ntt::convolution);\n  \
    \  for(std::size_t i=1;i<n;++i) g[i]=exp.push(derivative[i-1],g[i-1])*inv[i];\n\
    \    auto product=ntt::convolution(derivative,g);\n    for(std::size_t i=1;i<n;++i)\
    \ assert(Mint(i)*g[i]==product[i-1]);\n\n    RelaxedConvolution bad(Mint{},[](std::span<const\
    \ Mint>,std::span<const Mint>) {\n        return std::vector<Mint>{};\n    });\n\
    \    bool rejected=false;\n    try { for(int i=0;i<128;++i) bad.push(1,1); }\n\
    \    catch(const std::length_error&) { rejected=true; }\n    assert(rejected);\n\
    }\n"
  dependsOn:
  - daily/convolution/RelaxedConvolution.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/relaxed_convolution.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/relaxed_convolution.cpp
layout: document
redirect_from:
- /library/tests/relaxed_convolution.cpp
- /library/tests/relaxed_convolution.cpp.html
title: tests/relaxed_convolution.cpp
---
