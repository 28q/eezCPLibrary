---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/OrthogonalWindingIndex.hpp
    title: "\u76F4\u4EA4\u9589\u8DEF\u306E\u70B9\u5305\u542B\u30FB\u7B26\u53F7\u4ED8\
      \u304D\u5DFB\u304D\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/OrthogonalWindingIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalWindingIndex.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Static index\
    \ of directed, possibly nonsimple, orthogonal closed walks.\n// No coordinate\
    \ differences, products or sentinels: full signed 64-bit range.\nclass OrthogonalWindingIndex\
    \ {\npublic:\n    using Coord = std::int64_t;\n    struct Point { Coord x, y;\
    \ };\n    enum class Fill { nonzero, even_odd };\n    enum class Location { outside,\
    \ boundary, inside };\n\nprivate:\n    using Id = std::uint32_t;\n    struct Interval\
    \ { Coord key, lo, hi; auto operator<=>(const Interval&) const = default; };\n\
    \    struct Event { Coord x, y; int delta; auto operator<=>(const Event&) const\
    \ = default; };\n    struct Node { Id left = 0, right = 0; std::int64_t sum =\
    \ 0; };\n    std::vector<Interval> vertical_, horizontal_;\n    std::vector<Coord>\
    \ ys_;\n    std::vector<Node> tree_{Node{}};\n    std::vector<std::pair<Coord,\
    \ Id>> version_;\n\n    static void merge_intervals(std::vector<Interval>& a)\
    \ {\n        std::sort(a.begin(), a.end());\n        std::size_t out = 0;\n  \
    \      for (const auto& e : a) {\n            if (out && a[out-1].key == e.key\
    \ && e.lo <= a[out-1].hi)\n                a[out-1].hi = std::max(a[out-1].hi,\
    \ e.hi);\n            else a[out++] = e;\n        }\n        a.resize(out);\n\
    \    }\n    static bool covers(const std::vector<Interval>& a, Coord key, Coord\
    \ value) {\n        const auto it = std::upper_bound(a.begin(), a.end(), std::pair{key,\
    \ value},\n            [](const auto& p, const Interval& e) { return p < std::pair{e.key,e.lo};\
    \ });\n        return it != a.begin() && (it-1)->key == key && value <= (it-1)->hi;\n\
    \    }\n    // Each x has its own version. Nodes already copied for this x can\
    \ be edited in place.\n    Id add(Id root, std::size_t lo, std::size_t hi, std::size_t\
    \ pos,\n           std::int64_t delta, std::size_t fresh) {\n        if (root\
    \ < fresh) {\n            if (tree_.size() > std::numeric_limits<Id>::max())\n\
    \                throw std::length_error(\"too many orthogonal winding index nodes\"\
    );\n            const Node old = tree_[root];\n            root = static_cast<Id>(tree_.size());\n\
    \            tree_.push_back(old);\n        }\n        tree_[root].sum += delta;\n\
    \        if (hi-lo > 1) {\n            const auto mid = lo+(hi-lo)/2;\n      \
    \      if (pos < mid) tree_[root].left = add(tree_[root].left,lo,mid,pos,delta,fresh);\n\
    \            else tree_[root].right = add(tree_[root].right,mid,hi,pos,delta,fresh);\n\
    \        }\n        return root;\n    }\n\npublic:\n    explicit OrthogonalWindingIndex(std::span<const\
    \ std::vector<Point>> walks) {\n        std::vector<Event> events;\n        for\
    \ (const auto& walk : walks) {\n            if (walk.empty()) continue;\n    \
    \        auto prev = walk.back();\n            for (const auto& p : walk) {\n\
    \                if (prev.x == p.x) {\n                    auto [a,b] = std::minmax(prev.y,p.y);\n\
    \                    vertical_.push_back({p.x,a,b});\n                    if (a\
    \ != b) {\n                        const int sign = prev.y < p.y ? -1 : 1;\n \
    \                       events.push_back({p.x,a,sign});\n                    \
    \    events.push_back({p.x,b,-sign});\n                        ys_.push_back(a);\
    \ ys_.push_back(b);\n                    }\n                } else if (prev.y\
    \ == p.y) {\n                    horizontal_.push_back({p.y,std::min(prev.x,p.x),std::max(prev.x,p.x)});\n\
    \                } else throw std::invalid_argument(\"non-axis-aligned edge\"\
    );\n                prev = p;\n            }\n        }\n        merge_intervals(vertical_);\
    \ merge_intervals(horizontal_);\n        std::sort(ys_.begin(),ys_.end());\n \
    \       ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n        std::sort(events.begin(),events.end());\n\
    \        Id root = 0;\n        for (std::size_t i = 0; i < events.size();) {\n\
    \            const Coord x = events[i].x;\n            const auto fresh = tree_.size();\n\
    \            do {\n                const Coord y = events[i].y;\n            \
    \    std::int64_t delta = 0;\n                do { delta += events[i++].delta;\
    \ }\n                while (i < events.size() && events[i].x == x && events[i].y\
    \ == y);\n                if (delta) {\n                    auto p = std::lower_bound(ys_.begin(),ys_.end(),y)\
    \ - ys_.begin();\n                    root = add(root,0,ys_.size(),static_cast<std::size_t>(p),delta,fresh);\n\
    \                }\n            } while (i < events.size() && events[i].x == x);\n\
    \            if (tree_.size() != fresh) version_.push_back({x,root});\n      \
    \  }\n    }\n\n    // nullopt iff on an edge (including retraced and zero-length\
    \ edges).\n    std::optional<std::int64_t> query(Point p) const {\n        if\
    \ (covers(vertical_,p.x,p.y) || covers(horizontal_,p.y,p.x)) return std::nullopt;\n\
    \        auto it = std::lower_bound(version_.begin(),version_.end(),p.x,\n   \
    \                                [](const auto& v, Coord x) { return v.first <\
    \ x; });\n        if (it == version_.begin() || ys_.empty() || p.y < ys_.front()\
    \ || p.y >= ys_.back()) return 0;\n        const std::size_t bound = std::upper_bound(ys_.begin(),ys_.end(),p.y)\
    \ - ys_.begin();\n        Id root = (it-1)->second;\n        std::int64_t sum\
    \ = 0;\n        std::size_t lo = 0, hi = ys_.size();\n        while (root && bound\
    \ < hi) {\n            const auto mid = lo+(hi-lo)/2;\n            if (bound <=\
    \ mid) { hi = mid; root = tree_[root].left; }\n            else { sum += tree_[tree_[root].left].sum;\
    \ lo = mid; root = tree_[root].right; }\n        }\n        return sum + tree_[root].sum;\n\
    \    }\n    Location locate(Point p, Fill rule = Fill::nonzero) const {\n    \
    \    const auto w = query(p);\n        if (!w) return Location::boundary;\n  \
    \      const bool inside = rule == Fill::nonzero ? *w != 0 : *w % 2 != 0;\n  \
    \      return inside ? Location::inside : Location::outside;\n    }\n};\n\n} //\
    \ namespace eez::fast\n#line 3 \"benchmarks/orthogonal_winding_index.cpp\"\n#include\
    \ <array>\n#include <bit>\n#include <cassert>\n#include <chrono>\n#line 8 \"benchmarks/orthogonal_winding_index.cpp\"\
    \n#include <cstdlib>\n#include <iomanip>\n#include <iostream>\n#line 13 \"benchmarks/orthogonal_winding_index.cpp\"\
    \n#include <random>\n#line 15 \"benchmarks/orthogonal_winding_index.cpp\"\n#include\
    \ <string_view>\n#line 18 \"benchmarks/orthogonal_winding_index.cpp\"\n\nusing\
    \ Index = eez::fast::OrthogonalWindingIndex;\nusing Point = Index::Point;\nusing\
    \ Rings = std::vector<std::vector<Point>>;\nusing Value = std::optional<std::int64_t>;\n\
    using Clock = std::chrono::steady_clock;\n\nstruct FlatScan {\n    struct Edge\
    \ { std::int64_t fixed, lo, hi; };\n    struct V { Edge e; int direction; };\n\
    \    std::vector<V> vertical;\n    std::vector<Edge> horizontal;\n\n    explicit\
    \ FlatScan(const Rings& rings) {\n        for (const auto& ring : rings) {\n \
    \           for (std::size_t i = 0, j = ring.size()-1; i < ring.size(); j = i++)\
    \ {\n                const auto &a = ring[j], &b = ring[i];\n                if\
    \ (a.x == b.x) {\n                    const auto [lo, hi] = std::minmax(a.y,b.y);\n\
    \                    vertical.push_back({{a.x,lo,hi},b.y > a.y ? 1 : -1});\n \
    \               } else {\n                    const auto [lo, hi] = std::minmax(a.x,b.x);\n\
    \                    horizontal.push_back({a.y,lo,hi});\n                }\n \
    \           }\n        }\n    }\n    Value query(Point q) const {\n        std::int64_t\
    \ value = 0;\n        for (const auto& z : vertical) {\n            const auto\
    \ [x,lo,hi] = z.e;\n            if (q.x == x && lo <= q.y && q.y <= hi) return\
    \ std::nullopt;\n            if (x > q.x && lo <= q.y && q.y < hi) value += z.direction;\n\
    \        }\n        for (const auto& [y,lo,hi] : horizontal)\n            if (y\
    \ == q.y && lo <= q.x && q.x <= hi) return std::nullopt;\n        return value;\n\
    \    }\n};\n\nstatic auto rect(std::int64_t x, std::int64_t y, std::int64_t w,\
    \ std::int64_t h, bool clockwise) {\n    std::vector<Point> v{{x,y},{x+w,y},{x+w,y+h},{x,y+h}};\n\
    \    if (clockwise) std::reverse(v.begin(), v.end());\n    return v;\n}\n\nstruct\
    \ Data { Rings rings; std::vector<Point> q; };\nstatic Data make(std::string_view\
    \ kind, int n, int q) {\n    Data d;\n    std::mt19937_64 rng(0x01937713);\n \
    \   using I = std::int64_t;\n    I qx = 0, qy = 0, scale = 0;\n    if (kind ==\
    \ \"nested\") {\n        for (I i = 0; i < n; ++i) d.rings.push_back(rect(-i-1,\
    \ -i-1, 2*(i+1), 2*(i+1), i%3 == 0));\n        qx = qy = -n-32; scale = 2*(n+32);\n\
    \    } else if (kind == \"crossing\") {\n        for (I i = 0; i < n; ++i) {\n\
    \            const I x = I(rng()%n), y = I(rng()%n), w = 1+I(rng()%n/2), h = 1+I(rng()%n/2);\n\
    \            d.rings.push_back(rect(x,y,w,h,rng()&1));\n        }\n        qx\
    \ = qy = -16; scale = n*2;\n    } else {\n        for (I i = 0; i < n; ++i) d.rings.push_back(rect(13*i,(i%11)*11,8,9,i%3\
    \ == 0));\n        qx = -15; qy = -7; scale = 13*n+24;\n    }\n    for (int i\
    \ = 0; i < q; ++i) {\n        if (kind == \"repeat\") d.q.push_back({5,5});\n\
    \        else d.q.push_back({qx + I(rng()%scale), qy + I(rng()%(kind==\"disjoint\"\
    ?128:scale))});\n    }\n    return d;\n}\n\nstatic std::uint64_t fold(std::uint64_t\
    \ cur, Value v) {\n    const auto x = v ? std::uint64_t(*v)+1 : 0x3f7afbadULL;\n\
    \    return (cur*0x9e3779b97f4a7c15ULL)^x;\n}\nstatic auto micros(Clock::time_point\
    \ a, Clock::time_point b) {\n    return std::chrono::duration<double,std::micro>(b-a).count();\n\
    }\nstatic auto median(std::vector<double> x) {\n    std::sort(x.begin(),x.end());\
    \ return x[x.size()/2];\n}\n\nstatic void bench(std::string_view kind, int n,\
    \ int q) {\n    const auto data = make(kind,n,q);\n    const auto& a = data.rings;\n\
    \    const auto& z = data.q;\n    // Compare every answer outside the timed runs.\n\
    \    {\n        const Index index{std::span<const std::vector<Point>>(a)};\n \
    \       const FlatScan scan(a);\n        for (auto p : z) if (scan.query(p) !=\
    \ index.query(p)) {\n            std::cerr << \"mismatch kind=\" << kind << \"\
    \ x=\" << p.x << \" y=\" << p.y << '\\n'; std::exit(1);\n        }\n    }\n  \
    \  std::vector<double> scans, builds, queries, totals;\n    constexpr int reps\
    \ = 5;\n    std::uint64_t checksum=0;\n    for (int trial=0;trial<reps;++trial)\
    \ {\n        double tb=0, tq=0, ts=0;\n        std::uint64_t p=0, d=0;\n     \
    \   auto indexed = [&] {\n            const auto t0 = Clock::now();\n        \
    \    const Index index{std::span<const std::vector<Point>>(a)};\n            const\
    \ auto t1 = Clock::now();\n            for (auto x:z) p=fold(p,index.query(x));\n\
    \            const auto t2 = Clock::now();\n            tb=micros(t0,t1); tq=micros(t1,t2);\n\
    \        };\n        auto scan = [&] {\n            const auto t0=Clock::now();\n\
    \            const FlatScan baseline(a);\n            for (auto x:z) d=fold(d,baseline.query(x));\n\
    \            ts=micros(t0,Clock::now());\n        };\n        if (trial&1) { indexed();\
    \ scan(); } else { scan(); indexed(); }\n        if (p!=d) std::abort();\n   \
    \     checksum += p;\n        scans.push_back(ts); builds.push_back(tb); queries.push_back(tq);\
    \ totals.push_back(tb+tq);\n    }\n    std::cout << kind << \" | edges=\" << n*4\
    \ << \" Q=\" << q\n              << \" | direct \" << median(scans) << \" us |\
    \ build \" << median(builds)\n              << \" us | query \" << median(queries)\
    \ << \" us | total \" << median(totals)\n              << \" us | end-to-end \"\
    \ << median(scans)/median(totals) << \"x\"\n              << \" | checksum \"\
    \ << checksum << '\\n';\n}\n\nint main() {\n    std::cout << std::fixed << std::setprecision(2);\n\
    \    bench(\"disjoint\",16,4);\n    bench(\"disjoint\",256,4);\n    bench(\"disjoint\"\
    ,256,2000);\n    bench(\"disjoint\",4096,10000);\n    bench(\"nested\",4096,10000);\n\
    \    bench(\"crossing\",4096,10000);\n    bench(\"repeat\",4096,10000);\n}\n"
  code: "#include \"../fast/geometry/OrthogonalWindingIndex.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <chrono>\n#include\
    \ <cstdint>\n#include <cstdlib>\n#include <iomanip>\n#include <iostream>\n#include\
    \ <limits>\n#include <optional>\n#include <random>\n#include <span>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nusing Index = eez::fast::OrthogonalWindingIndex;\n\
    using Point = Index::Point;\nusing Rings = std::vector<std::vector<Point>>;\n\
    using Value = std::optional<std::int64_t>;\nusing Clock = std::chrono::steady_clock;\n\
    \nstruct FlatScan {\n    struct Edge { std::int64_t fixed, lo, hi; };\n    struct\
    \ V { Edge e; int direction; };\n    std::vector<V> vertical;\n    std::vector<Edge>\
    \ horizontal;\n\n    explicit FlatScan(const Rings& rings) {\n        for (const\
    \ auto& ring : rings) {\n            for (std::size_t i = 0, j = ring.size()-1;\
    \ i < ring.size(); j = i++) {\n                const auto &a = ring[j], &b = ring[i];\n\
    \                if (a.x == b.x) {\n                    const auto [lo, hi] =\
    \ std::minmax(a.y,b.y);\n                    vertical.push_back({{a.x,lo,hi},b.y\
    \ > a.y ? 1 : -1});\n                } else {\n                    const auto\
    \ [lo, hi] = std::minmax(a.x,b.x);\n                    horizontal.push_back({a.y,lo,hi});\n\
    \                }\n            }\n        }\n    }\n    Value query(Point q)\
    \ const {\n        std::int64_t value = 0;\n        for (const auto& z : vertical)\
    \ {\n            const auto [x,lo,hi] = z.e;\n            if (q.x == x && lo <=\
    \ q.y && q.y <= hi) return std::nullopt;\n            if (x > q.x && lo <= q.y\
    \ && q.y < hi) value += z.direction;\n        }\n        for (const auto& [y,lo,hi]\
    \ : horizontal)\n            if (y == q.y && lo <= q.x && q.x <= hi) return std::nullopt;\n\
    \        return value;\n    }\n};\n\nstatic auto rect(std::int64_t x, std::int64_t\
    \ y, std::int64_t w, std::int64_t h, bool clockwise) {\n    std::vector<Point>\
    \ v{{x,y},{x+w,y},{x+w,y+h},{x,y+h}};\n    if (clockwise) std::reverse(v.begin(),\
    \ v.end());\n    return v;\n}\n\nstruct Data { Rings rings; std::vector<Point>\
    \ q; };\nstatic Data make(std::string_view kind, int n, int q) {\n    Data d;\n\
    \    std::mt19937_64 rng(0x01937713);\n    using I = std::int64_t;\n    I qx =\
    \ 0, qy = 0, scale = 0;\n    if (kind == \"nested\") {\n        for (I i = 0;\
    \ i < n; ++i) d.rings.push_back(rect(-i-1, -i-1, 2*(i+1), 2*(i+1), i%3 == 0));\n\
    \        qx = qy = -n-32; scale = 2*(n+32);\n    } else if (kind == \"crossing\"\
    ) {\n        for (I i = 0; i < n; ++i) {\n            const I x = I(rng()%n),\
    \ y = I(rng()%n), w = 1+I(rng()%n/2), h = 1+I(rng()%n/2);\n            d.rings.push_back(rect(x,y,w,h,rng()&1));\n\
    \        }\n        qx = qy = -16; scale = n*2;\n    } else {\n        for (I\
    \ i = 0; i < n; ++i) d.rings.push_back(rect(13*i,(i%11)*11,8,9,i%3 == 0));\n \
    \       qx = -15; qy = -7; scale = 13*n+24;\n    }\n    for (int i = 0; i < q;\
    \ ++i) {\n        if (kind == \"repeat\") d.q.push_back({5,5});\n        else\
    \ d.q.push_back({qx + I(rng()%scale), qy + I(rng()%(kind==\"disjoint\"?128:scale))});\n\
    \    }\n    return d;\n}\n\nstatic std::uint64_t fold(std::uint64_t cur, Value\
    \ v) {\n    const auto x = v ? std::uint64_t(*v)+1 : 0x3f7afbadULL;\n    return\
    \ (cur*0x9e3779b97f4a7c15ULL)^x;\n}\nstatic auto micros(Clock::time_point a, Clock::time_point\
    \ b) {\n    return std::chrono::duration<double,std::micro>(b-a).count();\n}\n\
    static auto median(std::vector<double> x) {\n    std::sort(x.begin(),x.end());\
    \ return x[x.size()/2];\n}\n\nstatic void bench(std::string_view kind, int n,\
    \ int q) {\n    const auto data = make(kind,n,q);\n    const auto& a = data.rings;\n\
    \    const auto& z = data.q;\n    // Compare every answer outside the timed runs.\n\
    \    {\n        const Index index{std::span<const std::vector<Point>>(a)};\n \
    \       const FlatScan scan(a);\n        for (auto p : z) if (scan.query(p) !=\
    \ index.query(p)) {\n            std::cerr << \"mismatch kind=\" << kind << \"\
    \ x=\" << p.x << \" y=\" << p.y << '\\n'; std::exit(1);\n        }\n    }\n  \
    \  std::vector<double> scans, builds, queries, totals;\n    constexpr int reps\
    \ = 5;\n    std::uint64_t checksum=0;\n    for (int trial=0;trial<reps;++trial)\
    \ {\n        double tb=0, tq=0, ts=0;\n        std::uint64_t p=0, d=0;\n     \
    \   auto indexed = [&] {\n            const auto t0 = Clock::now();\n        \
    \    const Index index{std::span<const std::vector<Point>>(a)};\n            const\
    \ auto t1 = Clock::now();\n            for (auto x:z) p=fold(p,index.query(x));\n\
    \            const auto t2 = Clock::now();\n            tb=micros(t0,t1); tq=micros(t1,t2);\n\
    \        };\n        auto scan = [&] {\n            const auto t0=Clock::now();\n\
    \            const FlatScan baseline(a);\n            for (auto x:z) d=fold(d,baseline.query(x));\n\
    \            ts=micros(t0,Clock::now());\n        };\n        if (trial&1) { indexed();\
    \ scan(); } else { scan(); indexed(); }\n        if (p!=d) std::abort();\n   \
    \     checksum += p;\n        scans.push_back(ts); builds.push_back(tb); queries.push_back(tq);\
    \ totals.push_back(tb+tq);\n    }\n    std::cout << kind << \" | edges=\" << n*4\
    \ << \" Q=\" << q\n              << \" | direct \" << median(scans) << \" us |\
    \ build \" << median(builds)\n              << \" us | query \" << median(queries)\
    \ << \" us | total \" << median(totals)\n              << \" us | end-to-end \"\
    \ << median(scans)/median(totals) << \"x\"\n              << \" | checksum \"\
    \ << checksum << '\\n';\n}\n\nint main() {\n    std::cout << std::fixed << std::setprecision(2);\n\
    \    bench(\"disjoint\",16,4);\n    bench(\"disjoint\",256,4);\n    bench(\"disjoint\"\
    ,256,2000);\n    bench(\"disjoint\",4096,10000);\n    bench(\"nested\",4096,10000);\n\
    \    bench(\"crossing\",4096,10000);\n    bench(\"repeat\",4096,10000);\n}\n"
  dependsOn:
  - fast/geometry/OrthogonalWindingIndex.hpp
  isVerificationFile: false
  path: benchmarks/orthogonal_winding_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:05:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/orthogonal_winding_index.cpp
layout: document
redirect_from:
- /library/benchmarks/orthogonal_winding_index.cpp
- /library/benchmarks/orthogonal_winding_index.cpp.html
title: benchmarks/orthogonal_winding_index.cpp
---
