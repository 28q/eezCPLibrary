---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: fast/geometry/IndexedDynamicHull.hpp
    title: "\u524A\u9664\u6642\u523B\u304C\u672A\u77E5\u306E\u52D5\u7684\u51F8\u5305\
      \u3092\u511F\u5374 O(log^(3/2) N) \u3067\u66F4\u65B0\u3059\u308B (IndexedDynamicHull)"
  - icon: ':warning:'
    path: tests/amortized_dynamic_hull.cpp
    title: tests/amortized_dynamic_hull.cpp
  - icon: ':warning:'
    path: tests/indexed_dynamic_hull.cpp
    title: tests/indexed_dynamic_hull.cpp
  - icon: ':warning:'
    path: tests/integer_line_envelope.cpp
    title: tests/integer_line_envelope.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/AmortizedDynamicHull.hpp
  bundledCode: "#line 2 \"fast/geometry/AmortizedDynamicHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstdint>\n#include\
    \ <map>\n#include <memory>\n#include <optional>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// Fully online. Fixed K: amortized O(log\
    \ n) updates, O(n^(1/K) log n)\n// support, tangent, location and neighbor queries,\
    \ linear space.\n// See docs/geometry/AmortizedDynamicHull.md for the tradeoff\
    \ and proof.\ntemplate<int K = 8>\nclass AmortizedDynamicHull {\n    static_assert(K\
    \ >= 1 && K <= 64);\npublic:\n    using Point = std::pair<std::int32_t, std::int32_t>;\n\
    \    using Pair = std::pair<Point, Point>;\n    using Wide = __int128_t;\n   \
    \ enum class Location { outside, boundary, inside };\n\nprivate:\n    friend class\
    \ IndexedDynamicHull;\n    static Wide turn(Point a, Point b, Point c) {\n   \
    \     return (Wide(b.first)-a.first)*(Wide(c.second)-a.second)\n             -\
    \ (Wide(b.second)-a.second)*(Wide(c.first)-a.first);\n    }\n    static Wide dot(Point\
    \ p, Wide x, Wide y) {\n        return x*p.first + y*p.second;\n    }\n    //\
    \ Both chains run from lexicographic minimum to maximum.\n    struct Links { int\
    \ to[2] = {-1,-1}; }; // predecessor, successor\n    struct Bridge {\n       \
    \ int at[2] = {-1,-1};  // left and right endpoint\n        int old[2] = {-1,-1};\
    \ // links overwritten when splicing\n    };\n    struct Node {\n        int lo\
    \ = -1, hi = -1;\n        Bridge e[2];\n    };\n    struct Block {\n        struct\
    \ Item {\n            Point p;\n            Links chain[2]{};\n            bool\
    \ live = true;\n        };\n        std::vector<Item> a;\n        std::vector<Node>\
    \ t; // preorder, 2m-1 nodes\n\n        int& link(int i, int d, int side) { return\
    \ a[i].chain[d].to[side]; }\n        int link(int i, int d, int side) const {\
    \ return a[i].chain[d].to[side]; }\n        Wide orient(int i, int j, int k, int\
    \ d) const {\n            Wide z = turn(a[i].p,a[j].p,a[k].p);\n            return\
    \ d ? -z : z;\n        }\n        void splice(Bridge& e, int d, int x, int y)\
    \ {\n            e = {{x,y},{link(x,d,1),link(y,d,0)}};\n            link(x,d,1)\
    \ = y;\n            link(y,d,0) = x;\n        }\n        void build(int v, int\
    \ l, int r) {\n            Node& u = t[v];\n            u.lo = l;\n          \
    \  u.hi = r-1;\n            if (r-l == 1) return;\n            int m = l+(r-l)/2;\n\
    \            build(v+1,l,m);\n            build(v+2*(m-l),m,r);\n            for\
    \ (int d : {0,1}) {\n                int x = m-1, y = m;\n                for\
    \ (;;) {\n                    int i = link(x,d,0), j = link(y,d,1);\n        \
    \            if (i >= 0 && orient(x,y,i,d) <= 0) x = i;\n                    else\
    \ if (j >= 0 && orient(x,y,j,d) <= 0) y = j;\n                    else break;\n\
    \                }\n                splice(u.e[d],d,x,y);\n            }\n   \
    \     }\n\n        // Undo the two splices on descent. A bridge needs repair only\
    \ when\n        // one of its endpoints is removed. Empty children are bypassed.\n\
    \        void remove(int v, int l, int r, int id) {\n            Node& u = t[v];\n\
    \            if (r-l == 1) {\n                u.lo = u.hi = -1;\n            \
    \    a[id].live = false;\n                return;\n            }\n           \
    \ int m = l+(r-l)/2, c[2] = {v+1,v+2*(m-l)}, s = id >= m;\n            Node& left\
    \ = t[c[0]];\n            Node& right = t[c[1]];\n            if (left.lo >= 0\
    \ && right.lo >= 0) {\n                for (int d : {0,1}) {\n               \
    \     const Bridge& e = u.e[d];\n                    link(e.at[0],d,1) = e.old[0];\n\
    \                    link(e.at[1],d,0) = e.old[1];\n                }\n      \
    \      }\n            remove(c[s],s ? m : l,s ? r : m,id);\n            if (left.lo\
    \ < 0 || right.lo < 0) {\n                const Node& rest = left.lo < 0 ? right\
    \ : left;\n                u.lo = rest.lo;\n                u.hi = rest.hi;\n\
    \                return;\n            }\n            u.lo = left.lo;\n       \
    \     u.hi = right.hi;\n            for (int d : {0,1}) {\n                Bridge&\
    \ e = u.e[d];\n                int x = e.at[s], y = e.at[1-s];\n             \
    \   if (id == x) {\n                    // In scan order the affected child comes\
    \ first. Start\n                    // just past the gap, then both cursors move\
    \ backwards.\n                    x = e.old[s];\n                    if (x < 0)\
    \ x = s ? right.lo : left.hi;\n                    for (;;) {\n              \
    \          int i = link(x,d,s), j = link(y,d,s);\n                        if (i\
    \ >= 0 && orient(x,y,i,d^s) <= 0) x = i;\n                        else if (j >=\
    \ 0 && orient(x,y,j,d^s) < 0) y = j;\n                        else break;\n  \
    \                  }\n                }\n                splice(e,d,s ? y : x,s\
    \ ? x : y);\n            }\n        }\n        void erase(int id) { remove(0,0,int(a.size()),id);\
    \ }\n        void append(std::vector<Point>& out) const {\n            for (const\
    \ auto& item : a) if (item.live) out.push_back(item.p);\n        }\n\n       \
    \ // A clipped child chain is always an interval of the original one.\n      \
    \  template<class Right>\n        int search(int d, Right go_right) const {\n\
    \            int v = 0, l = 0, r = int(a.size()), lo = t[0].lo, hi = t[0].hi;\n\
    \            while (lo != hi) {\n                int m = l+(r-l)/2;\n        \
    \        bool right = lo >= m;\n                if (!right && hi >= m) {\n   \
    \                 const auto& e = t[v].e[d];\n                    int x = e.at[0],\
    \ y = e.at[1];\n                    right = go_right(a[x].p,a[y].p);\n       \
    \             if (right) lo = y;\n                    else hi = x;\n         \
    \       }\n                if (right) { v += 2*(m-l); l = m; }\n             \
    \   else { ++v; r = m; }\n            }\n            return lo;\n        }\n \
    \       Point support(Wide x, Wide y) const {\n            int i = search(y >\
    \ 0,[=](Point p, Point q) {\n                return dot(p,x,y) < dot(q,x,y);\n\
    \            });\n            return a[i].p;\n        }\n\n        // Keep a constant-size\
    \ witness for the directions seen from q.\n        // Include the far endpoint\
    \ as well if a tangent follows an edge.\n        void witness(Point q, std::vector<Point>&\
    \ out) const {\n            int lo = t[0].lo, hi = t[0].hi;\n            if (lo\
    \ == hi) { out.push_back(a[lo].p); return; }\n            auto add = [&](int i,\
    \ int d) {\n                out.push_back(a[i].p);\n                for (int s\
    \ : {0,1}) {\n                    int j = link(i,d,s);\n                    if\
    \ (j < 0) j = link(i,1-d,1-s);\n                    if (j >= 0 && !turn(q,a[i].p,a[j].p))\
    \ out.push_back(a[j].p);\n                }\n            };\n            auto\
    \ contact = [&](int d, bool last) {\n                int i = search(d,[=](Point\
    \ x, Point y) {\n                    Wide z = turn(x,y,q);\n                 \
    \   bool visible = d ? z > 0 : z < 0;\n                    return last ? (y <=\
    \ q || visible) : (y <= q && !visible);\n                });\n               \
    \ add(i,d);\n            };\n            if (q < a[lo].p || q > a[hi].p) {\n \
    \               for (int d : {0,1}) contact(d,q < a[lo].p);\n                return;\n\
    \            }\n            // The two edges straddling q certify containment.\
    \ If q is\n            // outside, only the violated chain supplies tangent points.\n\
    \            for (int d : {0,1}) {\n                int i = search(d,[=](Point,\
    \ Point y) { return y <= q; });\n                int j = link(i,d,1);\n      \
    \          if (j < 0) j = link(i,d,0);\n                Wide z = turn(a[i].p,a[j].p,q);\n\
    \                if (d ? z > 0 : z < 0) {\n                    contact(d,false);\n\
    \                    contact(d,true);\n                    return;\n         \
    \       }\n                out.push_back(a[i].p);\n                out.push_back(a[j].p);\n\
    \                if (a[i].p == q) add(i,d);\n            }\n        }\n    };\n\
    \n    struct Slot { Block* block = nullptr; int index = 0, count = 0; };\n   \
    \ using Owner = std::unique_ptr<Block>;\n    std::map<Point,Slot> data;\n    Owner\
    \ base;\n    std::array<std::vector<Owner>,K> levels;\n    int total = 0, scale\
    \ = 1, changes = 0;\n    std::size_t radix = 2;\n\n    Owner make(std::vector<Point>&\
    \ points) {\n        if (points.empty()) return {};\n        std::sort(points.begin(),points.end());\n\
    \        Owner b = std::make_unique<Block>();\n        b->a.reserve(points.size());\n\
    \        for (Point p : points) {\n            auto& slot = data.find(p)->second;\n\
    \            slot.block = b.get();\n            slot.index = int(b->a.size());\n\
    \            b->a.push_back({p});\n        }\n        b->t.resize(2*points.size()-1);\n\
    \        b->build(0,0,int(points.size()));\n        return b;\n    }\n    // End\
    \ an epoch after ceil(scale/2) distinct-coordinate changes.\n    // Base points\
    \ never enter the carry schedule during this epoch.\n    void rebuild() {\n  \
    \      for (auto& row : levels) std::vector<Owner>().swap(row);\n        base.reset();\n\
    \        changes = 0;\n        scale = std::max(1,int(data.size()));\n       \
    \ unsigned bits = std::bit_width(unsigned(scale));\n        radix = std::size_t(1)\
    \ << ((bits+K-1)/K);\n        std::vector<Point> points;\n        points.reserve(data.size());\n\
    \        for (auto& entry : data) points.push_back(entry.first);\n        base\
    \ = make(points);\n    }\n    bool expired() { return ++changes >= scale - scale/2;\
    \ }\n    void carry(Point p) {\n        std::vector<Point> points{p};\n      \
    \  for (auto& row : levels) {\n            if (row.size()+1 < radix) {\n     \
    \           row.push_back(make(points));\n                return;\n          \
    \  }\n            for (auto& b : row) b->append(points);\n            row.clear();\n\
    \        }\n        // radix^K > scale, so the current epoch cannot overflow.\n\
    \        rebuild();\n    }\n    template<class F> void blocks(F visit) const {\n\
    \        if (base && base->t[0].lo >= 0) visit(*base);\n        for (const auto&\
    \ row : levels)\n            for (const auto& b : row) if (b->t[0].lo >= 0) visit(*b);\n\
    \    }\n    std::optional<Point> support(Wide x, Wide y) const {\n        std::optional<Point>\
    \ best;\n        blocks([&](const Block& b) {\n            Point p = b.support(x,y);\n\
    \            if (!best || dot(p,x,y) > dot(*best,x,y) ||\n                (dot(p,x,y)\
    \ == dot(*best,x,y) && p < *best)) best = p;\n        });\n        return best;\n\
    \    }\n    static std::vector<Point> scan(const std::vector<Point>& points) {\n\
    \        if (points.size() < 2) return points;\n        std::vector<Point> h;\n\
    \        for (int d : {0,1}) {\n            auto start = h.size();\n         \
    \   for (std::size_t k = 0; k < points.size(); ++k) {\n                Point p\
    \ = points[d ? points.size()-1-k : k];\n                while (h.size() >= start+2\
    \ && turn(h[h.size()-2],h.back(),p) <= 0)\n                    h.pop_back();\n\
    \                h.push_back(p);\n            }\n            h.pop_back();\n \
    \       }\n        return h;\n    }\n    std::vector<Point> local(Point q) const\
    \ {\n        std::vector<Point> a;\n        blocks([&](const Block& b) { b.witness(q,a);\
    \ });\n        std::sort(a.begin(),a.end());\n        a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \        return scan(a);\n    }\n\npublic:\n    int size() const { return total;\
    \ }\n    bool empty() const { return data.empty(); }\n    int count(Point p) const\
    \ {\n        auto i = data.find(p);\n        return i == data.end() ? 0 : i->second.count;\n\
    \    }\n    void insert(Point p) {\n        ++total;\n        if (++data[p].count\
    \ > 1) return;\n        if (expired()) rebuild();\n        else carry(p);\n  \
    \  }\n    bool erase(Point p) {\n        auto i = data.find(p);\n        if (i\
    \ == data.end()) return false;\n        --total;\n        if (--i->second.count\
    \ == 0) {\n            auto s = i->second;\n            data.erase(i);\n     \
    \       if (expired()) rebuild();\n            else s.block->erase(s.index);\n\
    \        }\n        return true;\n    }\n    std::optional<Point> maximum(long\
    \ long x, long long y) const { return support(x,y); }\n    std::optional<Point>\
    \ minimum(long long x, long long y) const {\n        return support(-Wide(x),-Wide(y));\n\
    \    }\n    bool intersects(long long x, long long y, Wide c) const {\n      \
    \  return !empty() && dot(*minimum(x,y),x,y) <= c && c <= dot(*maximum(x,y),x,y);\n\
    \    }\n    Location locate(Point q) const {\n        auto h = local(q);\n   \
    \     int n = int(h.size());\n        if (!n) return Location::outside;\n    \
    \    if (n <= 2) return h.front() <= q && q <= h.back() && !turn(h.front(),h.back(),q)\n\
    \            ? Location::boundary : Location::outside;\n        bool boundary\
    \ = false;\n        for (int i=0; i<n; ++i) {\n            Wide z = turn(h[i],h[(i+1)%n],q);\n\
    \            if (z < 0) return Location::outside;\n            if (!z) boundary\
    \ = true;\n        }\n        return boundary ? Location::boundary : Location::inside;\n\
    \    }\n    std::optional<Pair> tangents(Point q) const {\n        auto h = local(q);\n\
    \        int n = int(h.size());\n        if (!n) return std::nullopt;\n      \
    \  if (n <= 2 && !turn(q,h.front(),h.back())) {\n            if (h.front() <=\
    \ q && q <= h.back()) return std::nullopt;\n            Point p = q < h.front()\
    \ ? h.front() : h.back();\n            return Pair{p,p};\n        }\n        Pair\
    \ ans{};\n        bool found = false;\n        auto visible = [&](int i) { return\
    \ turn(h[i],h[(i+1)%n],q) < 0; };\n        bool prev = visible(n-1);\n       \
    \ for (int i=0; i<n; ++i) {\n            bool next = visible(i);\n           \
    \ if (prev && !next) { ans.first = h[i]; found = true; }\n            if (!prev\
    \ && next) ans.second = h[i];\n            prev = next;\n        }\n        if\
    \ (!found) return std::nullopt;\n        return ans;\n    }\n    std::optional<Pair>\
    \ neighbors(Point q) const {\n        auto h = local(q);\n        int n = int(h.size());\n\
    \        for (int i=0; i<n && n>1; ++i)\n            if (h[i] == q) return Pair{h[(i+n-1)%n],h[(i+1)%n]};\n\
    \        return std::nullopt;\n    }\n    // For bulk output, iterating the already\
    \ sorted dictionary is linear.\n    std::vector<Point> vertices() const {\n  \
    \      std::vector<Point> p;\n        p.reserve(data.size());\n        for (auto&\
    \ entry : data) p.push_back(entry.first);\n        return scan(p);\n    }\n};\n\
    \n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/AmortizedDynamicHull.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstdint>\n#include\
    \ <map>\n#include <memory>\n#include <optional>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// Fully online. Fixed K: amortized O(log\
    \ n) updates, O(n^(1/K) log n)\n// support, tangent, location and neighbor queries,\
    \ linear space.\n// See docs/geometry/AmortizedDynamicHull.md for the tradeoff\
    \ and proof.\ntemplate<int K = 8>\nclass AmortizedDynamicHull {\n    static_assert(K\
    \ >= 1 && K <= 64);\npublic:\n    using Point = std::pair<std::int32_t, std::int32_t>;\n\
    \    using Pair = std::pair<Point, Point>;\n    using Wide = __int128_t;\n   \
    \ enum class Location { outside, boundary, inside };\n\nprivate:\n    friend class\
    \ IndexedDynamicHull;\n    static Wide turn(Point a, Point b, Point c) {\n   \
    \     return (Wide(b.first)-a.first)*(Wide(c.second)-a.second)\n             -\
    \ (Wide(b.second)-a.second)*(Wide(c.first)-a.first);\n    }\n    static Wide dot(Point\
    \ p, Wide x, Wide y) {\n        return x*p.first + y*p.second;\n    }\n    //\
    \ Both chains run from lexicographic minimum to maximum.\n    struct Links { int\
    \ to[2] = {-1,-1}; }; // predecessor, successor\n    struct Bridge {\n       \
    \ int at[2] = {-1,-1};  // left and right endpoint\n        int old[2] = {-1,-1};\
    \ // links overwritten when splicing\n    };\n    struct Node {\n        int lo\
    \ = -1, hi = -1;\n        Bridge e[2];\n    };\n    struct Block {\n        struct\
    \ Item {\n            Point p;\n            Links chain[2]{};\n            bool\
    \ live = true;\n        };\n        std::vector<Item> a;\n        std::vector<Node>\
    \ t; // preorder, 2m-1 nodes\n\n        int& link(int i, int d, int side) { return\
    \ a[i].chain[d].to[side]; }\n        int link(int i, int d, int side) const {\
    \ return a[i].chain[d].to[side]; }\n        Wide orient(int i, int j, int k, int\
    \ d) const {\n            Wide z = turn(a[i].p,a[j].p,a[k].p);\n            return\
    \ d ? -z : z;\n        }\n        void splice(Bridge& e, int d, int x, int y)\
    \ {\n            e = {{x,y},{link(x,d,1),link(y,d,0)}};\n            link(x,d,1)\
    \ = y;\n            link(y,d,0) = x;\n        }\n        void build(int v, int\
    \ l, int r) {\n            Node& u = t[v];\n            u.lo = l;\n          \
    \  u.hi = r-1;\n            if (r-l == 1) return;\n            int m = l+(r-l)/2;\n\
    \            build(v+1,l,m);\n            build(v+2*(m-l),m,r);\n            for\
    \ (int d : {0,1}) {\n                int x = m-1, y = m;\n                for\
    \ (;;) {\n                    int i = link(x,d,0), j = link(y,d,1);\n        \
    \            if (i >= 0 && orient(x,y,i,d) <= 0) x = i;\n                    else\
    \ if (j >= 0 && orient(x,y,j,d) <= 0) y = j;\n                    else break;\n\
    \                }\n                splice(u.e[d],d,x,y);\n            }\n   \
    \     }\n\n        // Undo the two splices on descent. A bridge needs repair only\
    \ when\n        // one of its endpoints is removed. Empty children are bypassed.\n\
    \        void remove(int v, int l, int r, int id) {\n            Node& u = t[v];\n\
    \            if (r-l == 1) {\n                u.lo = u.hi = -1;\n            \
    \    a[id].live = false;\n                return;\n            }\n           \
    \ int m = l+(r-l)/2, c[2] = {v+1,v+2*(m-l)}, s = id >= m;\n            Node& left\
    \ = t[c[0]];\n            Node& right = t[c[1]];\n            if (left.lo >= 0\
    \ && right.lo >= 0) {\n                for (int d : {0,1}) {\n               \
    \     const Bridge& e = u.e[d];\n                    link(e.at[0],d,1) = e.old[0];\n\
    \                    link(e.at[1],d,0) = e.old[1];\n                }\n      \
    \      }\n            remove(c[s],s ? m : l,s ? r : m,id);\n            if (left.lo\
    \ < 0 || right.lo < 0) {\n                const Node& rest = left.lo < 0 ? right\
    \ : left;\n                u.lo = rest.lo;\n                u.hi = rest.hi;\n\
    \                return;\n            }\n            u.lo = left.lo;\n       \
    \     u.hi = right.hi;\n            for (int d : {0,1}) {\n                Bridge&\
    \ e = u.e[d];\n                int x = e.at[s], y = e.at[1-s];\n             \
    \   if (id == x) {\n                    // In scan order the affected child comes\
    \ first. Start\n                    // just past the gap, then both cursors move\
    \ backwards.\n                    x = e.old[s];\n                    if (x < 0)\
    \ x = s ? right.lo : left.hi;\n                    for (;;) {\n              \
    \          int i = link(x,d,s), j = link(y,d,s);\n                        if (i\
    \ >= 0 && orient(x,y,i,d^s) <= 0) x = i;\n                        else if (j >=\
    \ 0 && orient(x,y,j,d^s) < 0) y = j;\n                        else break;\n  \
    \                  }\n                }\n                splice(e,d,s ? y : x,s\
    \ ? x : y);\n            }\n        }\n        void erase(int id) { remove(0,0,int(a.size()),id);\
    \ }\n        void append(std::vector<Point>& out) const {\n            for (const\
    \ auto& item : a) if (item.live) out.push_back(item.p);\n        }\n\n       \
    \ // A clipped child chain is always an interval of the original one.\n      \
    \  template<class Right>\n        int search(int d, Right go_right) const {\n\
    \            int v = 0, l = 0, r = int(a.size()), lo = t[0].lo, hi = t[0].hi;\n\
    \            while (lo != hi) {\n                int m = l+(r-l)/2;\n        \
    \        bool right = lo >= m;\n                if (!right && hi >= m) {\n   \
    \                 const auto& e = t[v].e[d];\n                    int x = e.at[0],\
    \ y = e.at[1];\n                    right = go_right(a[x].p,a[y].p);\n       \
    \             if (right) lo = y;\n                    else hi = x;\n         \
    \       }\n                if (right) { v += 2*(m-l); l = m; }\n             \
    \   else { ++v; r = m; }\n            }\n            return lo;\n        }\n \
    \       Point support(Wide x, Wide y) const {\n            int i = search(y >\
    \ 0,[=](Point p, Point q) {\n                return dot(p,x,y) < dot(q,x,y);\n\
    \            });\n            return a[i].p;\n        }\n\n        // Keep a constant-size\
    \ witness for the directions seen from q.\n        // Include the far endpoint\
    \ as well if a tangent follows an edge.\n        void witness(Point q, std::vector<Point>&\
    \ out) const {\n            int lo = t[0].lo, hi = t[0].hi;\n            if (lo\
    \ == hi) { out.push_back(a[lo].p); return; }\n            auto add = [&](int i,\
    \ int d) {\n                out.push_back(a[i].p);\n                for (int s\
    \ : {0,1}) {\n                    int j = link(i,d,s);\n                    if\
    \ (j < 0) j = link(i,1-d,1-s);\n                    if (j >= 0 && !turn(q,a[i].p,a[j].p))\
    \ out.push_back(a[j].p);\n                }\n            };\n            auto\
    \ contact = [&](int d, bool last) {\n                int i = search(d,[=](Point\
    \ x, Point y) {\n                    Wide z = turn(x,y,q);\n                 \
    \   bool visible = d ? z > 0 : z < 0;\n                    return last ? (y <=\
    \ q || visible) : (y <= q && !visible);\n                });\n               \
    \ add(i,d);\n            };\n            if (q < a[lo].p || q > a[hi].p) {\n \
    \               for (int d : {0,1}) contact(d,q < a[lo].p);\n                return;\n\
    \            }\n            // The two edges straddling q certify containment.\
    \ If q is\n            // outside, only the violated chain supplies tangent points.\n\
    \            for (int d : {0,1}) {\n                int i = search(d,[=](Point,\
    \ Point y) { return y <= q; });\n                int j = link(i,d,1);\n      \
    \          if (j < 0) j = link(i,d,0);\n                Wide z = turn(a[i].p,a[j].p,q);\n\
    \                if (d ? z > 0 : z < 0) {\n                    contact(d,false);\n\
    \                    contact(d,true);\n                    return;\n         \
    \       }\n                out.push_back(a[i].p);\n                out.push_back(a[j].p);\n\
    \                if (a[i].p == q) add(i,d);\n            }\n        }\n    };\n\
    \n    struct Slot { Block* block = nullptr; int index = 0, count = 0; };\n   \
    \ using Owner = std::unique_ptr<Block>;\n    std::map<Point,Slot> data;\n    Owner\
    \ base;\n    std::array<std::vector<Owner>,K> levels;\n    int total = 0, scale\
    \ = 1, changes = 0;\n    std::size_t radix = 2;\n\n    Owner make(std::vector<Point>&\
    \ points) {\n        if (points.empty()) return {};\n        std::sort(points.begin(),points.end());\n\
    \        Owner b = std::make_unique<Block>();\n        b->a.reserve(points.size());\n\
    \        for (Point p : points) {\n            auto& slot = data.find(p)->second;\n\
    \            slot.block = b.get();\n            slot.index = int(b->a.size());\n\
    \            b->a.push_back({p});\n        }\n        b->t.resize(2*points.size()-1);\n\
    \        b->build(0,0,int(points.size()));\n        return b;\n    }\n    // End\
    \ an epoch after ceil(scale/2) distinct-coordinate changes.\n    // Base points\
    \ never enter the carry schedule during this epoch.\n    void rebuild() {\n  \
    \      for (auto& row : levels) std::vector<Owner>().swap(row);\n        base.reset();\n\
    \        changes = 0;\n        scale = std::max(1,int(data.size()));\n       \
    \ unsigned bits = std::bit_width(unsigned(scale));\n        radix = std::size_t(1)\
    \ << ((bits+K-1)/K);\n        std::vector<Point> points;\n        points.reserve(data.size());\n\
    \        for (auto& entry : data) points.push_back(entry.first);\n        base\
    \ = make(points);\n    }\n    bool expired() { return ++changes >= scale - scale/2;\
    \ }\n    void carry(Point p) {\n        std::vector<Point> points{p};\n      \
    \  for (auto& row : levels) {\n            if (row.size()+1 < radix) {\n     \
    \           row.push_back(make(points));\n                return;\n          \
    \  }\n            for (auto& b : row) b->append(points);\n            row.clear();\n\
    \        }\n        // radix^K > scale, so the current epoch cannot overflow.\n\
    \        rebuild();\n    }\n    template<class F> void blocks(F visit) const {\n\
    \        if (base && base->t[0].lo >= 0) visit(*base);\n        for (const auto&\
    \ row : levels)\n            for (const auto& b : row) if (b->t[0].lo >= 0) visit(*b);\n\
    \    }\n    std::optional<Point> support(Wide x, Wide y) const {\n        std::optional<Point>\
    \ best;\n        blocks([&](const Block& b) {\n            Point p = b.support(x,y);\n\
    \            if (!best || dot(p,x,y) > dot(*best,x,y) ||\n                (dot(p,x,y)\
    \ == dot(*best,x,y) && p < *best)) best = p;\n        });\n        return best;\n\
    \    }\n    static std::vector<Point> scan(const std::vector<Point>& points) {\n\
    \        if (points.size() < 2) return points;\n        std::vector<Point> h;\n\
    \        for (int d : {0,1}) {\n            auto start = h.size();\n         \
    \   for (std::size_t k = 0; k < points.size(); ++k) {\n                Point p\
    \ = points[d ? points.size()-1-k : k];\n                while (h.size() >= start+2\
    \ && turn(h[h.size()-2],h.back(),p) <= 0)\n                    h.pop_back();\n\
    \                h.push_back(p);\n            }\n            h.pop_back();\n \
    \       }\n        return h;\n    }\n    std::vector<Point> local(Point q) const\
    \ {\n        std::vector<Point> a;\n        blocks([&](const Block& b) { b.witness(q,a);\
    \ });\n        std::sort(a.begin(),a.end());\n        a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \        return scan(a);\n    }\n\npublic:\n    int size() const { return total;\
    \ }\n    bool empty() const { return data.empty(); }\n    int count(Point p) const\
    \ {\n        auto i = data.find(p);\n        return i == data.end() ? 0 : i->second.count;\n\
    \    }\n    void insert(Point p) {\n        ++total;\n        if (++data[p].count\
    \ > 1) return;\n        if (expired()) rebuild();\n        else carry(p);\n  \
    \  }\n    bool erase(Point p) {\n        auto i = data.find(p);\n        if (i\
    \ == data.end()) return false;\n        --total;\n        if (--i->second.count\
    \ == 0) {\n            auto s = i->second;\n            data.erase(i);\n     \
    \       if (expired()) rebuild();\n            else s.block->erase(s.index);\n\
    \        }\n        return true;\n    }\n    std::optional<Point> maximum(long\
    \ long x, long long y) const { return support(x,y); }\n    std::optional<Point>\
    \ minimum(long long x, long long y) const {\n        return support(-Wide(x),-Wide(y));\n\
    \    }\n    bool intersects(long long x, long long y, Wide c) const {\n      \
    \  return !empty() && dot(*minimum(x,y),x,y) <= c && c <= dot(*maximum(x,y),x,y);\n\
    \    }\n    Location locate(Point q) const {\n        auto h = local(q);\n   \
    \     int n = int(h.size());\n        if (!n) return Location::outside;\n    \
    \    if (n <= 2) return h.front() <= q && q <= h.back() && !turn(h.front(),h.back(),q)\n\
    \            ? Location::boundary : Location::outside;\n        bool boundary\
    \ = false;\n        for (int i=0; i<n; ++i) {\n            Wide z = turn(h[i],h[(i+1)%n],q);\n\
    \            if (z < 0) return Location::outside;\n            if (!z) boundary\
    \ = true;\n        }\n        return boundary ? Location::boundary : Location::inside;\n\
    \    }\n    std::optional<Pair> tangents(Point q) const {\n        auto h = local(q);\n\
    \        int n = int(h.size());\n        if (!n) return std::nullopt;\n      \
    \  if (n <= 2 && !turn(q,h.front(),h.back())) {\n            if (h.front() <=\
    \ q && q <= h.back()) return std::nullopt;\n            Point p = q < h.front()\
    \ ? h.front() : h.back();\n            return Pair{p,p};\n        }\n        Pair\
    \ ans{};\n        bool found = false;\n        auto visible = [&](int i) { return\
    \ turn(h[i],h[(i+1)%n],q) < 0; };\n        bool prev = visible(n-1);\n       \
    \ for (int i=0; i<n; ++i) {\n            bool next = visible(i);\n           \
    \ if (prev && !next) { ans.first = h[i]; found = true; }\n            if (!prev\
    \ && next) ans.second = h[i];\n            prev = next;\n        }\n        if\
    \ (!found) return std::nullopt;\n        return ans;\n    }\n    std::optional<Pair>\
    \ neighbors(Point q) const {\n        auto h = local(q);\n        int n = int(h.size());\n\
    \        for (int i=0; i<n && n>1; ++i)\n            if (h[i] == q) return Pair{h[(i+n-1)%n],h[(i+1)%n]};\n\
    \        return std::nullopt;\n    }\n    // For bulk output, iterating the already\
    \ sorted dictionary is linear.\n    std::vector<Point> vertices() const {\n  \
    \      std::vector<Point> p;\n        p.reserve(data.size());\n        for (auto&\
    \ entry : data) p.push_back(entry.first);\n        return scan(p);\n    }\n};\n\
    \n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/AmortizedDynamicHull.hpp
  requiredBy:
  - tests/indexed_dynamic_hull.cpp
  - tests/amortized_dynamic_hull.cpp
  - tests/integer_line_envelope.cpp
  - fast/geometry/IndexedDynamicHull.hpp
  timestamp: '2026-12-22 00:03:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/AmortizedDynamicHull.hpp
