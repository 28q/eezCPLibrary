---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/complement_bipartite_matching.hpp
    title: "\u4E8C\u90E8\u88DC\u30B0\u30E9\u30D5\u306E\u6700\u5927\u30DE\u30C3\u30C1\
      \u30F3\u30B0"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/complement_bipartite_matching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/complement_bipartite_matching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ComplementBipartiteMatching\
    \ {\n    int size = 0;\n    std::vector<int> left, right; // partner on the other\
    \ side, or -1\n};\n\n// Every pair of left/right vertices is allowed, except the\
    \ listed pairs.\n// Duplicate forbidden pairs have no effect.\ninline ComplementBipartiteMatching\
    \ complement_bipartite_matching(\n    int l, int r, const std::vector<std::pair<int,\
    \ int>>& forbidden) {\n    if (l < 0 || r < 0) throw std::invalid_argument(\"\
    negative side size\");\n    std::vector<std::vector<int>> blocked(l);\n    for\
    \ (auto [u, v] : forbidden) {\n        if (u < 0 || u >= l || v < 0 || v >= r)\
    \ throw std::out_of_range(\"forbidden endpoint\");\n        blocked[u].push_back(v);\n\
    \    }\n    for (auto& row : blocked) {\n        std::sort(row.begin(), row.end());\n\
    \        row.erase(std::unique(row.begin(), row.end()), row.end());\n    }\n \
    \   ComplementBipartiteMatching ans{0, std::vector<int>(l, -1), std::vector<int>(r,\
    \ -1)};\n    if (!l || !r) return ans;\n    std::vector<int> next(r), dl(l), dr(r),\
    \ queue;\n    queue.reserve(l);\n\n    // Find and erase the next allowed right\
    \ vertex from an ordered list.\n    // Each left vertex has its own cursors, suspended\
    \ across deeper DFS levels.\n    auto take = [&](int u, int& head, int& prev,\
    \ std::size_t& at) {\n        const auto& row = blocked[u];\n        for (;;)\
    \ {\n            int& link = prev < 0 ? head : next[prev];\n            const\
    \ int v = link;\n            if (v < 0) return -1;\n            while (at < row.size()\
    \ && row[at] < v) ++at;\n            if (at < row.size() && row[at] == v) prev\
    \ = v;\n            else {\n                link = next[v];\n                return\
    \ v;\n            }\n        }\n    };\n\n    struct Frame { int u, prev = -1,\
    \ pick = -1; std::size_t at = 0; };\n    std::vector<Frame> stack;\n    std::vector<std::pair<int,\
    \ int>> changes;\n    for (;;) {\n        // BFS using one list of right vertices\
    \ whose layer is still unknown.\n        std::fill(dl.begin(), dl.end(), -1);\n\
    \        std::fill(dr.begin(), dr.end(), -1);\n        std::iota(next.begin(),\
    \ next.end(), 1);\n        next.back() = -1;\n        int unseen = 0, last = -1;\n\
    \        queue.clear();\n        for (int u = 0; u < l; ++u) if (ans.left[u] <\
    \ 0) {\n            dl[u] = 0;\n            queue.push_back(u);\n        }\n \
    \       for (std::size_t i = 0; i < queue.size(); ++i) {\n            const int\
    \ u = queue[i], d = dl[u];\n            if (last >= 0 && d > last) break;\n  \
    \          int prev = -1;\n            std::size_t at = 0;\n            for (int\
    \ v; (v = take(u, unseen, prev, at)) >= 0;) {\n                dr[v] = d;\n  \
    \              const int w = ans.right[v];\n                if (w < 0) last =\
    \ d;\n                else if (dl[w] < 0 && last < 0) {\n                    dl[w]\
    \ = d + 1;\n                    queue.push_back(w);\n                }\n     \
    \       }\n        }\n        if (last < 0) return ans;\n\n        // One consumable\
    \ list per layer. The matching stays frozen throughout\n        // DFS, so a matched\
    \ right vertex has a unique successor on the left.\n        std::vector<int> head(std::size_t(last)\
    \ + 1, -1);\n        for (int v = r; v-- > 0;) {\n            const int d = dr[v];\n\
    \            if (d < 0 || d > last || ((d == last) != (ans.right[v] < 0))) continue;\n\
    \            next[v] = head[d];\n            head[d] = v;\n        }\n       \
    \ changes.clear();\n        for (int u = 0; u < l; ++u) if (ans.left[u] < 0) {\n\
    \            stack.push_back({u});\n            while (!stack.empty()) {\n   \
    \             auto& f = stack.back();\n                const int v = take(f.u,\
    \ head[dl[f.u]], f.prev, f.at);\n                if (v < 0) {\n              \
    \      stack.pop_back();\n                    continue;\n                }\n \
    \               f.pick = v;\n                // Once tried, v leads only to a\
    \ dead end or a reserved path.\n                if (ans.right[v] >= 0) {\n   \
    \                 stack.push_back({ans.right[v]});\n                } else {\n\
    \                    for (const auto& x : stack) changes.emplace_back(x.u, x.pick);\n\
    \                    stack.clear();\n                    ++ans.size;\n       \
    \         }\n            }\n        }\n        for (auto [u, v] : changes) {\n\
    \            ans.left[u] = v;\n            ans.right[v] = u;\n        }\n    }\n\
    }\n} // namespace eez::daily\n#line 2 \"tests/complement_bipartite_matching.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing eez::daily::complement_bipartite_matching;\n\
    using Pairs = std::vector<std::pair<int, int>>;\n\nvoid check(int l, int r, const\
    \ Pairs& forbidden) {\n    std::vector<std::vector<bool>> allowed(l, std::vector<bool>(r,\
    \ true));\n    for (auto [u, v] : forbidden) allowed[u][v] = false;\n    // Explicit\
    \ allowed graph, reference augmenting one path at a time.\n    std::vector<int>\
    \ mate(r, -1);\n    int max_size = 0;\n    for (int u = 0; u < l; ++u) {\n   \
    \     std::vector<bool> seen(r);\n        auto dfs = [&](auto&& self, int x) ->\
    \ bool {\n            for (int y = 0; y < r; ++y) if (allowed[x][y] && !seen[y])\
    \ {\n                seen[y] = true;\n                if (mate[y] < 0 || self(self,\
    \ mate[y])) {\n                    mate[y] = x;\n                    return true;\n\
    \                }\n            }\n            return false;\n        };\n   \
    \     max_size += dfs(dfs, u);\n    }\n\n    const auto got = complement_bipartite_matching(l,\
    \ r, forbidden);\n    assert(got.size == max_size);\n    assert(got.left.size()\
    \ == static_cast<std::size_t>(l));\n    assert(got.right.size() == static_cast<std::size_t>(r));\n\
    \    int pairs = 0;\n    for (int u = 0; u < l; ++u) if (got.left[u] != -1) {\n\
    \        const int v = got.left[u];\n        assert(v >= 0 && v < r && got.right[v]\
    \ == u && allowed[u][v]);\n        ++pairs;\n    }\n    for (int v = 0; v < r;\
    \ ++v) if (got.right[v] != -1) {\n        const int u = got.right[v];\n      \
    \  assert(u >= 0 && u < l && got.left[u] == v);\n    }\n    assert(pairs == max_size);\n\
    }\n\nint main() {\n    check(0, 7, {});\n    check(6, 0, {});\n    check(0, 0,\
    \ {});\n    for (int l = 0; l <= 4; ++l) for (int r = 0; r <= 4; ++r) {\n    \
    \    for (int mask = 0; mask < (1 << (l*r)); ++mask) {\n            Pairs forbidden;\n\
    \            for (int u = 0; u < l; ++u) for (int v = 0; v < r; ++v)\n       \
    \         if ((mask >> (u*r+v)) & 1) forbidden.emplace_back(u, v);\n         \
    \   check(l, r, forbidden);\n        }\n    }\n\n    std::mt19937 rng(314159);\n\
    \    for (int t = 0; t < 4000; ++t) {\n        const int l = 1 + rng() % 29, r\
    \ = 1 + rng() % 31, density = rng() % 101;\n        Pairs forbidden;\n       \
    \ for (int u = 0; u < l; ++u) for (int v = 0; v < r; ++v) if (int(rng() % 100)\
    \ < density) {\n            forbidden.emplace_back(u, v);\n            if (rng()\
    \ % 3 == 0) forbidden.emplace_back(u, v);\n        }\n        std::shuffle(forbidden.begin(),\
    \ forbidden.end(), rng);\n        check(l, r, forbidden);\n    }\n\n    // Phase\
    \ 1 matches u to v=u for u<n-1, leaving the last left/right\n    // unmatched.\
    \ The next phase's only augmenting path has n left vertices.\n    {\n        constexpr\
    \ int n = 1200;\n        Pairs forbidden;\n        for (int u = 0; u < n; ++u)\
    \ for (int v = 0; v < n; ++v) {\n            const bool allowed = u == n-1 ? v\
    \ == 0 : (v == u || v == u+1);\n            if (!allowed) forbidden.emplace_back(u,\
    \ v);\n        }\n        const auto m = complement_bipartite_matching(n, n, forbidden);\n\
    \        assert(m.size == n && m.left.back() == 0);\n        for (int u = 0; u\
    \ < n-1; ++u) assert(m.left[u] == u+1);\n    }\n    const auto dense = complement_bipartite_matching(100000,\
    \ 101000, {{0, 0}, {99999, 100001}});\n    assert(dense.size == 100000 && dense.left.front()\
    \ != 0);\n\n    try { complement_bipartite_matching(-1, 0, {}); assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { complement_bipartite_matching(0,\
    \ 2, {{0, 0}}); assert(false); }\n    catch (const std::out_of_range&) {}\n}\n"
  code: "#include \"../daily/graph/complement_bipartite_matching.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing eez::daily::complement_bipartite_matching;\nusing Pairs\
    \ = std::vector<std::pair<int, int>>;\n\nvoid check(int l, int r, const Pairs&\
    \ forbidden) {\n    std::vector<std::vector<bool>> allowed(l, std::vector<bool>(r,\
    \ true));\n    for (auto [u, v] : forbidden) allowed[u][v] = false;\n    // Explicit\
    \ allowed graph, reference augmenting one path at a time.\n    std::vector<int>\
    \ mate(r, -1);\n    int max_size = 0;\n    for (int u = 0; u < l; ++u) {\n   \
    \     std::vector<bool> seen(r);\n        auto dfs = [&](auto&& self, int x) ->\
    \ bool {\n            for (int y = 0; y < r; ++y) if (allowed[x][y] && !seen[y])\
    \ {\n                seen[y] = true;\n                if (mate[y] < 0 || self(self,\
    \ mate[y])) {\n                    mate[y] = x;\n                    return true;\n\
    \                }\n            }\n            return false;\n        };\n   \
    \     max_size += dfs(dfs, u);\n    }\n\n    const auto got = complement_bipartite_matching(l,\
    \ r, forbidden);\n    assert(got.size == max_size);\n    assert(got.left.size()\
    \ == static_cast<std::size_t>(l));\n    assert(got.right.size() == static_cast<std::size_t>(r));\n\
    \    int pairs = 0;\n    for (int u = 0; u < l; ++u) if (got.left[u] != -1) {\n\
    \        const int v = got.left[u];\n        assert(v >= 0 && v < r && got.right[v]\
    \ == u && allowed[u][v]);\n        ++pairs;\n    }\n    for (int v = 0; v < r;\
    \ ++v) if (got.right[v] != -1) {\n        const int u = got.right[v];\n      \
    \  assert(u >= 0 && u < l && got.left[u] == v);\n    }\n    assert(pairs == max_size);\n\
    }\n\nint main() {\n    check(0, 7, {});\n    check(6, 0, {});\n    check(0, 0,\
    \ {});\n    for (int l = 0; l <= 4; ++l) for (int r = 0; r <= 4; ++r) {\n    \
    \    for (int mask = 0; mask < (1 << (l*r)); ++mask) {\n            Pairs forbidden;\n\
    \            for (int u = 0; u < l; ++u) for (int v = 0; v < r; ++v)\n       \
    \         if ((mask >> (u*r+v)) & 1) forbidden.emplace_back(u, v);\n         \
    \   check(l, r, forbidden);\n        }\n    }\n\n    std::mt19937 rng(314159);\n\
    \    for (int t = 0; t < 4000; ++t) {\n        const int l = 1 + rng() % 29, r\
    \ = 1 + rng() % 31, density = rng() % 101;\n        Pairs forbidden;\n       \
    \ for (int u = 0; u < l; ++u) for (int v = 0; v < r; ++v) if (int(rng() % 100)\
    \ < density) {\n            forbidden.emplace_back(u, v);\n            if (rng()\
    \ % 3 == 0) forbidden.emplace_back(u, v);\n        }\n        std::shuffle(forbidden.begin(),\
    \ forbidden.end(), rng);\n        check(l, r, forbidden);\n    }\n\n    // Phase\
    \ 1 matches u to v=u for u<n-1, leaving the last left/right\n    // unmatched.\
    \ The next phase's only augmenting path has n left vertices.\n    {\n        constexpr\
    \ int n = 1200;\n        Pairs forbidden;\n        for (int u = 0; u < n; ++u)\
    \ for (int v = 0; v < n; ++v) {\n            const bool allowed = u == n-1 ? v\
    \ == 0 : (v == u || v == u+1);\n            if (!allowed) forbidden.emplace_back(u,\
    \ v);\n        }\n        const auto m = complement_bipartite_matching(n, n, forbidden);\n\
    \        assert(m.size == n && m.left.back() == 0);\n        for (int u = 0; u\
    \ < n-1; ++u) assert(m.left[u] == u+1);\n    }\n    const auto dense = complement_bipartite_matching(100000,\
    \ 101000, {{0, 0}, {99999, 100001}});\n    assert(dense.size == 100000 && dense.left.front()\
    \ != 0);\n\n    try { complement_bipartite_matching(-1, 0, {}); assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { complement_bipartite_matching(0,\
    \ 2, {{0, 0}}); assert(false); }\n    catch (const std::out_of_range&) {}\n}\n"
  dependsOn:
  - daily/graph/complement_bipartite_matching.hpp
  isVerificationFile: false
  path: tests/complement_bipartite_matching.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/complement_bipartite_matching.cpp
layout: document
redirect_from:
- /library/tests/complement_bipartite_matching.cpp
- /library/tests/complement_bipartite_matching.cpp.html
title: tests/complement_bipartite_matching.cpp
---
