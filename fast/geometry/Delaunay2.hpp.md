---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/euclidean_color_separation.cpp
    title: benchmarks/euclidean_color_separation.cpp
  - icon: ':warning:'
    path: fast/geometry/EuclideanColorSeparation.hpp
    title: "\u8272\u304C\u7570\u306A\u308B\u70B9\u306E\u6700\u8FD1\u5BFE\u3068\u3001\
      \u6307\u5B9A\u96C6\u5408\u3092\u307E\u305F\u3050\u6700\u8FD1\u5BFE"
  - icon: ':warning:'
    path: tests/delaunay2.cpp
    title: tests/delaunay2.cpp
  - icon: ':warning:'
    path: tests/euclidean_color_separation.cpp
    title: tests/euclidean_color_separation.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-euclidean-mst.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-euclidean-mst.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/Delaunay2.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/Delaunay2.hpp
  bundledCode: "#line 2 \"fast/geometry/Delaunay2.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/Delaunay2.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n// Exact Euclidean proximity graph\
    \ of integer planar points in [-10^9,10^9]^2.\nclass Delaunay2 {\npublic:\n  \
    \  struct Point { int x, y; };\n    struct Edge { int u, v; std::int64_t squared;\
    \ };\n    struct Result {\n        std::vector<int> representative, nearest;\n\
    \        // One triangulation of distinct sites, then the canonical MST of all\
    \ IDs.\n        std::vector<Edge> edges, mst;\n    };\n\nprivate:\n    using I\
    \ = std::int64_t;\n    using Wide = __int128_t;\n    struct Vector { I x,y; };\n\
    \    static Vector diff(Point a, Point b) { return {I(a.x)-b.x,I(a.y)-b.y}; }\n\
    \    static I norm(Vector a) { return a.x*a.x + a.y*a.y; }\n    static I cross(Vector\
    \ a, Vector b) { return a.x*b.y - a.y*b.x; }\n    static bool before(const Edge&\
    \ a, const Edge& b) {\n        return std::tie(a.squared,a.u,a.v) < std::tie(b.squared,b.u,b.v);\n\
    \    }\n    struct Arc { int to, prev, next; };\n    std::vector<Point> point;\n\
    \    std::vector<int> head, released, hull;\n    std::vector<Arc> ring;\n\n  \
    \  I turn(int a, int b, int c) const {\n        return cross(diff(point[b],point[a]),diff(point[c],point[a]));\n\
    \    }\n    // a,b,c are CCW. Each cross product is twice the area of a triangle\n\
    \    // inside a square of side 2e9, hence <= 4e18 in absolute value.\n    bool\
    \ inside(int a, int b, int c, int d) const {\n        Vector u = diff(point[a],point[d]),\
    \ v = diff(point[b],point[d]);\n        Vector w = diff(point[c],point[d]);\n\
    \        return Wide(norm(u))*cross(v,w) + Wide(norm(v))*cross(w,u)\n        \
    \     + Wide(norm(w))*cross(u,v) > 0;\n    }\n\n    // Arc e and e^1 are twins;\
    \ prev/next traverse the origin's CCW ring.\n    void insert(int e, int u, int\
    \ v, int after) {\n        if (after < 0) {\n            head[u] = e;\n      \
    \      ring[e] = {v,e,e};\n        } else {\n            int q = ring[after].next;\n\
    \            ring[e] = {v,after,q};\n            ring[after].next = ring[q].prev\
    \ = e;\n        }\n    }\n    int link(int a, int b, int prev_a, int prev_b) {\n\
    \        int e;\n        if (released.empty()) {\n            e = int(ring.size());\n\
    \            ring.resize(e+2);\n        } else {\n            e = released.back();\n\
    \            released.pop_back();\n        }\n        insert(e,a,b,prev_a);\n\
    \        insert(e^1,b,a,prev_b);\n        return e;\n    }\n    void unlink(int\
    \ e) {\n        for (int t : {e,e^1}) {\n            int u = ring[t^1].to;\n \
    \           int l = ring[t].prev, r = ring[t].next;\n            head[u] = r ==\
    \ t ? -1 : r;\n            ring[l].next = r;\n            ring[r].prev = l;\n\
    \        }\n        ring[e].to = ring[e^1].to = -1;\n        released.push_back(e\
    \ & ~1);\n    }\n\n    // Before inserting the common lower tangent, all neighbors\
    \ are in\n    // the upper closed half-plane. Find the most CCW ray of that fan.\n\
    \    int last(int v) const {\n        int first = head[v], best = first;\n   \
    \     if (first >= 0) for (int e = ring[first].next; e != first; e = ring[e].next)\n\
    \            if (turn(v,ring[best].to,ring[e].to) > 0) best = e;\n        return\
    \ best;\n    }\n    void triangulate(int lo, int hi) {\n        if (hi-lo <= 1)\
    \ return;\n        int mid = lo+(hi-lo)/2;\n        triangulate(lo,mid);\n   \
    \     triangulate(mid,hi);\n        // Keep collinear sites. The lower chain has\
    \ just one crossing edge.\n        hull.clear();\n        for (int i = lo; i <\
    \ hi; ++i) {\n            while (hull.size() >= 2 && turn(hull[hull.size()-2],hull.back(),i)\
    \ < 0)\n                hull.pop_back();\n            hull.push_back(i);\n   \
    \     }\n        auto it = std::lower_bound(hull.begin(),hull.end(),mid);\n  \
    \      int a = *(it-1), b = *it;\n        int e = link(a,b,last(a),last(b));\n\
    \        for (;;) {\n            int l = ring[e].next, r = ring[e^1].prev;\n \
    \           while (turn(a,b,ring[l].to) > 0 &&\n                   inside(a,b,ring[l].to,ring[ring[l].next].to))\
    \ {\n                int next = ring[l].next;\n                unlink(l);\n  \
    \              l = next;\n            }\n            while (turn(a,b,ring[r].to)\
    \ > 0 &&\n                   inside(a,b,ring[r].to,ring[ring[r].prev].to)) {\n\
    \                int prev = ring[r].prev;\n                unlink(r);\n      \
    \          r = prev;\n            }\n            int c = ring[l].to, d = ring[r].to;\n\
    \            bool left = turn(a,b,c) > 0, right = turn(a,b,d) > 0;\n         \
    \   if (!left && !right) break;\n            if (right && (!left || inside(a,b,c,d)))\
    \ {\n                // Triangle a,b,d; new upper edge a -> d.\n             \
    \   b = d;\n                e = link(a,b,e,ring[r^1].prev);\n            } else\
    \ {\n                // Triangle a,b,c; choose the left one on cocircular ties.\n\
    \                a = c;\n                e = link(a,b,l^1,ring[e^1].prev);\n \
    \           }\n        }\n    }\n    static std::vector<Edge> spanning(const std::vector<Edge>&\
    \ sorted, int n) {\n        std::vector<int> parent(n,-1);\n        auto find\
    \ = [&](int u) {\n            while (parent[u] >= 0) {\n                if (parent[parent[u]]\
    \ >= 0) parent[u] = parent[parent[u]];\n                u = parent[u];\n     \
    \       }\n            return u;\n        };\n        std::vector<Edge> mst;\n\
    \        for (auto e : sorted) {\n            int a = find(e.u), b = find(e.v);\n\
    \            if (a == b) continue;\n            if (parent[a] > parent[b]) std::swap(a,b);\n\
    \            parent[a] += parent[b];\n            parent[b] = a;\n           \
    \ mst.push_back(e);\n        }\n        return mst;\n    }\n    Result run(const\
    \ std::vector<Point>& p) {\n        if (p.size() > INT_MAX/8) throw std::length_error(\"\
    planar point count\");\n        int n = int(p.size());\n        for (auto [x,y]\
    \ : p)\n            if (x < -1000000000 || x > 1000000000 || y < -1000000000 ||\
    \ y > 1000000000)\n                throw std::out_of_range(\"planar coordinate\"\
    );\n        std::vector<int> order(n), key;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int a,int b) {\n            return\
    \ std::tie(p[a].x,p[a].y,a) < std::tie(p[b].x,p[b].y,b);\n        });\n      \
    \  Result out;\n        out.representative.resize(n);\n        out.nearest.assign(n,-1);\n\
    \        std::vector<Edge> candidate;\n        for (int i : order) {\n       \
    \     if (point.empty() || point.back().x != p[i].x || point.back().y != p[i].y)\
    \ {\n                point.push_back(p[i]);\n                key.push_back(i);\n\
    \            } else {\n                int first = key.back();\n             \
    \   if (out.nearest[first] < 0) out.nearest[first] = i;\n                out.nearest[i]\
    \ = first;\n                candidate.push_back({first,i,0});\n            }\n\
    \            out.representative[i] = key.back();\n        }\n        head.assign(key.size(),-1);\n\
    \        triangulate(0,int(key.size()));\n        auto update = [&](int i, int\
    \ j, I distance) {\n            int old = out.nearest[i];\n            if (old\
    \ < 0 || std::pair{distance,j} < std::pair{norm(diff(p[i],p[old])),old})\n   \
    \             out.nearest[i] = j;\n        };\n        for (int i = 0; i < int(ring.size());\
    \ i += 2) if (ring[i].to >= 0) {\n            int u = key[ring[i].to], v = key[ring[i+1].to];\n\
    \            if (u > v) std::swap(u,v);\n            I d = norm(diff(p[u],p[v]));\n\
    \            candidate.push_back({u,v,d});\n            update(u,v,d);\n     \
    \       update(v,u,d);\n        }\n        std::sort(candidate.begin(),candidate.end(),before);\n\
    \        out.mst = spanning(candidate,n);\n        for (auto e : candidate) if\
    \ (e.squared) out.edges.push_back(e);\n        return out;\n    }\n\n    Delaunay2()\
    \ = default;\npublic:\n    static Result build(const std::vector<Point>& points)\
    \ {\n        return Delaunay2().run(points);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/Delaunay2.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/Delaunay2.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <numeric>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n// Exact Euclidean proximity graph of integer\
    \ planar points in [-10^9,10^9]^2.\nclass Delaunay2 {\npublic:\n    struct Point\
    \ { int x, y; };\n    struct Edge { int u, v; std::int64_t squared; };\n    struct\
    \ Result {\n        std::vector<int> representative, nearest;\n        // One\
    \ triangulation of distinct sites, then the canonical MST of all IDs.\n      \
    \  std::vector<Edge> edges, mst;\n    };\n\nprivate:\n    using I = std::int64_t;\n\
    \    using Wide = __int128_t;\n    struct Vector { I x,y; };\n    static Vector\
    \ diff(Point a, Point b) { return {I(a.x)-b.x,I(a.y)-b.y}; }\n    static I norm(Vector\
    \ a) { return a.x*a.x + a.y*a.y; }\n    static I cross(Vector a, Vector b) { return\
    \ a.x*b.y - a.y*b.x; }\n    static bool before(const Edge& a, const Edge& b) {\n\
    \        return std::tie(a.squared,a.u,a.v) < std::tie(b.squared,b.u,b.v);\n \
    \   }\n    struct Arc { int to, prev, next; };\n    std::vector<Point> point;\n\
    \    std::vector<int> head, released, hull;\n    std::vector<Arc> ring;\n\n  \
    \  I turn(int a, int b, int c) const {\n        return cross(diff(point[b],point[a]),diff(point[c],point[a]));\n\
    \    }\n    // a,b,c are CCW. Each cross product is twice the area of a triangle\n\
    \    // inside a square of side 2e9, hence <= 4e18 in absolute value.\n    bool\
    \ inside(int a, int b, int c, int d) const {\n        Vector u = diff(point[a],point[d]),\
    \ v = diff(point[b],point[d]);\n        Vector w = diff(point[c],point[d]);\n\
    \        return Wide(norm(u))*cross(v,w) + Wide(norm(v))*cross(w,u)\n        \
    \     + Wide(norm(w))*cross(u,v) > 0;\n    }\n\n    // Arc e and e^1 are twins;\
    \ prev/next traverse the origin's CCW ring.\n    void insert(int e, int u, int\
    \ v, int after) {\n        if (after < 0) {\n            head[u] = e;\n      \
    \      ring[e] = {v,e,e};\n        } else {\n            int q = ring[after].next;\n\
    \            ring[e] = {v,after,q};\n            ring[after].next = ring[q].prev\
    \ = e;\n        }\n    }\n    int link(int a, int b, int prev_a, int prev_b) {\n\
    \        int e;\n        if (released.empty()) {\n            e = int(ring.size());\n\
    \            ring.resize(e+2);\n        } else {\n            e = released.back();\n\
    \            released.pop_back();\n        }\n        insert(e,a,b,prev_a);\n\
    \        insert(e^1,b,a,prev_b);\n        return e;\n    }\n    void unlink(int\
    \ e) {\n        for (int t : {e,e^1}) {\n            int u = ring[t^1].to;\n \
    \           int l = ring[t].prev, r = ring[t].next;\n            head[u] = r ==\
    \ t ? -1 : r;\n            ring[l].next = r;\n            ring[r].prev = l;\n\
    \        }\n        ring[e].to = ring[e^1].to = -1;\n        released.push_back(e\
    \ & ~1);\n    }\n\n    // Before inserting the common lower tangent, all neighbors\
    \ are in\n    // the upper closed half-plane. Find the most CCW ray of that fan.\n\
    \    int last(int v) const {\n        int first = head[v], best = first;\n   \
    \     if (first >= 0) for (int e = ring[first].next; e != first; e = ring[e].next)\n\
    \            if (turn(v,ring[best].to,ring[e].to) > 0) best = e;\n        return\
    \ best;\n    }\n    void triangulate(int lo, int hi) {\n        if (hi-lo <= 1)\
    \ return;\n        int mid = lo+(hi-lo)/2;\n        triangulate(lo,mid);\n   \
    \     triangulate(mid,hi);\n        // Keep collinear sites. The lower chain has\
    \ just one crossing edge.\n        hull.clear();\n        for (int i = lo; i <\
    \ hi; ++i) {\n            while (hull.size() >= 2 && turn(hull[hull.size()-2],hull.back(),i)\
    \ < 0)\n                hull.pop_back();\n            hull.push_back(i);\n   \
    \     }\n        auto it = std::lower_bound(hull.begin(),hull.end(),mid);\n  \
    \      int a = *(it-1), b = *it;\n        int e = link(a,b,last(a),last(b));\n\
    \        for (;;) {\n            int l = ring[e].next, r = ring[e^1].prev;\n \
    \           while (turn(a,b,ring[l].to) > 0 &&\n                   inside(a,b,ring[l].to,ring[ring[l].next].to))\
    \ {\n                int next = ring[l].next;\n                unlink(l);\n  \
    \              l = next;\n            }\n            while (turn(a,b,ring[r].to)\
    \ > 0 &&\n                   inside(a,b,ring[r].to,ring[ring[r].prev].to)) {\n\
    \                int prev = ring[r].prev;\n                unlink(r);\n      \
    \          r = prev;\n            }\n            int c = ring[l].to, d = ring[r].to;\n\
    \            bool left = turn(a,b,c) > 0, right = turn(a,b,d) > 0;\n         \
    \   if (!left && !right) break;\n            if (right && (!left || inside(a,b,c,d)))\
    \ {\n                // Triangle a,b,d; new upper edge a -> d.\n             \
    \   b = d;\n                e = link(a,b,e,ring[r^1].prev);\n            } else\
    \ {\n                // Triangle a,b,c; choose the left one on cocircular ties.\n\
    \                a = c;\n                e = link(a,b,l^1,ring[e^1].prev);\n \
    \           }\n        }\n    }\n    static std::vector<Edge> spanning(const std::vector<Edge>&\
    \ sorted, int n) {\n        std::vector<int> parent(n,-1);\n        auto find\
    \ = [&](int u) {\n            while (parent[u] >= 0) {\n                if (parent[parent[u]]\
    \ >= 0) parent[u] = parent[parent[u]];\n                u = parent[u];\n     \
    \       }\n            return u;\n        };\n        std::vector<Edge> mst;\n\
    \        for (auto e : sorted) {\n            int a = find(e.u), b = find(e.v);\n\
    \            if (a == b) continue;\n            if (parent[a] > parent[b]) std::swap(a,b);\n\
    \            parent[a] += parent[b];\n            parent[b] = a;\n           \
    \ mst.push_back(e);\n        }\n        return mst;\n    }\n    Result run(const\
    \ std::vector<Point>& p) {\n        if (p.size() > INT_MAX/8) throw std::length_error(\"\
    planar point count\");\n        int n = int(p.size());\n        for (auto [x,y]\
    \ : p)\n            if (x < -1000000000 || x > 1000000000 || y < -1000000000 ||\
    \ y > 1000000000)\n                throw std::out_of_range(\"planar coordinate\"\
    );\n        std::vector<int> order(n), key;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int a,int b) {\n            return\
    \ std::tie(p[a].x,p[a].y,a) < std::tie(p[b].x,p[b].y,b);\n        });\n      \
    \  Result out;\n        out.representative.resize(n);\n        out.nearest.assign(n,-1);\n\
    \        std::vector<Edge> candidate;\n        for (int i : order) {\n       \
    \     if (point.empty() || point.back().x != p[i].x || point.back().y != p[i].y)\
    \ {\n                point.push_back(p[i]);\n                key.push_back(i);\n\
    \            } else {\n                int first = key.back();\n             \
    \   if (out.nearest[first] < 0) out.nearest[first] = i;\n                out.nearest[i]\
    \ = first;\n                candidate.push_back({first,i,0});\n            }\n\
    \            out.representative[i] = key.back();\n        }\n        head.assign(key.size(),-1);\n\
    \        triangulate(0,int(key.size()));\n        auto update = [&](int i, int\
    \ j, I distance) {\n            int old = out.nearest[i];\n            if (old\
    \ < 0 || std::pair{distance,j} < std::pair{norm(diff(p[i],p[old])),old})\n   \
    \             out.nearest[i] = j;\n        };\n        for (int i = 0; i < int(ring.size());\
    \ i += 2) if (ring[i].to >= 0) {\n            int u = key[ring[i].to], v = key[ring[i+1].to];\n\
    \            if (u > v) std::swap(u,v);\n            I d = norm(diff(p[u],p[v]));\n\
    \            candidate.push_back({u,v,d});\n            update(u,v,d);\n     \
    \       update(v,u,d);\n        }\n        std::sort(candidate.begin(),candidate.end(),before);\n\
    \        out.mst = spanning(candidate,n);\n        for (auto e : candidate) if\
    \ (e.squared) out.edges.push_back(e);\n        return out;\n    }\n\n    Delaunay2()\
    \ = default;\npublic:\n    static Result build(const std::vector<Point>& points)\
    \ {\n        return Delaunay2().run(points);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/Delaunay2.hpp
  requiredBy:
  - tests/delaunay2.cpp
  - tests/euclidean_color_separation.cpp
  - fast/geometry/EuclideanColorSeparation.hpp
  - benchmarks/euclidean_color_separation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-euclidean-mst.test.cpp
