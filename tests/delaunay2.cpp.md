---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/geometry/Delaunay2.hpp
    title: "\u30C9\u30ED\u30CD\u30FC\u4E09\u89D2\u5F62\u5206\u5272\u3068\u30E6\u30FC\
      \u30AF\u30EA\u30C3\u30C9\u6700\u5C0F\u5168\u57DF\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ {\n        return Delaunay2().run(points);\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"tests/delaunay2.cpp\"\n#include <cassert>\n#include <random>\nusing\
    \ D=eez::fast::Delaunay2;\nusing P=D::Point;\nusing E=D::Edge;\nusing I=std::int64_t;\n\
    I dist(P p,P q){I x=I(p.x)-q.x,y=I(p.y)-q.y;return x*x+y*y;}\nauto key(E a){return\
    \ std::tuple{a.squared,a.u,a.v};}\nstruct DSU{\n std::vector<int> p;explicit DSU(int\
    \ n):p(n,-1){}\n int root(int a){while(p[a]>=0){if(p[p[a]]>=0)p[a]=p[p[a]];a=p[a];}return\
    \ a;}\n bool join(int a,int b){a=root(a);b=root(b);if(a==b)return false;if(p[a]>p[b])std::swap(a,b);p[a]+=p[b];p[b]=a;return\
    \ true;}\n};\nstd::vector<E> kruskal(std::vector<E> e,int n){\n std::sort(e.begin(),e.end(),[](E\
    \ a,E b){return key(a)<key(b);});\n DSU d(n);std::vector<E> r;\n for(auto x:e)if(d.join(x.u,x.v))r.push_back(x);\n\
    \ return r;\n}\nint nn(const std::vector<P>&p,int i){\n I best=INT64_MAX;int j=-1;\n\
    \ for(int k=0;k<int(p.size());++k)if(k!=i){\n  auto x=dist(p[k],p[i]);if(x<best){best=x;j=k;}\n\
    \ }\n return j;\n}\nvoid check(const D::Result&r,const std::vector<P>& p){\n int\
    \ n=p.size();assert(int(r.representative.size())==n&&int(r.nearest.size())==n);\n\
    \ for(int i=0;i<n;++i){int x=r.representative[i];assert(0<=x&&x<=i&&!dist(p[x],p[i])&&r.representative[x]==x);}\n\
    \ auto validate=[&](const std::vector<E>& v,bool reps){\n  for(size_t i=0;i<v.size();++i){\n\
    \   auto [a,b,w]=v[i];assert(0<=a&&a<b&&b<n&&w==dist(p[a],p[b]));\n   assert(!i||key(v[i-1])<key(v[i]));\n\
    \   if(reps)assert(r.representative[a]==a&&r.representative[b]==b);\n  }\n };\n\
    \ validate(r.edges,true);validate(r.mst,false);\n DSU f(n);assert(int(r.mst.size())==std::max(0,n-1));for(auto\
    \ a:r.mst)assert(f.join(a.u,a.v));\n}\n\nvoid oracle(const std::vector<P>& p)\
    \ {\n    auto r=D::build(p);\n    check(r,p);\n    std::vector<E> e;\n    int\
    \ n=int(p.size());\n    for(int u=0;u<n;++u) {\n        assert(r.nearest[u]==nn(p,u));\n\
    \        int v=0;\n        while(dist(p[v],p[u])) ++v;\n        assert(r.representative[u]==v);\n\
    \        for(int j=u+1;j<n;++j) e.push_back({u,j,dist(p[u],p[j])});\n    }\n \
    \   auto k=kruskal(std::move(e),n);\n    assert(k.size()==r.mst.size());\n   \
    \ for(std::size_t i=0;i<k.size();++i) assert(key(k[i])==key(r.mst[i]));\n}\nint\
    \ main() {\n    oracle({});\n    oracle({{1,1}});\n    oracle({{1,1},{1,1},{1,1}});\n\
    \    constexpr int m=1000000000;\n    oracle({{-m,-m},{m,m},{m,-m},{-m,m},{0,0},{-m,m},{0,m},{0,-m}});\n\
    \    for(int mask=0;mask<(1<<12);++mask) {\n        std::vector<P> p;\n      \
    \  for(int i=0;i<12;++i) if(mask>>i&1) p.push_back({i%4,i/4});\n        oracle(p);\n\
    \    }\n    std::mt19937 rng(5186661);\n    for(int run=0;run<1500;++run) {\n\
    \        std::vector<P> p;\n        for(int i=0,n=int(rng()%45);i<n;++i) {\n \
    \           int x=int(rng()%31)-15,y=int(rng()%31)-15;\n            if(run%3==0)\
    \ y=x;\n            if(run%3==1) { x*=m/15; y*=m/15; }\n            p.push_back({x,y});\n\
    \        }\n        std::shuffle(p.begin(),p.end(),rng);\n        oracle(p);\n\
    \    }\n    bool threw=false;\n    try { D::build({{m+1,0}}); } catch(const std::out_of_range&)\
    \ { threw=true; }\n    assert(threw);\n}\n"
  code: "#include \"../fast/geometry/Delaunay2.hpp\"\n#include <cassert>\n#include\
    \ <random>\nusing D=eez::fast::Delaunay2;\nusing P=D::Point;\nusing E=D::Edge;\n\
    using I=std::int64_t;\nI dist(P p,P q){I x=I(p.x)-q.x,y=I(p.y)-q.y;return x*x+y*y;}\n\
    auto key(E a){return std::tuple{a.squared,a.u,a.v};}\nstruct DSU{\n std::vector<int>\
    \ p;explicit DSU(int n):p(n,-1){}\n int root(int a){while(p[a]>=0){if(p[p[a]]>=0)p[a]=p[p[a]];a=p[a];}return\
    \ a;}\n bool join(int a,int b){a=root(a);b=root(b);if(a==b)return false;if(p[a]>p[b])std::swap(a,b);p[a]+=p[b];p[b]=a;return\
    \ true;}\n};\nstd::vector<E> kruskal(std::vector<E> e,int n){\n std::sort(e.begin(),e.end(),[](E\
    \ a,E b){return key(a)<key(b);});\n DSU d(n);std::vector<E> r;\n for(auto x:e)if(d.join(x.u,x.v))r.push_back(x);\n\
    \ return r;\n}\nint nn(const std::vector<P>&p,int i){\n I best=INT64_MAX;int j=-1;\n\
    \ for(int k=0;k<int(p.size());++k)if(k!=i){\n  auto x=dist(p[k],p[i]);if(x<best){best=x;j=k;}\n\
    \ }\n return j;\n}\nvoid check(const D::Result&r,const std::vector<P>& p){\n int\
    \ n=p.size();assert(int(r.representative.size())==n&&int(r.nearest.size())==n);\n\
    \ for(int i=0;i<n;++i){int x=r.representative[i];assert(0<=x&&x<=i&&!dist(p[x],p[i])&&r.representative[x]==x);}\n\
    \ auto validate=[&](const std::vector<E>& v,bool reps){\n  for(size_t i=0;i<v.size();++i){\n\
    \   auto [a,b,w]=v[i];assert(0<=a&&a<b&&b<n&&w==dist(p[a],p[b]));\n   assert(!i||key(v[i-1])<key(v[i]));\n\
    \   if(reps)assert(r.representative[a]==a&&r.representative[b]==b);\n  }\n };\n\
    \ validate(r.edges,true);validate(r.mst,false);\n DSU f(n);assert(int(r.mst.size())==std::max(0,n-1));for(auto\
    \ a:r.mst)assert(f.join(a.u,a.v));\n}\n\nvoid oracle(const std::vector<P>& p)\
    \ {\n    auto r=D::build(p);\n    check(r,p);\n    std::vector<E> e;\n    int\
    \ n=int(p.size());\n    for(int u=0;u<n;++u) {\n        assert(r.nearest[u]==nn(p,u));\n\
    \        int v=0;\n        while(dist(p[v],p[u])) ++v;\n        assert(r.representative[u]==v);\n\
    \        for(int j=u+1;j<n;++j) e.push_back({u,j,dist(p[u],p[j])});\n    }\n \
    \   auto k=kruskal(std::move(e),n);\n    assert(k.size()==r.mst.size());\n   \
    \ for(std::size_t i=0;i<k.size();++i) assert(key(k[i])==key(r.mst[i]));\n}\nint\
    \ main() {\n    oracle({});\n    oracle({{1,1}});\n    oracle({{1,1},{1,1},{1,1}});\n\
    \    constexpr int m=1000000000;\n    oracle({{-m,-m},{m,m},{m,-m},{-m,m},{0,0},{-m,m},{0,m},{0,-m}});\n\
    \    for(int mask=0;mask<(1<<12);++mask) {\n        std::vector<P> p;\n      \
    \  for(int i=0;i<12;++i) if(mask>>i&1) p.push_back({i%4,i/4});\n        oracle(p);\n\
    \    }\n    std::mt19937 rng(5186661);\n    for(int run=0;run<1500;++run) {\n\
    \        std::vector<P> p;\n        for(int i=0,n=int(rng()%45);i<n;++i) {\n \
    \           int x=int(rng()%31)-15,y=int(rng()%31)-15;\n            if(run%3==0)\
    \ y=x;\n            if(run%3==1) { x*=m/15; y*=m/15; }\n            p.push_back({x,y});\n\
    \        }\n        std::shuffle(p.begin(),p.end(),rng);\n        oracle(p);\n\
    \    }\n    bool threw=false;\n    try { D::build({{m+1,0}}); } catch(const std::out_of_range&)\
    \ { threw=true; }\n    assert(threw);\n}\n"
  dependsOn:
  - fast/geometry/Delaunay2.hpp
  isVerificationFile: false
  path: tests/delaunay2.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/delaunay2.cpp
layout: document
redirect_from:
- /library/tests/delaunay2.cpp
- /library/tests/delaunay2.cpp.html
title: tests/delaunay2.cpp
---
