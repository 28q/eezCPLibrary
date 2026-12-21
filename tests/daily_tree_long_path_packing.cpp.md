---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/TreeLongPathPacking.hpp
    title: "\u9577\u3055\u4E0B\u9650\u4ED8\u304D\u306E\u8FBA\u7D20\u306A\u6728\u30D1\
      \u30B9\u8A70\u3081\u8FBC\u307F (TreeLongPathPacking)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreeLongPathPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeLongPathPacking.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass TreeLongPathPacking {\npublic:\n\
    \    using Length = std::uint64_t;\n    struct Edge { int u, v; Length length;\
    \ };\n    struct Path { int u, v; Length length; };\n    struct Optimum { Length\
    \ minimum_length; std::vector<Path> paths; };\n\n    TreeLongPathPacking(int n,\
    \ std::span<const Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"\
    TreeLongPathPacking: negative vertex count\");\n        std::vector<std::vector<std::pair<int,\
    \ std::size_t>>> adj(n);\n        for (std::size_t i = 0; i < edges.size(); ++i)\
    \ {\n            const auto [u, v, w] = edges[i];\n            if (u < 0 || u\
    \ >= n || v < 0 || v >= n)\n                throw std::invalid_argument(\"TreeLongPathPacking:\
    \ invalid vertex\");\n            if (w > std::numeric_limits<Length>::max() -\
    \ total_)\n                throw std::overflow_error(\"TreeLongPathPacking: total\
    \ length overflow\");\n            total_ += w;\n            adj[u].emplace_back(v,\
    \ i);\n            adj[v].emplace_back(u, i);\n        }\n        parent_.assign(n,\
    \ -2);\n        weight_.resize(n);\n        std::vector<std::size_t> incoming(n,\
    \ edges.size());\n        for (int r = 0; r < n; ++r) if (parent_[r] == -2) {\n\
    \            parent_[r] = -1;\n            const auto start = order_.size();\n\
    \            order_.push_back(r);\n            for (auto j = start; j < order_.size();\
    \ ++j) {\n                const int v = order_[j];\n                for (const\
    \ auto& [u, i] : adj[v]) {\n                    if (i == incoming[v]) continue;\n\
    \                    if (parent_[u] != -2)\n                        throw std::invalid_argument(\"\
    TreeLongPathPacking: input is not a forest\");\n                    parent_[u]\
    \ = v;\n                    incoming[u] = i;\n                    weight_[u] =\
    \ edges[i].length;\n                    order_.push_back(u);\n               \
    \ }\n            }\n        }\n        edge_count_ = static_cast<int>(edges.size());\n\
    \    }\n\n    int count(Length minimum_length) const { return solve(minimum_length,\
    \ nullptr); }\n\n    std::vector<Path> pack(Length minimum_length) const {\n \
    \       std::vector<Path> paths;\n        solve(minimum_length, &paths);\n   \
    \     return paths;\n    }\n\n    // Require a positive number of nonempty paths.\n\
    \    std::optional<Optimum> maximize_minimum(int k) const {\n        if (k <=\
    \ 0) throw std::invalid_argument(\"TreeLongPathPacking: nonpositive path count\"\
    );\n        if (k > edge_count_) return std::nullopt;\n        Length low = 0,\
    \ high = total_ / static_cast<Length>(k);\n        while (low < high) {\n    \
    \        const auto width = high - low;\n            const auto mid = low + width\
    \ / 2 + width % 2;\n            if (count(mid) >= k) low = mid;\n            else\
    \ high = mid - 1;\n        }\n        auto paths = pack(low);\n        paths.resize(static_cast<std::size_t>(k));\n\
    \        return Optimum{low, std::move(paths)};\n    }\n\nprivate:\n    struct\
    \ Stub { Length length; int end; };\n    Length total_ = 0;\n    int edge_count_\
    \ = 0;\n    std::vector<int> parent_, order_;\n    std::vector<Length> weight_;\n\
    \n    int solve(Length threshold, std::vector<Path>* paths) const {\n        const\
    \ auto n = parent_.size();\n        std::vector<std::vector<Stub>> waiting(n);\n\
    \        int count = 0;\n        const auto emit = [&](int u, int v, Length w)\
    \ {\n            ++count;\n            if (paths) paths->push_back({u, v, w});\n\
    \        };\n        for (auto it = order_.rbegin(); it != order_.rend(); ++it)\
    \ {\n            const int v = *it, p = parent_[v];\n            auto& stubs =\
    \ waiting[v];\n            std::sort(stubs.begin(), stubs.end(), [](Stub a, Stub\
    \ b) { return a.length < b.length; });\n            const int size = static_cast<int>(stubs.size());\n\
    \            const auto pair = [&](int skip, bool record) {\n                int\
    \ l = 0, r = size - 1, pairs = 0;\n                while (l < r) {\n         \
    \           if (l == skip) { ++l; continue; }\n                    if (r == skip)\
    \ { --r; continue; }\n                    if (stubs[l].length + stubs[r].length\
    \ < threshold) ++l;\n                    else {\n                        if (record)\
    \ emit(stubs[l].end, stubs[r].end, stubs[l].length + stubs[r].length);\n     \
    \                   ++l; --r; ++pairs;\n                    }\n              \
    \  }\n                return pairs;\n            };\n            int skip = -1;\n\
    \            if (p >= 0 && size > 0) {\n                const int pairs = pair(-1,\
    \ false);\n                // If index i can be spared, so can every smaller index:\n\
    \                // replace the smaller used length by the larger freed length.\n\
    \                int lo = -1, hi = size;\n                while (hi - lo > 1)\
    \ {\n                    const int mid = lo + (hi - lo) / 2;\n               \
    \     if (pair(mid, false) == pairs) lo = mid;\n                    else hi =\
    \ mid;\n                }\n                skip = lo;\n            }\n       \
    \     pair(skip, true);\n            if (p >= 0) {\n                Stub residual\
    \ = skip < 0 ? Stub{0, v} : stubs[skip];\n                residual.length += weight_[v];\n\
    \                if (residual.length >= threshold) emit(residual.end, p, residual.length);\n\
    \                else waiting[p].push_back(residual);\n            }\n       \
    \ }\n        return count;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    tests/daily_tree_long_path_packing.cpp\"\n\n#include <cassert>\n#include <random>\n\
    \nusing Packing = eez::daily::TreeLongPathPacking;\nusing Length = Packing::Length;\n\
    \nint main() {\n    std::mt19937 rng(339106);\n    for (int t = 0; t < 3500; ++t)\
    \ {\n        const int n = static_cast<int>(rng() % 10);\n        std::vector<Packing::Edge>\
    \ edges;\n        for (int i = 1; i < n; ++i) if (rng() % 6 != 0)\n          \
    \  edges.push_back({i, static_cast<int>(rng() % i), rng() % 8});\n        std::shuffle(edges.begin(),\
    \ edges.end(), rng);\n        Packing p(n, edges);\n        std::vector<Length>\
    \ lengths(1 << edges.size());\n        std::vector<std::vector<int>> masks(n,\
    \ std::vector<int>(n, -1));\n        for (int root = 0; root < n; ++root) {\n\
    \            masks[root][root] = 0;\n            for (int round = 0; round < n;\
    \ ++round) for (int i = 0; i < static_cast<int>(edges.size()); ++i) {\n      \
    \          auto [u, v, w] = edges[i];\n                if (masks[root][u] == -1)\
    \ std::swap(u, v);\n                if (masks[root][u] == -1 || masks[root][v]\
    \ != -1) continue;\n                const auto used = masks[root][u];\n      \
    \          masks[root][v] = used | (1 << i);\n                lengths[masks[root][v]]\
    \ = lengths[used] + w;\n            }\n        }\n        std::vector<int> all;\n\
    \        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v)\n       \
    \     if (masks[u][v] != -1) all.push_back(masks[u][v]);\n        std::vector<std::optional<Length>>\
    \ best(edges.size() + 2);\n        const auto check = [&](const std::vector<Packing::Path>&\
    \ paths, Length threshold) {\n            int used = 0;\n            for (const\
    \ auto [u, v, w] : paths) {\n                assert(u >= 0 && u < n && v >= 0\
    \ && v < n && u != v);\n                const int path = masks[u][v];\n      \
    \          assert(path > 0 && (used & path) == 0 && lengths[path] == w && w >=\
    \ threshold);\n                used |= path;\n            }\n        };\n    \
    \    Length sum = 0;\n        for (const auto& e : edges) sum += e.length;\n \
    \       for (Length threshold = 0; threshold <= sum + 1; ++threshold) {\n    \
    \        std::vector<int> dp(lengths.size(), -1);\n            dp[0] = 0;\n  \
    \          for (int path : all) if (lengths[path] >= threshold)\n            \
    \    for (int used = 0; used < static_cast<int>(dp.size()); ++used)\n        \
    \            if ((used & path) == 0 && dp[used] >= 0)\n                      \
    \  dp[used | path] = std::max(dp[used | path], dp[used] + 1);\n            const\
    \ int want = *std::max_element(dp.begin(), dp.end());\n            for (int k\
    \ = 1; k <= want; ++k) best[k] = threshold;\n            const auto paths = p.pack(threshold);\n\
    \            assert(static_cast<int>(paths.size()) == want && p.count(threshold)\
    \ == want);\n            check(paths, threshold);\n        }\n        for (int\
    \ k = 1; k < static_cast<int>(best.size()); ++k) {\n            const auto ans\
    \ = p.maximize_minimum(k);\n            assert(ans.has_value() == best[k].has_value());\n\
    \            if (ans) {\n                assert(ans->minimum_length == *best[k]\
    \ && static_cast<int>(ans->paths.size()) == k);\n                check(ans->paths,\
    \ *best[k]);\n            }\n        }\n    }\n    const auto top = std::numeric_limits<Length>::max();\n\
    \    const std::vector<Packing::Edge> wide{{0, 1, top}, {1, 2, 0}};\n    assert(Packing(3,\
    \ wide).maximize_minimum(1)->minimum_length == top);\n    assert(Packing(3, wide).maximize_minimum(2)->minimum_length\
    \ == 0);\n    for (const auto& bad : std::vector<std::vector<Packing::Edge>>{\n\
    \           {{0, 0, 0}}, {{0, 1, 0}, {1, 0, 0}}, {{0, 2, 0}}, {{0, 1, top}, {0,\
    \ 1, 1}}}) {\n        bool threw = false;\n        try { (void)Packing(2, bad);\
    \ }\n        catch (const std::invalid_argument&) { threw = true; }\n        catch\
    \ (const std::overflow_error&) { threw = true; }\n        assert(threw);\n   \
    \ }\n    bool threw = false;\n    try { (void)Packing(0, {}).maximize_minimum(0);\
    \ }\n    catch (const std::invalid_argument&) { threw = true; }\n    assert(threw);\n\
    \    std::vector<Packing::Edge> stress;\n    for (int v = 1; v < 120001; ++v)\
    \ stress.push_back({v - 1, v, 1});\n    assert(Packing(120001, stress).count(3)\
    \ == 40000);\n    for (auto& e : stress) e.u = 0;\n    assert(Packing(120001,\
    \ stress).count(2) == 60000);\n}\n"
  code: "#include \"../daily/tree/TreeLongPathPacking.hpp\"\n\n#include <cassert>\n\
    #include <random>\n\nusing Packing = eez::daily::TreeLongPathPacking;\nusing Length\
    \ = Packing::Length;\n\nint main() {\n    std::mt19937 rng(339106);\n    for (int\
    \ t = 0; t < 3500; ++t) {\n        const int n = static_cast<int>(rng() % 10);\n\
    \        std::vector<Packing::Edge> edges;\n        for (int i = 1; i < n; ++i)\
    \ if (rng() % 6 != 0)\n            edges.push_back({i, static_cast<int>(rng()\
    \ % i), rng() % 8});\n        std::shuffle(edges.begin(), edges.end(), rng);\n\
    \        Packing p(n, edges);\n        std::vector<Length> lengths(1 << edges.size());\n\
    \        std::vector<std::vector<int>> masks(n, std::vector<int>(n, -1));\n  \
    \      for (int root = 0; root < n; ++root) {\n            masks[root][root] =\
    \ 0;\n            for (int round = 0; round < n; ++round) for (int i = 0; i <\
    \ static_cast<int>(edges.size()); ++i) {\n                auto [u, v, w] = edges[i];\n\
    \                if (masks[root][u] == -1) std::swap(u, v);\n                if\
    \ (masks[root][u] == -1 || masks[root][v] != -1) continue;\n                const\
    \ auto used = masks[root][u];\n                masks[root][v] = used | (1 << i);\n\
    \                lengths[masks[root][v]] = lengths[used] + w;\n            }\n\
    \        }\n        std::vector<int> all;\n        for (int u = 0; u < n; ++u)\
    \ for (int v = u + 1; v < n; ++v)\n            if (masks[u][v] != -1) all.push_back(masks[u][v]);\n\
    \        std::vector<std::optional<Length>> best(edges.size() + 2);\n        const\
    \ auto check = [&](const std::vector<Packing::Path>& paths, Length threshold)\
    \ {\n            int used = 0;\n            for (const auto [u, v, w] : paths)\
    \ {\n                assert(u >= 0 && u < n && v >= 0 && v < n && u != v);\n \
    \               const int path = masks[u][v];\n                assert(path > 0\
    \ && (used & path) == 0 && lengths[path] == w && w >= threshold);\n          \
    \      used |= path;\n            }\n        };\n        Length sum = 0;\n   \
    \     for (const auto& e : edges) sum += e.length;\n        for (Length threshold\
    \ = 0; threshold <= sum + 1; ++threshold) {\n            std::vector<int> dp(lengths.size(),\
    \ -1);\n            dp[0] = 0;\n            for (int path : all) if (lengths[path]\
    \ >= threshold)\n                for (int used = 0; used < static_cast<int>(dp.size());\
    \ ++used)\n                    if ((used & path) == 0 && dp[used] >= 0)\n    \
    \                    dp[used | path] = std::max(dp[used | path], dp[used] + 1);\n\
    \            const int want = *std::max_element(dp.begin(), dp.end());\n     \
    \       for (int k = 1; k <= want; ++k) best[k] = threshold;\n            const\
    \ auto paths = p.pack(threshold);\n            assert(static_cast<int>(paths.size())\
    \ == want && p.count(threshold) == want);\n            check(paths, threshold);\n\
    \        }\n        for (int k = 1; k < static_cast<int>(best.size()); ++k) {\n\
    \            const auto ans = p.maximize_minimum(k);\n            assert(ans.has_value()\
    \ == best[k].has_value());\n            if (ans) {\n                assert(ans->minimum_length\
    \ == *best[k] && static_cast<int>(ans->paths.size()) == k);\n                check(ans->paths,\
    \ *best[k]);\n            }\n        }\n    }\n    const auto top = std::numeric_limits<Length>::max();\n\
    \    const std::vector<Packing::Edge> wide{{0, 1, top}, {1, 2, 0}};\n    assert(Packing(3,\
    \ wide).maximize_minimum(1)->minimum_length == top);\n    assert(Packing(3, wide).maximize_minimum(2)->minimum_length\
    \ == 0);\n    for (const auto& bad : std::vector<std::vector<Packing::Edge>>{\n\
    \           {{0, 0, 0}}, {{0, 1, 0}, {1, 0, 0}}, {{0, 2, 0}}, {{0, 1, top}, {0,\
    \ 1, 1}}}) {\n        bool threw = false;\n        try { (void)Packing(2, bad);\
    \ }\n        catch (const std::invalid_argument&) { threw = true; }\n        catch\
    \ (const std::overflow_error&) { threw = true; }\n        assert(threw);\n   \
    \ }\n    bool threw = false;\n    try { (void)Packing(0, {}).maximize_minimum(0);\
    \ }\n    catch (const std::invalid_argument&) { threw = true; }\n    assert(threw);\n\
    \    std::vector<Packing::Edge> stress;\n    for (int v = 1; v < 120001; ++v)\
    \ stress.push_back({v - 1, v, 1});\n    assert(Packing(120001, stress).count(3)\
    \ == 40000);\n    for (auto& e : stress) e.u = 0;\n    assert(Packing(120001,\
    \ stress).count(2) == 60000);\n}\n"
  dependsOn:
  - daily/tree/TreeLongPathPacking.hpp
  isVerificationFile: false
  path: tests/daily_tree_long_path_packing.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_tree_long_path_packing.cpp
layout: document
redirect_from:
- /library/tests/daily_tree_long_path_packing.cpp
- /library/tests/daily_tree_long_path_packing.cpp.html
title: tests/daily_tree_long_path_packing.cpp
---
