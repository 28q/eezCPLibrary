---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/RerootMessages.hpp
    title: "\u9806\u5E8F\u3092\u4FDD\u3064\u68EE\u306E\u5168\u65B9\u4F4D\u6728 DP"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/tree_path_composite_sum
    links:
    - https://judge.yosupo.jp/problem/tree_path_composite_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/tree_path_composite_sum\"\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/tree/RerootMessages.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html\n\
    #include <array>\n#line 5 \"daily/tree/RerootMessages.hpp\"\n#include <limits>\n\
    #line 8 \"daily/tree/RerootMessages.hpp\"\n#include <type_traits>\n#include <utility>\n\
    #line 11 \"daily/tree/RerootMessages.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ M, class R>\nstruct RerootMessageResult {\n    std::vector<R> vertices;\n  \
    \  std::vector<std::array<M, 2>> messages;\n};\n\ntemplate<class M, class Combine,\
    \ class Send, class Finish>\nauto reroot_messages(int n, std::span<const std::pair<int,\
    \ int>> edges,\n                     const M& identity, Combine combine, Send\
    \ send, Finish finish) {\n    using Size = std::size_t;\n    using R = std::decay_t<std::invoke_result_t<Finish&,\
    \ int, const M&>>;\n    constexpr Size none = std::numeric_limits<Size>::max();\n\
    \    if (n < 0) throw std::invalid_argument(\"negative rerooting forest size\"\
    );\n    if (edges.size() > (n ? static_cast<Size>(n - 1) : 0))\n        throw\
    \ std::invalid_argument(\"rerooting requires a forest\");\n    std::vector<std::vector<Size>>\
    \ adj(n);\n    for (Size i = 0; i < edges.size(); ++i) {\n        const auto [u,\
    \ v] = edges[i];\n        if (u < 0 || u >= n || v < 0 || v >= n)\n          \
    \  throw std::out_of_range(\"rerooting endpoint outside forest\");\n        adj[u].push_back(2\
    \ * i);\n        adj[v].push_back(2 * i + 1);\n    }\n    const auto to = [&](Size\
    \ arc) {\n        const auto [u, v] = edges[arc / 2];\n        return arc % 2\
    \ ? u : v;\n    };\n    std::vector<Size> parent(n, none);\n    std::vector<bool>\
    \ seen(n);\n    std::vector<int> order;\n    order.reserve(n);\n    for (int root\
    \ = 0; root < n; ++root) {\n        if (seen[root]) continue;\n        Size start\
    \ = order.size();\n        order.push_back(root);\n        seen[root] = true;\n\
    \        for (; start < order.size(); ++start) {\n            const int v = order[start];\n\
    \            for (Size a : adj[v]) {\n                if (a == parent[v]) continue;\n\
    \                const int w = to(a);\n                if (seen[w]) throw std::invalid_argument(\"\
    rerooting requires a forest\");\n                seen[w] = true;\n           \
    \     parent[w] = a ^ 1;\n                order.push_back(w);\n            }\n\
    \        }\n    }\n\n    const auto join = [&](const M& a, const M& b) -> M {\
    \ return combine(a, b); };\n    RerootMessageResult<M, R> result;\n    result.messages.assign(edges.size(),\
    \ std::array<M, 2>{identity, identity});\n    const auto value = [&](Size arc)\
    \ -> M& { return result.messages[arc / 2][arc % 2]; };\n    for (auto i = order.rbegin();\
    \ i != order.rend(); ++i) {\n        const int v = *i;\n        const Size p =\
    \ parent[v];\n        if (p == none) continue;\n        M acc = identity;\n  \
    \      for (Size a : adj[v]) if (a != p) acc = join(acc, value(a ^ 1));\n    \
    \    value(p) = send(p / 2, v, to(p), std::as_const(acc));\n    }\n\n    std::vector<M>\
    \ all(n, identity), prefix;\n    for (int v : order) {\n        const auto& outgoing\
    \ = adj[v];\n        const Size k = outgoing.size();\n        prefix.resize(k\
    \ + 1, identity);\n        prefix[0] = identity;\n        for (Size j = 0; j <\
    \ k; ++j) prefix[j + 1] = join(prefix[j], value(outgoing[j] ^ 1));\n        all[v]\
    \ = prefix[k];\n        M suffix = identity;\n        for (Size j = k; j-- > 0;)\
    \ {\n            const Size a = outgoing[j];\n            if (a != parent[v])\
    \ {\n                const M without = join(prefix[j], suffix);\n            \
    \    value(a) = send(a / 2, v, to(a), without);\n            }\n            suffix\
    \ = join(value(a ^ 1), suffix);\n        }\n    }\n    result.vertices.reserve(n);\n\
    \    for (int v = 0; v < n; ++v) {\n        const M& acc = std::as_const(all)[v];\n\
    \        result.vertices.push_back(finish(v, acc));\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, x;\n    if (!(std::cin >> n)) return 0;\n    using M = eez::daily::ntt998::mint;\n\
    \    using Pair = std::pair<M, M>; // (count, sum).\n    std::vector<M> a(n);\n\
    \    for (auto& y : a) { std::cin >> x; y = x; }\n    std::vector<std::pair<int,\
    \ int>> edges(n - 1);\n    std::vector<Pair> affine(n - 1);\n    for (int i =\
    \ 0; i + 1 < n; ++i) {\n        int b, c;\n        std::cin >> edges[i].first\
    \ >> edges[i].second >> b >> c;\n        affine[i] = {b, c};\n    }\n    const\
    \ auto result = eez::daily::reroot_messages(n, edges, Pair{},\n        [](Pair\
    \ x, Pair y) { return Pair{x.first + y.first, x.second + y.second}; },\n     \
    \   [&](std::size_t i, int from, int, Pair agg) {\n            const auto [b,\
    \ c] = affine[i];\n            const M count = agg.first + 1;\n            return\
    \ Pair{count, b * (agg.second + a[from]) + c * count};\n        },\n        [&](int\
    \ v, Pair agg) { return agg.second + a[v]; });\n    for (int i = 0; i < n; ++i)\n\
    \        std::cout << result.vertices[i].val() << (i + 1 == n ? '\\n' : ' ');\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/tree_path_composite_sum\"\
    \n#include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/tree/RerootMessages.hpp\"\
    \n#include <iostream>\n#include <utility>\n#include <vector>\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n,\
    \ x;\n    if (!(std::cin >> n)) return 0;\n    using M = eez::daily::ntt998::mint;\n\
    \    using Pair = std::pair<M, M>; // (count, sum).\n    std::vector<M> a(n);\n\
    \    for (auto& y : a) { std::cin >> x; y = x; }\n    std::vector<std::pair<int,\
    \ int>> edges(n - 1);\n    std::vector<Pair> affine(n - 1);\n    for (int i =\
    \ 0; i + 1 < n; ++i) {\n        int b, c;\n        std::cin >> edges[i].first\
    \ >> edges[i].second >> b >> c;\n        affine[i] = {b, c};\n    }\n    const\
    \ auto result = eez::daily::reroot_messages(n, edges, Pair{},\n        [](Pair\
    \ x, Pair y) { return Pair{x.first + y.first, x.second + y.second}; },\n     \
    \   [&](std::size_t i, int from, int, Pair agg) {\n            const auto [b,\
    \ c] = affine[i];\n            const M count = agg.first + 1;\n            return\
    \ Pair{count, b * (agg.second + a[from]) + c * count};\n        },\n        [&](int\
    \ v, Pair agg) { return agg.second + a[v]; });\n    for (int i = 0; i < n; ++i)\n\
    \        std::cout << result.vertices[i].val() << (i + 1 == n ? '\\n' : ' ');\n\
    }\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/tree/RerootMessages.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp
---
