---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/FixedMaskIntervalXor.hpp
    title: "\u540C\u3058\u30DE\u30B9\u30AF\u306E\u533A\u9593 XOR \u3067\u76EE\u6A19\
      \u5217\u306B\u5408\u308F\u305B\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/FixedMaskIntervalXor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedMaskIntervalXor.hpp.html\n\
    #include <concepts>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <ranges>\n#include <type_traits>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass FixedXorIntervals {\npublic:\n    enum class\
    \ Shape { all, prefix, suffix, fixed_length };\n    static constexpr FixedXorIntervals\
    \ all() { return {Shape::all, 0}; }\n    static constexpr FixedXorIntervals prefix()\
    \ { return {Shape::prefix, 0}; }\n    static constexpr FixedXorIntervals suffix()\
    \ { return {Shape::suffix, 0}; }\n    static constexpr FixedXorIntervals fixed_length(std::size_t\
    \ k) { return {Shape::fixed_length, k}; }\n    constexpr Shape shape() const {\
    \ return shape_; }\n    constexpr std::size_t length() const { return length_;\
    \ }\nprivate:\n    constexpr FixedXorIntervals(Shape s, std::size_t k) : shape_(s),\
    \ length_(k) {}\n    Shape shape_;\n    std::size_t length_;\n};\n\nstruct FixedMaskXorInterval\
    \ {\n    std::size_t left, right;  // [left, right)\n};\n\nnamespace fixed_mask_interval_xor_detail\
    \ {\ntemplate<class P, class Q, class Emit>\nbool scan(const P& p, const Q& q,\
    \ std::uint64_t mask, FixedXorIntervals allowed, Emit emit) {\n    using A = std::ranges::range_value_t<P>;\n\
    \    using B = std::ranges::range_value_t<Q>;\n    static_assert(std::integral<A>\
    \ && std::integral<B> && sizeof(A) <= sizeof(std::uint64_t)\n                \
    \  && sizeof(B) <= sizeof(std::uint64_t));\n    const std::size_t n = p.size();\n\
    \    if (n != q.size()) return false;\n    bool changed = false;\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        const auto d = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);\n\
    \        if (d && d != mask) return false;\n        changed |= d != 0;\n    }\n\
    \    if (!changed) return true;\n\n    const auto bit = [&](std::size_t i) { return\
    \ std::uint64_t(p[i]) != std::uint64_t(q[i]); };\n    using Shape = FixedXorIntervals::Shape;\n\
    \    if (allowed.shape() == Shape::fixed_length) {\n        const auto k = allowed.length();\n\
    \        if (!k || k > n) return false;  // no nonempty interval of this length\n\
    \        for (std::size_t r = 0; r < k; ++r) {\n            bool start = false;\n\
    \            for (std::size_t i = r;;) {\n                // At boundary i, starts\
    \ at i and ends from i-k jointly change coverage.\n                start ^= bit(i)\
    \ != (i && bit(i - 1));\n                if (start) {\n                    if\
    \ (k > n - i) return false;\n                    emit(i, i + k);\n           \
    \     }\n                if (k >= n - i) break;\n                i += k;\n   \
    \         }\n        }\n    } else {\n        bool previous = false;\n       \
    \ std::size_t open = 0;\n        for (std::size_t i = 0; i < n; ++i) {\n     \
    \       const bool b = bit(i);\n            if (b != previous) {\n           \
    \     if (allowed.shape() == Shape::suffix) emit(i, n);\n                else\
    \ if (allowed.shape() == Shape::prefix) {\n                    if (i) emit(0,\
    \ i);\n                } else if (b) open = i;\n                else emit(open,\
    \ i);\n            }\n            previous = b;\n        }\n        if (previous)\
    \ {\n            if (allowed.shape() == Shape::prefix) emit(0, n);\n         \
    \   if (allowed.shape() == Shape::all) emit(open, n);\n        }\n    }\n    return\
    \ true;\n}\n}  // namespace fixed_mask_interval_xor_detail\n\n// Each move XORs\
    \ exactly the same literal mask into all entries of one allowed\n// nonempty interval.\
    \ Different masks or index-dependent values are not supported.\ntemplate<class\
    \ P, class Q>\nstd::optional<std::size_t> fixed_mask_interval_xor_count(\n   \
    \     const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed =\
    \ FixedXorIntervals::all()) {\n    std::size_t count = 0;\n    if (!fixed_mask_interval_xor_detail::scan(p,\
    \ q, mask, allowed,\n            [&](std::size_t, std::size_t) { ++count; }))\
    \ return std::nullopt;\n    return count;\n}\n\n// Shortest witness. Its intervals\
    \ commute and are not necessarily in starting-index order.\ntemplate<class P,\
    \ class Q>\nstd::optional<std::vector<FixedMaskXorInterval>> fixed_mask_interval_xor_plan(\n\
    \        const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed\
    \ = FixedXorIntervals::all()) {\n    std::vector<FixedMaskXorInterval> ranges;\n\
    \    if (!fixed_mask_interval_xor_detail::scan(p, q, mask, allowed,\n        \
    \    [&](std::size_t l, std::size_t r) { ranges.push_back({l, r}); })) return\
    \ std::nullopt;\n    return ranges;\n}\n\n}  // namespace eez::daily\n#line 2\
    \ \"tests/daily_fixed_mask_interval_xor.cpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#line 6 \"tests/daily_fixed_mask_interval_xor.cpp\"\
    \n#include <iostream>\n#line 8 \"tests/daily_fixed_mask_interval_xor.cpp\"\n#include\
    \ <queue>\n#include <random>\n#line 11 \"tests/daily_fixed_mask_interval_xor.cpp\"\
    \n\nusing namespace eez::daily;\nusing F = FixedXorIntervals;\nusing Word = std::uint64_t;\n\
    \nbool legal(std::size_t l, std::size_t r, std::size_t n, F family) {\n    if\
    \ (l >= r || r > n) return false;\n    switch (family.shape()) {\n    case F::Shape::all:\
    \ return true;\n    case F::Shape::prefix: return l == 0;\n    case F::Shape::suffix:\
    \ return r == n;\n    case F::Shape::fixed_length: return r - l == family.length();\n\
    \    }\n    return false;\n}\n\nstd::vector<int> bfs(int n, F family) {\n    std::vector<unsigned>\
    \ moves;\n    for (int l = 0; l < n; ++l)\n        for (int r = l + 1; r <= n;\
    \ ++r)\n            if (legal(l, r, n, family)) moves.push_back(((1U << (r - l))\
    \ - 1) << l);\n    std::vector<int> distance(1U << n, -1);\n    std::queue<unsigned>\
    \ pending;\n    pending.push(0);\n    distance[0] = 0;\n    while (!pending.empty())\
    \ {\n        const auto u = pending.front();\n        pending.pop();\n       \
    \ for (auto move : moves) {\n            auto v = u ^ move;\n            if (distance[v]\
    \ < 0) {\n                distance[v] = distance[u] + 1;\n                pending.push(v);\n\
    \            }\n        }\n    }\n    return distance;\n}\n\nint main() {\n  \
    \  std::mt19937_64 rng(28);\n    std::size_t cases = 0;\n    for (int n = 0; n\
    \ <= 9; ++n) {\n        std::vector<F> families{F::all(), F::prefix(), F::suffix()};\n\
    \        for (int k = 0; k <= n + 1; ++k) families.push_back(F::fixed_length(k));\n\
    \        std::vector<Word> p(n);\n        for (auto& x : p) x = rng();\n     \
    \   for (auto family : families) {\n            auto expected = bfs(n, family);\n\
    \            for (unsigned target = 0; target < (1U << n); ++target) {\n     \
    \           const auto mask = rng() | Word{1};\n                auto q = p;\n\
    \                for (int i = 0; i < n; ++i) if (target >> i & 1U) q[i] ^= mask;\n\
    \                const auto count = fixed_mask_interval_xor_count(p, q, mask,\
    \ family);\n                const auto plan = fixed_mask_interval_xor_plan(p,\
    \ q, mask, family);\n                assert(bool(count) == (expected[target] >=\
    \ 0) && bool(plan) == bool(count));\n                if (plan) {\n           \
    \         assert(*count == std::size_t(expected[target]) && plan->size() == *count);\n\
    \                    auto cur = p;\n                    for (auto [l, r] : *plan)\
    \ {\n                        assert(legal(l, r, n, family));\n               \
    \         for (auto i = l; i < r; ++i) cur[i] ^= mask;\n                    }\n\
    \                    assert(cur == q);\n                }\n                ++cases;\n\
    \            }\n        }\n    }\n    std::vector<bool> bits{false, false, true,\
    \ false}, flipped{true, true, false, false};\n    assert(fixed_mask_interval_xor_count(bits,\
    \ flipped, 1, F::fixed_length(3)) == 1);\n    assert(fixed_mask_interval_xor_count(bits,\
    \ bits, 0, F::fixed_length(0)) == 0);\n    assert(!fixed_mask_interval_xor_plan(bits,\
    \ flipped, 0));\n    assert(!fixed_mask_interval_xor_count(bits, flipped, 2));\n\
    \    assert(!fixed_mask_interval_xor_count(bits, flipped, 1, F::fixed_length(std::size_t(-1))));\n\
    \    assert(!fixed_mask_interval_xor_plan(bits, std::vector<int>{0}, 1));\n\n\
    \    // Signed inputs are first converted to 64-bit words, never narrowed to the\n\
    \    // storage width of the sequence. A sign-bit-only XOR remains one operation.\n\
    \    constexpr auto lo = std::numeric_limits<std::int64_t>::min();\n    std::array<std::int64_t,\
    \ 2> a{lo, lo + 3}, b{0, 3};\n    assert(fixed_mask_interval_xor_count(a, b, Word{1}\
    \ << 63) == 1);\n    assert(!fixed_mask_interval_xor_count(std::array<int, 1>{-1},\
    \ std::array<int, 1>{0}, 0xffffffffULL));\n    assert(fixed_mask_interval_xor_count(std::array<int,\
    \ 1>{-1}, std::array<int, 1>{0}, ~Word{0}) == 1);\n\n    constexpr std::size_t\
    \ n = 200000, k = 100003;\n    const Word mask = 0x9865312389abcdefULL;\n    std::vector<Word>\
    \ p(n), q(n);\n    std::vector<bool> edges(n + 1);\n    std::vector<std::size_t>\
    \ expected;\n    for (std::size_t i = 0; i + k <= n; ++i) if (rng() % 5 < 3) {\n\
    \        expected.push_back(i);\n        edges[i].flip();\n        edges[i + k].flip();\n\
    \    }\n    bool toggle = false;\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        toggle ^= edges[i];\n        p[i] = rng();\n        q[i] = toggle ? p[i]\
    \ ^ mask : p[i];\n    }\n    auto shape = F::fixed_length(k);\n    assert(fixed_mask_interval_xor_count(p,\
    \ q, mask, shape) == expected.size());\n    auto plan = fixed_mask_interval_xor_plan(p,\
    \ q, mask, shape);\n    assert(plan && plan->size() == expected.size());\n   \
    \ std::vector<std::size_t> starts;\n    for (auto [l, r] : *plan) {\n        assert(legal(l,\
    \ r, n, shape));\n        starts.push_back(l);\n    }\n    std::sort(starts.begin(),\
    \ starts.end());\n    assert(starts == expected);\n    q.back() ^= mask;\n   \
    \ assert(!fixed_mask_interval_xor_count(p, q, mask, shape));\n    std::cout <<\
    \ cases << \" full-state BFS distances/obstructions checked; large fixed window\
    \ passed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/FixedMaskIntervalXor.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <queue>\n#include <random>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing F = FixedXorIntervals;\nusing Word = std::uint64_t;\n\
    \nbool legal(std::size_t l, std::size_t r, std::size_t n, F family) {\n    if\
    \ (l >= r || r > n) return false;\n    switch (family.shape()) {\n    case F::Shape::all:\
    \ return true;\n    case F::Shape::prefix: return l == 0;\n    case F::Shape::suffix:\
    \ return r == n;\n    case F::Shape::fixed_length: return r - l == family.length();\n\
    \    }\n    return false;\n}\n\nstd::vector<int> bfs(int n, F family) {\n    std::vector<unsigned>\
    \ moves;\n    for (int l = 0; l < n; ++l)\n        for (int r = l + 1; r <= n;\
    \ ++r)\n            if (legal(l, r, n, family)) moves.push_back(((1U << (r - l))\
    \ - 1) << l);\n    std::vector<int> distance(1U << n, -1);\n    std::queue<unsigned>\
    \ pending;\n    pending.push(0);\n    distance[0] = 0;\n    while (!pending.empty())\
    \ {\n        const auto u = pending.front();\n        pending.pop();\n       \
    \ for (auto move : moves) {\n            auto v = u ^ move;\n            if (distance[v]\
    \ < 0) {\n                distance[v] = distance[u] + 1;\n                pending.push(v);\n\
    \            }\n        }\n    }\n    return distance;\n}\n\nint main() {\n  \
    \  std::mt19937_64 rng(28);\n    std::size_t cases = 0;\n    for (int n = 0; n\
    \ <= 9; ++n) {\n        std::vector<F> families{F::all(), F::prefix(), F::suffix()};\n\
    \        for (int k = 0; k <= n + 1; ++k) families.push_back(F::fixed_length(k));\n\
    \        std::vector<Word> p(n);\n        for (auto& x : p) x = rng();\n     \
    \   for (auto family : families) {\n            auto expected = bfs(n, family);\n\
    \            for (unsigned target = 0; target < (1U << n); ++target) {\n     \
    \           const auto mask = rng() | Word{1};\n                auto q = p;\n\
    \                for (int i = 0; i < n; ++i) if (target >> i & 1U) q[i] ^= mask;\n\
    \                const auto count = fixed_mask_interval_xor_count(p, q, mask,\
    \ family);\n                const auto plan = fixed_mask_interval_xor_plan(p,\
    \ q, mask, family);\n                assert(bool(count) == (expected[target] >=\
    \ 0) && bool(plan) == bool(count));\n                if (plan) {\n           \
    \         assert(*count == std::size_t(expected[target]) && plan->size() == *count);\n\
    \                    auto cur = p;\n                    for (auto [l, r] : *plan)\
    \ {\n                        assert(legal(l, r, n, family));\n               \
    \         for (auto i = l; i < r; ++i) cur[i] ^= mask;\n                    }\n\
    \                    assert(cur == q);\n                }\n                ++cases;\n\
    \            }\n        }\n    }\n    std::vector<bool> bits{false, false, true,\
    \ false}, flipped{true, true, false, false};\n    assert(fixed_mask_interval_xor_count(bits,\
    \ flipped, 1, F::fixed_length(3)) == 1);\n    assert(fixed_mask_interval_xor_count(bits,\
    \ bits, 0, F::fixed_length(0)) == 0);\n    assert(!fixed_mask_interval_xor_plan(bits,\
    \ flipped, 0));\n    assert(!fixed_mask_interval_xor_count(bits, flipped, 2));\n\
    \    assert(!fixed_mask_interval_xor_count(bits, flipped, 1, F::fixed_length(std::size_t(-1))));\n\
    \    assert(!fixed_mask_interval_xor_plan(bits, std::vector<int>{0}, 1));\n\n\
    \    // Signed inputs are first converted to 64-bit words, never narrowed to the\n\
    \    // storage width of the sequence. A sign-bit-only XOR remains one operation.\n\
    \    constexpr auto lo = std::numeric_limits<std::int64_t>::min();\n    std::array<std::int64_t,\
    \ 2> a{lo, lo + 3}, b{0, 3};\n    assert(fixed_mask_interval_xor_count(a, b, Word{1}\
    \ << 63) == 1);\n    assert(!fixed_mask_interval_xor_count(std::array<int, 1>{-1},\
    \ std::array<int, 1>{0}, 0xffffffffULL));\n    assert(fixed_mask_interval_xor_count(std::array<int,\
    \ 1>{-1}, std::array<int, 1>{0}, ~Word{0}) == 1);\n\n    constexpr std::size_t\
    \ n = 200000, k = 100003;\n    const Word mask = 0x9865312389abcdefULL;\n    std::vector<Word>\
    \ p(n), q(n);\n    std::vector<bool> edges(n + 1);\n    std::vector<std::size_t>\
    \ expected;\n    for (std::size_t i = 0; i + k <= n; ++i) if (rng() % 5 < 3) {\n\
    \        expected.push_back(i);\n        edges[i].flip();\n        edges[i + k].flip();\n\
    \    }\n    bool toggle = false;\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        toggle ^= edges[i];\n        p[i] = rng();\n        q[i] = toggle ? p[i]\
    \ ^ mask : p[i];\n    }\n    auto shape = F::fixed_length(k);\n    assert(fixed_mask_interval_xor_count(p,\
    \ q, mask, shape) == expected.size());\n    auto plan = fixed_mask_interval_xor_plan(p,\
    \ q, mask, shape);\n    assert(plan && plan->size() == expected.size());\n   \
    \ std::vector<std::size_t> starts;\n    for (auto [l, r] : *plan) {\n        assert(legal(l,\
    \ r, n, shape));\n        starts.push_back(l);\n    }\n    std::sort(starts.begin(),\
    \ starts.end());\n    assert(starts == expected);\n    q.back() ^= mask;\n   \
    \ assert(!fixed_mask_interval_xor_count(p, q, mask, shape));\n    std::cout <<\
    \ cases << \" full-state BFS distances/obstructions checked; large fixed window\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/FixedMaskIntervalXor.hpp
  isVerificationFile: false
  path: tests/daily_fixed_mask_interval_xor.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:38:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fixed_mask_interval_xor.cpp
layout: document
redirect_from:
- /library/tests/daily_fixed_mask_interval_xor.cpp
- /library/tests/daily_fixed_mask_interval_xor.cpp.html
title: tests/daily_fixed_mask_interval_xor.cpp
---