layout: document
title: "\u66F4\u65B0\u304C\u591A\u3044\u52D5\u7684\u51F8\u5305\u3092\u511F\u5374 O(log\
  \ N) \u3067\u66F4\u65B0\u3059\u308B (AmortizedDynamicHull)"
---

点が頻繁に増減し、ときどき指定方向の最大点や外部からの接点を調べる問題に使えます。
次の点を直前の答えから決めても構いません。座標の事前登録は不要です。
例えば直線 y = ax + b を点 (a,b) として登録すると、直線を自由に追加・削除しながら
`minimum(x,1)` で最小値を実現する直線を求められます。

| 使い分け | 更新 | 支持点・接線・内外判定・隣接頂点 |
| --- | --- | --- |
| `AmortizedDynamicHull<>` | 償却 O(log N) | 最悪 O(N^(1/8) log N) |
| [DynamicConvexHull](https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html) | 最悪 O(log² N) | 最悪 O(log N) |

両方とも空間は O(N) です。面積・頂点数・k 番目の頂点が必要な場合は後者を使ってください。
この実装では 1 回の更新で全点を再構築することがあります。

挿入時に点の失効時刻が分かる場合は、[ScheduledDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/ScheduledDynamicHull.hpp.html) で更新を償却 O(log N)、支持点・接線を最悪 O(log N) にできます。