documentation_of: fast/geometry/Delaunay2.hpp
layout: document
title: "\u30C9\u30ED\u30CD\u30FC\u4E09\u89D2\u5F62\u5206\u5272\u3068\u30E6\u30FC\u30AF\
  \u30EA\u30C3\u30C9\u6700\u5C0F\u5168\u57DF\u6728"
---

整数座標の静的点集合から、ドロネー三角形分割の辺・各点の最近点・ユークリッド最小全域木をまとめて求める。平方根も浮動小数点も使わない。

## API

- `eez::fast::Delaunay2::build(const std::vector<Point>& points)` が `Result` を返す。 `Point{x,y}` の座標は整数で、両軸とも絶対値が $10^9$ 以下。点数は `INT_MAX/8` 以下。違反はそれぞれ `std::out_of_range` と `std::length_error`。
- `representative[i]` は点 `i` と同じ座標を持つ最小 ID。ID は入力順の 0 始まり。
- `nearest[i]` は点 `i` 自身を除く最近点。距離が同じなら最小 ID。不在なら −1。同座標の別 ID は距離 0 の候補。
- `edges` は代表点上のドロネー三角形分割の 1 つ。全点が一直線なら、順に隣接点を結ぶ辺を返す。共円時に可能な対角線をすべて返すわけではない。
- `mst` は元の全 ID を頂点とする完全グラフの Kruskal 結果と同一。両辺列の要素は `Edge{u,v,squared}`、`u<v`、二乗距離は符号付き 64 ビット、順序は `(squared,u,v)` の昇順。空入力・1 点なら両辺列は空。
- 時間 $O(n\log n)$、追加領域と返り値は $O(n)$。

