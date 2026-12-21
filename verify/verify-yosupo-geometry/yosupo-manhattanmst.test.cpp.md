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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/manhattanmst
    links:
    - https://judge.yosupo.jp/problem/manhattanmst
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/manhattanmst\"\n#line 2 \"\
    daily/geometry/ManhattanMST.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanMST.hpp.html\n\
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
    \ result;\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n;\n    if (!(std::cin >> n)) return 0;\n    std::vector<eez::daily::ManhattanPoint>\
    \ p(n);\n    for (auto& e : p) std::cin >> e.x >> e.y;\n    const auto mst = eez::daily::manhattan_mst(p);\n\
    \    // This problem's input bounds guarantee that the weight fits in uint64_t.\n\
    \    std::cout << static_cast<std::uint64_t>(mst.weight) << '\\n';\n    for (const\
    \ auto& e : mst.edges) std::cout << e.from << ' ' << e.to << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/manhattanmst\"\n#include\
    \ \"../../daily/geometry/ManhattanMST.hpp\"\n#include <iostream>\n#include <vector>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n;\n    if (!(std::cin >> n)) return 0;\n    std::vector<eez::daily::ManhattanPoint>\
    \ p(n);\n    for (auto& e : p) std::cin >> e.x >> e.y;\n    const auto mst = eez::daily::manhattan_mst(p);\n\
    \    // This problem's input bounds guarantee that the weight fits in uint64_t.\n\
    \    std::cout << static_cast<std::uint64_t>(mst.weight) << '\\n';\n    for (const\
    \ auto& e : mst.edges) std::cout << e.from << ' ' << e.to << '\\n';\n}\n"
  dependsOn:
  - daily/geometry/ManhattanMST.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp
---
