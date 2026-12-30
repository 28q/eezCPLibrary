---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/geometry/PolygonWeights.hpp
    title: "\u591A\u89D2\u5F62\u5185\u30FB\u5883\u754C\u30FB\u5916\u306E\u70B9\u306E\
      \u91CD\u307F\u548C\uFF08\u767B\u9332\u9802\u70B9\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/count_points_in_triangle
    links:
    - https://judge.yosupo.jp/problem/count_points_in_triangle
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/count_points_in_triangle\"\
    \n#line 2 \"fast/geometry/PolygonWeights.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/PolygonWeights.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <climits>\n#include <cstddef>\n\
    #include <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Queries use registered vertex IDs. Samples and vertices\
    \ are independent\n// multisets; equal sample coordinates do not merge their input\
    \ weights.\nclass PolygonWeights {\npublic:\n    using Wide = __int128_t;\n  \
    \  struct Point { std::int64_t x, y; };\n    struct Sample { Point p; std::int64_t\
    \ weight; };\n    struct Result { Wide inside, boundary, outside; };\n\nprivate:\n\
    \    struct Arc { Wide left = 0, open = 0; };\n    std::vector<Point> v_;\n  \
    \  std::vector<Wide> at_;\n    std::vector<Arc> edge_;\n    Wide total_ = 0;\n\
    \n    static bool less(Point a, Point b) {\n        return a.y != b.y ? a.y <\
    \ b.y : a.x < b.x;\n    }\n    static bool same(Point a, Point b) { return a.x\
    \ == b.x && a.y == b.y; }\n    static __uint128_t mag(Wide x) { return x < 0 ?\
    \ -x : x; }\n    static int turn(Point a, Point b, Point c) {\n        Wide x\
    \ = Wide(b.x)-a.x, y = Wide(b.y)-a.y;\n        Wide u = Wide(c.x)-a.x, v = Wide(c.y)-a.y;\n\
    \        auto p = mag(x)*mag(v), q = mag(y)*mag(u);\n        bool negp = p &&\
    \ ((x < 0) != (v < 0));\n        bool negq = q && ((y < 0) != (u < 0));\n    \
    \    if (negp != negq) return negp ? -1 : 1;\n        int d = int(p > q)-int(p\
    \ < q);\n        return negp ? -d : d;\n    }\n    static std::size_t index(int\
    \ i, int j) {\n        if (i < j) std::swap(i,j);\n        return std::size_t(std::uint64_t(i)*(i-1)/2+j);\n\
    \    }\n    void check(int i) const {\n        if (i < 0 || i >= int(v_.size()))\
    \ throw std::out_of_range(\"polygon vertex\");\n    }\n\n    // Height is y +\
    \ infinitesimal*x, preserving orientation. Sweep taller\n    // endpoints in height\
    \ order; all rays lie in the same open half-plane.\n    void build(const std::vector<Sample>&\
    \ samples) {\n        const int n = int(v_.size()), m = int(samples.size());\n\
    \        auto pt = [&](int i) { return i < n ? v_[i] : samples[i-n].p; };\n  \
    \      std::vector<int> order(n+m), rank(n+m), rays;\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j) {\n            if\
    \ (same(pt(i),pt(j))) return i < j; // queries before insertions\n           \
    \ return less(pt(i),pt(j));\n        });\n        std::vector<Wide> tree;\n  \
    \      for (int a = 0; a < n; ++a) {\n            rays.clear();\n            for\
    \ (int i : order) {\n                if (less(v_[a],pt(i))) rays.push_back(i);\n\
    \                if (i >= n && same(v_[a],pt(i))) at_[a] += samples[i-n].weight;\n\
    \            }\n            auto before = [&](int i,int j) { return turn(v_[a],pt(i),pt(j))\
    \ > 0; };\n            std::sort(rays.begin(),rays.end(),before);\n          \
    \  int classes = 0, prev = -1;\n            for (int i : rays) {\n           \
    \     if (prev == -1 || before(prev,i)) ++classes;\n                rank[i] =\
    \ classes;\n                prev = i;\n            }\n            tree.assign(classes+1,0);\n\
    \            auto prefix = [&](int k) {\n                Wide s = 0;\n       \
    \         for (; k; k &= k-1) s += tree[k];\n                return s;\n     \
    \       };\n            Wide sum = 0;\n            for (int i : order) if (less(v_[a],pt(i)))\
    \ {\n                int k = rank[i];\n                if (i < n) {\n        \
    \            Wide through = prefix(k);\n                    edge_[index(a,i)]\
    \ = {sum-through,through-prefix(k-1)};\n                } else {\n           \
    \         Wide w = samples[i-n].weight;\n                    for (; k <= classes;\
    \ k += k & -k) tree[k] += w;\n                    sum += w;\n                }\n\
    \            }\n        }\n    }\n\n    template<class IDs>\n    Result simple(const\
    \ IDs& id, int orientation) const {\n        const int n = int(id.size());\n \
    \       Wide winding = 0, boundary = 0, perturb = 0;\n        for (int i = 0;\
    \ i < n; ++i) {\n            const int u = id[i ? i-1 : n-1], a = id[i], b = id[i+1\
    \ == n ? 0 : i+1];\n            const auto& arc = edge_[index(a,b)];\n       \
    \     const bool up = less(v_[a],v_[b]), incoming = less(v_[u],v_[a]);\n     \
    \       winding += up ? arc.left : -arc.left;\n            boundary += at_[a]+arc.open;\n\
    \            // Our half-open ray test equals winding after shifting the\n   \
    \         // sample infinitesimally to the right at fixed sheared height.\n  \
    \          bool into = up != (orientation > 0);\n            if (into) perturb\
    \ += arc.open;\n            if (incoming == up ? into : turn(v_[u],v_[a],v_[b])\
    \ == -orientation)\n                perturb += at_[a];\n        }\n        Wide\
    \ inside = orientation*winding-perturb;\n        return {inside,boundary,total_-inside-boundary};\n\
    \    }\n\npublic:\n    PolygonWeights(const std::vector<Point>& vertices, const\
    \ std::vector<Sample>& samples,\n                   std::size_t pair_budget =\
    \ 8'000'000) {\n        if (vertices.size() > INT_MAX/4 || samples.size() > INT_MAX/4)\n\
    \            throw std::length_error(\"polygon size\");\n        std::uint64_t\
    \ n = vertices.size(), pairs = n ? n*(n-1)/2 : 0;\n        if (pairs > pair_budget)\
    \ throw std::length_error(\"polygon pair budget\");\n        v_ = vertices;\n\
    \        at_.resize(n);\n        edge_.resize(pairs);\n        for (const auto&\
    \ s : samples) total_ += s.weight;\n        if (n) build(samples);\n    }\n\n\
    \    Result triangle(int a,int b,int c) const {\n        check(a); check(b); check(c);\n\
    \        std::array<int,3> id{a,b,c};\n        int t = turn(v_[a],v_[b],v_[c]);\n\
    \        if (t) return simple(id,t);\n        auto lt = [&](int i,int j) { return\
    \ less(v_[i],v_[j]); };\n        int i = *std::min_element(id.begin(),id.end(),lt);\n\
    \        int j = *std::max_element(id.begin(),id.end(),lt);\n        Wide s =\
    \ at_[i];\n        if (!same(v_[i],v_[j])) s += at_[j]+edge_[index(i,j)].open;\n\
    \        return {0,s,total_-s};\n    }\n\n    // Precondition: simple, nondegenerate\
    \ polygon. The first vertex is\n    // not repeated at the end. We do not test\
    \ simplicity.\n    Result polygon(const std::vector<int>& id) const {\n      \
    \  if (id.size() < 3) throw std::invalid_argument(\"short polygon\");\n      \
    \  if (id.size() > INT_MAX/4) throw std::length_error(\"polygon length\");\n \
    \       int n = int(id.size()), p = 0;\n        for (int i : id) check(i);\n \
    \       for (int i = 0; i < n; ++i) {\n            if (same(v_[id[i]],v_[id[(i+1)%n]]))\n\
    \                throw std::invalid_argument(\"zero edge\");\n            if (less(v_[id[i]],v_[id[p]]))\
    \ p = i;\n        }\n        int t = turn(v_[id[(p+n-1)%n]],v_[id[p]],v_[id[(p+1)%n]]);\n\
    \        if (!t) throw std::invalid_argument(\"degenerate polygon\");\n      \
    \  return simple(id,t);\n    }\n};\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp\"\
    \n#include <iostream>\nint main(){\n using X=eez::fast::PolygonWeights;std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m,q;if(!(std::cin>>n))return 0;\n std::vector<X::Point>a(n);for(auto& p:a)std::cin>>p.x>>p.y;std::cin>>m;std::vector<X::Sample>b(m);\n\
    \ for(auto& x:b){std::cin>>x.p.x>>x.p.y;x.weight=1;}\n X f(a,b);std::cin>>q;for(int\
    \ i,j,k;q--;){std::cin>>i>>j>>k;std::cout<<static_cast<long long>(f.triangle(i,j,k).inside)<<'\\\
    n';}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/count_points_in_triangle\"\
    \n#include \"../../fast/geometry/PolygonWeights.hpp\"\n#include <iostream>\nint\
    \ main(){\n using X=eez::fast::PolygonWeights;std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m,q;if(!(std::cin>>n))return 0;\n std::vector<X::Point>a(n);for(auto& p:a)std::cin>>p.x>>p.y;std::cin>>m;std::vector<X::Sample>b(m);\n\
    \ for(auto& x:b){std::cin>>x.p.x>>x.p.y;x.weight=1;}\n X f(a,b);std::cin>>q;for(int\
    \ i,j,k;q--;){std::cin>>i>>j>>k;std::cout<<static_cast<long long>(f.triangle(i,j,k).inside)<<'\\\
    n';}\n}\n"
  dependsOn:
  - fast/geometry/PolygonWeights.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-count-points-in-triangle.test.cpp
---