```cpp
#include "fast/geometry/AmortizedDynamicHull.hpp"
#include <cassert>

int main() {
    using Hull = eez::fast::AmortizedDynamicHull<>;
    using P = Hull::Point;
    Hull h;
    for (P p : {P(0,0), P(4,0), P(0,4), P(1,1), P(0,4)}) h.insert(p);
    assert(h.maximum(1,1) == P(0,4));
    h.erase({0,4});
    assert(h.count({0,4}) == 1);
    auto [a,b] = *h.tangents({4,4});
    assert(a == P(0,4) && b == P(4,0));
    assert(h.locate({1,1}) == Hull::Location::inside);
    h.erase({0,4});
    assert(h.locate({1,1}) == Hull::Location::boundary);
    auto [prev,next] = *h.neighbors({1,1});
    assert(prev == P(4,0) && next == P(0,0));
}
```

## API

`eez::fast::AmortizedDynamicHull<K>`。K は 1 以上 64 以下のコンパイル時定数で、既定値は 8。
N は現在の異なる座標数、Q = O(K N^(1/K) log N) とします。K を大きくすると
各点が再構築に参加する回数の上限が増えます。更新の計算量は K を固定したときのものです。

- `Point` は `std::pair<std::int32_t,std::int32_t>`。問い合わせ点も同じ範囲です。
  重複込みの点数を int に収めてください。外積や内積は符号付き 128 bit の `Wide` で計算します。
