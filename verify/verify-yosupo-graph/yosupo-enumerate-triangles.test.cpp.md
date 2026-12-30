---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/graph/ShortCycles.hpp
    title: "\u4E09\u89D2\u5F62\u30FB\u56DB\u89D2\u5F62\u306E\u8FBA\u91CD\u307F\u7A4D\
      \u548C\u3068\u8FBA\u3054\u3068\u306E\u5BC4\u4E0E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/enumerate_triangles
    links:
    - https://judge.yosupo.jp/problem/enumerate_triangles
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_triangles\"\n#define\
    \ TRI\n#line 2 \"fast/graph/ShortCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/ShortCycles.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Vertex-simple undirected cycles; different parallel input edges are\n\
    // different choices. F is a commutative semiring with F(0), + and *.\ntemplate<class\
    \ F>\nclass ShortCycles {\npublic:\n    struct Profile {\n        F total;\n \
    \       // Partial derivatives, not contributions multiplied by own weight.\n\
    \        std::vector<F> vertex, edge;\n    };\nprivate:\n    struct Arc { int\
    \ to, id; };\n    int n_, unique_ = 0;\n    std::vector<int> group_, rank_;\n\
    \    std::vector<std::vector<Arc>> adj_;\n\n    template<bool four>\n    Profile\
    \ evaluate(const std::vector<F>& x, const std::vector<F>& w) const {\n       \
    \ if (x.size() != adj_.size() || w.size() != group_.size())\n            throw\
    \ std::invalid_argument(\"cycle weight count\");\n        std::vector<F> y(unique_,F(0)),\
    \ g(unique_,F(0)), h(n_,F(0));\n        for (std::size_t i = 0; i < group_.size();\
    \ ++i) {\n            int j = group_[i];\n            if (j >= 0) y[j] = y[j]\
    \ + w[i];\n        }\n        std::vector<int> mark(n_,INT_MIN);\n        std::vector<int>\
    \ direct(four ? 0 : n_);\n        std::vector<F> sums(four ? n_ : 0,F(0));\n \
    \       F total(0);\n        for (int a = 0; a < n_; ++a) {\n            // a\
    \ is the unique maximum in degree order.\n            int lower = 0;\n       \
    \     for (auto [b,i] : adj_[a]) {\n                if (rank_[b] >= rank_[a])\
    \ break;\n                ++lower;\n                if constexpr (!four) { mark[b]\
    \ = a; direct[b] = i; }\n            }\n            if (lower < 2) continue;\n\
    \            for (int pass = 0; pass < (four ? 2 : 1); ++pass) {\n           \
    \     int stamp = pass ? -a-1 : a;\n                for (int t = 0; t < lower;\
    \ ++t) {\n                    auto [b,i] = adj_[a][pass ? lower-1-t : t];\n  \
    \                  F via = x[b]*y[i];\n                    F leave(0);\n     \
    \               for (auto [c,j] : adj_[b]) {\n                        if (rank_[c]\
    \ >= (four ? rank_[a] : rank_[b])) break;\n                        if constexpr\
    \ (four) {\n                            // Sums of earlier a-d-c wedges excluding\
    \ both\n                            // endpoints. Reverse order supplies the other\
    \ side.\n                            F path = via*y[j];\n                    \
    \        if (mark[c] != stamp) {\n                                mark[c] = stamp;\n\
    \                                sums[c] = path;\n                           \
    \     continue;\n                            }\n                            F\
    \ rest = x[a]*x[c]*sums[c];\n                            leave = leave + rest*y[j];\n\
    \                            g[j] = g[j] + rest*via;\n                       \
    \     if (!pass) {\n                                F both = path*sums[c];\n \
    \                               h[a] = h[a] + x[c]*both;\n                   \
    \             h[c] = h[c] + x[a]*both;\n                            }\n      \
    \                      sums[c] = sums[c] + path;\n                        } else\
    \ {\n                            if (mark[c] != a) continue;\n               \
    \             int k = direct[c];\n                            F ends = x[a]*x[c];\n\
    \                            F rest = ends*y[k];\n                           \
    \ F path = via*y[j];\n                            F both = path*y[k];\n      \
    \                      h[a] = h[a] + x[c]*both;\n                            h[c]\
    \ = h[c] + x[a]*both;\n                            leave = leave + rest*y[j];\n\
    \                            g[j] = g[j] + rest*via;\n                       \
    \     g[k] = g[k] + ends*path;\n                        }\n                  \
    \  }\n                    if (!pass) total = total + via*leave;\n            \
    \        h[b] = h[b] + y[i]*leave;\n                    g[i] = g[i] + x[b]*leave;\n\
    \                }\n            }\n        }\n        std::vector<F> answer;\n\
    \        answer.reserve(group_.size());\n        for (int j : group_) answer.push_back(j\
    \ < 0 ? F(0) : g[j]);\n        return {std::move(total),std::move(h),std::move(answer)};\n\
    \    }\npublic:\n    ShortCycles(int n, const std::vector<std::pair<int,int>>&\
    \ edges) : n_(n) {\n        if (n < 0) throw std::invalid_argument(\"negative\
    \ vertex count\");\n        if (edges.size() > INT_MAX) throw std::length_error(\"\
    edge count\");\n        adj_.resize(n);\n        group_.assign(edges.size(),-1);\n\
    \        struct Edge { int u,v,id; };\n        std::vector<Edge> sorted;\n   \
    \     sorted.reserve(edges.size());\n        for (int i = 0; i < int(edges.size());\
    \ ++i) {\n            auto [u,v] = edges[i];\n            if (u < 0 || u >= n\
    \ || v < 0 || v >= n)\n                throw std::out_of_range(\"cycle endpoint\"\
    );\n            if (u > v) std::swap(u,v);\n            if (u != v) sorted.push_back({u,v,i});\n\
    \        }\n        std::sort(sorted.begin(),sorted.end(),[](const Edge& a, const\
    \ Edge& b) {\n            return a.u != b.u ? a.u < b.u : a.v < b.v;\n       \
    \ });\n        int prev = -1, end = -1;\n        for (auto [u,v,i] : sorted) {\n\
    \            if (u != prev || v != end) {\n                adj_[u].push_back({v,unique_});\n\
    \                adj_[v].push_back({u,unique_});\n                prev = u; end\
    \ = v; ++unique_;\n            }\n            group_[i] = unique_-1;\n       \
    \ }\n        std::vector<int> order(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int u, int v) {\n           \
    \ auto a = adj_[u].size(), b = adj_[v].size();\n            return a != b ? a\
    \ < b : u < v;\n        });\n        rank_.resize(n);\n        for (int i = 0;\
    \ i < n; ++i) rank_[order[i]] = i;\n        for (auto& row : adj_) std::sort(row.begin(),row.end(),[&](Arc\
    \ a, Arc b) {\n            return rank_[a.to] < rank_[b.to];\n        });\n  \
    \  }\n    Profile triangles(const std::vector<F>& vertex, const std::vector<F>&\
    \ edge) const {\n        return evaluate<false>(vertex,edge);\n    }\n    Profile\
    \ quadrangles(const std::vector<F>& vertex, const std::vector<F>& edge) const\
    \ {\n        return evaluate<true>(vertex,edge);\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#include <span>\n\
    #line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\n\
    using u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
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
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;\n#ifdef TRI\n using F=eez::daily::ntt998::mint;\n\
    #else\n using F=__int128_t;\n#endif\n std::vector<F> a(n,F(1)),b(m,F(1));\n#ifdef\
    \ TRI\n for(auto& x:a){int v;std::cin>>v;x=v;}\n#endif\n std::vector<std::pair<int,int>>\
    \ e(m);for(auto& [u,v]:e)std::cin>>u>>v;\n eez::fast::ShortCycles<F> f(n,e);\n\
    #ifdef TRI\n std::cout<<f.triangles(a,b).total.val()<<'\\n';\n#else\n auto z=f.quadrangles(a,b);for(int\
    \ i=0;i<m;++i){if(i)std::cout<<' ';std::cout<<static_cast<unsigned long long>(z.edge[i]);}std::cout<<'\\\
    n';\n#endif\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/enumerate_triangles\"\n\
    #define TRI\n#include \"../../fast/graph/ShortCycles.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;\n#ifdef TRI\n using F=eez::daily::ntt998::mint;\n\
    #else\n using F=__int128_t;\n#endif\n std::vector<F> a(n,F(1)),b(m,F(1));\n#ifdef\
    \ TRI\n for(auto& x:a){int v;std::cin>>v;x=v;}\n#endif\n std::vector<std::pair<int,int>>\
    \ e(m);for(auto& [u,v]:e)std::cin>>u>>v;\n eez::fast::ShortCycles<F> f(n,e);\n\
    #ifdef TRI\n std::cout<<f.triangles(a,b).total.val()<<'\\n';\n#else\n auto z=f.quadrangles(a,b);for(int\
    \ i=0;i<m;++i){if(i)std::cout<<' ';std::cout<<static_cast<unsigned long long>(z.edge[i]);}std::cout<<'\\\
    n';\n#endif\n}\n"
  dependsOn:
  - fast/graph/ShortCycles.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-enumerate-triangles.test.cpp
---
