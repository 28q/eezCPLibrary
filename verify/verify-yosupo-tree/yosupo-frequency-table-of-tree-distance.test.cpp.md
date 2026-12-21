---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDistanceConvolution.hpp
    title: "\u6728\u4E0A\u306E\u91CD\u307F\u4ED8\u304D\u8DDD\u96E2\u7573\u307F\u8FBC\
      \u307F (TreeDistanceConvolution)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
    links:
    - https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/frequency_table_of_tree_distance\"\
    \n#line 2 \"daily/tree/TreeDistanceConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceConvolution.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Coefficient d is the sum of a[u]*b[v] over ordered\
    \ pairs at distance d.\n// The callback computes the ordered bilinear convolution\
    \ of its spans.\ntemplate<class T,class Convolution,class Add=std::plus<T>,class\
    \ Sub=std::minus<T>>\nstd::vector<T> tree_distance_convolution(\n    std::span<const\
    \ std::pair<int,int>> edges,std::span<const T> a,\n    std::span<const T> b,T\
    \ zero,Convolution convolution,Add add={},Sub sub={}) {\n    if(a.size()!=b.size()\
    \ || edges.size()!=(a.empty()?0:a.size()-1))\n        throw std::invalid_argument(\"\
    invalid tree distance convolution sizes\");\n    if(a.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree distance convolution too large\");\n \
    \   const int n=int(a.size());\n    if(!n) return {};\n\n    std::vector<std::vector<int>>\
    \ graph(n);\n    for(auto [u,v]:edges) {\n        if(u<0 || u>=n || v<0 || v>=n\
    \ || u==v)\n            throw std::invalid_argument(\"invalid tree edge\");\n\
    \        graph[u].push_back(v); graph[v].push_back(u);\n    }\n    {\n       \
    \ std::vector<bool> seen(n);\n        std::vector<int> queue{0};\n        seen[0]=true;\n\
    \        for(std::size_t i=0;i<queue.size();++i) for(int v:graph[queue[i]])\n\
    \            if(!seen[v]) {seen[v]=true;queue.push_back(v);}\n        if(int(queue.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n    }\n\n    std::vector<T>\
    \ answer(n,zero);\n    std::vector<bool> removed(n);\n    std::vector<int> todo{0},order,parent(n),size(n);\n\
    \    struct Visit { int v,parent,depth; };\n    std::vector<Visit> stack;\n  \
    \  std::vector<T> all_a,all_b,branch_a,branch_b;\n    auto append=[&](std::vector<T>&\
    \ x,std::vector<T>& y,int d,int v) {\n        if(int(x.size())<=d) {x.resize(d+1,zero);\
    \ y.resize(d+1,zero);}\n        x[d]=add(x[d],a[v]); y[d]=add(y[d],b[v]);\n  \
    \  };\n    auto fold=[&](const std::vector<T>& x,const std::vector<T>& y,\n  \
    \                std::size_t offset,bool subtract) {\n        auto c=convolution(std::span<const\
    \ T>(x),std::span<const T>(y));\n        if(c.size()!=x.size()+y.size()-1)\n \
    \           throw std::length_error(\"invalid distance convolution length\");\n\
    \        for(std::size_t i=0;i<c.size() && i+offset<answer.size();++i) {\n   \
    \         auto& cell=answer[i+offset];\n            cell=subtract?sub(cell,c[i]):add(cell,c[i]);\n\
    \        }\n    };\n    while(!todo.empty()) {\n        int root=todo.back();\n\
    \        todo.pop_back();\n        parent[root]=-1;\n        order.clear(); order.push_back(root);\n\
    \        for(std::size_t i=0;i<order.size();++i) {\n            int u=order[i];\n\
    \            for(int v:graph[u]) if(!removed[v] && v!=parent[u]) {\n         \
    \       parent[v]=u;\n                order.push_back(v);\n            }\n   \
    \     }\n        const int total=int(order.size());\n        int c=root;\n   \
    \     for(int i=total;i-- > 0;) {\n            int u=order[i], largest=0;\n  \
    \          size[u]=1;\n            for(int v:graph[u]) if(!removed[v] && v!=parent[u])\
    \ {\n                size[u]+=size[v];\n                largest=std::max(largest,size[v]);\n\
    \            }\n            if(std::max(largest,total-size[u])<=total/2) c=u;\n\
    \        }\n        removed[c]=true;\n        all_a.assign(1,a[c]); all_b.assign(1,b[c]);\n\
    \        for(int v:graph[c]) if(!removed[v]) {\n            todo.push_back(v);\n\
    \            branch_a.clear(); branch_b.clear();\n            stack.clear(); stack.push_back({v,c,1});\n\
    \            while(!stack.empty()) {\n                auto [u,p,d]=stack.back();\
    \ stack.pop_back();\n                append(all_a,all_b,d,u);\n              \
    \  append(branch_a,branch_b,d-1,u);\n                for(int w:graph[u]) if(!removed[w]\
    \ && w!=p) stack.push_back({w,u,d+1});\n            }\n            fold(branch_a,branch_b,2,true);\n\
    \        }\n        fold(all_a,all_b,0,false);\n    }\n    return answer;\n}\n\
    \n} // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#line 11 \"daily/convolution/ntt998.hpp\"\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp\"\
    \n\n#line 6 \"verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp\"\
    \n#include <iostream>\n#include <tuple>\n\nnamespace ntt=eez::daily::ntt998;\n\
    using U=std::uint64_t;\nusing Mint=ntt::mint;\nusing Span=std::span<const U>;\n\
    \n// In this verifier only, histogram mass on either side is <= 200,000.\n// Splitting\
    \ by 4096 makes all limb products exact under one NTT modulus.\nstatic std::vector<U>\
    \ exact(Span a,Span b) {\n    const std::size_t n=a.size()+b.size()-1;\n    std::vector<U>\
    \ out(n);\n    if(std::min(a.size(),b.size())<=32) {\n        for(std::size_t\
    \ i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\n            out[i+j]+=a[i]*b[j];\n\
    \        return out;\n    }\n    const bool square=std::equal(a.begin(),a.end(),b.begin(),b.end());\n\
    \    auto mul=[&](const std::vector<Mint>& x,const std::vector<Mint>& y) {\n \
    \       return square?ntt::square(x):ntt::convolution(x,y);\n    };\n    U sa=0,sb=0,ma=0,mb=0;\n\
    \    for(U x:a) {sa+=x;ma=std::max(ma,x);}\n    for(U x:b) {sb+=x;mb=std::max(mb,x);}\n\
    \    if(std::min(ma*sb,mb*sa)<ntt::mod) {\n        auto c=mul(std::vector<Mint>(a.begin(),a.end()),std::vector<Mint>(b.begin(),b.end()));\n\
    \        for(std::size_t i=0;i<n;++i) out[i]=c[i].val();\n        return out;\n\
    \    }\n    constexpr U base=4096;\n    auto split=[](Span x) {\n        std::vector<Mint>\
    \ lo,hi,both;\n        for(U v:x) {\n            lo.emplace_back(v%base); hi.emplace_back(v/base);\n\
    \            both.emplace_back(v%base+v/base);\n        }\n        return std::tuple{std::move(lo),std::move(hi),std::move(both)};\n\
    \    };\n    auto [a0,a1,a2]=split(a);\n    auto [b0,b1,b2]=split(b);\n    auto\
    \ lo=mul(a0,b0),hi=mul(a1,b1),both=mul(a2,b2);\n    for(std::size_t i=0;i<n;++i)\
    \ {\n        U cross=(both[i]-lo[i]-hi[i]).val();\n        out[i]=lo[i].val()+base*cross+base*base*hi[i].val();\n\
    \    }\n    return out;\n}\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin>>n)) return 0;\n \
    \   std::vector<std::pair<int,int>> edges(n-1);\n    for(auto& [u,v]:edges) std::cin>>u>>v;\n\
    \    const std::vector<U> one(n,1);\n    auto ans=eez::daily::tree_distance_convolution<U>(edges,one,one,0,exact);\n\
    \    for(int i=1;i<n;++i) std::cout<<ans[i]/2<<(i+1==n?'\\n':' ');\n    if(n==1)\
    \ std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/frequency_table_of_tree_distance\"\
    \n#include \"../../daily/tree/TreeDistanceConvolution.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n\n#include <cstdint>\n#include <iostream>\n#include <tuple>\n\nnamespace ntt=eez::daily::ntt998;\n\
    using U=std::uint64_t;\nusing Mint=ntt::mint;\nusing Span=std::span<const U>;\n\
    \n// In this verifier only, histogram mass on either side is <= 200,000.\n// Splitting\
    \ by 4096 makes all limb products exact under one NTT modulus.\nstatic std::vector<U>\
    \ exact(Span a,Span b) {\n    const std::size_t n=a.size()+b.size()-1;\n    std::vector<U>\
    \ out(n);\n    if(std::min(a.size(),b.size())<=32) {\n        for(std::size_t\
    \ i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\n            out[i+j]+=a[i]*b[j];\n\
    \        return out;\n    }\n    const bool square=std::equal(a.begin(),a.end(),b.begin(),b.end());\n\
    \    auto mul=[&](const std::vector<Mint>& x,const std::vector<Mint>& y) {\n \
    \       return square?ntt::square(x):ntt::convolution(x,y);\n    };\n    U sa=0,sb=0,ma=0,mb=0;\n\
    \    for(U x:a) {sa+=x;ma=std::max(ma,x);}\n    for(U x:b) {sb+=x;mb=std::max(mb,x);}\n\
    \    if(std::min(ma*sb,mb*sa)<ntt::mod) {\n        auto c=mul(std::vector<Mint>(a.begin(),a.end()),std::vector<Mint>(b.begin(),b.end()));\n\
    \        for(std::size_t i=0;i<n;++i) out[i]=c[i].val();\n        return out;\n\
    \    }\n    constexpr U base=4096;\n    auto split=[](Span x) {\n        std::vector<Mint>\
    \ lo,hi,both;\n        for(U v:x) {\n            lo.emplace_back(v%base); hi.emplace_back(v/base);\n\
    \            both.emplace_back(v%base+v/base);\n        }\n        return std::tuple{std::move(lo),std::move(hi),std::move(both)};\n\
    \    };\n    auto [a0,a1,a2]=split(a);\n    auto [b0,b1,b2]=split(b);\n    auto\
    \ lo=mul(a0,b0),hi=mul(a1,b1),both=mul(a2,b2);\n    for(std::size_t i=0;i<n;++i)\
    \ {\n        U cross=(both[i]-lo[i]-hi[i]).val();\n        out[i]=lo[i].val()+base*cross+base*base*hi[i].val();\n\
    \    }\n    return out;\n}\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin>>n)) return 0;\n \
    \   std::vector<std::pair<int,int>> edges(n-1);\n    for(auto& [u,v]:edges) std::cin>>u>>v;\n\
    \    const std::vector<U> one(n,1);\n    auto ans=eez::daily::tree_distance_convolution<U>(edges,one,one,0,exact);\n\
    \    for(int i=1;i<n;++i) std::cout<<ans[i]/2<<(i+1==n?'\\n':' ');\n    if(n==1)\
    \ std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/tree/TreeDistanceConvolution.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-frequency-table-of-tree-distance.test.cpp
---