- `insert(p)` は 1 個追加、`erase(p)` は 1 個削除し成功時に true。存在しない座標の削除は false。
  ともに償却 O(log N)。`count(p)` は多重度を O(log N)、`size()` と `empty()` は総数と空判定を O(1) で返します。
- `maximum(a,b)` と `minimum(a,b)` は ax+by の最大点と最小点を時間 Q で返します。
  同点は辞書順最小、空集合では nullopt。a,b は符号付き 64 bit です。
- `intersects(a,b,c)` は直線 ax+by=c と凸包が接触または交差するかを時間 Q で返します。
  (a,b) ≠ (0,0)、c は Wide です。
- `locate(q)` は `Location::outside`、`boundary`、`inside` のどれかを時間 Q で返します。
  点と線分ではその上が境界です。
- `tangents(q)` は外部点からの接点対 (u,v) を時間 Q で返します。
  全点 p で (u−q)×(p−q) ≥ 0、(v−q)×(p−q) ≤ 0。辺が接する場合は近い端を選びます。
  空集合、内部、境界では nullopt です。
- `neighbors(p)` は反時計回りの直前・直後の頂点を時間 Q で返します。
  頂点でない場合と 1 点以下は nullopt。線分の端ではもう一方の端を 2 回返します。
- `vertices()` は辞書順最小から反時計回りの全頂点を O(N) で返します。
  辺の途中の点と重複は除き、始点を末尾に重ねません。

