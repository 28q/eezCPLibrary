---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PalindromeRadiiReconstruction.hpp
    title: "\u56DE\u6587\u534A\u5F84\u304B\u3089\u306E\u6574\u6570\u5217\u306E\u5FA9\
      \u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/PalindromeRadiiReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRadiiReconstruction.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/string/Manacher.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n#include\
    \ <algorithm>\n#include <cassert>\n#line 8 \"daily/string/Manacher.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t> odd_, even_;\n\
    \n    template<bool Odd, class Seq>\n    static std::vector<std::size_t> radii(const\
    \ Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 9 \"daily/string/PalindromeRadiiReconstruction.hpp\"\
    \n#include <optional>\n#include <span>\n#line 13 \"daily/string/PalindromeRadiiReconstruction.hpp\"\
    \n\nnamespace eez::daily {\n\n// Reconstructs integer labels realizing both exact\
    \ Manacher arrays, if possible.\ninline std::optional<std::vector<std::int32_t>>\n\
    reconstruct_palindrome_radii(std::span<const std::size_t> odd,\n             \
    \               std::span<const std::size_t> even) {\n    const auto n = odd.size();\n\
    \    if (even.size() != n) return std::nullopt;\n    if (n > std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"palindrome radii reconstruction length\");\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        if (odd[i] == 0 || odd[i]\
    \ > std::min(i + 1, n - i) ||\n            even[i] > std::min(i, n - i)) return\
    \ std::nullopt;\n    }\n    UnionFind eq(static_cast<std::uint32_t>(n));\n   \
    \ const auto constrain = [&]<bool Odd>(std::span<const std::size_t> rad) {\n \
    \       for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n            auto\
    \ k = std::size_t(Odd);\n            const auto target = rad[i];\n           \
    \ if (i < r) {\n                const auto mirror = l + (r - 1 - i) + !Odd;\n\
    \                k = std::min(r - i, rad[mirror]);\n                if (target\
    \ < k) return false;\n                if (k < r - i) {\n                    //\
    \ The reflected maximal palindrome ends strictly inside [l,r).\n             \
    \       if (target != k) return false;\n                    continue;\n      \
    \          }\n            }\n            for (; k < target; ++k)\n           \
    \     eq.merge(static_cast<std::int32_t>(i - k - !Odd),\n                    \
    \     static_cast<std::int32_t>(i + k));\n            if (i + target > r) {\n\
    \                l = i - (target - Odd);\n                r = i + target;\n  \
    \          }\n        }\n        return true;\n    };\n    if (!constrain.template\
    \ operator()<true>(odd) ||\n        !constrain.template operator()<false>(even))\n\
    \        return std::nullopt;\n\n    std::vector<std::int32_t> labels(n, -1),\
    \ word(n);\n    std::int32_t next = 0;\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        auto& q = labels[eq.leader(static_cast<std::int32_t>(i))];\n    \
    \    if (q < 0) q = next++;\n        word[i] = q;\n    }\n    const Manacher check(word);\n\
    \    if (!std::equal(odd.begin(), odd.end(), check.odd().begin()) ||\n       \
    \ !std::equal(even.begin(), even.end(), check.even().begin())) return std::nullopt;\n\
    \    return word;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_palindrome_radii_reconstruction.cpp\"\
    \n#include <random>\n#line 5 \"tests/daily_palindrome_radii_reconstruction.cpp\"\
    \n\nusing namespace eez::daily;\nusing I = std::size_t;\nusing Radius = std::vector<I>;\n\
    using Word = std::vector<std::int32_t>;\n\nstatic std::pair<Radius,Radius> naive(const\
    \ Word& w) {\n    const I n = w.size();\n    Radius a(n, 1), b(n);\n    for (I\
    \ i = 0; i < n; ++i) {\n        while (a[i] <= i && a[i] < n - i && w[i - a[i]]\
    \ == w[i + a[i]]) ++a[i];\n        while (b[i] < i && b[i] < n - i && w[i - b[i]\
    \ - 1] == w[i + b[i]]) ++b[i];\n    }\n    return {a, b};\n}\n\n// Direct all\
    \ equal-pair constraints and boolean transitive closure; no mirroring or DSU.\n\
    static bool valid(const Radius& a, const Radius& b) {\n    const I n = a.size();\n\
    \    std::vector<std::uint64_t> same(n);\n    for (I i = 0; i < n; ++i) same[i]\
    \ = 1ULL << i;\n    for (I i = 0; i < n; ++i) {\n        if (!a[i] || a[i] > std::min(i\
    \ + 1, n - i) || b[i] > std::min(i, n - i))\n            return false;\n     \
    \   for (I k = 1; k < a[i]; ++k) {\n            same[i-k] |= 1ULL << (i+k);\n\
    \            same[i+k] |= 1ULL << (i-k);\n        }\n        for (I k = 0; k <\
    \ b[i]; ++k) {\n            same[i-k-1] |= 1ULL << (i+k);\n            same[i+k]\
    \ |= 1ULL << (i-k-1);\n        }\n    }\n    for (I k = 0; k < n; ++k)\n     \
    \   for (I i = 0; i < n; ++i)\n            if ((same[i] >> k) & 1ULL) same[i]\
    \ |= same[k];\n    for (I i = 0; i < n; ++i) {\n        const I x = a[i], y =\
    \ b[i];\n        if (x <= i && x < n-i && ((same[i-x] >> (i+x)) & 1ULL)) return\
    \ false;\n        if (y < i && y < n-i && ((same[i-y-1] >> (i+y)) & 1ULL)) return\
    \ false;\n    }\n    return true;\n}\n\nstatic void compare(const Radius& a, const\
    \ Radius& b) {\n    const auto got = reconstruct_palindrome_radii(a,b);\n    assert(got.has_value()\
    \ == valid(a,b));\n    if (got) {\n        auto [x,y] = naive(*got);\n       \
    \ assert(x == a && y == b);\n    }\n}\n\nint main() {\n    assert(reconstruct_palindrome_radii({},\
    \ {}) == Word{});\n    assert(!reconstruct_palindrome_radii(Radius{1}, {}));\n\
    \    assert(!reconstruct_palindrome_radii(Radius{0}, Radius{0}));\n    assert(!reconstruct_palindrome_radii(Radius{1,2,1},\
    \ Radius{0,1,0}));\n    for (I n = 1; n <= 7; ++n) {\n        Radius a(n), b(n);\n\
    \        const auto go = [&](auto&& self, I i) -> void {\n            if (i ==\
    \ n) { compare(a,b); return; }\n            for (a[i] = 1; a[i] <= std::min(i+1,\
    \ n-i); ++a[i])\n                for (b[i] = 0; b[i] <= std::min(i, n-i); ++b[i])\n\
    \                    self(self, i+1);\n        };\n        go(go, 0);\n    }\n\
    \n    std::mt19937 rng(450067);\n    for (int t = 0; t < 13500; ++t) {\n     \
    \   const I n = rng() % 42 + 1;\n        Word w(n);\n        const unsigned alphabet\
    \ = 1 + rng() % 10;\n        for (auto& x : w) x = rng() % alphabet;\n       \
    \ auto [a,b] = naive(w);\n        compare(a,b);\n        for (unsigned mutations\
    \ = 1 + rng() % 5; mutations > 0; --mutations) {\n            const I i = rng()\
    \ % n;\n            if (rng() & 1) a[i] = 1 + rng() % std::min(i+1,n-i);\n   \
    \         else b[i] = rng() % (1 + std::min(i,n-i));\n        }\n        compare(a,b);\n\
    \    }\n\n    const I n = 500000;\n    Word flat(n);\n    const Manacher m(flat);\n\
    \    assert(reconstruct_palindrome_radii(m.odd(), m.even()) == flat);\n    for\
    \ (I i = 0; i < n; ++i) flat[i] = i % 2;\n    const Manacher alt(flat);\n    assert(reconstruct_palindrome_radii(alt.odd(),\
    \ alt.even()) == flat);\n}\n"
  code: "#include \"../daily/string/PalindromeRadiiReconstruction.hpp\"\n#include\
    \ <cassert>\n#include <random>\n#include <utility>\n\nusing namespace eez::daily;\n\
    using I = std::size_t;\nusing Radius = std::vector<I>;\nusing Word = std::vector<std::int32_t>;\n\
    \nstatic std::pair<Radius,Radius> naive(const Word& w) {\n    const I n = w.size();\n\
    \    Radius a(n, 1), b(n);\n    for (I i = 0; i < n; ++i) {\n        while (a[i]\
    \ <= i && a[i] < n - i && w[i - a[i]] == w[i + a[i]]) ++a[i];\n        while (b[i]\
    \ < i && b[i] < n - i && w[i - b[i] - 1] == w[i + b[i]]) ++b[i];\n    }\n    return\
    \ {a, b};\n}\n\n// Direct all equal-pair constraints and boolean transitive closure;\
    \ no mirroring or DSU.\nstatic bool valid(const Radius& a, const Radius& b) {\n\
    \    const I n = a.size();\n    std::vector<std::uint64_t> same(n);\n    for (I\
    \ i = 0; i < n; ++i) same[i] = 1ULL << i;\n    for (I i = 0; i < n; ++i) {\n \
    \       if (!a[i] || a[i] > std::min(i + 1, n - i) || b[i] > std::min(i, n - i))\n\
    \            return false;\n        for (I k = 1; k < a[i]; ++k) {\n         \
    \   same[i-k] |= 1ULL << (i+k);\n            same[i+k] |= 1ULL << (i-k);\n   \
    \     }\n        for (I k = 0; k < b[i]; ++k) {\n            same[i-k-1] |= 1ULL\
    \ << (i+k);\n            same[i+k] |= 1ULL << (i-k-1);\n        }\n    }\n   \
    \ for (I k = 0; k < n; ++k)\n        for (I i = 0; i < n; ++i)\n            if\
    \ ((same[i] >> k) & 1ULL) same[i] |= same[k];\n    for (I i = 0; i < n; ++i) {\n\
    \        const I x = a[i], y = b[i];\n        if (x <= i && x < n-i && ((same[i-x]\
    \ >> (i+x)) & 1ULL)) return false;\n        if (y < i && y < n-i && ((same[i-y-1]\
    \ >> (i+y)) & 1ULL)) return false;\n    }\n    return true;\n}\n\nstatic void\
    \ compare(const Radius& a, const Radius& b) {\n    const auto got = reconstruct_palindrome_radii(a,b);\n\
    \    assert(got.has_value() == valid(a,b));\n    if (got) {\n        auto [x,y]\
    \ = naive(*got);\n        assert(x == a && y == b);\n    }\n}\n\nint main() {\n\
    \    assert(reconstruct_palindrome_radii({}, {}) == Word{});\n    assert(!reconstruct_palindrome_radii(Radius{1},\
    \ {}));\n    assert(!reconstruct_palindrome_radii(Radius{0}, Radius{0}));\n  \
    \  assert(!reconstruct_palindrome_radii(Radius{1,2,1}, Radius{0,1,0}));\n    for\
    \ (I n = 1; n <= 7; ++n) {\n        Radius a(n), b(n);\n        const auto go\
    \ = [&](auto&& self, I i) -> void {\n            if (i == n) { compare(a,b); return;\
    \ }\n            for (a[i] = 1; a[i] <= std::min(i+1, n-i); ++a[i])\n        \
    \        for (b[i] = 0; b[i] <= std::min(i, n-i); ++b[i])\n                  \
    \  self(self, i+1);\n        };\n        go(go, 0);\n    }\n\n    std::mt19937\
    \ rng(450067);\n    for (int t = 0; t < 13500; ++t) {\n        const I n = rng()\
    \ % 42 + 1;\n        Word w(n);\n        const unsigned alphabet = 1 + rng() %\
    \ 10;\n        for (auto& x : w) x = rng() % alphabet;\n        auto [a,b] = naive(w);\n\
    \        compare(a,b);\n        for (unsigned mutations = 1 + rng() % 5; mutations\
    \ > 0; --mutations) {\n            const I i = rng() % n;\n            if (rng()\
    \ & 1) a[i] = 1 + rng() % std::min(i+1,n-i);\n            else b[i] = rng() %\
    \ (1 + std::min(i,n-i));\n        }\n        compare(a,b);\n    }\n\n    const\
    \ I n = 500000;\n    Word flat(n);\n    const Manacher m(flat);\n    assert(reconstruct_palindrome_radii(m.odd(),\
    \ m.even()) == flat);\n    for (I i = 0; i < n; ++i) flat[i] = i % 2;\n    const\
    \ Manacher alt(flat);\n    assert(reconstruct_palindrome_radii(alt.odd(), alt.even())\
    \ == flat);\n}\n"
  dependsOn:
  - daily/string/PalindromeRadiiReconstruction.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: tests/daily_palindrome_radii_reconstruction.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_palindrome_radii_reconstruction.cpp
layout: document
redirect_from:
- /library/tests/daily_palindrome_radii_reconstruction.cpp
- /library/tests/daily_palindrome_radii_reconstruction.cpp.html
title: tests/daily_palindrome_radii_reconstruction.cpp
---
