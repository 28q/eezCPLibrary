---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/additive_semigroup.hpp
    title: "\u52A0\u6CD5\u534A\u7FA4\uFF08\u4F5C\u308C\u308B\u548C\u306E\u5224\u5B9A\
      \u3068\u533A\u9593\u5185\u306E\u500B\u6570\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/additive_semigroup.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/additive_semigroup.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Distinct sums of arbitrarily many\
    \ copies of nonnegative generators, including 0.\nclass AdditiveSemigroup {\n\
    \    using I = std::int64_t;\n    using U = std::uint64_t;\n    static constexpr\
    \ U limit = std::numeric_limits<I>::max();\n    static constexpr U inf = std::numeric_limits<U>::max();\n\
    \    U gcd_ = 0, mod_ = 0;\n    std::vector<U> dist_;\n\npublic:\n    // Space\
    \ O(m), where m = min positive generator / gcd of generators.\n    // Choose only\
    \ when m is small enough to allocate arrays of length m.\n    template<std::signed_integral\
    \ T = long long> requires (sizeof(T) <= sizeof(I))\n    explicit AdditiveSemigroup(const\
    \ std::vector<T>& generators) {\n        U smallest = inf;\n        for (I x :\
    \ generators) {\n            if (x < 0) throw std::invalid_argument(\"negative\
    \ generator\");\n            if (!x) continue;\n            gcd_ = std::gcd(gcd_,\
    \ U(x));\n            smallest = std::min(smallest, U(x));\n        }\n      \
    \  if (!gcd_) return;\n        mod_ = smallest / gcd_;\n        if (mod_ > dist_.max_size())\
    \ throw std::length_error(\"modulus too large\");\n        const U cap = limit\
    \ / gcd_;\n        std::vector<U> step(mod_, inf);\n        for (I value : generators)\
    \ if (value) {\n            const U x = U(value) / gcd_;\n            const U\
    \ r = x % mod_;\n            if (r) step[r] = std::min(step[r], x);\n        }\n\
    \        step.erase(std::remove(step.begin(), step.end(), inf), step.end());\n\
    \n        dist_.assign(mod_, inf);\n        dist_[0] = 0;\n        std::set<std::pair<U,\
    \ U>> queue{{0, 0}};\n        while (!queue.empty()) {\n            const U d\
    \ = queue.begin()->first;\n            queue.erase(queue.begin());\n         \
    \   for (U w : step) {\n                if (w > cap - d) continue;\n         \
    \       const U next = d + w, to = next % mod_;\n                if (next >= dist_[to])\
    \ continue;\n                if (dist_[to] != inf) queue.erase({dist_[to], to});\n\
    \                dist_[to] = next;\n                queue.emplace(next, to);\n\
    \            }\n        }\n    }\n\n    bool contains(I x) const {\n        if\
    \ (x < 0) return false;\n        if (!gcd_) return x == 0;\n        if (U(x) %\
    \ gcd_) return false;\n        const U y = U(x) / gcd_;\n        return dist_[y\
    \ % mod_] <= y;\n    }\n\n    U count_leq(I x) const {\n        if (x < 0) return\
    \ 0;\n        if (!gcd_) return 1;\n        const U y = U(x) / gcd_;\n       \
    \ U count = 0;\n        for (U d : dist_) if (d <= y) count += (y - d) / mod_\
    \ + 1;\n        return count;\n    }\n\n    U count_range(I lo, I hi) const {\
    \ // inclusive\n        if (lo > hi) return 0;\n        return count_leq(hi) -\
    \ (lo > 0 ? count_leq(lo - 1) : 0);\n    }\n};\n} // namespace eez::daily\n#line\
    \ 2 \"tests/additive_semigroup.cpp\"\n#include <cassert>\n#include <random>\n\n\
    using eez::daily::AdditiveSemigroup;\nusing I = std::int64_t;\nusing U = std::uint64_t;\n\
    \nint main() {\n    constexpr I hi = std::numeric_limits<I>::max();\n    constexpr\
    \ I lo = std::numeric_limits<I>::min();\n    for (const auto& a : {std::vector<I>{},\
    \ std::vector<I>{0, 0}}) {\n        const AdditiveSemigroup s(a);\n        assert(s.contains(0)\
    \ && !s.contains(1) && !s.contains(-1));\n        assert(s.count_range(lo, hi)\
    \ == 1);\n        assert(s.count_range(1, hi) == 0);\n    }\n    assert(AdditiveSemigroup(std::vector<long\
    \ long>{3, 5}).contains(8));\n    assert(!AdditiveSemigroup(std::vector<int>{3,\
    \ 5}).contains(7));\n    const AdditiveSemigroup all({1, 0, hi});\n    assert(all.count_leq(hi)\
    \ == (U(1) << 63));\n    assert(all.count_range(lo, -1) == 0);\n    assert(all.count_range(lo,\
    \ hi) == (U(1) << 63));\n    assert(all.count_range(1, 0) == 0);\n    const AdditiveSemigroup\
    \ even({2, 6, 10});\n    assert(even.count_leq(hi) == (U(1) << 62));\n    assert(!even.contains(hi)\
    \ && even.contains(hi - 1));\n    // LLONG_MAX is reachable; another edge from\
    \ it exceeds the domain.\n    const AdditiveSemigroup endpoint({2, hi});\n   \
    \ assert(endpoint.contains(hi) && !endpoint.contains(hi - 2));\n    assert(endpoint.count_leq(hi)\
    \ == (U(1) << 62) + 1);\n    // Residue 1 needs two copies of hi - 2, exceeding\
    \ LLONG_MAX.\n    const AdditiveSemigroup clipped({3, hi - 2});\n    assert(clipped.contains(hi\
    \ - 2) && !clipped.contains(hi));\n    assert(clipped.count_range(hi - 2, hi)\
    \ == 2);\n    const AdditiveSemigroup huge_gcd({hi, 0, hi});\n    assert(huge_gcd.count_leq(hi)\
    \ == 2);\n    assert(huge_gcd.contains(hi));\n    try { AdditiveSemigroup huge({hi\
    \ - 1, hi}); assert(false); }\n    catch (const std::length_error&) {}\n    try\
    \ { AdditiveSemigroup bad({5, -1}); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n\n    std::mt19937 rng(2371);\n    for (int t = 0; t < 2500; ++t) {\n  \
    \      std::vector<I> a(rng() % 10);\n        const int g = 1 + rng() % 6;\n \
    \       for (I& x : a) x = g * (rng() % 30);\n        const AdditiveSemigroup\
    \ s(a);\n        std::vector<bool> b(301);\n        b[0] = true;\n        U count\
    \ = 0;\n        for (int i = 0; i <= 300; ++i) {\n            if (b[i]) for (I\
    \ w : a) if (i + w <= 300) b[i + w] = true;\n            count += b[i];\n    \
    \        assert(s.contains(i) == b[i]);\n            assert(s.count_leq(i) ==\
    \ count);\n        }\n        for (int q = 0; q < 10; ++q) {\n            const\
    \ int l = int(rng() % 321) - 20, r = int(rng() % 321) - 20;\n            U expected\
    \ = 0;\n            for (int i = std::max(0, l); i <= r; ++i) expected += b[i];\n\
    \            assert(s.count_range(l, r) == expected);\n        }\n    }\n}\n"
  code: "#include \"../daily/math/additive_semigroup.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing eez::daily::AdditiveSemigroup;\nusing I = std::int64_t;\n\
    using U = std::uint64_t;\n\nint main() {\n    constexpr I hi = std::numeric_limits<I>::max();\n\
    \    constexpr I lo = std::numeric_limits<I>::min();\n    for (const auto& a :\
    \ {std::vector<I>{}, std::vector<I>{0, 0}}) {\n        const AdditiveSemigroup\
    \ s(a);\n        assert(s.contains(0) && !s.contains(1) && !s.contains(-1));\n\
    \        assert(s.count_range(lo, hi) == 1);\n        assert(s.count_range(1,\
    \ hi) == 0);\n    }\n    assert(AdditiveSemigroup(std::vector<long long>{3, 5}).contains(8));\n\
    \    assert(!AdditiveSemigroup(std::vector<int>{3, 5}).contains(7));\n    const\
    \ AdditiveSemigroup all({1, 0, hi});\n    assert(all.count_leq(hi) == (U(1) <<\
    \ 63));\n    assert(all.count_range(lo, -1) == 0);\n    assert(all.count_range(lo,\
    \ hi) == (U(1) << 63));\n    assert(all.count_range(1, 0) == 0);\n    const AdditiveSemigroup\
    \ even({2, 6, 10});\n    assert(even.count_leq(hi) == (U(1) << 62));\n    assert(!even.contains(hi)\
    \ && even.contains(hi - 1));\n    // LLONG_MAX is reachable; another edge from\
    \ it exceeds the domain.\n    const AdditiveSemigroup endpoint({2, hi});\n   \
    \ assert(endpoint.contains(hi) && !endpoint.contains(hi - 2));\n    assert(endpoint.count_leq(hi)\
    \ == (U(1) << 62) + 1);\n    // Residue 1 needs two copies of hi - 2, exceeding\
    \ LLONG_MAX.\n    const AdditiveSemigroup clipped({3, hi - 2});\n    assert(clipped.contains(hi\
    \ - 2) && !clipped.contains(hi));\n    assert(clipped.count_range(hi - 2, hi)\
    \ == 2);\n    const AdditiveSemigroup huge_gcd({hi, 0, hi});\n    assert(huge_gcd.count_leq(hi)\
    \ == 2);\n    assert(huge_gcd.contains(hi));\n    try { AdditiveSemigroup huge({hi\
    \ - 1, hi}); assert(false); }\n    catch (const std::length_error&) {}\n    try\
    \ { AdditiveSemigroup bad({5, -1}); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n\n    std::mt19937 rng(2371);\n    for (int t = 0; t < 2500; ++t) {\n  \
    \      std::vector<I> a(rng() % 10);\n        const int g = 1 + rng() % 6;\n \
    \       for (I& x : a) x = g * (rng() % 30);\n        const AdditiveSemigroup\
    \ s(a);\n        std::vector<bool> b(301);\n        b[0] = true;\n        U count\
    \ = 0;\n        for (int i = 0; i <= 300; ++i) {\n            if (b[i]) for (I\
    \ w : a) if (i + w <= 300) b[i + w] = true;\n            count += b[i];\n    \
    \        assert(s.contains(i) == b[i]);\n            assert(s.count_leq(i) ==\
    \ count);\n        }\n        for (int q = 0; q < 10; ++q) {\n            const\
    \ int l = int(rng() % 321) - 20, r = int(rng() % 321) - 20;\n            U expected\
    \ = 0;\n            for (int i = std::max(0, l); i <= r; ++i) expected += b[i];\n\
    \            assert(s.count_range(l, r) == expected);\n        }\n    }\n}\n"
  dependsOn:
  - daily/math/additive_semigroup.hpp
  isVerificationFile: false
  path: tests/additive_semigroup.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/additive_semigroup.cpp
layout: document
redirect_from:
- /library/tests/additive_semigroup.cpp
- /library/tests/additive_semigroup.cpp.html
title: tests/additive_semigroup.cpp
---
