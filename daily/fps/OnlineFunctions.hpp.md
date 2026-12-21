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
  - icon: ':warning:'
    path: daily/fps/OnlineSeries.hpp
    title: "\u7247\u5074\u56FA\u5B9A\u306E\u9010\u6B21\u7573\u307F\u8FBC\u307F\u30FB\
      \u30AA\u30F3\u30E9\u30A4\u30F3\u9006\u5143\u3068\u6307\u6570\u30FB\u30B0\u30E9\
      \u30D5\u4E0A\u306E\u7573\u307F\u8FBC\u307F DP"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_functions.cpp
    title: tests/daily_online_functions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/OnlineFunctions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/OnlineFunctions.hpp
  bundledCode: "#line 2 \"daily/fps/OnlineFunctions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/OnlineFunctions.hpp.html\n\
    #line 2 \"daily/fps/OnlineSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/OnlineSeries.hpp.html\n\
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
    \    return a;\n    }\n};\n} // namespace eez::daily::fps998\n#line 2 \"daily/math/ModularSquareRoots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModularSquareRoots.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #line 4 \"daily/math/Factor64.hpp\"\n#include <array>\n#line 8 \"daily/math/Factor64.hpp\"\
    \n#include <numeric>\n#line 11 \"daily/math/Factor64.hpp\"\n\nnamespace eez::daily\
    \ {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline constexpr\
    \ std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\ninline\
    \ constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a, U b,\
    \ U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U a,\
    \ U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n      \
    \  if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s) {\n\
    \    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 8 \"daily/math/ModularSquareRoots.hpp\"\
    \n#include <optional>\n#line 13 \"daily/math/ModularSquareRoots.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace square_root_detail {\nusing U = std::uint64_t;\nusing\
    \ W = __uint128_t;\n\ninline U mul(U a, U b, U m) { return static_cast<U>(W(a)\
    \ * b % m); }\ninline U sub(U a, U b, U m) { return a >= b ? a - b : m - (b -\
    \ a); }\ninline U power(U a, U n, U m) {\n    U result = 1;\n    for (; n; n >>=\
    \ 1, a = mul(a, a, m))\n        if (n & 1) result = mul(result, a, m);\n    return\
    \ result;\n}\n\n// p is already known to be prime.\ninline std::optional<U> prime_root(U\
    \ a, U p) {\n    if (p == 2 || a == 0) return a;\n    if (power(a, (p - 1) / 2,\
    \ p) != 1) return std::nullopt;\n    const int s = std::countr_zero(p - 1);\n\
    \    const U q = (p - 1) >> s;\n    U r = power(a, q / 2 + 1, p);\n    if (s ==\
    \ 1) return r;\n    U z = 2;\n    while (power(z, (p - 1) / 2, p) != p - 1) ++z;\n\
    \    U c = power(z, q, p), t = power(a, q, p);\n    int m = s;\n    while (t !=\
    \ 1) {\n        U tt = mul(t, t, p);\n        int i = 1;\n        while (tt !=\
    \ 1) { tt = mul(tt, tt, p); ++i; }\n        U b = c;\n        for (int j = i +\
    \ 1; j < m; ++j) b = mul(b, b, p);\n        c = mul(b, b, p);\n        r = mul(r,\
    \ b, p);\n        t = mul(t, c, p);\n        m = i;\n    }\n    return r;\n}\n\
    \ninline U inverse(U a, U m) {\n    U b = m, x = 1, y = 0;\n    while (b) {\n\
    \        const U q = a / b;\n        const U r = a % b;\n        const U z = sub(x,\
    \ mul(q, y, m), m);\n        a = b; b = r; x = y; y = z;\n    }\n    return x;\n\
    }\n\ninline std::pair<U, std::vector<U>> local(U a, U p, U q, unsigned e) {\n\
    \    a %= q;\n    if (!a) {\n        U stride = 1;\n        for (unsigned j =\
    \ 0; j < (e + 1) / 2; ++j) stride *= p;\n        return {stride, {0}};\n    }\n\
    \    unsigned v = 0;\n    for (; a % p == 0; a /= p) ++v;\n    if (v % 2) return\
    \ {1, {}};\n    U scale = 1;\n    for (unsigned j = 0; j < v / 2; ++j) scale *=\
    \ p;\n    // For v=2h, divide out p^(2h) before lifting the unit roots.\n    const\
    \ U mod = q / scale / scale;\n    std::vector<U> roots;\n    if (p == 2) {\n \
    \       roots.push_back(1);\n        for (U cur = 2; cur < mod; cur *= 2) {\n\
    \            std::vector<U> next;\n            for (U r : roots)\n           \
    \     for (U x : {r, r + cur})\n                    if (mul(x, x, cur * 2) ==\
    \ a % (cur * 2)) next.push_back(x);\n            if (next.empty()) return {1,\
    \ {}};\n            roots = std::move(next);\n        }\n    } else {\n      \
    \  const auto u = prime_root(a % p, p);\n        if (!u) return {1, {}};\n   \
    \     U r = *u;\n        if (mod != p) {\n            const U inv = power(mul(2,\
    \ r, p), p - 2, p);\n            for (U cur = p; cur < mod; cur *= p) {\n    \
    \            const U next = cur * p;\n                // The modular difference\
    \ is divisible by the old modulus cur.\n                const U delta = sub(a\
    \ % next, mul(r, r, next), next);\n                r += cur * mul(delta / cur,\
    \ inv, p);\n            }\n        }\n        roots = {r, mod - r};\n    }\n \
    \   for (U& r : roots) r *= scale;\n    return {q / scale, std::move(roots)};\n\
    }\n} // namespace square_root_detail\n\ninline std::optional<std::uint64_t> modular_sqrt_prime(std::uint64_t\
    \ a, std::uint64_t p) {\n    if (!is_prime_64(p)) throw std::invalid_argument(\"\
    prime square root needs a prime modulus\");\n    return square_root_detail::prime_root(a\
    \ % p, p);\n}\n\nclass ModularSquareRoots {\n    using U = std::uint64_t;\n  \
    \  U modulus_, stride_;\n    std::vector<U> residues_;\n    ModularSquareRoots(U\
    \ modulus, U stride, std::vector<U> residues)\n        : modulus_(modulus), stride_(stride),\
    \ residues_(std::move(residues)) {}\n    friend ModularSquareRoots modular_square_roots(U,\
    \ U);\n\npublic:\n    U modulus() const { return modulus_; }\n    U stride() const\
    \ { return stride_; }\n    std::span<const U> residues() const { return residues_;\
    \ }\n    U count() const { return (modulus_ / stride_) * residues_.size(); }\n\
    \    std::optional<U> kth(U k) const {\n        if (k >= count()) return std::nullopt;\n\
    \        return (k / residues_.size()) * stride_ + residues_[k % residues_.size()];\n\
    \    }\n};\n\ninline ModularSquareRoots modular_square_roots(std::uint64_t a,\
    \ std::uint64_t m) {\n    using namespace square_root_detail;\n    if (!m) throw\
    \ std::invalid_argument(\"square root needs a positive modulus\");\n    const\
    \ auto factors = factorize_64(m);\n    std::vector<U> residues{0};\n    U stride\
    \ = 1;\n    for (std::size_t i = 0, j; i < factors.size(); i = j) {\n        const\
    \ U p = factors[i];\n        U q = 1;\n        for (j = i; j < factors.size()\
    \ && factors[j] == p; ++j) q *= p;\n        auto [next_stride, roots] = local(a,\
    \ p, q, static_cast<unsigned>(j - i));\n        if (roots.empty()) return ModularSquareRoots(m,\
    \ 1, {});\n        // Combine modulo the chosen strides, not the full prime powers.\n\
    \        const U inv = inverse(stride % next_stride, next_stride);\n        std::vector<U>\
    \ next;\n        next.reserve(residues.size() * roots.size());\n        for (U\
    \ x : residues)\n            for (U y : roots) {\n                const U k =\
    \ mul(sub(y, x % next_stride, next_stride), inv, next_stride);\n             \
    \   next.push_back(x + stride * k);\n            }\n        stride *= next_stride;\n\
    \        residues = std::move(next);\n    }\n    std::sort(residues.begin(), residues.end());\n\
    \    return ModularSquareRoots(m, stride, std::move(residues));\n}\n\n} // namespace\
    \ eez::daily\n#line 5 \"daily/fps/OnlineFunctions.hpp\"\n\nnamespace eez::daily::fps998\
    \ {\n\n// Q[0]*C[t] = P[t] - [x^(t-1)] ((Q-Q[0])/x)*C.\nclass OnlineDivision {\n\
    \    OnlineProduct product{0,ntt998::convolution};\n    mint inv,prev;\n    bool\
    \ first=true;\npublic:\n    mint push(mint p,mint q) {\n        if (first) {\n\
    \            inv=q.inv();\n            first=false;\n            return prev=p*inv;\n\
    \        }\n        auto rest=product.push(q,prev);\n        return prev=(p-rest)*inv;\n\
    \    }\n};\n\nnamespace online_detail {\nclass IndexInverses {\n    std::vector<mint>\
    \ a{0};\npublic:\n    std::pair<usize,mint> next() {\n        const usize n=a.size();\n\
    \        if (n>=ntt998::mod) throw std::length_error(\"online precision\");\n\
    \        a.push_back(n==1 ? mint(1) : -mint(ntt998::mod/n)*a[ntt998::mod%n]);\n\
    \        return {n,a.back()};\n    }\n};\n} // namespace online_detail\n\n// D\
    \ log(f) = Df/f, D=x*d/dx. No lookahead needed.\nclass OnlineLog {\n    OnlineDivision\
    \ quotient;\n    online_detail::IndexInverses indices;\n    bool first=true;\n\
    public:\n    mint push(mint x) {\n        if (first) {\n            if (x!=1)\
    \ throw std::invalid_argument(\"log needs constant one\");\n            first=false;\n\
    \            return quotient.push(0,1);\n        }\n        auto [t,inv]=indices.next();\n\
    \        return quotient.push(x*t,x)*inv;\n    }\n};\n\nclass OnlinePower {\n\
    \    OnlineLog log;\n    OnlineExp exp;\n    mint alpha;\npublic:\n    explicit\
    \ OnlinePower(mint exponent) : alpha(exponent) {}\n    mint push(mint x) { return\
    \ exp.push(alpha*log.push(x)); }\n};\n\n// Nonzero constant is necessary for a\
    \ causal square-root stream.\n// A series starting at x^(2k), k>0, would require\
    \ k future coefficients.\nclass OnlineSqrt {\n    OnlineSquare square;\n    mint\
    \ scale,prev;\n    usize count=0;\n    bool negative;\npublic:\n    explicit OnlineSqrt(bool\
    \ other_root=false) : negative(other_root) {}\n    mint push(mint x) {\n     \
    \   if (!count) {\n            if (x==0) throw std::invalid_argument(\"square\
    \ root needs nonzero constant\");\n            auto r=modular_sqrt_prime(x.val(),ntt998::mod);\n\
    \            if (!r) throw std::domain_error(\"no square root of constant\");\n\
    \            prev=negative ? -mint(*r) : mint(*r);\n            scale=(prev*2).inv();\n\
    \            count=1;\n            return prev;\n        }\n        mint rest=count==1\
    \ ? mint(0) : square.push(prev);\n        ++count;\n        return prev=(x-rest)*scale;\n\
    \    }\n};\n\n// Track both outputs. The derivatives have a common input f' and\
    \ use\n// only previously emitted coefficients of sin(f) and cos(f).\nclass OnlineSinCos\
    \ {\n    OnlineProduct a{0,ntt998::convolution},b{0,ntt998::convolution};\n  \
    \  online_detail::IndexInverses indices;\n    mint s=0,c=1;\n    bool first=true;\n\
    public:\n    std::pair<mint,mint> push(mint x) {\n        if (first) {\n     \
    \       if (x!=0) throw std::invalid_argument(\"sine needs zero constant\");\n\
    \            first=false;\n            return {s,c};\n        }\n        auto\
    \ [t,inv]=indices.next();\n        const mint ds=a.push(t*x,c),dc=-b.push(t*x,s);\n\
    \        s=ds*inv;\n        c=dc*inv;\n        return {s,c};\n    }\n};\n} //\
    \ namespace eez::daily::fps998\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/OnlineFunctions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/OnlineFunctions.hpp.html\n#include\
    \ \"OnlineSeries.hpp\"\n#include \"../math/ModularSquareRoots.hpp\"\n\nnamespace\
    \ eez::daily::fps998 {\n\n// Q[0]*C[t] = P[t] - [x^(t-1)] ((Q-Q[0])/x)*C.\nclass\
    \ OnlineDivision {\n    OnlineProduct product{0,ntt998::convolution};\n    mint\
    \ inv,prev;\n    bool first=true;\npublic:\n    mint push(mint p,mint q) {\n \
    \       if (first) {\n            inv=q.inv();\n            first=false;\n   \
    \         return prev=p*inv;\n        }\n        auto rest=product.push(q,prev);\n\
    \        return prev=(p-rest)*inv;\n    }\n};\n\nnamespace online_detail {\nclass\
    \ IndexInverses {\n    std::vector<mint> a{0};\npublic:\n    std::pair<usize,mint>\
    \ next() {\n        const usize n=a.size();\n        if (n>=ntt998::mod) throw\
    \ std::length_error(\"online precision\");\n        a.push_back(n==1 ? mint(1)\
    \ : -mint(ntt998::mod/n)*a[ntt998::mod%n]);\n        return {n,a.back()};\n  \
    \  }\n};\n} // namespace online_detail\n\n// D log(f) = Df/f, D=x*d/dx. No lookahead\
    \ needed.\nclass OnlineLog {\n    OnlineDivision quotient;\n    online_detail::IndexInverses\
    \ indices;\n    bool first=true;\npublic:\n    mint push(mint x) {\n        if\
    \ (first) {\n            if (x!=1) throw std::invalid_argument(\"log needs constant\
    \ one\");\n            first=false;\n            return quotient.push(0,1);\n\
    \        }\n        auto [t,inv]=indices.next();\n        return quotient.push(x*t,x)*inv;\n\
    \    }\n};\n\nclass OnlinePower {\n    OnlineLog log;\n    OnlineExp exp;\n  \
    \  mint alpha;\npublic:\n    explicit OnlinePower(mint exponent) : alpha(exponent)\
    \ {}\n    mint push(mint x) { return exp.push(alpha*log.push(x)); }\n};\n\n//\
    \ Nonzero constant is necessary for a causal square-root stream.\n// A series\
    \ starting at x^(2k), k>0, would require k future coefficients.\nclass OnlineSqrt\
    \ {\n    OnlineSquare square;\n    mint scale,prev;\n    usize count=0;\n    bool\
    \ negative;\npublic:\n    explicit OnlineSqrt(bool other_root=false) : negative(other_root)\
    \ {}\n    mint push(mint x) {\n        if (!count) {\n            if (x==0) throw\
    \ std::invalid_argument(\"square root needs nonzero constant\");\n           \
    \ auto r=modular_sqrt_prime(x.val(),ntt998::mod);\n            if (!r) throw std::domain_error(\"\
    no square root of constant\");\n            prev=negative ? -mint(*r) : mint(*r);\n\
    \            scale=(prev*2).inv();\n            count=1;\n            return prev;\n\
    \        }\n        mint rest=count==1 ? mint(0) : square.push(prev);\n      \
    \  ++count;\n        return prev=(x-rest)*scale;\n    }\n};\n\n// Track both outputs.\
    \ The derivatives have a common input f' and use\n// only previously emitted coefficients\
    \ of sin(f) and cos(f).\nclass OnlineSinCos {\n    OnlineProduct a{0,ntt998::convolution},b{0,ntt998::convolution};\n\
    \    online_detail::IndexInverses indices;\n    mint s=0,c=1;\n    bool first=true;\n\
    public:\n    std::pair<mint,mint> push(mint x) {\n        if (first) {\n     \
    \       if (x!=0) throw std::invalid_argument(\"sine needs zero constant\");\n\
    \            first=false;\n            return {s,c};\n        }\n        auto\
    \ [t,inv]=indices.next();\n        const mint ds=a.push(t*x,c),dc=-b.push(t*x,s);\n\
    \        s=ds*inv;\n        c=dc*inv;\n        return {s,c};\n    }\n};\n} //\
    \ namespace eez::daily::fps998\n"
  dependsOn:
  - daily/fps/OnlineSeries.hpp
  - daily/convolution/ntt998.hpp
  - daily/convolution/RelaxedConvolution.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: daily/fps/OnlineFunctions.hpp
  requiredBy:
  - tests/daily_online_functions.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/OnlineFunctions.hpp
layout: document
title: "\u9010\u6B21\u5165\u529B\u306E FPS \u9664\u7B97\u30FB\u5BFE\u6570\u30FB\u4E00\
  \u822C\u5316\u51AA\u30FB\u5E73\u65B9\u6839\u30FB\u6B63\u5F26\u3068\u4F59\u5F26"
---

## 問題

入力が 1 係数ずつ確定する計算で、将来の係数を使わずに同じ次数の結果を取り出す。
次の入力が直前の出力に依存する母関数の漸化式にも利用できる。

## API

法 998244353。名前空間は `eez::daily::fps998`。最初の push が定数項、次が一次の項。

- `OnlineDivision d` の `d.push(p,q)` は分子と分母の次の係数を受け取り、P/Q の現在の係数を返す。分母の定数項は非零。
- `OnlineLog l` の `l.push(x)` は対数の現在の係数。入力の定数項は 1。
- `OnlinePower p(alpha)` の `p.push(x)` は一般化冪の現在の係数。定数項は 1、指数は係数型。負の整数や法上の分数も使える。
- `OnlineSqrt s` の `s.push(x)` は平方根の現在の係数。定数項が非零の平方剰余であること。`OnlineSqrt s(true)` で反対の符号を選ぶ。定数項 0 の場合は先の項が必要になるため、全体が分かってから Series の sqrt を使う。
- `OnlineSinCos t` の `t.push(x)` は正弦・余弦の現在の係数の組。入力の定数項は 0。

## 計算量

各演算は N 項合計で $O(N\\log^2 N)$ 時間、$O(N)$ 追加領域。各ブロックの畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/OnlineFunctions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    OnlineDivision cat;
    mint y=cat.push(1,1);
    for (int t=1; t<=5; ++t) y=cat.push(0,-y);
    assert(y==42);
}
~~~
