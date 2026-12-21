---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ManhattanMST.hpp
    title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u306E\u6700\u5C0F\u5168\
      \u57DF\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ManhattanMST.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanMST.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct ManhattanPoint { std::int64_t x, y; };\nstruct\
    \ ManhattanEdge { std::size_t from, to; __uint128_t weight; };\nstruct ManhattanMSTResult\
    \ { __uint128_t weight = 0; std::vector<ManhattanEdge> edges; };\n\ninline std::vector<ManhattanEdge>\
    \ manhattan_mst_candidates(std::span<const ManhattanPoint> points) {\n    using\
    \ Wide = __int128_t;\n    using Size = std::size_t;\n    struct Point { Wide x,\
    \ y; Size id; };\n    std::vector<ManhattanEdge> edges;\n    std::vector<Point>\
    \ p;\n    p.reserve(points.size());\n    for (Size i = 0; i < points.size(); ++i)\
    \ p.push_back({points[i].x, points[i].y, i});\n    std::sort(p.begin(), p.end(),\
    \ [](Point a, Point b) {\n        if (a.x != b.x) return a.x < b.x;\n        if\
    \ (a.y != b.y) return a.y < b.y;\n        return a.id < b.id;\n    });\n    Size\
    \ n = 0;\n    for (const Point a : p) {\n        if (n && a.x == p[n - 1].x &&\
    \ a.y == p[n - 1].y)\n            edges.push_back({p[n - 1].id, a.id, 0});\n \
    \       else p[n++] = a;\n    }\n    p.resize(n);\n    std::vector<Wide> t(n);\n\
    \    std::vector<Size> rank(n), fenwick(n + 1);\n    for (int rotation = 0; rotation\
    \ < 4; ++rotation) {\n        for (bool strict_y : {false, true}) {\n        \
    \    if (strict_y)\n                for (auto& a : p) std::swap(a.x, a.y);\n \
    \           std::sort(p.begin(), p.end(), [](Point a, Point b) {\n           \
    \     if (a.y != b.y) return a.y > b.y;\n                return a.x > b.x; //\
    \ For equal y, descending x-y.\n            });\n            for (Size i = 0;\
    \ i < n; ++i) t[i] = p[i].x - p[i].y;\n            std::sort(t.begin(), t.end(),\
    \ std::greater<Wide>());\n            const auto tend = std::unique(t.begin(),\
    \ t.end());\n            const Size ranks = tend - t.begin();\n            for\
    \ (Size i = 0; i < n; ++i)\n                rank[i] = 1 + (std::lower_bound(t.begin(),\
    \ tend, p[i].x - p[i].y,\n                                                std::greater<Wide>())\
    \ - t.begin());\n            std::fill(fenwick.begin(), fenwick.end(), n);\n \
    \           const auto sum = [&](Size i) { return p[i].x + p[i].y; };\n      \
    \      const auto better = [&](Size a, Size b) {\n                return a !=\
    \ n && (b == n || sum(a) < sum(b) ||\n                                  (sum(a)\
    \ == sum(b) && p[a].id < p[b].id));\n            };\n            const auto query\
    \ = [&](Size i) {\n                Size best = n;\n                for (Size k\
    \ = rank[i] - !strict_y; k; k &= k - 1)\n                    if (better(fenwick[k],\
    \ best)) best = fenwick[k];\n                if (best != n)\n                \
    \    edges.push_back({p[i].id, p[best].id, static_cast<__uint128_t>(sum(best)\
    \ - sum(i))});\n            };\n            const auto update = [&](Size i) {\n\
    \                for (Size k = rank[i]; k <= ranks; k += k & -k)\n           \
    \         if (better(i, fenwick[k])) fenwick[k] = i;\n            };\n       \
    \     for (Size l = 0, r; l < n; l = r) {\n                r = l + 1;\n      \
    \          if (strict_y) while (r < n && p[l].y == p[r].y) ++r;\n            \
    \    for (Size i = l; i < r; ++i) query(i);\n                for (Size i = l;\
    \ i < r; ++i) update(i);\n            }\n        }\n        // Undo the swap,\
    \ then rotate (x,y) -> (-y,x).\n        for (auto& a : p) a.x = -a.x;\n    }\n\
    \    return edges;\n}\n\ninline ManhattanMSTResult manhattan_mst(std::span<const\
    \ ManhattanPoint> points) {\n    auto edges = manhattan_mst_candidates(points);\n\
    \    std::sort(edges.begin(), edges.end(), [](ManhattanEdge a, ManhattanEdge b)\
    \ {\n        return a.weight < b.weight;\n    });\n    std::vector<std::size_t>\
    \ parent(points.size()), size(points.size(), 1);\n    std::iota(parent.begin(),\
    \ parent.end(), std::size_t{0});\n    const auto find = [&](std::size_t x) {\n\
    \        while (x != parent[x]) x = parent[x] = parent[parent[x]];\n        return\
    \ x;\n    };\n    ManhattanMSTResult result;\n    for (const auto e : edges) {\n\
    \        auto a = find(e.from), b = find(e.to);\n        if (a == b) continue;\n\
    \        if (size[a] < size[b]) std::swap(a, b);\n        parent[b] = a;\n   \
    \     size[a] += size[b];\n        result.weight += e.weight;\n        result.edges.push_back(e);\n\
    \        if (result.edges.size() + 1 == points.size()) break;\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/manhattan_mst.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/manhattan_mst.cpp\"\n#include <limits>\n\
    #line 7 \"tests/manhattan_mst.cpp\"\n#include <random>\n#line 9 \"tests/manhattan_mst.cpp\"\
    \n\nusing namespace eez::daily;\nusing U = __uint128_t;\nusing W = __int128_t;\n\
    \nstatic U dist(ManhattanPoint a, ManhattanPoint b) {\n    const W dx = W(a.x)\
    \ - b.x, dy = W(a.y) - b.y;\n    return U(dx < 0 ? -dx : dx) + U(dy < 0 ? -dy\
    \ : dy);\n}\n\nstatic U prim(const std::vector<ManhattanPoint>& points) {\n  \
    \  const auto n = points.size();\n    if (!n) return 0;\n    U result = 0;\n \
    \   std::vector<U> cost(n, ~U(0));\n    std::vector<bool> used(n);\n    cost[0]\
    \ = 0;\n    for (std::size_t k = 0; k < n; ++k) {\n        std::size_t v = n;\n\
    \        for (std::size_t i = 0; i < n; ++i)\n            if (!used[i] && (v ==\
    \ n || cost[i] < cost[v])) v = i;\n        result += cost[v];\n        used[v]\
    \ = true;\n        for (std::size_t i = 0; i < n; ++i)\n            if (!used[i])\
    \ cost[i] = std::min(cost[i], dist(points[v], points[i]));\n    }\n    return\
    \ result;\n}\n\nstatic void certify(const std::vector<ManhattanPoint>& p, bool\
    \ threshold) {\n    const auto n = p.size();\n    const auto edges = manhattan_mst_candidates(p);\n\
    \    const auto tree = manhattan_mst(p);\n    assert(edges.size() <= 8 * n);\n\
    \    assert(tree.edges.size() == (n ? n - 1 : 0));\n    U cost = 0;\n    std::vector<std::size_t>\
    \ parent(n);\n    std::iota(parent.begin(), parent.end(), std::size_t(0));\n \
    \   const auto find = [&](std::size_t x) { while (parent[x] != x) x = parent[x];\
    \ return x; };\n    for (auto e : tree.edges) {\n        assert(e.from < n &&\
    \ e.to < n && e.weight == dist(p[e.from], p[e.to]));\n        assert(find(e.from)\
    \ != find(e.to));\n        parent[find(e.from)] = find(e.to);\n        cost +=\
    \ e.weight;\n    }\n    assert(cost == tree.weight && cost == prim(p));\n    for\
    \ (auto e : edges)\n        assert(e.from < n && e.to < n && e.from != e.to &&\
    \ e.weight == dist(p[e.from], p[e.to]));\n    if (!threshold) return;\n    std::vector<U>\
    \ bounds{0};\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < i; ++j) bounds.push_back(dist(p[i], p[j]));\n    std::sort(bounds.begin(),\
    \ bounds.end());\n    bounds.erase(std::unique(bounds.begin(), bounds.end()),\
    \ bounds.end());\n    for (U b : bounds) {\n        std::iota(parent.begin(),\
    \ parent.end(), std::size_t(0));\n        for (auto e : edges)\n            if\
    \ (e.weight <= b) parent[find(e.from)] = find(e.to);\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            for (std::size_t j = 0; j < i; ++j)\n      \
    \          if (dist(p[i], p[j]) <= b) assert(find(i) == find(j));\n    }\n}\n\n\
    int main() {\n    std::mt19937_64 rng(448581);\n    constexpr auto L = std::numeric_limits<std::int64_t>::min();\n\
    \    constexpr auto H = std::numeric_limits<std::int64_t>::max();\n    certify({},\
    \ true);\n    certify({{L, L}, {H, H}}, true);\n    certify({{L, L}, {L, H}, {H,\
    \ L}, {H, H}, {0, 0}, {L, L}}, true);\n    for (int t = 0; t < 5500; ++t) {\n\
    \        const int n = rng() % (t < 1600 ? 15 : 61);\n        std::vector<ManhattanPoint>\
    \ p;\n        for (int i = 0; i < n; ++i) {\n            const auto x = std::int64_t(rng()\
    \ % 71) - 35;\n            const auto y = std::int64_t(rng() % 71) - 35;\n   \
    \         switch (t % 6) {\n                case 0: p.push_back({x % 3, y % 3});\
    \ break;\n                case 1: p.push_back({x, x}); break;\n              \
    \  case 2: p.push_back({x, 0}); break;\n                case 3: p.push_back({x,\
    \ -x}); break;\n                case 4: p.push_back({x < 0 ? L - x : H - x, y\
    \ < 0 ? L - y : H - y}); break;\n                default: p.push_back({x, y});\n\
    \            }\n        }\n        certify(p, t < 1600);\n    }\n    std::vector<ManhattanPoint>\
    \ p;\n    for (int i = 0; i < 200000; ++i) p.push_back({i, -i});\n    const auto\
    \ mst = manhattan_mst(p);\n    assert(mst.weight == 399998 && mst.edges.size()\
    \ == 199999);\n}\n"
  code: "#include \"../daily/geometry/ManhattanMST.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n#include\
    \ <random>\n#include <vector>\n\nusing namespace eez::daily;\nusing U = __uint128_t;\n\
    using W = __int128_t;\n\nstatic U dist(ManhattanPoint a, ManhattanPoint b) {\n\
    \    const W dx = W(a.x) - b.x, dy = W(a.y) - b.y;\n    return U(dx < 0 ? -dx\
    \ : dx) + U(dy < 0 ? -dy : dy);\n}\n\nstatic U prim(const std::vector<ManhattanPoint>&\
    \ points) {\n    const auto n = points.size();\n    if (!n) return 0;\n    U result\
    \ = 0;\n    std::vector<U> cost(n, ~U(0));\n    std::vector<bool> used(n);\n \
    \   cost[0] = 0;\n    for (std::size_t k = 0; k < n; ++k) {\n        std::size_t\
    \ v = n;\n        for (std::size_t i = 0; i < n; ++i)\n            if (!used[i]\
    \ && (v == n || cost[i] < cost[v])) v = i;\n        result += cost[v];\n     \
    \   used[v] = true;\n        for (std::size_t i = 0; i < n; ++i)\n           \
    \ if (!used[i]) cost[i] = std::min(cost[i], dist(points[v], points[i]));\n   \
    \ }\n    return result;\n}\n\nstatic void certify(const std::vector<ManhattanPoint>&\
    \ p, bool threshold) {\n    const auto n = p.size();\n    const auto edges = manhattan_mst_candidates(p);\n\
    \    const auto tree = manhattan_mst(p);\n    assert(edges.size() <= 8 * n);\n\
    \    assert(tree.edges.size() == (n ? n - 1 : 0));\n    U cost = 0;\n    std::vector<std::size_t>\
    \ parent(n);\n    std::iota(parent.begin(), parent.end(), std::size_t(0));\n \
    \   const auto find = [&](std::size_t x) { while (parent[x] != x) x = parent[x];\
    \ return x; };\n    for (auto e : tree.edges) {\n        assert(e.from < n &&\
    \ e.to < n && e.weight == dist(p[e.from], p[e.to]));\n        assert(find(e.from)\
    \ != find(e.to));\n        parent[find(e.from)] = find(e.to);\n        cost +=\
    \ e.weight;\n    }\n    assert(cost == tree.weight && cost == prim(p));\n    for\
    \ (auto e : edges)\n        assert(e.from < n && e.to < n && e.from != e.to &&\
    \ e.weight == dist(p[e.from], p[e.to]));\n    if (!threshold) return;\n    std::vector<U>\
    \ bounds{0};\n    for (std::size_t i = 0; i < n; ++i)\n        for (std::size_t\
    \ j = 0; j < i; ++j) bounds.push_back(dist(p[i], p[j]));\n    std::sort(bounds.begin(),\
    \ bounds.end());\n    bounds.erase(std::unique(bounds.begin(), bounds.end()),\
    \ bounds.end());\n    for (U b : bounds) {\n        std::iota(parent.begin(),\
    \ parent.end(), std::size_t(0));\n        for (auto e : edges)\n            if\
    \ (e.weight <= b) parent[find(e.from)] = find(e.to);\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            for (std::size_t j = 0; j < i; ++j)\n      \
    \          if (dist(p[i], p[j]) <= b) assert(find(i) == find(j));\n    }\n}\n\n\
    int main() {\n    std::mt19937_64 rng(448581);\n    constexpr auto L = std::numeric_limits<std::int64_t>::min();\n\
    \    constexpr auto H = std::numeric_limits<std::int64_t>::max();\n    certify({},\
    \ true);\n    certify({{L, L}, {H, H}}, true);\n    certify({{L, L}, {L, H}, {H,\
    \ L}, {H, H}, {0, 0}, {L, L}}, true);\n    for (int t = 0; t < 5500; ++t) {\n\
    \        const int n = rng() % (t < 1600 ? 15 : 61);\n        std::vector<ManhattanPoint>\
    \ p;\n        for (int i = 0; i < n; ++i) {\n            const auto x = std::int64_t(rng()\
    \ % 71) - 35;\n            const auto y = std::int64_t(rng() % 71) - 35;\n   \
    \         switch (t % 6) {\n                case 0: p.push_back({x % 3, y % 3});\
    \ break;\n                case 1: p.push_back({x, x}); break;\n              \
    \  case 2: p.push_back({x, 0}); break;\n                case 3: p.push_back({x,\
    \ -x}); break;\n                case 4: p.push_back({x < 0 ? L - x : H - x, y\
    \ < 0 ? L - y : H - y}); break;\n                default: p.push_back({x, y});\n\
    \            }\n        }\n        certify(p, t < 1600);\n    }\n    std::vector<ManhattanPoint>\
    \ p;\n    for (int i = 0; i < 200000; ++i) p.push_back({i, -i});\n    const auto\
    \ mst = manhattan_mst(p);\n    assert(mst.weight == 399998 && mst.edges.size()\
    \ == 199999);\n}\n"
  dependsOn:
  - daily/geometry/ManhattanMST.hpp
  isVerificationFile: false
  path: tests/manhattan_mst.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/manhattan_mst.cpp
layout: document
redirect_from:
- /library/tests/manhattan_mst.cpp
- /library/tests/manhattan_mst.cpp.html
title: tests/manhattan_mst.cpp
---
