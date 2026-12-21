---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/manhattan_mst.cpp
    title: tests/manhattan_mst.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanMST.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanMST.hpp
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
    \ result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanMST.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanMST.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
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
    \ result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/ManhattanMST.hpp
  requiredBy:
  - tests/manhattan_mst.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-manhattanmst.test.cpp
documentation_of: daily/geometry/ManhattanMST.hpp
layout: document
title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u306E\u6700\u5C0F\u5168\u57DF\
  \u6728"
---

整数座標の点列に対して、マンハッタン距離を辺重みとする完全グラフの最小全域木と、その総重みを求める。 完全グラフの全辺は列挙しない。

## API

`eez::daily` 名前空間にあります。

- `ManhattanPoint{x, y}`：各座標は符号付き64ビット整数。同一座標の点も別頂点です。
- `manhattan_mst_candidates(points)`：元の重みを変えない完全グラフの最小全域木を少なくとも1つ含む $O(N)$ 本の候補辺。全辺やすべての最小全域木の列挙ではない。
  各 `ManhattanEdge` は入力順の0始まり頂点番号 `from, to` と重み `weight` を持ちます。
  辺は無向ですが同じ組が複数回現れることがあります。重みの型は `__uint128_t` です。
- `manhattan_mst(points)`：最小全域木の辺列 `edges` と、その重みの合計 `weight` を返します。
  $N\ge1$ なら選ばれた辺数は $N-1$。同じ重みの解が複数ある場合、特定の頂点番号順の木は保証しない。
  空入力と1点では辺なし、重み0。合計も `__uint128_t`。

両方とも `std::span<const ManhattanPoint>` を受け取る。$N\ge2$ で時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ は定数時間・空間。
符号付き128ビットに拡張してから座標を回転・変形するため、64ビット座標の端点も扱えます。
GCC / Clang の128ビット整数拡張を使いますが、SIMDは不要です。

```cpp
#include "daily/geometry/ManhattanMST.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<ManhattanPoint> points{ {0, 0}, {3, 0}, {3, 2}, {0, 0} };
    const auto tree = manhattan_mst(points);
    assert(tree.weight == 5 && tree.edges.size() == 3);
}
```

## アルゴリズム

点ごとに、境界をどちらか一方にだけ含む8個の八分領域から最寄り点を探します。
4回の回転と座標の交換で、各探索を y と x−y の順位による Fenwick 木の最小値取得に帰着します。
同一座標は先に重み0の辺でつなぎ、各座標の代表だけを掃き出しに使います。

同じ半開領域内の異なる2点間の距離は、原点役の点からそれらへの距離の最大値より真に小さくなります。
そのため、完全グラフでカットを横切る最小辺と同じ重みの候補辺が、任意のカットに存在します。
候補辺に Kruskal 法を適用すれば、元の完全グラフの最小全域木が得られます。

参考：[Zhou・Shenoy・Nicholls, Efficient minimum spanning tree construction without Delaunay triangulation](https://users.ece.northwestern.edu/~haizhou/publications/zhou02ipl.pdf)。
検証：[Manhattan MST](https://judge.yosupo.jp/problem/manhattanmst)。
