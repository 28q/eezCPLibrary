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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/PolygonWeights.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/PolygonWeights.hpp.html\n\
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
    \  return simple(id,t);\n    }\n};\n} // namespace eez::fast\n#line 2 \"tests/polygon_weights.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\nusing P=eez::fast::PolygonWeights;using\
    \ Point=P::Point;using W=P::Wide;\nW cross(Point a,Point b,Point p){return (W(b.x)-a.x)*(W(p.y)-a.y)-(W(b.y)-a.y)*(W(p.x)-a.x);}\n\
    P::Result slow(const std::vector<Point>& v,const std::vector<P::Sample>& s,const\
    \ std::vector<int>& q){\n P::Result r{};int n=q.size();\n bool deg=n==3&&cross(v[q[0]],v[q[1]],v[q[2]])==0;\n\
    \ for(auto [p,w]:s){\n  int wind=0;bool border=false;\n  for(int i=0;i<n;++i){\n\
    \   Point a=v[q[i]],b=v[q[(i+1)%n]];auto c=cross(a,b,p);\n   if(!c&&std::min(a.x,b.x)<=p.x&&p.x<=std::max(a.x,b.x)&&std::min(a.y,b.y)<=p.y&&p.y<=std::max(a.y,b.y))border=true;\n\
    \   if(a.y<=p.y&&p.y<b.y&&c>0)++wind;\n   if(b.y<=p.y&&p.y<a.y&&c<0)--wind;\n\
    \  }\n  if(border)r.boundary+=w;else if(wind&&!deg)r.inside+=w;else r.outside+=w;\n\
    \ }\n return r;\n}\nvoid equal(P::Result a,P::Result b){assert(a.inside==b.inside&&a.boundary==b.boundary&&a.outside==b.outside);}\n\
    #include <limits>\n\nint main(){\n std::mt19937 rng(55213);\n for(int z=0;z<550;++z){\n\
    \  std::vector<Point> v{{0,0},{4,0},{4,4},{2,2},{0,4},{-2,2}};\n  for(int i=0;i<9;++i)v.push_back({int(rng()%11)-5,z%3?int(rng()%11)-5:0});\n\
    \  std::vector<P::Sample> s;\n  for(int i=0;i<28;++i)s.push_back({{int(rng()%11)-5,int(rng()%11)-5},int(rng()%2001)-1000});\n\
    \  s.push_back({{3,3},7});s.push_back({{3,3},-2});s.push_back({{2,0},-9});\n \
    \ for(auto p:v)if(rng()%3==0)s.push_back({p,17});\n  P index(v,s);\n  std::vector<int>\
    \ ids{0,1,2,3,4,5};\n  for(int i=0;i<10;++i){\n   equal(index.polygon(ids),slow(v,s,ids));\n\
    \   std::reverse(ids.begin(),ids.end());\n   std::rotate(ids.begin(),ids.begin()+rng()%ids.size(),ids.end());\n\
    \  }\n  for(int i=0;i<25;++i){\n   int a=rng()%v.size(),b=rng()%v.size(),c=rng()%v.size();\n\
    \   equal(index.triangle(a,b,c),slow(v,s,{a,b,c}));\n  }\n }\n\n using P=eez::fast::PolygonWeights;using\
    \ I=std::int64_t;using W=P::Wide;\n I a=std::numeric_limits<I>::min(),b=std::numeric_limits<I>::max();\n\
    \ P f({{a,a},{b,a},{b,b},{a,b},{0,0},{a,a}},\n     {{{0,0},b},{{b,b},a},{{0,a},7},{{a,0},-9},{{a,a},2},{{b,0},-6},{{0,0},11}});\n\
    \ for(auto ids:std::vector<std::vector<int>>{{0,1,2,3},{3,2,1,0}}){\n  auto x=f.polygon(ids);assert(x.inside==W(b)+11&&x.boundary==W(a)-6&&x.outside==0);\n\
    \ }\n auto y=f.triangle(0,2,5);\n assert(y.inside==0&&y.boundary==W(b)+11+W(a)+2&&y.outside==-8);\n\
    \n int rejected=0;\n try{(void)f.triangle(2,0,-1);}catch(const std::out_of_range&){++rejected;}\n\
    \ try{(void)f.polygon({0,1,5,0});}catch(const std::invalid_argument&){++rejected;}\n\
    \ try{(void)P({{0,0},{0,1},{1,1}},{},2);}catch(const std::length_error&){++rejected;}\n\
    \ assert(rejected==3);\n}\n"
  code: "#include \"../fast/geometry/PolygonWeights.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <string>\nusing P=eez::fast::PolygonWeights;using Point=P::Point;using\
    \ W=P::Wide;\nW cross(Point a,Point b,Point p){return (W(b.x)-a.x)*(W(p.y)-a.y)-(W(b.y)-a.y)*(W(p.x)-a.x);}\n\
    P::Result slow(const std::vector<Point>& v,const std::vector<P::Sample>& s,const\
    \ std::vector<int>& q){\n P::Result r{};int n=q.size();\n bool deg=n==3&&cross(v[q[0]],v[q[1]],v[q[2]])==0;\n\
    \ for(auto [p,w]:s){\n  int wind=0;bool border=false;\n  for(int i=0;i<n;++i){\n\
    \   Point a=v[q[i]],b=v[q[(i+1)%n]];auto c=cross(a,b,p);\n   if(!c&&std::min(a.x,b.x)<=p.x&&p.x<=std::max(a.x,b.x)&&std::min(a.y,b.y)<=p.y&&p.y<=std::max(a.y,b.y))border=true;\n\
    \   if(a.y<=p.y&&p.y<b.y&&c>0)++wind;\n   if(b.y<=p.y&&p.y<a.y&&c<0)--wind;\n\
    \  }\n  if(border)r.boundary+=w;else if(wind&&!deg)r.inside+=w;else r.outside+=w;\n\
    \ }\n return r;\n}\nvoid equal(P::Result a,P::Result b){assert(a.inside==b.inside&&a.boundary==b.boundary&&a.outside==b.outside);}\n\
    #include <limits>\n\nint main(){\n std::mt19937 rng(55213);\n for(int z=0;z<550;++z){\n\
    \  std::vector<Point> v{{0,0},{4,0},{4,4},{2,2},{0,4},{-2,2}};\n  for(int i=0;i<9;++i)v.push_back({int(rng()%11)-5,z%3?int(rng()%11)-5:0});\n\
    \  std::vector<P::Sample> s;\n  for(int i=0;i<28;++i)s.push_back({{int(rng()%11)-5,int(rng()%11)-5},int(rng()%2001)-1000});\n\
    \  s.push_back({{3,3},7});s.push_back({{3,3},-2});s.push_back({{2,0},-9});\n \
    \ for(auto p:v)if(rng()%3==0)s.push_back({p,17});\n  P index(v,s);\n  std::vector<int>\
    \ ids{0,1,2,3,4,5};\n  for(int i=0;i<10;++i){\n   equal(index.polygon(ids),slow(v,s,ids));\n\
    \   std::reverse(ids.begin(),ids.end());\n   std::rotate(ids.begin(),ids.begin()+rng()%ids.size(),ids.end());\n\
    \  }\n  for(int i=0;i<25;++i){\n   int a=rng()%v.size(),b=rng()%v.size(),c=rng()%v.size();\n\
    \   equal(index.triangle(a,b,c),slow(v,s,{a,b,c}));\n  }\n }\n\n using P=eez::fast::PolygonWeights;using\
    \ I=std::int64_t;using W=P::Wide;\n I a=std::numeric_limits<I>::min(),b=std::numeric_limits<I>::max();\n\
    \ P f({{a,a},{b,a},{b,b},{a,b},{0,0},{a,a}},\n     {{{0,0},b},{{b,b},a},{{0,a},7},{{a,0},-9},{{a,a},2},{{b,0},-6},{{0,0},11}});\n\
    \ for(auto ids:std::vector<std::vector<int>>{{0,1,2,3},{3,2,1,0}}){\n  auto x=f.polygon(ids);assert(x.inside==W(b)+11&&x.boundary==W(a)-6&&x.outside==0);\n\
    \ }\n auto y=f.triangle(0,2,5);\n assert(y.inside==0&&y.boundary==W(b)+11+W(a)+2&&y.outside==-8);\n\
    \n int rejected=0;\n try{(void)f.triangle(2,0,-1);}catch(const std::out_of_range&){++rejected;}\n\
    \ try{(void)f.polygon({0,1,5,0});}catch(const std::invalid_argument&){++rejected;}\n\
    \ try{(void)P({{0,0},{0,1},{1,1}},{},2);}catch(const std::length_error&){++rejected;}\n\
    \ assert(rejected==3);\n}\n"
  dependsOn:
  - fast/geometry/PolygonWeights.hpp
  isVerificationFile: false
  path: tests/polygon_weights.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/polygon_weights.cpp
layout: document
redirect_from:
- /library/tests/polygon_weights.cpp
- /library/tests/polygon_weights.cpp.html
title: tests/polygon_weights.cpp
---
