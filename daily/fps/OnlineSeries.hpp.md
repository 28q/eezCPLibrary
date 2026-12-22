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
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/ImplicitSystem.hpp
    title: "\u9023\u7ACB\u975E\u7DDA\u5F62\u65B9\u7A0B\u5F0F\u3068\u9023\u7ACB\u5FAE\
      \u5206\u65B9\u7A0B\u5F0F\u3092\u81EA\u52D5\u5FAE\u5206\u3067\u89E3\u304F"
  - icon: ':warning:'
    path: daily/fps/OnlineFunctions.hpp
    title: "\u9010\u6B21\u5165\u529B\u306E FPS \u9664\u7B97\u30FB\u5BFE\u6570\u30FB\
      \u4E00\u822C\u5316\u51AA\u30FB\u5E73\u65B9\u6839\u30FB\u6B63\u5F26\u3068\u4F59\
      \u5F26"
  - icon: ':warning:'
    path: tests/daily_fps_system.cpp
    title: tests/daily_fps_system.cpp
  - icon: ':warning:'
    path: tests/daily_fps_toolkit.cpp
    title: tests/daily_fps_toolkit.cpp
  - icon: ':warning:'
    path: tests/daily_online_functions.cpp
    title: tests/daily_online_functions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/OnlineSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/OnlineSeries.hpp
  bundledCode: "#line 2 \"daily/fps/OnlineSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/OnlineSeries.hpp.html\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/convolution/RelaxedConvolution.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/RelaxedConvolution.hpp.html\n\
    \n#line 5 \"daily/convolution/RelaxedConvolution.hpp\"\n#include <functional>\n\
    #line 8 \"daily/convolution/RelaxedConvolution.hpp\"\n#include <utility>\n#line\
    \ 10 \"daily/convolution/RelaxedConvolution.hpp\"\n\nnamespace eez::daily {\n\n\
    // Both input streams are extended together. Returns c_t = sum_i a_i*b_(t-i)\n\
    // on the push at timestamp t. The block backend must preserve operand order.\n\
    template<class T,class Convolution,class Add=std::plus<T>,class Multiply=std::multiplies<T>>\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/fps/OnlineSeries.hpp\"\
    \n\nnamespace eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\n\
    \n// Return [x^t] A(x)K(x) on receipt of a_t. K is known in advance.\nclass SemiRelaxedConvolution\
    \ {\n    std::vector<mint> k,a,c;\npublic:\n    explicit SemiRelaxedConvolution(std::vector<mint>\
    \ kernel) : k(std::move(kernel)) {\n        while (!k.empty() && k.back()==0)\
    \ k.pop_back();\n    }\n    usize size() const { return a.size(); }\n    mint\
    \ push(mint x) {\n        a.push_back(x);\n        const usize p=a.size();\n \
    \       if (k.empty()) return 0;\n        if (c.size()<p) c.resize(p);\n     \
    \   c[p-1]+=k[0]*x;\n        // Lag [w,2w) only needs to be scheduled after each\
    \ full w-block.\n        for (usize w=1; w<k.size() && p%w==0; w*=2) {\n     \
    \       const usize len=std::min(w,k.size()-w);\n            if (c.size()<p+w+len-1)\
    \ c.resize(p+w+len-1);\n            if (len<=16) {\n                for (usize\
    \ i=0; i<w; ++i)\n                    for (usize j=0; j<len; ++j) c[p+i+j]+=a[p-w+i]*k[w+j];\n\
    \            } else {\n                auto r=ntt998::convolution(std::span(a).last(w),std::span(k).subspan(w,len));\n\
    \                for (usize i=0; i<r.size(); ++i) c[p+i]+=r[i];\n            }\n\
    \        }\n        return c[p-1];\n    }\n};\n\nusing OnlineProduct=RelaxedConvolution<mint,decltype(&ntt998::convolution)>;\n\
    // Symmetric off-diagonal blocks contribute twice. Diagonal blocks are squared.\n\
    class OnlineSquare {\n    std::vector<mint> a,c;\npublic:\n    mint push(mint\
    \ x) {\n        a.push_back(x);\n        const usize p=a.size();\n        if (c.size()<p)\
    \ c.resize(p);\n        c[p-1]+=a[0]*x*(p==1 ? 1 : 2);\n        for (usize w=1;\
    \ w<=p/2 && p%w==0; w*=2) {\n            if (c.size()<p+2*w-1) c.resize(p+2*w-1);\n\
    \            const auto left=std::span(a).subspan(w,w),right=std::span(a).last(w);\n\
    \            const mint factor=(p==2*w ? 1 : 2);\n            if (w<=16) {\n \
    \               for (usize i=0; i<w; ++i)\n                    for (usize j=0;\
    \ j<w; ++j) c[p+i+j]+=left[i]*right[j]*factor;\n            } else {\n       \
    \         auto prod=ntt998::convolution(left,right);\n                for (usize\
    \ j=0; j<prod.size(); ++j) c[p+j]+=prod[j]*factor;\n            }\n        }\n\
    \        return c[p-1];\n    }\n};\n\nclass OnlineInverse {\n    OnlineProduct\
    \ product{0,ntt998::convolution};\n    mint constant,prev;\n    bool init=false;\n\
    public:\n    mint push(mint x) {\n        if (!init) {\n            constant=x.inv();\n\
    \            init=true;\n            return prev=constant;\n        }\n      \
    \  return prev=-constant*product.push(x,prev);\n    }\n};\nclass OnlineExp {\n\
    \    OnlineProduct product{0,ntt998::convolution};\n    mint prev=1;\n    std::vector<mint>\
    \ inv;\npublic:\n    mint push(mint x) {\n        usize t=inv.size();\n      \
    \  if (!t) {\n            if (x!=0) throw std::invalid_argument(\"online exp needs\
    \ zero constant\");\n            inv.push_back(0);\n            return 1;\n  \
    \      }\n        if (t>=ntt998::mod) throw std::length_error(\"online exp precision\"\
    );\n        inv.push_back(t==1 ? mint(1) : -mint(ntt998::mod/t)*inv[ntt998::mod%t]);\n\
    \        return prev=product.push(x*t,prev)*inv[t];\n    }\n};\n\n// dp[v][t]\
    \ = base[v][t] + sum_{u->v} sum_{d=1..t} k[d]*dp[u][t-d].\nclass ConvolutionDP\
    \ {\n    using Row=std::vector<mint>;\n    using Table=std::vector<Row>;\n   \
    \ struct Edge { usize u,v; Row k; };\n    usize len;\n    Table base;\n    std::vector<Edge>\
    \ edges;\n\n    void solve_range(Table& a,usize l,usize r) const {\n        if\
    \ (r-l<=1) return;\n        const usize m=l+(r-l)/2;\n        solve_range(a,l,m);\n\
    \        // Each pair (source time, destination time) crosses exactly one split.\n\
    \        for (const auto& [u,v,k]:edges) {\n            const usize h=std::min(r-l,k.size());\n\
    \            if (h<=1) continue;\n            const usize start=std::max(l,m-std::min(m,h-1));\n\
    \            if (std::min(m-start,h)<=24) {\n                for (usize i=start;\
    \ i<m; ++i)\n                    for (usize j=m; j<std::min(r,i+h); ++j) a[v][j]+=a[u][i]*k[j-i];\n\
    \            } else {\n                auto c=ntt998::convolution(std::span(a[u]).subspan(start,m-start),\n\
    \                                           std::span(k).first(h));\n        \
    \        for (usize j=m; j<r && j-start<c.size(); ++j) a[v][j]+=c[j-start];\n\
    \            }\n        }\n        solve_range(a,m,r);\n    }\npublic:\n    ConvolutionDP(usize\
    \ vertices,usize last_time) : len(last_time+1) {\n        if (!len || len>ntt998::max_size/2)\
    \ throw std::length_error(\"DP horizon\");\n        base.assign(vertices,Row(len));\n\
    \    }\n    void set(usize u,usize t,mint value) { base.at(u).at(t)=value; }\n\
    \    void add_edge(usize u,usize v,Row k) {\n        if (u>=base.size() || v>=base.size())\
    \ throw std::out_of_range(\"DP vertex\");\n        if (!k.empty() && k[0]!=0)\
    \ throw std::invalid_argument(\"zero-time transition\");\n        if (k.size()>len)\
    \ k.resize(len);\n        while (!k.empty() && k.back()==0) k.pop_back();\n  \
    \      if (!k.empty()) edges.push_back({u,v,std::move(k)});\n    }\n    Table\
    \ solve() const {\n        Table a=base;\n        solve_range(a,0,len);\n    \
    \    return a;\n    }\n};\n} // namespace eez::daily::fps998\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/OnlineSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/OnlineSeries.hpp.html\n#include\
    \ \"../convolution/ntt998.hpp\"\n#include \"../convolution/RelaxedConvolution.hpp\"\
    \n\nnamespace eez::daily::fps998 {\nusing ntt998::mint;\nusing ntt998::usize;\n\
    \n// Return [x^t] A(x)K(x) on receipt of a_t. K is known in advance.\nclass SemiRelaxedConvolution\
    \ {\n    std::vector<mint> k,a,c;\npublic:\n    explicit SemiRelaxedConvolution(std::vector<mint>\
    \ kernel) : k(std::move(kernel)) {\n        while (!k.empty() && k.back()==0)\
    \ k.pop_back();\n    }\n    usize size() const { return a.size(); }\n    mint\
    \ push(mint x) {\n        a.push_back(x);\n        const usize p=a.size();\n \
    \       if (k.empty()) return 0;\n        if (c.size()<p) c.resize(p);\n     \
    \   c[p-1]+=k[0]*x;\n        // Lag [w,2w) only needs to be scheduled after each\
    \ full w-block.\n        for (usize w=1; w<k.size() && p%w==0; w*=2) {\n     \
    \       const usize len=std::min(w,k.size()-w);\n            if (c.size()<p+w+len-1)\
    \ c.resize(p+w+len-1);\n            if (len<=16) {\n                for (usize\
    \ i=0; i<w; ++i)\n                    for (usize j=0; j<len; ++j) c[p+i+j]+=a[p-w+i]*k[w+j];\n\
    \            } else {\n                auto r=ntt998::convolution(std::span(a).last(w),std::span(k).subspan(w,len));\n\
    \                for (usize i=0; i<r.size(); ++i) c[p+i]+=r[i];\n            }\n\
    \        }\n        return c[p-1];\n    }\n};\n\nusing OnlineProduct=RelaxedConvolution<mint,decltype(&ntt998::convolution)>;\n\
    // Symmetric off-diagonal blocks contribute twice. Diagonal blocks are squared.\n\
    class OnlineSquare {\n    std::vector<mint> a,c;\npublic:\n    mint push(mint\
    \ x) {\n        a.push_back(x);\n        const usize p=a.size();\n        if (c.size()<p)\
    \ c.resize(p);\n        c[p-1]+=a[0]*x*(p==1 ? 1 : 2);\n        for (usize w=1;\
    \ w<=p/2 && p%w==0; w*=2) {\n            if (c.size()<p+2*w-1) c.resize(p+2*w-1);\n\
    \            const auto left=std::span(a).subspan(w,w),right=std::span(a).last(w);\n\
    \            const mint factor=(p==2*w ? 1 : 2);\n            if (w<=16) {\n \
    \               for (usize i=0; i<w; ++i)\n                    for (usize j=0;\
    \ j<w; ++j) c[p+i+j]+=left[i]*right[j]*factor;\n            } else {\n       \
    \         auto prod=ntt998::convolution(left,right);\n                for (usize\
    \ j=0; j<prod.size(); ++j) c[p+j]+=prod[j]*factor;\n            }\n        }\n\
    \        return c[p-1];\n    }\n};\n\nclass OnlineInverse {\n    OnlineProduct\
    \ product{0,ntt998::convolution};\n    mint constant,prev;\n    bool init=false;\n\
    public:\n    mint push(mint x) {\n        if (!init) {\n            constant=x.inv();\n\
    \            init=true;\n            return prev=constant;\n        }\n      \
    \  return prev=-constant*product.push(x,prev);\n    }\n};\nclass OnlineExp {\n\
    \    OnlineProduct product{0,ntt998::convolution};\n    mint prev=1;\n    std::vector<mint>\
    \ inv;\npublic:\n    mint push(mint x) {\n        usize t=inv.size();\n      \
    \  if (!t) {\n            if (x!=0) throw std::invalid_argument(\"online exp needs\
    \ zero constant\");\n            inv.push_back(0);\n            return 1;\n  \
    \      }\n        if (t>=ntt998::mod) throw std::length_error(\"online exp precision\"\
    );\n        inv.push_back(t==1 ? mint(1) : -mint(ntt998::mod/t)*inv[ntt998::mod%t]);\n\
    \        return prev=product.push(x*t,prev)*inv[t];\n    }\n};\n\n// dp[v][t]\
    \ = base[v][t] + sum_{u->v} sum_{d=1..t} k[d]*dp[u][t-d].\nclass ConvolutionDP\
    \ {\n    using Row=std::vector<mint>;\n    using Table=std::vector<Row>;\n   \
    \ struct Edge { usize u,v; Row k; };\n    usize len;\n    Table base;\n    std::vector<Edge>\
    \ edges;\n\n    void solve_range(Table& a,usize l,usize r) const {\n        if\
    \ (r-l<=1) return;\n        const usize m=l+(r-l)/2;\n        solve_range(a,l,m);\n\
    \        // Each pair (source time, destination time) crosses exactly one split.\n\
    \        for (const auto& [u,v,k]:edges) {\n            const usize h=std::min(r-l,k.size());\n\
    \            if (h<=1) continue;\n            const usize start=std::max(l,m-std::min(m,h-1));\n\
    \            if (std::min(m-start,h)<=24) {\n                for (usize i=start;\
    \ i<m; ++i)\n                    for (usize j=m; j<std::min(r,i+h); ++j) a[v][j]+=a[u][i]*k[j-i];\n\
    \            } else {\n                auto c=ntt998::convolution(std::span(a[u]).subspan(start,m-start),\n\
    \                                           std::span(k).first(h));\n        \
    \        for (usize j=m; j<r && j-start<c.size(); ++j) a[v][j]+=c[j-start];\n\
    \            }\n        }\n        solve_range(a,m,r);\n    }\npublic:\n    ConvolutionDP(usize\
    \ vertices,usize last_time) : len(last_time+1) {\n        if (!len || len>ntt998::max_size/2)\
    \ throw std::length_error(\"DP horizon\");\n        base.assign(vertices,Row(len));\n\
    \    }\n    void set(usize u,usize t,mint value) { base.at(u).at(t)=value; }\n\
    \    void add_edge(usize u,usize v,Row k) {\n        if (u>=base.size() || v>=base.size())\
    \ throw std::out_of_range(\"DP vertex\");\n        if (!k.empty() && k[0]!=0)\
    \ throw std::invalid_argument(\"zero-time transition\");\n        if (k.size()>len)\
    \ k.resize(len);\n        while (!k.empty() && k.back()==0) k.pop_back();\n  \
    \      if (!k.empty()) edges.push_back({u,v,std::move(k)});\n    }\n    Table\
    \ solve() const {\n        Table a=base;\n        solve_range(a,0,len);\n    \
    \    return a;\n    }\n};\n} // namespace eez::daily::fps998\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/convolution/RelaxedConvolution.hpp
  isVerificationFile: false
  path: daily/fps/OnlineSeries.hpp
  requiredBy:
  - tests/daily_fps_toolkit.cpp
  - tests/daily_fps_system.cpp
  - tests/daily_online_functions.cpp
  - daily/fps/ImplicitSystem.hpp
  - daily/fps/OnlineFunctions.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/OnlineSeries.hpp
