---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/incremental_scc_events.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u4F34\u3046\u5F37\u9023\u7D50\u6210\u5206\u306E\
      \u4F75\u5408\u30A4\u30D9\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/incremental_scc
    links:
    - https://judge.yosupo.jp/problem/incremental_scc
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/incremental_scc\"\n\n#line\
    \ 2 \"daily/graph/incremental_scc_events.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/incremental_scc_events.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct IncrementalSccEvent\
    \ {\n    int prefix, u, v;\n};\n\nnamespace incremental_scc_detail {\nstruct Arc\
    \ { int u, v, time; };\n\nclass Solver {\n    std::vector<int> index_;\n    std::vector<IncrementalSccEvent>\
    \ events_;\n\n    std::pair<std::vector<Arc>, std::vector<Arc>>\n    split(std::vector<Arc>&\
    \ arcs, int mid, bool leaf) {\n        std::vector<int> label;\n        auto compact\
    \ = [&](int u) {\n            if (index_[u] < 0) {\n                index_[u]\
    \ = static_cast<int>(label.size());\n                label.push_back(u);\n   \
    \         }\n            return index_[u];\n        };\n        for (auto& e :\
    \ arcs) {\n            e.u = compact(e.u);\n            e.v = compact(e.v);\n\
    \        }\n        const int n = static_cast<int>(label.size()), m = static_cast<int>(arcs.size());\n\
    \        std::vector<int> out(n, -1), in(n, -1), next_out(m), next_in(m);\n  \
    \      for (int i = 0; i < m; ++i) if (arcs[i].time <= mid) {\n            const\
    \ auto [u, v, time] = arcs[i];\n            next_out[i] = std::exchange(out[u],\
    \ i);\n            next_in[i] = std::exchange(in[v], i);\n        }\n        for\
    \ (int u : label) index_[u] = -1;\n\n        // Iterative Kosaraju, consuming\
    \ forward adjacency cursors.\n        std::vector<unsigned char> seen(n);\n  \
    \      std::vector<int> stack, order;\n        order.reserve(n);\n        for\
    \ (int i = 0; i < n; ++i) if (!seen[i]) {\n            seen[i] = 1;\n        \
    \    stack.push_back(i);\n            while (!stack.empty()) {\n             \
    \   const int v = stack.back(), j = out[v];\n                if (j < 0) {\n  \
    \                  order.push_back(v);\n                    stack.pop_back();\n\
    \                } else {\n                    out[v] = next_out[j];\n       \
    \             const int u = arcs[j].v;\n                    if (!seen[u]) {\n\
    \                        seen[u] = 1;\n                        stack.push_back(u);\n\
    \                    }\n                }\n            }\n        }\n        std::vector<int>\
    \ comp(n, -1), rep;\n        for (auto it = order.rbegin(); it != order.rend();\
    \ ++it) if (comp[*it] < 0) {\n            const int c = static_cast<int>(rep.size());\n\
    \            int smallest = label[*it];\n            comp[*it] = c;\n        \
    \    stack.push_back(*it);\n            while (!stack.empty()) {\n           \
    \     const int v = stack.back();\n                stack.pop_back();\n       \
    \         smallest = std::min(smallest, label[v]);\n                for (int j\
    \ = in[v]; j >= 0; j = next_in[j]) {\n                    const int u = arcs[j].u;\n\
    \                    if (comp[u] < 0) {\n                        comp[u] = c;\n\
    \                        stack.push_back(u);\n                    }\n        \
    \        }\n            }\n            rep.push_back(smallest);\n        }\n\n\
    \        if (leaf) {\n            for (int v = 0; v < n; ++v)\n              \
    \  if (label[v] != rep[comp[v]]) events_.push_back({mid, rep[comp[v]], label[v]});\n\
    \            return {};\n        }\n        std::pair<std::vector<Arc>, std::vector<Arc>>\
    \ parts;\n        auto& [left, right] = parts;\n        for (auto [u, v, time]\
    \ : arcs) {\n            if (comp[u] != comp[v]) right.push_back({rep[comp[u]],\
    \ rep[comp[v]], time});\n            else if (time <= mid) left.push_back({label[u],\
    \ label[v], time});\n            // Later arcs internal to an already contracted\
    \ SCC are irrelevant.\n        }\n        return parts;\n    }\n\n    void divide(std::vector<Arc>\
    \ arcs, int lo, int hi) {\n        if (arcs.empty()) return;\n        const int\
    \ mid = lo + (hi - lo) / 2;\n        auto [left, right] = split(arcs, mid, lo\
    \ == hi);\n        if (lo == hi) return;\n        // Release the parent partition\
    \ before recursion; siblings are disjoint.\n        std::vector<Arc>().swap(arcs);\n\
    \        divide(std::move(left), lo, mid);\n        divide(std::move(right), mid\
    \ + 1, hi);\n    }\n\npublic:\n    explicit Solver(int n) : index_(n, -1) {}\n\
    \n    std::vector<IncrementalSccEvent> run(const std::vector<std::pair<int, int>>&\
    \ edges) {\n        const int n = static_cast<int>(index_.size()), m = static_cast<int>(edges.size());\n\
    \        std::vector<Arc> arcs;\n        arcs.reserve(edges.size());\n       \
    \ for (int i = 0; i < m; ++i) {\n            const auto [u, v] = edges[i];\n \
    \           if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    edge endpoint\");\n            if (u != v) arcs.push_back({u, v, i + 1});\n  \
    \      }\n        if (m) divide(std::move(arcs), 1, m);\n        return std::move(events_);\n\
    \    }\n};\n} // namespace incremental_scc_detail\n\n// Replay with a DSU. After\
    \ consuming ALL events with prefix <= p, the\n// partition is the SCC partition\
    \ after inserting edges[0:p].\n// Each event joins different DSU components; intermediate\
    \ equal-time\n// partitions have no graph meaning.\ninline std::vector<IncrementalSccEvent>\
    \ incremental_scc_events(\n    int vertices, const std::vector<std::pair<int,\
    \ int>>& edges) {\n    if (vertices < 0) throw std::invalid_argument(\"negative\
    \ vertex count\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many edge insertions\");\n    return incremental_scc_detail::Solver(vertices).run(edges);\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n, m;\n    if (!(std::cin >> n >> m)) return\
    \ 0;\n    using eez::daily::ntt998::mint;\n    std::vector<mint> sum(n);\n   \
    \ for (auto& v : sum) {\n        int x;\n        std::cin >> x;\n        v = x;\n\
    \    }\n    std::vector<std::pair<int, int>> edges(m);\n    for (auto& [u, v]\
    \ : edges) std::cin >> u >> v;\n    const auto events = eez::daily::incremental_scc_events(n,\
    \ edges);\n    std::vector<int> p(n, -1);\n    auto leader = [&](int v) {\n  \
    \      while (p[v] >= 0) {\n            if (p[p[v]] >= 0) p[v] = p[p[v]];\n  \
    \          else v = p[v];\n        }\n        return v;\n    };\n    mint ans\
    \ = 0;\n    std::size_t i = 0;\n    for (int pfx = 1; pfx <= m; ++pfx) {\n   \
    \     while (i < events.size() && events[i].prefix == pfx) {\n            auto\
    \ [prefix, u, v] = events[i++];\n            int a = leader(u), b = leader(v);\n\
    \            if (p[a] > p[b]) std::swap(a, b);\n            p[a] += p[b];\n  \
    \          p[b] = a;\n            ans += sum[a] * sum[b];\n            sum[a]\
    \ += sum[b];\n        }\n        std::cout << ans.val() << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/incremental_scc\"\n\n#include\
    \ \"../../daily/graph/incremental_scc_events.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n, m;\n    if (!(std::cin >> n >> m)) return\
    \ 0;\n    using eez::daily::ntt998::mint;\n    std::vector<mint> sum(n);\n   \
    \ for (auto& v : sum) {\n        int x;\n        std::cin >> x;\n        v = x;\n\
    \    }\n    std::vector<std::pair<int, int>> edges(m);\n    for (auto& [u, v]\
    \ : edges) std::cin >> u >> v;\n    const auto events = eez::daily::incremental_scc_events(n,\
    \ edges);\n    std::vector<int> p(n, -1);\n    auto leader = [&](int v) {\n  \
    \      while (p[v] >= 0) {\n            if (p[p[v]] >= 0) p[v] = p[p[v]];\n  \
    \          else v = p[v];\n        }\n        return v;\n    };\n    mint ans\
    \ = 0;\n    std::size_t i = 0;\n    for (int pfx = 1; pfx <= m; ++pfx) {\n   \
    \     while (i < events.size() && events[i].prefix == pfx) {\n            auto\
    \ [prefix, u, v] = events[i++];\n            int a = leader(u), b = leader(v);\n\
    \            if (p[a] > p[b]) std::swap(a, b);\n            p[a] += p[b];\n  \
    \          p[b] = a;\n            ans += sum[a] * sum[b];\n            sum[a]\
    \ += sum[b];\n        }\n        std::cout << ans.val() << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/graph/incremental_scc_events.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-incremental-scc.test.cpp
---
