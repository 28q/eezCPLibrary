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
    \ namespace eez::fast\n#line 3 \"tests/orthogonal_winding_index.cpp\"\n#include\
    \ <cassert>\n#include <cmath>\n#line 7 \"tests/orthogonal_winding_index.cpp\"\n\
    #include <random>\n#line 9 \"tests/orthogonal_winding_index.cpp\"\n\nusing I =\
    \ eez::fast::OrthogonalWindingIndex;\nusing P = I::Point;\nusing Ring = std::vector<P>;\n\
    using Rings = std::vector<Ring>;\n\nstatic Ring box(std::int64_t l, std::int64_t\
    \ b, std::int64_t r, std::int64_t t, bool ccw = true) {\n    Ring v{{l,b},{r,b},{r,t},{l,t}};\n\
    \    if (!ccw) std::reverse(v.begin(),v.end());\n    return v;\n}\n// Oracle does\
    \ not sweep or use a crossing rule: sum signed turning angles around q.\n// This\
    \ oracle is used only for small integer coordinates.\nstatic std::optional<std::int64_t>\
    \ angle(const Rings& walks, P q) {\n    long double sum = 0;\n    for (const auto&\
    \ w : walks) if (!w.empty()) {\n        P prev = w.back();\n        for (P next\
    \ : w) {\n            const auto x = prev.x-q.x, y = prev.y-q.y, u = next.x-q.x,\
    \ v = next.y-q.y;\n            const auto cross = x*v-y*u, dot = x*u+y*v;\n  \
    \          if (!cross && dot <= 0) return {};\n            sum += std::atan2(static_cast<long\
    \ double>(cross),static_cast<long double>(dot));\n            prev = next;\n \
    \       }\n    }\n    return std::llround(sum / (2*std::acos(-1.0L)));\n}\nstatic\
    \ void check(const Rings& walks) {\n    const I index(walks);\n    for (int x\
    \ = -7; x <= 7; ++x) for (int y = -7; y <= 7; ++y) {\n        P q{x,y};\n    \
    \    auto want = angle(walks,q);\n        assert(want == index.query(q));\n  \
    \      assert(index.locate(q,I::Fill::nonzero) == (!want ? I::Location::boundary\
    \ :\n               *want ? I::Location::inside : I::Location::outside));\n  \
    \      assert(index.locate(q,I::Fill::even_odd) == (!want ? I::Location::boundary\
    \ :\n               *want % 2 ? I::Location::inside : I::Location::outside));\n\
    \    }\n}\n\nint main() {\n    check({}); check({{},{{0,1}},{{2,2},{2,5}},{{0,-4},{2,-4},{4,-4}}});\n\
    \    check({box(-5,-5,5,5),box(-3,-3,3,3),box(-1,-1,1,1,false)});\n    check({box(-5,-4,0,3),box(0,-2,3,5,false),box(-5,-4,0,3,false)});\n\
    \    check({{{-3,-3},{0,-3},{0,3},{3,3},{3,0},{-3,0}}}); // crossing\n    bool\
    \ threw = false;\n    try { I bad(Rings{{{0,0},{1,1},{0,0}}}); }\n    catch (const\
    \ std::invalid_argument&) { threw = true; }\n    assert(threw);\n    std::mt19937\
    \ gen(159759);\n    auto coord = [&]() { return int(gen()%11)-5; };\n    for (int\
    \ t = 0; t < 220; ++t) {\n        Rings walks;\n        const int w = 1+int(gen()%5);\n\
    \        for (int i = 0; i < w; ++i) {\n            P p{coord(),coord()};\n  \
    \          Ring r{p};\n            const int n = int(gen()%18);\n            for\
    \ (int j = 0; j < n; ++j) {\n                if (gen()&1) p.x = coord(); else\
    \ p.y = coord();\n                r.push_back(p);\n            }\n           \
    \ r.push_back({r[0].x,p.y});\n            if (gen()&1) r.push_back(r.front());\n\
    \            walks.push_back(r);\n            if (gen()%6==0) { std::reverse(r.begin(),r.end());\
    \ walks.push_back(r); }\n        }\n        check(walks);\n    }\n    const auto\
    \ lo = std::numeric_limits<std::int64_t>::min();\n    const auto hi = std::numeric_limits<std::int64_t>::max();\n\
    \    I extreme(Rings{box(lo,lo,hi,hi),box(-3,-2,2,2,false)});\n    assert(!extreme.query({lo,hi})\
    \ && !extreme.query({hi,lo+1}));\n    assert(extreme.query({lo+1,hi-1})==1 &&\
    \ extreme.query({0,0})==0);\n    Rings many;\n    for (int i = 1; i <= 20000;\
    \ ++i) many.push_back(box(-2*i,-2*i,2*i,2*i));\n    const I nested(many);\n  \
    \  assert(nested.query({0,0}) == 20000);\n    for (int i = 1; i <= 20000; ++i)\
    \ {\n        assert(!nested.query({2*i,-2*i}));\n        assert(nested.query({0,2*i-1})\
    \ == 20001-i);\n    }\n}\n"
  code: "#include \"../fast/geometry/OrthogonalWindingIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <vector>\n\nusing I = eez::fast::OrthogonalWindingIndex;\n\
    using P = I::Point;\nusing Ring = std::vector<P>;\nusing Rings = std::vector<Ring>;\n\
    \nstatic Ring box(std::int64_t l, std::int64_t b, std::int64_t r, std::int64_t\
    \ t, bool ccw = true) {\n    Ring v{{l,b},{r,b},{r,t},{l,t}};\n    if (!ccw) std::reverse(v.begin(),v.end());\n\
    \    return v;\n}\n// Oracle does not sweep or use a crossing rule: sum signed\
    \ turning angles around q.\n// This oracle is used only for small integer coordinates.\n\
    static std::optional<std::int64_t> angle(const Rings& walks, P q) {\n    long\
    \ double sum = 0;\n    for (const auto& w : walks) if (!w.empty()) {\n       \
    \ P prev = w.back();\n        for (P next : w) {\n            const auto x = prev.x-q.x,\
    \ y = prev.y-q.y, u = next.x-q.x, v = next.y-q.y;\n            const auto cross\
    \ = x*v-y*u, dot = x*u+y*v;\n            if (!cross && dot <= 0) return {};\n\
    \            sum += std::atan2(static_cast<long double>(cross),static_cast<long\
    \ double>(dot));\n            prev = next;\n        }\n    }\n    return std::llround(sum\
    \ / (2*std::acos(-1.0L)));\n}\nstatic void check(const Rings& walks) {\n    const\
    \ I index(walks);\n    for (int x = -7; x <= 7; ++x) for (int y = -7; y <= 7;\
    \ ++y) {\n        P q{x,y};\n        auto want = angle(walks,q);\n        assert(want\
    \ == index.query(q));\n        assert(index.locate(q,I::Fill::nonzero) == (!want\
    \ ? I::Location::boundary :\n               *want ? I::Location::inside : I::Location::outside));\n\
    \        assert(index.locate(q,I::Fill::even_odd) == (!want ? I::Location::boundary\
    \ :\n               *want % 2 ? I::Location::inside : I::Location::outside));\n\
    \    }\n}\n\nint main() {\n    check({}); check({{},{{0,1}},{{2,2},{2,5}},{{0,-4},{2,-4},{4,-4}}});\n\
    \    check({box(-5,-5,5,5),box(-3,-3,3,3),box(-1,-1,1,1,false)});\n    check({box(-5,-4,0,3),box(0,-2,3,5,false),box(-5,-4,0,3,false)});\n\
    \    check({{{-3,-3},{0,-3},{0,3},{3,3},{3,0},{-3,0}}}); // crossing\n    bool\
    \ threw = false;\n    try { I bad(Rings{{{0,0},{1,1},{0,0}}}); }\n    catch (const\
    \ std::invalid_argument&) { threw = true; }\n    assert(threw);\n    std::mt19937\
    \ gen(159759);\n    auto coord = [&]() { return int(gen()%11)-5; };\n    for (int\
    \ t = 0; t < 220; ++t) {\n        Rings walks;\n        const int w = 1+int(gen()%5);\n\
    \        for (int i = 0; i < w; ++i) {\n            P p{coord(),coord()};\n  \
    \          Ring r{p};\n            const int n = int(gen()%18);\n            for\
    \ (int j = 0; j < n; ++j) {\n                if (gen()&1) p.x = coord(); else\
    \ p.y = coord();\n                r.push_back(p);\n            }\n           \
    \ r.push_back({r[0].x,p.y});\n            if (gen()&1) r.push_back(r.front());\n\
    \            walks.push_back(r);\n            if (gen()%6==0) { std::reverse(r.begin(),r.end());\
    \ walks.push_back(r); }\n        }\n        check(walks);\n    }\n    const auto\
    \ lo = std::numeric_limits<std::int64_t>::min();\n    const auto hi = std::numeric_limits<std::int64_t>::max();\n\
    \    I extreme(Rings{box(lo,lo,hi,hi),box(-3,-2,2,2,false)});\n    assert(!extreme.query({lo,hi})\
    \ && !extreme.query({hi,lo+1}));\n    assert(extreme.query({lo+1,hi-1})==1 &&\
    \ extreme.query({0,0})==0);\n    Rings many;\n    for (int i = 1; i <= 20000;\
    \ ++i) many.push_back(box(-2*i,-2*i,2*i,2*i));\n    const I nested(many);\n  \
    \  assert(nested.query({0,0}) == 20000);\n    for (int i = 1; i <= 20000; ++i)\
    \ {\n        assert(!nested.query({2*i,-2*i}));\n        assert(nested.query({0,2*i-1})\
    \ == 20001-i);\n    }\n}\n"
  dependsOn:
  - fast/geometry/OrthogonalWindingIndex.hpp
  isVerificationFile: false
  path: tests/orthogonal_winding_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:05:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/orthogonal_winding_index.cpp
layout: document
redirect_from:
- /library/tests/orthogonal_winding_index.cpp
- /library/tests/orthogonal_winding_index.cpp.html
title: tests/orthogonal_winding_index.cpp
---