```cpp
#include "fast/geometry/Delaunay2.hpp"
#include <cassert>

int main() {
    using D = eez::fast::Delaunay2;
    auto r = D::build({ {0,0}, {2,0}, {0,0}, {0,2} });
    assert(r.representative[2] == 0);
    assert(r.nearest[0] == 2 && r.nearest[1] == 0);
    assert(r.edges.size() == 3 && r.mst.size() == 3);
    assert(r.mst.front().squared == 0);
}
```

## 原理

座標を `(x,y)` で整列するのは、十分小さい正の ε で座標軸を微小回転し、新座標を `(x+εy,y−εx)`（共通の正規化係数を省略）とした x 順に等しい。向きと共円判定は不変。重複をまとめてから左右に分割し、子の三角形分割を作る。

下側凸包は共線点を残すので、左右を渡る唯一の辺が結合の最初の接線となる。点を中心とする半辺の反時計回り環を保ち、接線の上側にある端の候補を左右の扇から順に見る。隣の点が候補三角形の外接円の**内部**にあれば、その片側の候補辺は残せないため消去する。両候補が有効なら反対側の点が内部に入らない方を採用し、新しい左右の境界辺で上へ進む。共円は内部とせず、選択同値なら左候補を採る。これで下から順に空円を持つ面を追加し、上側接線に達する。左右の辺の走査・削除と張った境界辺の数は結合サイズに線形。分割木の各深さで合計 $O(n)$、平面グラフの辺数は線形で、削除した半辺スロットは再利用する。結合の背景は [Guibas・Stolfi, ACM TOG 1985, §9](https://doi.org/10.1145/282918.282923)。

正方形内の任意の三角形の有向面積の 2 倍は、各頂点座標について多重アフィンなので、絶対値の最大は頂点を正方形の角に置いたときに達し $4\cdot10^{18}$ 以下。距離の二乗は $8\cdot10^{18}$ 以下。内円判定は判定点を原点とした各二乗距離と外積の積 3 項の和で、絶対値は $9.6\cdot10^{37}$ 以下。途中値も含め符号付き 128 ビットに収まる。

代表点間の辺の直径円盤（境界を含む）に第三の座標があれば、第三点から両端への距離は元の辺より真に短い。従ってその辺を完全グラフの Kruskal が採ることはなく、片端にとって同距離最小の最近点辺でもない。残る候補は第三点を含まない閉直径円盤を持ち、ボロノイ図で両端のセルが辺を共有するため、共円があってもどのドロネー三角形分割にも含まれる。代表間では同じ距離の元 ID の組のうち代表同士が最初。距離 0 では各グループの最小 ID からの星を先に採れば、同座標グループ内の Kruskal は確定する。よって辺を絞っても完全グラフのタイブレークまで一致する。

## 検証・計測

独立検証のうち 1,900 例で平面性や空円などを調べ、4×4 格子の 65,536 部分集合・ランダム 25,000 例では完全グラフ Kruskal とも照合。Library Checker の Euclidean MST は 29 ケースをローカルで照合した（検証対象は MST のみ。サイトへの提出ではない）。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 回の中央値。ランダム 1,500 点では 1.26 ms、全最近点走査＋完全グラフ Kruskal は 120 ms。ランダム 20 万点は 0.279 s、ピーク約 61 MiB（最近点は 100 点を照合、MST は形と辺長を検査し大規模最適性の全照合はしていない）。一方、4 点を 15,000 回なら 11.9 ms 対 3.80 ms、500×400 格子の専用手法なら 145 ms 対 14.5 ms、同座標 3 点ずつの直線も 29.7 ms 対 11.4 ms で専用手法が速い。構造が既知の場合やごく小規模では専用手法が有利。