## 更新の償却解析

[Jacob・Brodal の論文](https://arxiv.org/abs/1902.11169) §3.3 のブロック分割と全体再構築、
[Engineering Fully Dynamic Convex Hulls](https://arxiv.org/abs/2604.00271) §2 の削除専用木を参考にしています。
ここでは段数 K を固定し、問い合わせ時に各ブロックを調べます。
Jacob・Brodal の定理 1 では問い合わせも O(log N) ですが、この版には上表の追加コストがあります。

### ブロック内の削除

m 点を辞書順の葉に持つ平衡木を作ります。各節点で左右の子の下側凸鎖をつなぐ辺を橋と呼びます。
上側も同様です。各点には鎖ごとに前後のリンクを持たせます。橋の両端で上書きした 2 本のリンクを
節点に保存すると、親の鎖から子の鎖に戻す操作と再接続は O(1) です。構築は各段の走査が O(m) です。

削除では葉に向かってリンクを戻し、帰りに橋を修復します。片方の子が空なら残る鎖を使います。
両端が残っていれば元の橋はまだ有効です。下側の橋の左端を消した場合を考えます。
縦辺も辞書順に扱うため、水平座標を x + εy（正の無限小 ε）と考えます。向きの符号は変わりません。

1. 左の候補を削除前の左端の次の点（なければ更新後の左の鎖の末尾）、右の候補を元の右端にします。
   元の橋の傾きより右の候補への傾きが大きくなることはなく、左の鎖の辺の傾きは増加するので、
   左の探索をこれより右から始める必要はありません。
2. 右の候補を固定し、左の直前の点が候補直線以下にある間、左の候補を前に戻します。
   これで左の鎖全体を下から支えます。右の直前の点が直線より下なら右の候補を 1 点戻して繰り返します。
   このとき新しい支持直線は傾きが小さくなるので、左の候補も左にしか動かず、右で通過した点は直線の上に残ります。
   等号は左だけで動かすため共線の外側の端が残ります。
3. 左で元の左端の直前の点を越えることはありません。その点は親の頂点のままだからです。
   このため左の走査は子で新たに露出した点数に定数を加えた範囲です。右の走査で通過した区間は
   親で新たに露出します。右端を削除する場合は左右を反転します。

削除だけなら一度頂点になった点は自身の削除まで頂点です。従って各点を各祖先で高々定数回数えます。
ブロックが途中で廃棄されても、構築から廃棄までの任意の削除列で費用は合計 O(m log m) 以下です。
最初の少数の削除に費用が集中し得るため、削除回数だけで割ることはできません。

### ブロック間の更新

全体再構築時の異なる点数を S（最小 1）とし、その点を専用の 1 ブロックに置きます。
異なる座標の追加・最後の 1 個の削除を合わせて ⌈S/2⌉ 回行うと全体を再構築します。
この期間は N と S が定数倍の範囲で一致します。重複数だけの変更は辞書の更新だけです。

新規座標は B 進カウンタでまとめます。B は B^K > S を満たす最小の 2 の冪で、
各段に B 個たまると生存点だけを次の段の 1 ブロックにまとめます。
削除で桁を戻さず、空になったブロックも繰り上げまで 1 個と数えます。
この期間の挿入は S 回以下なので桁あふれは起きません。

1 点は期間中に高々 K 段の構築に参加します。同じ座標を消して再挿入した場合は新しい 1 点として数えます。
各ブロックの全削除費用を構築時に計上しても、辞書・ソート・廃棄を含む総費用は O(K S log S) です。
全体再構築と次の専用ブロックの削除予算も直前の期間に課せます。
よって固定 K で 1 更新償却 O(log N)、空間は全ブロックの元の大きさの和から O(N) です。

## 問い合わせの合成

ブロックは高々 1 + K(B−1) 個です。支持点は各木で橋の両端を比較し、より良い側に降ります。
接線は q から見える辺の区間の端を上下の鎖で二分探索します。各ブロックで時間 O(log N) です。

q がブロックの外なら 2 接点と、接線に重なった辺の反対端を残します。
q がブロック内なら上下で q の水平座標をまたぐ辺の両端を残し、q が頂点なら両隣も残します。
この少数の点で、q が内部にあること、または q から見た方向の範囲とその両端の最近点・最遠点を保存できます。
従って候補全体の静的凸包から、全体の内外判定、外部からの接点、頂点の隣接点を求められます。
候補のソートを含めて時間 Q に収まります。