layout: document
title: "\u7247\u5074\u56FA\u5B9A\u306E\u9010\u6B21\u7573\u307F\u8FBC\u307F\u30FB\u30AA\
  \u30F3\u30E9\u30A4\u30F3\u9006\u5143\u3068\u6307\u6570\u30FB\u30B0\u30E9\u30D5\u4E0A\
  \u306E\u7573\u307F\u8FBC\u307F DP"
---

## 問題

係数列が低次から一項ずつ与えられるとき、積・逆元・指数の最新の係数を求める。
また、辺ごとに移動時間別の重みがある有向グラフで、各頂点への到着時刻別の重み総和を求める。

## API

`eez::daily::fps998`、法 998244353。最初の push が時刻 0。

- `SemiRelaxedConvolution s(kernel)` の `s.push(x)` は入力列と固定列の積の現在の係数。kernel[0] も使う。
- `OnlineSquare sq` の `sq.push(x)` は入力級数の二乗の現在の係数。異なるブロック間の積は対称性でまとめる。
- `OnlineInverse inv` と `OnlineExp exp` の `push(x)` は逆元と指数の現在の係数。最初の入力はそれぞれ非零と 0。
- `ConvolutionDP dp(V,T)` は 0 始まりの V 頂点、時刻 0 から T まで。`set(v,t,x)` で初期寄与を上書きする。既定は 0。
- `add_edge(u,v,k)` は遷移時間 d の重み k[d] を設定した辺を追加する。省略項は 0。k[0] は 0 に限る。自己ループ・多重辺・閉路も使える。
- `solve()` は $a_v[t]=b_v[t]+\\sum_{u\\to v}\\sum_{d=1}^{t} k_{uv}[d]a_u[t-d]$ を二次元 vector で返す。初期寄与 b は変化しない。

## 計算量

長さ K の固定列の保存に $O(K)$。逐次演算は N 回合計 $O(N\\log^2 N)$ 時間、入力保存を含め $O(N)$ 追加領域。
頂点数 $V>0$、辺数 $E$、時刻数 $L=T+1$ として $O(VL+EL\log^2 L)$ 時間、辺の重み列の保存を除いて $O(VL)$ 追加領域。
$V=0$ でも構築と `solve()` はそれぞれ $O(L)$ 時間。構築時は長さ $L$ の一時配列を使う。
L は $2^{22}$ 以下。逐次演算も各ブロックの積の全長を $2^{23}$ 以下にする。

## 使用例

~~~cpp
#include "daily/fps/OnlineSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    ConvolutionDP dp(2,4);
    dp.set(0,0,1);
    dp.add_edge(0,1,{0,2});
    dp.add_edge(1,0,{0,3});
    assert(dp.solve()[0][4]==36);
}
~~~
