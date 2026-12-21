---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/range_parallel_union.hpp
    title: "\u533A\u9593\u306E\u5BFE\u5FDC\u4F4D\u7F6E\u3092\u4E00\u62EC\u7D50\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/range_parallel_union.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/range_parallel_union.hpp.html\n\
    #include <bit>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nclass RangeParallelUnion {\n    int n_;\n    std::vector<std::vector<int>>\
    \ parent_;\n\n    static int root(std::vector<int>& p, int x) {\n        while\
    \ (p[x] >= 0) {\n            const int y = p[x];\n            if (p[y] >= 0) p[x]\
    \ = p[y];\n            x = y;\n        }\n        return x;\n    }\n\n    template<class\
    \ Hook>\n    int unite_block(int a, int b, int level, Hook& on_merge) {\n    \
    \    auto& p = parent_[level];\n        int x = root(p, a), y = root(p, b);\n\
    \        if (x == y) return 0;\n        if (p[x] > p[y]) std::swap(x, y);\n  \
    \      p[x] += p[y];\n        p[y] = x;\n        if (!level) {\n            on_merge(x,\
    \ y);\n            return 1;\n        }\n        const int half = 1 << (level\
    \ - 1);\n        const int left = unite_block(a, b, level - 1, on_merge);\n  \
    \      return left + unite_block(a + half, b + half, level - 1, on_merge);\n \
    \   }\n\npublic:\n    explicit RangeParallelUnion(int n) : n_(n) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative vertex count\");\n        for\
    \ (int len = 1; len <= n;) {\n            parent_.emplace_back(n - len + 1, -1);\n\
    \            if (len > n / 2) break;\n            len *= 2;\n        }\n    }\n\
    \n    int leader(int i) {\n        if (i < 0 || i >= n_) throw std::out_of_range(\"\
    vertex index\");\n        return root(parent_[0], i);\n    }\n\n    bool same(int\
    \ a, int b) { return leader(a) == leader(b); }\n    int size(int i) {\n      \
    \  const int r = leader(i);\n        return -parent_[0][r];\n    }\n\n    // Merge\
    \ a+i with b+i for 0 <= i < len; return the number of new vertex unions.\n   \
    \ // on_merge(winner, loser) runs after each new vertex union. It must not throw\n\
    \    // or call merge on this structure. Old component data can be kept externally.\n\
    \    template<class Hook>\n    int merge(int a, int b, int len, Hook&& on_merge)\
    \ {\n        if (len < 0 || len > n_ || a < 0 || b < 0 || a > n_ - len || b >\
    \ n_ - len)\n            throw std::out_of_range(\"range or length\");\n     \
    \   if (!len || a == b) return 0;\n        const int level = std::bit_width(static_cast<unsigned>(len))\
    \ - 1;\n        const int tail = len - (1 << level);\n        const int first\
    \ = unite_block(a, b, level, on_merge);\n        return first + (tail ? unite_block(a\
    \ + tail, b + tail, level, on_merge) : 0);\n    }\n\n    int merge(int a, int\
    \ b, int len) {\n        return merge(a, b, len, [](int, int) {});\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"tests/range_parallel_union.cpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n\nusing eez::daily::RangeParallelUnion;\n\
    \nint main() {\n    RangeParallelUnion empty(0);\n    assert(empty.merge(0, 0,\
    \ 0) == 0);\n    auto rejects = [](auto f) {\n        try { f(); } catch (const\
    \ std::out_of_range&) { return; }\n        assert(false);\n    };\n    rejects([&]\
    \ { empty.leader(0); });\n    rejects([&] { empty.size(0); });\n    RangeParallelUnion\
    \ single(1);\n    rejects([&] { single.merge(0, 0, -1); });\n    rejects([&] {\
    \ single.merge(0, 1, 1); });\n    rejects([&] { single.merge(0, 0, 2); });\n \
    \   rejects([&] { single.merge(-1, 0, 1); });\n    try { RangeParallelUnion bad(-1);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    std::mt19937\
    \ rng(113631);\n    for (int t = 0; t < 1600; ++t) {\n        const int n = 1\
    \ + rng() % 50;\n        RangeParallelUnion uf(n);\n        std::vector<int> id(n),\
    \ size(n, 1), weight(n), sum(n);\n        std::iota(id.begin(), id.end(), 0);\n\
    \        for (int i = 0; i < n; ++i) sum[i] = weight[i] = int(rng() % 11) - 5;\n\
    \        long long score = 0;\n        for (int q = 0; q < 24; ++q) {\n      \
    \      const int len = rng() % (n + 1);\n            const int a = rng() % (n\
    \ - len + 1), b = rng() % (n - len + 1);\n            // Update the model one\
    \ vertex pair at a time, relabeling by scan.\n            int changes = 0;\n \
    \           for (int i = 0; i < len; ++i) {\n                int x = id[a+i],\
    \ y = id[b+i];\n                if (x == y) continue;\n                for (int&\
    \ z : id) if (z == y) z = x;\n                ++changes;\n            }\n    \
    \        int calls = 0;\n            const int actual = uf.merge(a, b, len, [&](int\
    \ x, int y) {\n                assert(x != y && size[x] >= size[y] && size[y]\
    \ > 0);\n                assert(uf.leader(x) == x && uf.leader(y) == x);\n   \
    \             size[x] += size[y];\n                size[y] = 0;\n            \
    \    assert(uf.size(x) == size[x]);\n                score += sum[x] * sum[y];\n\
    \                sum[x] += sum[y];\n                ++calls;\n            });\n\
    \            assert(actual == changes && calls == changes);\n            long\
    \ long expected_score = 0;\n            for (int i = 0; i < n; ++i) {\n      \
    \          int want = 0, w = 0;\n                for (int j = 0; j < n; ++j) {\n\
    \                    bool same = id[i] == id[j];\n                    assert(uf.same(i,\
    \ j) == same);\n                    if (!same) continue;\n                   \
    \ ++want;\n                    w += weight[j];\n                    if (i < j)\
    \ expected_score += weight[i] * weight[j];\n                }\n              \
    \  assert(uf.size(i) == want && sum[uf.leader(i)] == w);\n            }\n    \
    \        assert(score == expected_score);\n        }\n    }\n\n    RangeParallelUnion\
    \ large(500000);\n    assert(large.merge(0, 1, 499999) == 499999);\n    assert(large.size(123456)\
    \ == 500000);\n    assert(large.merge(3, 9, 499991) == 0);\n}\n"
  code: "#include \"../daily/data-structure/range_parallel_union.hpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n\nusing eez::daily::RangeParallelUnion;\n\
    \nint main() {\n    RangeParallelUnion empty(0);\n    assert(empty.merge(0, 0,\
    \ 0) == 0);\n    auto rejects = [](auto f) {\n        try { f(); } catch (const\
    \ std::out_of_range&) { return; }\n        assert(false);\n    };\n    rejects([&]\
    \ { empty.leader(0); });\n    rejects([&] { empty.size(0); });\n    RangeParallelUnion\
    \ single(1);\n    rejects([&] { single.merge(0, 0, -1); });\n    rejects([&] {\
    \ single.merge(0, 1, 1); });\n    rejects([&] { single.merge(0, 0, 2); });\n \
    \   rejects([&] { single.merge(-1, 0, 1); });\n    try { RangeParallelUnion bad(-1);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    std::mt19937\
    \ rng(113631);\n    for (int t = 0; t < 1600; ++t) {\n        const int n = 1\
    \ + rng() % 50;\n        RangeParallelUnion uf(n);\n        std::vector<int> id(n),\
    \ size(n, 1), weight(n), sum(n);\n        std::iota(id.begin(), id.end(), 0);\n\
    \        for (int i = 0; i < n; ++i) sum[i] = weight[i] = int(rng() % 11) - 5;\n\
    \        long long score = 0;\n        for (int q = 0; q < 24; ++q) {\n      \
    \      const int len = rng() % (n + 1);\n            const int a = rng() % (n\
    \ - len + 1), b = rng() % (n - len + 1);\n            // Update the model one\
    \ vertex pair at a time, relabeling by scan.\n            int changes = 0;\n \
    \           for (int i = 0; i < len; ++i) {\n                int x = id[a+i],\
    \ y = id[b+i];\n                if (x == y) continue;\n                for (int&\
    \ z : id) if (z == y) z = x;\n                ++changes;\n            }\n    \
    \        int calls = 0;\n            const int actual = uf.merge(a, b, len, [&](int\
    \ x, int y) {\n                assert(x != y && size[x] >= size[y] && size[y]\
    \ > 0);\n                assert(uf.leader(x) == x && uf.leader(y) == x);\n   \
    \             size[x] += size[y];\n                size[y] = 0;\n            \
    \    assert(uf.size(x) == size[x]);\n                score += sum[x] * sum[y];\n\
    \                sum[x] += sum[y];\n                ++calls;\n            });\n\
    \            assert(actual == changes && calls == changes);\n            long\
    \ long expected_score = 0;\n            for (int i = 0; i < n; ++i) {\n      \
    \          int want = 0, w = 0;\n                for (int j = 0; j < n; ++j) {\n\
    \                    bool same = id[i] == id[j];\n                    assert(uf.same(i,\
    \ j) == same);\n                    if (!same) continue;\n                   \
    \ ++want;\n                    w += weight[j];\n                    if (i < j)\
    \ expected_score += weight[i] * weight[j];\n                }\n              \
    \  assert(uf.size(i) == want && sum[uf.leader(i)] == w);\n            }\n    \
    \        assert(score == expected_score);\n        }\n    }\n\n    RangeParallelUnion\
    \ large(500000);\n    assert(large.merge(0, 1, 499999) == 499999);\n    assert(large.size(123456)\
    \ == 500000);\n    assert(large.merge(3, 9, 499991) == 0);\n}\n"
  dependsOn:
  - daily/data-structure/range_parallel_union.hpp
  isVerificationFile: false
  path: tests/range_parallel_union.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/range_parallel_union.cpp
layout: document
redirect_from:
- /library/tests/range_parallel_union.cpp
- /library/tests/range_parallel_union.cpp.html
title: tests/range_parallel_union.cpp
---
