---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/AmortizedDynamicHull.hpp
    title: "\u66F4\u65B0\u304C\u591A\u3044\u52D5\u7684\u51F8\u5305\u3092\u511F\u5374\
      \ O(log N) \u3067\u66F4\u65B0\u3059\u308B (AmortizedDynamicHull)"
  - icon: ':warning:'
    path: fast/geometry/DynamicConvexHull.hpp
    title: "\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3068\u51F8\u5305\u306E\u9762\
      \u7A4D\u30FB\u63A5\u7DDA\u30FB\u652F\u6301\u70B9 (DynamicConvexHull)"
  _extendedRequiredBy:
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
    - https://28q.github.io/eezCPLibrary/fast/geometry/IndexedDynamicHull.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/IndexedDynamicHull.hpp
  bundledCode: "#line 2 \"fast/geometry/IndexedDynamicHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/IndexedDynamicHull.hpp.html\n\
    #line 2 \"fast/geometry/AmortizedDynamicHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html\n\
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
    \n} // namespace eez::fast\n#line 2 \"fast/geometry/DynamicConvexHull.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html\n\
    #line 9 \"fast/geometry/DynamicConvexHull.hpp\"\n\nnamespace eez::fast {\n\n//\
    \ Online multiset. Leaf-oriented AVL with two implicit convex chains.\n// O(log^2\
    \ n) worst-case updates, O(log n) searches, O(n) space.\n// See Jacob & Brodal,\
    \ arXiv:1902.11169, sec. 1.1 (Overmars--van Leeuwen).\nclass DynamicConvexHull\
    \ {\npublic:\n    using Point = std::pair<std::int32_t, std::int32_t>;\n    using\
    \ Wide = __int128_t;\n    using Pair = std::pair<Point, Point>;\n    enum class\
    \ Location { outside, boundary, inside };\n\nprivate:\n    friend class IndexedDynamicHull;\n\
    \    // Prefix of a chain: number of edges and sum of determinants.\n    struct\
    \ Prefix {\n        Wide area = 0;\n        int rank = 0;\n        void add(const\
    \ Prefix& d) { area += d.area; rank += d.rank; }\n    };\n    struct Bridge {\n\
    \        Point a, b;\n        int cut;       // rank of a in the left child\n\
    \        Prefix shift;  // add to prefixes in the right child to get parent prefixes\n\
    \    };\n    struct Node;\n    using Ptr = std::unique_ptr<Node>;\n    struct\
    \ Node {\n        Ptr child[2];\n        Point first;\n        int height = 0,\
    \ copies = 1;\n        Bridge link[2]; // lower, upper, both in lexicographic\
    \ order\n        explicit Node(Point p) : first(p) {}\n        bool leaf() const\
    \ { return height == 0; }\n        int balance() const { return child[0]->height\
    \ - child[1]->height; }\n    };\n    Ptr root;\n    int total = 0;\n    Point\
    \ last{};\n    Prefix end[2]{};\n\n    static Wide det(Point a, Point b) {\n \
    \       return Wide(a.first)*b.second - Wide(a.second)*b.first;\n    }\n    static\
    \ Wide turn(Point a, Point b, Point p) {\n        return (Wide(b.first)-a.first)*(Wide(p.second)-a.second)\n\
    \             - (Wide(b.second)-a.second)*(Wide(p.first)-a.first);\n    }\n  \
    \  static Wide dot(Point p, Wide x, Wide y) {\n        return x*p.first + y*p.second;\n\
    \    }\n\n    // x' = x + eps*y makes lexicographic order strict even on vertical\
    \ edges.\n    // Evaluate each candidate line at the first point of the right\
    \ subtree.\n    struct Line {\n        long long dx, dy;\n        Wide h;\n  \
    \      Line(const Bridge& e, Point s)\n            : dx(1LL*e.b.first-e.a.first),\
    \ dy(1LL*e.b.second-e.a.second),\n              h(turn(e.a, s, e.b)) {}\n    };\n\
    \    static Bridge join(const Node* l, const Node* r, int upper) {\n        const\
    \ Point s = r->first;\n        Prefix a, b;\n        auto down = [upper](const\
    \ Node*& v, Prefix& p, bool right) {\n            if (right) p.add(v->link[upper].shift);\n\
    \            v = v->child[right].get();\n        };\n        while (!l->leaf()\
    \ && !r->leaf()) {\n            Line x(l->link[upper], s), y(r->link[upper], s);\n\
    \            Wide k = Wide(x.dy)*y.dx - Wide(y.dy)*x.dx;\n            Wide h =\
    \ x.h*y.dx - y.h*x.dx;\n            if (!h) h = x.h*y.dy - y.h*x.dy;\n       \
    \     if (upper) { k = -k; h = -h; }\n            // In lower-hull coordinates\
    \ the left support height increases\n            // with slope, the right one\
    \ never increases. Discard one half.\n            if (k < 0) {\n             \
    \   if (h < 0) down(l, a, true);\n                else down(r, b, false);\n  \
    \          } else {\n                if (h >= 0) down(l, a, false);\n        \
    \        else down(r, b, true);\n            }\n        }\n        // At equality\
    \ take the outer endpoints, dropping collinear interiors.\n        while (!l->leaf())\
    \ {\n            const auto& e = l->link[upper];\n            Wide z = turn(e.a,\
    \ e.b, r->first);\n            down(l, a, upper ? z < 0 : z > 0);\n        }\n\
    \        while (!r->leaf()) {\n            const auto& e = r->link[upper];\n \
    \           Wide z = turn(e.a, e.b, l->first);\n            down(r, b, upper ?\
    \ z >= 0 : z <= 0);\n        }\n        return {l->first, r->first, a.rank,\n\
    \                {a.area + det(l->first, r->first) - b.area, a.rank + 1 - b.rank}};\n\
    \    }\n    static void pull(Node& v, int mask = 3) {\n        auto l = v.child[0].get(),\
    \ r = v.child[1].get();\n        v.first = l->first;\n        v.height = 1 + std::max(l->height,\
    \ r->height);\n        for (int d : {0, 1}) if (mask & (1<<d)) v.link[d] = join(l,\
    \ r, d);\n    }\n    static void rotate(Ptr& v, int side) {\n        Ptr t = std::move(v->child[side]);\n\
    \        v->child[side] = std::move(t->child[1-side]);\n        pull(*v);\n  \
    \      t->child[1-side] = std::move(v);\n        v = std::move(t);\n        //\
    \ Caller pulls the new root.\n    }\n    static void fix(Ptr& v, int mask) {\n\
    \        int b = v->balance();\n        if (b > 1 || b < -1) {\n            int\
    \ side = b < 0;\n            if (v->child[side]->balance()*b < 0) {\n        \
    \        rotate(v->child[side], 1-side);\n                pull(*v->child[side]);\n\
    \            }\n            rotate(v, side);\n            mask = 3;\n        }\n\
    \        pull(*v, mask);\n    }\n\n    // Bits 0 and 1 indicate which geometric\
    \ chains may have changed.\n    // A different AVL shape alone does not affect\
    \ a parent's bridge.\n    static int update(Ptr& v, Point p, int delta) {\n  \
    \      if (!v || v->leaf()) {\n            if (v && v->first == p) {\n       \
    \         if ((v->copies += delta) != 0) return 0;\n                v.reset();\n\
    \            } else {\n                if (delta < 0) return -1;\n           \
    \     Ptr t = std::make_unique<Node>(p);\n                if (v) {\n         \
    \           Ptr parent = std::make_unique<Node>(p);\n                    int side\
    \ = v->first < p;\n                    parent->child[side] = std::move(t);\n \
    \                   parent->child[1-side] = std::move(v);\n                  \
    \  pull(*parent);\n                    t = std::move(parent);\n              \
    \  }\n                v = std::move(t);\n            }\n            return 3;\n\
    \        }\n        int side = p >= v->child[1]->first;\n        int height =\
    \ v->child[side]->height;\n        int mask = update(v->child[side], p, delta);\n\
    \        if (mask < 0 || (!mask && height == v->child[side]->height)) return mask;\n\
    \        if (!v->child[side]) {\n            Ptr sibling = std::move(v->child[1-side]);\n\
    \            v = std::move(sibling);\n            return 3;\n        }\n     \
    \   int changed = mask;\n        for (int d : {0, 1}) if (mask & (1<<d)) {\n \
    \           const auto& e = v->link[d];\n            if (e.a < p && p < e.b) {\n\
    \                Wide z = turn(e.a,e.b,p);\n                if (delta < 0 || (d\
    \ ? z <= 0 : z >= 0)) changed ^= 1<<d;\n            }\n        }\n        // Hidden\
    \ points in the right child can still alter the prefix\n        // subtracted\
    \ at b. On the left even the prefix at a is unchanged.\n        fix(v, side ?\
    \ mask : changed);\n        return changed;\n    }\n    void refresh() {\n   \
    \     end[0] = end[1] = {};\n        if (!root) return;\n        auto v = root.get();\n\
    \        while (!v->leaf()) {\n            for (int d : {0, 1}) end[d].add(v->link[d].shift);\n\
    \            v = v->child[1].get();\n        }\n        last = v->first;\n   \
    \ }\n\n    std::optional<Point> support(Wide x, Wide y) const {\n        if (!root)\
    \ return std::nullopt;\n        auto v = root.get();\n        while (!v->leaf())\
    \ {\n            const auto& e = v->link[y > 0];\n            v = v->child[dot(e.a,x,y)\
    \ < dot(e.b,x,y)].get();\n        }\n        return v->first;\n    }\n    // Each\
    \ retained child interval is contiguous. A bridge hidden by an\n    // ancestor\
    \ lies completely to one side of the current search interval.\n    template<class\
    \ Right>\n    Point search(int d, Right right) const {\n        auto v = root.get();\n\
    \        Point lo = v->first, hi = last;\n        while (lo != hi) {\n       \
    \     const auto& e = v->link[d];\n            if (hi <= e.a) v = v->child[0].get();\n\
    \            else if (e.b <= lo) v = v->child[1].get();\n            else if (right(e.a,\
    \ e.b)) {\n                lo = e.b;\n                v = v->child[1].get();\n\
    \            } else {\n                hi = e.a;\n                v = v->child[0].get();\n\
    \            }\n        }\n        return lo;\n    }\n    // Sign relative to\
    \ a chain at the projected abscissa of p.\n    Wide side(Point p, int d) const\
    \ {\n        auto v = root.get();\n        while (!v->leaf()) {\n            const\
    \ auto& e = v->link[d];\n            if (p < e.a) v = v->child[0].get();\n   \
    \         else if (p > e.b) v = v->child[1].get();\n            else return turn(e.a,\
    \ e.b, p);\n        }\n        return 0;\n    }\n    Point contact(Point q, int\
    \ d, bool rightmost) const {\n        return search(d, [=](Point a, Point b) {\n\
    \            Wide z = turn(a,b,q);\n            bool visible = d ? z > 0 : z <\
    \ 0;\n            return rightmost ? (b <= q || visible) : (b <= q && !visible);\n\
    \        });\n    }\n    int rank_on(Point p, int d) const {\n        auto v =\
    \ root.get();\n        int rank = 0;\n        while (!v->leaf()) {\n         \
    \   const auto& e = v->link[d];\n            if (p <= e.a) v = v->child[0].get();\n\
    \            else if (p >= e.b) {\n                rank += e.shift.rank;\n   \
    \             v = v->child[1].get();\n            } else return -1;\n        }\n\
    \        return v->first == p ? rank : -1;\n    }\n    static void emit(const\
    \ Node* v, int d, Point lo, Point hi, std::vector<Point>& out) {\n        if (lo\
    \ == hi) { out.push_back(lo); return; }\n        const auto& e = v->link[d];\n\
    \        if (lo <= e.a) emit(v->child[0].get(), d, lo, std::min(hi,e.a), out);\n\
    \        if (hi >= e.b) emit(v->child[1].get(), d, std::max(lo,e.b), hi, out);\n\
    \    }\n\npublic:\n    int size() const { return total; }\n    bool empty() const\
    \ { return !root; }\n    int count(Point p) const {\n        auto v = root.get();\n\
    \        if (!v) return 0;\n        while (!v->leaf()) v = v->child[p >= v->child[1]->first].get();\n\
    \        return p == v->first ? v->copies : 0;\n    }\n    void insert(Point p)\
    \ {\n        if (update(root, p, 1)) refresh();\n        ++total;\n    }\n   \
    \ bool erase(Point p) {\n        int mask = update(root, p, -1);\n        if (mask\
    \ < 0) return false;\n        if (mask) refresh();\n        --total;\n       \
    \ return true;\n    }\n    int hull_size() const {\n        return root && !root->leaf()\
    \ ? end[0].rank + end[1].rank : int(bool(root));\n    }\n    Wide area2() const\
    \ { return end[0].area - end[1].area; }\n    std::optional<Point> maximum(long\
    \ long a, long long b) const { return support(a,b); }\n    std::optional<Point>\
    \ minimum(long long a, long long b) const {\n        return support(-Wide(a),\
    \ -Wide(b));\n    }\n    // Nonzero normal (a,b). Touching the hull counts as\
    \ intersection.\n    bool intersects(long long a, long long b, Wide c) const {\n\
    \        return root && dot(*minimum(a,b),a,b) <= c && c <= dot(*maximum(a,b),a,b);\n\
    \    }\n    Location locate(Point p) const {\n        if (!root || p < root->first\
    \ || p > last) return Location::outside;\n        Wide l = side(p,0), r = side(p,1);\n\
    \        if (l < 0 || r > 0) return Location::outside;\n        return l && r\
    \ ? Location::inside : Location::boundary;\n    }\n    // For an exterior q, all\
    \ points p satisfy turn(q,first,p) >= 0 and\n    // turn(q,second,p) <= 0. Choose\
    \ the nearer endpoint of a tangent edge.\n    std::optional<Pair> tangents(Point\
    \ q) const {\n        if (!root) return std::nullopt;\n        if (q < root->first)\
    \ return Pair{contact(q,0,true), contact(q,1,true)};\n        if (q > last) return\
    \ Pair{contact(q,1,false), contact(q,0,false)};\n        if (side(q,0) < 0) return\
    \ Pair{contact(q,0,true), contact(q,0,false)};\n        if (side(q,1) > 0) return\
    \ Pair{contact(q,1,false), contact(q,1,true)};\n        return std::nullopt;\n\
    \    }\n    // Zero-based CCW, starting at the lexicographic minimum.\n    std::optional<Point>\
    \ kth(int k) const {\n        int n = hull_size();\n        if (k < 0 || k >=\
    \ n) return std::nullopt;\n        int d = k > end[0].rank;\n        if (d) k\
    \ = n-k;\n        auto v = root.get();\n        while (!v->leaf()) {\n       \
    \     const auto& e = v->link[d];\n            bool right = k > e.cut;\n     \
    \       if (right) k -= e.shift.rank;\n            v = v->child[right].get();\n\
    \        }\n        return v->first;\n    }\n    std::optional<Pair> neighbors(Point\
    \ p) const {\n        int n = hull_size();\n        if (n < 2) return std::nullopt;\n\
    \        int k = rank_on(p,0);\n        if (k < 0) {\n            int j = rank_on(p,1);\n\
    \            if (j < 0) return std::nullopt;\n            k = n-j;\n        }\n\
    \        return Pair{*kth(k ? k-1 : n-1), *kth(k+1 == n ? 0 : k+1)};\n    }\n\
    \    std::vector<Point> vertices() const {\n        std::vector<Point> out;\n\
    \        if (!root) return out;\n        out.reserve(hull_size()+std::size_t(2));\n\
    \        emit(root.get(), 0, root->first, last, out);\n        if (end[1].rank\
    \ > 1) {\n            auto n = out.size();\n            emit(root.get(), 1, root->first,\
    \ last, out);\n            out.pop_back();\n            std::reverse(out.begin()+n,\
    \ out.end());\n            out.pop_back();\n        }\n        return out;\n \
    \   }\n};\n\n} // namespace eez::fast\n#line 9 \"fast/geometry/IndexedDynamicHull.hpp\"\
    \n\nnamespace eez::fast {\n\n// Fully online, including arbitrary erasures. Amortized\
    \ O(log^(3/2) n)\n// updates, worst-case O(log n) geometric queries, O(n) space.\n\
    // See docs/geometry/IndexedDynamicHull.md for the interval index.\nclass IndexedDynamicHull\
    \ {\n    using Hull = DynamicConvexHull;\n    using Blocks = AmortizedDynamicHull<>;\n\
    \    using Block = Blocks::Block;\n    using Owner = Blocks::Owner;\n    using\
    \ Int = long long;\npublic:\n    using Point = Hull::Point;\n    using Pair =\
    \ Hull::Pair;\n    using Wide = Hull::Wide;\n    using Location = Hull::Location;\n\
    \nprivate:\n    static Wide dot(Point p, Wide a, Wide b) { return Hull::dot(p,a,b);\
    \ }\n    static constexpr Int inf = 1LL << 32;\n    struct Slope {\n        Int\
    \ x, y;\n        bool operator<(Slope b) const { return Wide(x)*b.y < Wide(b.x)*y;\
    \ }\n    };\n    struct Range {\n        Slope l{-inf,1}, r{inf,1};\n    };\n\
    \    struct Node {\n        std::vector<Slope> cuts;\n        std::vector<std::unique_ptr<Node>>\
    \ kids;\n        std::map<Point,Range> items;\n        Hull hull;\n\n        int\
    \ child(Slope s) const {\n            return int(std::upper_bound(cuts.begin(),cuts.end(),s)-cuts.begin());\n\
    \        }\n        const Node* descend(Wide x, Wide den) const {\n          \
    \  if (kids.empty()) return nullptr;\n            auto it = std::upper_bound(cuts.begin(),cuts.end(),x,\n\
    \                [den](Wide a, Slope b) { return a*b.y < Wide(b.x)*den; });\n\
    \            return kids[it-cuts.begin()].get();\n        }\n        // Stop at\
    \ the first separator in (l,r], otherwise at a leaf.\n        int route(Range\
    \ a) const {\n            if (kids.empty()) return -1;\n            int i = child(a.l);\n\
    \            return i == child(a.r) ? i : -1;\n        }\n        void put(Point\
    \ p, Range a) {\n            items.emplace(p,a);\n            hull.insert(p);\n\
    \        }\n        void erase(Point p, Range a) {\n            int i = route(a);\n\
    \            if (i >= 0) kids[i]->erase(p,a);\n            else {\n          \
    \      items.erase(p);\n                hull.erase(p);\n            }\n      \
    \  }\n        // Only ranges owned by the splitting node can change owner.\n \
    \       void split(int i) {\n            Node& left = *kids[i];\n            auto\
    \ right = std::make_unique<Node>();\n            Slope s;\n            if (left.kids.empty())\
    \ {\n                std::vector<Slope> keys;\n                keys.reserve(left.items.size());\n\
    \                for (const auto& e : left.items) keys.push_back(e.second.l);\n\
    \                std::sort(keys.begin(),keys.end());\n                s = keys[keys.size()/2];\n\
    \            } else {\n                int m = int(left.cuts.size()/2);\n    \
    \            s = left.cuts[m];\n                right->cuts.assign(left.cuts.begin()+m+1,left.cuts.end());\n\
    \                left.cuts.resize(m);\n                for (int j=m+1; j<int(left.kids.size());\
    \ ++j)\n                    right->kids.push_back(std::move(left.kids[j]));\n\
    \                left.kids.resize(m+1);\n            }\n            for (auto\
    \ it=left.items.begin(); it!=left.items.end();) {\n                auto [p,a]\
    \ = *it;\n                if (a.r < s) { ++it; continue; }\n                (a.l\
    \ < s ? *this : *right).put(p,a);\n                left.hull.erase(p);\n     \
    \           it = left.items.erase(it);\n            }\n            cuts.insert(cuts.begin()+i,s);\n\
    \            kids.insert(kids.begin()+i+1,std::move(right));\n        }\n    \
    \    bool add(Point p, Range a, std::size_t degree, std::size_t limit) {\n   \
    \         int i = route(a);\n            if (i < 0) put(p,a);\n            else\
    \ if (kids[i]->add(p,a,degree,limit)) split(i);\n            return kids.empty()\
    \ ? items.size() > limit : kids.size() > 2*degree;\n        }\n    };\n    struct\
    \ Index {\n        std::unique_ptr<Node> root;\n        std::size_t degree = 0,\
    \ limit = 0, budget = 0, used = 0;\n        void reset(std::size_t b, std::size_t\
    \ blocks, int scale) {\n            root = std::make_unique<Node>();\n       \
    \     degree = b;\n            limit = 4*blocks;\n            budget = 3*std::size_t(scale);\n\
    \            used = 0;\n        }\n        void add(Point p, Range a) {\n    \
    \        if (root->add(p,a,degree,limit)) {\n                auto top = std::make_unique<Node>();\n\
    \                top->kids.push_back(std::move(root));\n                top->split(0);\n\
    \                root = std::move(top);\n            }\n        }\n        void\
    \ copy_from(const Node& v) {\n            for (const auto& [p,a] : v.items) add(p,a);\n\
    \            for (const auto& c : v.kids) copy_from(*c);\n        }\n        void\
    \ insert(Point p, Range a) {\n            // Discard obsolete cuts, keeping the\
    \ tree linear in current n.\n            if (++used > budget) {\n            \
    \    auto old = std::move(root);\n                root = std::make_unique<Node>();\n\
    \                copy_from(*old);\n                used = 1;\n            }\n\
    \            add(p,a);\n        }\n    } index[2];\n\n    std::map<Point,Blocks::Slot>\
    \ data;\n    Owner base;\n    std::vector<std::vector<Owner>> levels;\n    int\
    \ total = 0, scale = 1, changes = 0;\n    std::size_t radix = 2;\n\n    // Consecutive\
    \ vertices exchange optimality at a rational normal.\n    // The unfavourable\
    \ endpoint of a vertical edge has no finite interval.\n    void change(const Block&\
    \ b, int i, int d, bool add) {\n        Point p = b.a[i].p;\n        int sign\
    \ = d ? 1 : -1;\n        Range a;\n        for (int side : {0,1}) {\n        \
    \    int j = b.link(i,d,side);\n            if (j < 0) continue;\n           \
    \ Point q = b.a[j].p;\n            Int dx = Int(q.first)-p.first, dy = sign*(Int(p.second)-q.second);\n\
    \            if (!dx) {\n                if (dy < 0) return;\n            } else\
    \ if (side) a.r = {dy,dx};\n            else a.l = {-dy,-dx};\n        }\n   \
    \     if (add) index[d].insert(p,a);\n        else index[d].root->erase(p,a);\n\
    \    }\n    void register_block(const Block& b, bool add) {\n        for (int\
    \ d : {0,1})\n            for (int i=b.t[0].lo; i>=0; i=b.link(i,d,1)) change(b,i,d,add);\n\
    \    }\n    void remove(Block& b, int id) {\n        Point p = b.a[id].p;\n  \
    \      int l[2]{}, r[2]{};\n        bool active[2];\n        for (int d : {0,1})\
    \ {\n            active[d] = b.search(d,[=](Point,Point y) { return y <= p; })\
    \ == id;\n            if (!active[d]) continue;\n            l[d] = b.link(id,d,0);\n\
    \            r[d] = b.link(id,d,1);\n            for (int i : {l[d],id,r[d]})\
    \ if (i >= 0) change(b,i,d,false);\n        }\n        b.erase(id);\n        //\
    \ Surviving vertices persist. Only the two old neighbours and\n        // newly\
    \ exposed vertices in the gap need new intervals.\n        for (int d : {0,1})\
    \ if (active[d]) {\n            int i = l[d] < 0 ? b.t[0].lo : l[d];\n       \
    \     for (; i>=0; i=b.link(i,d,1)) {\n                change(b,i,d,true);\n \
    \               if (i == r[d]) break;\n            }\n        }\n    }\n    Owner\
    \ make(std::vector<Point>& points) {\n        if (points.empty()) return {};\n\
    \        std::sort(points.begin(),points.end());\n        Owner b = std::make_unique<Block>();\n\
    \        b->a.reserve(points.size());\n        for (Point p : points) {\n    \
    \        auto& slot = data.find(p)->second;\n            slot.block = b.get();\n\
    \            slot.index = int(b->a.size());\n            b->a.push_back({p});\n\
    \        }\n        b->t.resize(2*points.size()-1);\n        b->build(0,0,int(points.size()));\n\
    \        register_block(*b,true);\n        return b;\n    }\n    // End an epoch\
    \ after ceil(scale/2) distinct-coordinate changes.\n    // Base points never enter\
    \ the carry schedule during this epoch.\n    void rebuild() {\n        levels.clear();\n\
    \        base.reset();\n        changes = 0;\n        scale = std::max(1,int(data.size()));\n\
    \        unsigned bits = std::bit_width(unsigned(scale));\n        unsigned log_b\
    \ = 1;\n        while (4*log_b*log_b < bits) ++log_b;\n        radix = std::size_t(1)\
    \ << log_b;\n        levels.resize((bits+log_b-1)/log_b);\n        for (auto&\
    \ tree : index)\n            tree.reset(radix,1+levels.size()*(radix-1),scale);\n\
    \        std::vector<Point> points;\n        points.reserve(data.size());\n  \
    \      for (auto& entry : data) points.push_back(entry.first);\n        base =\
    \ make(points);\n    }\n    bool expired() { return ++changes >= scale - scale/2;\
    \ }\n    void carry(Point p) {\n        std::vector<Point> points{p};\n      \
    \  for (auto& row : levels) {\n            if (row.size()+1 < radix) {\n     \
    \           row.push_back(make(points));\n                return;\n          \
    \  }\n            for (auto& b : row) {\n                register_block(*b,false);\n\
    \                b->append(points);\n            }\n            row.clear();\n\
    \        }\n        // radix^levels.size() > scale, so the current epoch cannot\
    \ overflow.\n        rebuild();\n    }\n\n    Pair face(int d, Wide x, Wide y)\
    \ const {\n        Pair ans{};\n        bool any = false;\n        auto take =\
    \ [&](Point p) {\n            if (!any || dot(p,x,y) > dot(ans.first,x,y)) ans\
    \ = {p,p};\n            else if (dot(p,x,y) == dot(ans.first,x,y)) {\n       \
    \         ans.first = std::min(ans.first,p);\n                ans.second = std::max(ans.second,p);\n\
    \            }\n            any = true;\n        };\n        for (const Node*\
    \ v=index[d].root.get(); v; v=v->descend(x,d ? y : -y)) {\n            const Hull&\
    \ h = v->hull;\n            if (h.empty()) continue;\n            take(*h.support(x,y));\n\
    \            take(h.search(d,[=](Point p,Point q) { return dot(p,x,y) <= dot(q,x,y);\
    \ }));\n        }\n        return ans;\n    }\n    std::optional<Point> support(Wide\
    \ x, Wide y) const {\n        if (data.empty()) return std::nullopt;\n       \
    \ if (!y) return x <= 0 ? data.begin()->first : face(0,inf,-1).first;\n      \
    \  return face(y>0,x,y).first;\n    }\n\n    // Intersect (p-q).(t,sign) <= 0\
    \ over a secondary hull. At an\n    // exterior point or a vertex, two extreme\
    \ rays generate the cone.\n    static bool clip(const Hull& h, Point q, int d,\
    \ Slope& lo, Slope& hi) {\n        if (h.empty()) return true;\n        auto cut\
    \ = [&](Point p) {\n            Int x = Int(p.first)-q.first, y = (d ? 1 : -1)*(Int(q.second)-p.second);\n\
    \            if (!x) return y >= 0;\n            if (x > 0) hi = std::min(hi,Slope{y,x});\n\
    \            else lo = std::max(lo,Slope{-y,-x});\n            return !(hi < lo);\n\
    \        };\n        if (h.size() == 1) return cut(h.last);\n        if (auto\
    \ t = h.tangents(q)) return cut(t->first) && cut(t->second);\n        if (auto\
    \ n = h.neighbors(q)) return cut(n->first) && cut(n->second);\n        // A nonvertex\
    \ boundary point allows only an edge normal.\n        Point a = h.search(d,[=](Point,Point\
    \ b) { return b <= q; });\n        auto n = *h.neighbors(a);\n        Point b\
    \ = d ? n.first : n.second;\n        return a < q && q < b && a.first != b.first\
    \ && !Hull::turn(a,b,q)\n            && cut(a) && cut(b);\n    }\n    bool feasible(Point\
    \ q, int d, Slope& lo, Slope& hi) const {\n        int sign = d ? 1 : -1;\n  \
    \      for (int side : {0,1}) {\n            Slope l{-inf,1}, r{inf,1};\n    \
    \        // At every separator the path so far already contains a\n          \
    \  // global maximizer. No feasible endpoint can skip such a cut.\n          \
    \  for (const Node* v=index[d].root.get(); v;) {\n                if (!clip(v->hull,q,d,l,r))\
    \ return false;\n                Slope t = side ? r : l;\n                v =\
    \ v->descend(t.x,t.y);\n            }\n            Slope t = side ? r : l;\n \
    \           if (dot(face(d,t.x,sign*t.y).first,t.x,sign*t.y) > dot(q,t.x,sign*t.y))\n\
    \                return false;\n            (side ? hi : lo) = t;\n        }\n\
    \        return !(hi < lo);\n    }\n\n    struct View {\n        Location where\
    \ = Location::inside;\n        Pair contacts{};\n        bool vertex = false;\n\
    \    };\n    View inspect(Point q) const {\n        View z;\n        if (data.empty())\
    \ { z.where = Location::outside; return z; }\n        auto touch = [&](Pair f,\
    \ Int x, Int y) {\n            if (dot(f.first,x,y) != dot(q,x,y)) return;\n \
    \           if (z.where == Location::inside) z.where = Location::boundary;\n \
    \           for (Point p : {f.first,f.second}) if (p != q) {\n               \
    \ // For a supporting edge, retain the endpoint nearest q on\n               \
    \ // the exterior, and the other endpoint if q is a vertex.\n                Point\
    \ other = p == f.first ? f.second : f.first;\n                if (other != q &&\
    \ p != other && std::min(p,q) <= other && other <= std::max(p,q))\n          \
    \          continue;\n                Wide dir = Wide(x)*(Int(p.second)-q.second)\
    \ - Wide(y)*(Int(p.first)-q.first);\n                (dir > 0 ? z.contacts.first\
    \ : z.contacts.second) = p;\n            }\n        };\n        for (int d : {0,1})\
    \ {\n            Slope lo{-inf,1}, hi{inf,1};\n            if (!feasible(q,d,lo,hi))\
    \ continue;\n            int s = d ? 1 : -1;\n            if (lo < hi) {\n   \
    \             Int x = lo.x+hi.x, y = s*(lo.y+hi.y);\n                if (face(d,x,y).first\
    \ == q) z.vertex = true;\n                else z.where = Location::outside;\n\
    \            }\n            for (auto t : {lo,hi}) touch(face(d,t.x,s*t.y),t.x,s*t.y);\n\
    \        }\n        // All finite breakpoints have magnitude < 2^32. At the two\n\
    \        // horizontal normals the full support face can be vertical.\n      \
    \  for (int s : {-1,1}) {\n            auto p = s < 0 ? data.begin()->first :\
    \ data.rbegin()->first;\n            if (q.first == p.first)\n               \
    \ touch({face(0,s*inf,-1).first,face(1,s*inf,1).first},s,0);\n        }\n    \
    \    return z;\n    }\n\npublic:\n    int size() const { return total; }\n   \
    \ bool empty() const { return data.empty(); }\n    int count(Point p) const {\n\
    \        auto i = data.find(p);\n        return i == data.end() ? 0 : i->second.count;\n\
    \    }\n    void insert(Point p) {\n        ++total;\n        if (++data[p].count\
    \ > 1) return;\n        if (expired()) rebuild();\n        else carry(p);\n  \
    \  }\n    bool erase(Point p) {\n        auto i = data.find(p);\n        if (i\
    \ == data.end()) return false;\n        --total;\n        if (--i->second.count\
    \ == 0) {\n            auto s = i->second;\n            data.erase(i);\n     \
    \       if (expired()) rebuild();\n            else remove(*s.block,s.index);\n\
    \        }\n        return true;\n    }\n    std::optional<Point> maximum(long\
    \ long x, long long y) const { return support(x,y); }\n    std::optional<Point>\
    \ minimum(long long x, long long y) const {\n        return support(-Wide(x),-Wide(y));\n\
    \    }\n    bool intersects(long long x, long long y, Wide c) const {\n      \
    \  return !empty() && dot(*minimum(x,y),x,y) <= c && c <= dot(*maximum(x,y),x,y);\n\
    \    }\n    Location locate(Point q) const { return inspect(q).where; }\n    std::optional<Pair>\
    \ tangents(Point q) const {\n        auto v = inspect(q);\n        if (v.where\
    \ != Location::outside || empty()) return std::nullopt;\n        return v.contacts;\n\
    \    }\n    std::optional<Pair> neighbors(Point p) const {\n        if (empty()\
    \ || data.begin()->first == data.rbegin()->first) return std::nullopt;\n     \
    \   auto v = inspect(p);\n        if (!v.vertex) return std::nullopt;\n      \
    \  return Pair{v.contacts.second,v.contacts.first};\n    }\n    // For bulk output,\
    \ iterating the already sorted dictionary is linear.\n    std::vector<Point> vertices()\
    \ const {\n        std::vector<Point> p;\n        p.reserve(data.size());\n  \
    \      for (auto& entry : data) p.push_back(entry.first);\n        return Blocks::scan(p);\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/IndexedDynamicHull.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/IndexedDynamicHull.hpp.html\n\
    #include \"AmortizedDynamicHull.hpp\"\n#include \"DynamicConvexHull.hpp\"\n#include\
    \ <bit>\n#include <map>\n#include <memory>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Fully online, including arbitrary erasures. Amortized O(log^(3/2) n)\n\
    // updates, worst-case O(log n) geometric queries, O(n) space.\n// See docs/geometry/IndexedDynamicHull.md\
    \ for the interval index.\nclass IndexedDynamicHull {\n    using Hull = DynamicConvexHull;\n\
    \    using Blocks = AmortizedDynamicHull<>;\n    using Block = Blocks::Block;\n\
    \    using Owner = Blocks::Owner;\n    using Int = long long;\npublic:\n    using\
    \ Point = Hull::Point;\n    using Pair = Hull::Pair;\n    using Wide = Hull::Wide;\n\
    \    using Location = Hull::Location;\n\nprivate:\n    static Wide dot(Point p,\
    \ Wide a, Wide b) { return Hull::dot(p,a,b); }\n    static constexpr Int inf =\
    \ 1LL << 32;\n    struct Slope {\n        Int x, y;\n        bool operator<(Slope\
    \ b) const { return Wide(x)*b.y < Wide(b.x)*y; }\n    };\n    struct Range {\n\
    \        Slope l{-inf,1}, r{inf,1};\n    };\n    struct Node {\n        std::vector<Slope>\
    \ cuts;\n        std::vector<std::unique_ptr<Node>> kids;\n        std::map<Point,Range>\
    \ items;\n        Hull hull;\n\n        int child(Slope s) const {\n         \
    \   return int(std::upper_bound(cuts.begin(),cuts.end(),s)-cuts.begin());\n  \
    \      }\n        const Node* descend(Wide x, Wide den) const {\n            if\
    \ (kids.empty()) return nullptr;\n            auto it = std::upper_bound(cuts.begin(),cuts.end(),x,\n\
    \                [den](Wide a, Slope b) { return a*b.y < Wide(b.x)*den; });\n\
    \            return kids[it-cuts.begin()].get();\n        }\n        // Stop at\
    \ the first separator in (l,r], otherwise at a leaf.\n        int route(Range\
    \ a) const {\n            if (kids.empty()) return -1;\n            int i = child(a.l);\n\
    \            return i == child(a.r) ? i : -1;\n        }\n        void put(Point\
    \ p, Range a) {\n            items.emplace(p,a);\n            hull.insert(p);\n\
    \        }\n        void erase(Point p, Range a) {\n            int i = route(a);\n\
    \            if (i >= 0) kids[i]->erase(p,a);\n            else {\n          \
    \      items.erase(p);\n                hull.erase(p);\n            }\n      \
    \  }\n        // Only ranges owned by the splitting node can change owner.\n \
    \       void split(int i) {\n            Node& left = *kids[i];\n            auto\
    \ right = std::make_unique<Node>();\n            Slope s;\n            if (left.kids.empty())\
    \ {\n                std::vector<Slope> keys;\n                keys.reserve(left.items.size());\n\
    \                for (const auto& e : left.items) keys.push_back(e.second.l);\n\
    \                std::sort(keys.begin(),keys.end());\n                s = keys[keys.size()/2];\n\
    \            } else {\n                int m = int(left.cuts.size()/2);\n    \
    \            s = left.cuts[m];\n                right->cuts.assign(left.cuts.begin()+m+1,left.cuts.end());\n\
    \                left.cuts.resize(m);\n                for (int j=m+1; j<int(left.kids.size());\
    \ ++j)\n                    right->kids.push_back(std::move(left.kids[j]));\n\
    \                left.kids.resize(m+1);\n            }\n            for (auto\
    \ it=left.items.begin(); it!=left.items.end();) {\n                auto [p,a]\
    \ = *it;\n                if (a.r < s) { ++it; continue; }\n                (a.l\
    \ < s ? *this : *right).put(p,a);\n                left.hull.erase(p);\n     \
    \           it = left.items.erase(it);\n            }\n            cuts.insert(cuts.begin()+i,s);\n\
    \            kids.insert(kids.begin()+i+1,std::move(right));\n        }\n    \
    \    bool add(Point p, Range a, std::size_t degree, std::size_t limit) {\n   \
    \         int i = route(a);\n            if (i < 0) put(p,a);\n            else\
    \ if (kids[i]->add(p,a,degree,limit)) split(i);\n            return kids.empty()\
    \ ? items.size() > limit : kids.size() > 2*degree;\n        }\n    };\n    struct\
    \ Index {\n        std::unique_ptr<Node> root;\n        std::size_t degree = 0,\
    \ limit = 0, budget = 0, used = 0;\n        void reset(std::size_t b, std::size_t\
    \ blocks, int scale) {\n            root = std::make_unique<Node>();\n       \
    \     degree = b;\n            limit = 4*blocks;\n            budget = 3*std::size_t(scale);\n\
    \            used = 0;\n        }\n        void add(Point p, Range a) {\n    \
    \        if (root->add(p,a,degree,limit)) {\n                auto top = std::make_unique<Node>();\n\
    \                top->kids.push_back(std::move(root));\n                top->split(0);\n\
    \                root = std::move(top);\n            }\n        }\n        void\
    \ copy_from(const Node& v) {\n            for (const auto& [p,a] : v.items) add(p,a);\n\
    \            for (const auto& c : v.kids) copy_from(*c);\n        }\n        void\
    \ insert(Point p, Range a) {\n            // Discard obsolete cuts, keeping the\
    \ tree linear in current n.\n            if (++used > budget) {\n            \
    \    auto old = std::move(root);\n                root = std::make_unique<Node>();\n\
    \                copy_from(*old);\n                used = 1;\n            }\n\
    \            add(p,a);\n        }\n    } index[2];\n\n    std::map<Point,Blocks::Slot>\
    \ data;\n    Owner base;\n    std::vector<std::vector<Owner>> levels;\n    int\
    \ total = 0, scale = 1, changes = 0;\n    std::size_t radix = 2;\n\n    // Consecutive\
    \ vertices exchange optimality at a rational normal.\n    // The unfavourable\
    \ endpoint of a vertical edge has no finite interval.\n    void change(const Block&\
    \ b, int i, int d, bool add) {\n        Point p = b.a[i].p;\n        int sign\
    \ = d ? 1 : -1;\n        Range a;\n        for (int side : {0,1}) {\n        \
    \    int j = b.link(i,d,side);\n            if (j < 0) continue;\n           \
    \ Point q = b.a[j].p;\n            Int dx = Int(q.first)-p.first, dy = sign*(Int(p.second)-q.second);\n\
    \            if (!dx) {\n                if (dy < 0) return;\n            } else\
    \ if (side) a.r = {dy,dx};\n            else a.l = {-dy,-dx};\n        }\n   \
    \     if (add) index[d].insert(p,a);\n        else index[d].root->erase(p,a);\n\
    \    }\n    void register_block(const Block& b, bool add) {\n        for (int\
    \ d : {0,1})\n            for (int i=b.t[0].lo; i>=0; i=b.link(i,d,1)) change(b,i,d,add);\n\
    \    }\n    void remove(Block& b, int id) {\n        Point p = b.a[id].p;\n  \
    \      int l[2]{}, r[2]{};\n        bool active[2];\n        for (int d : {0,1})\
    \ {\n            active[d] = b.search(d,[=](Point,Point y) { return y <= p; })\
    \ == id;\n            if (!active[d]) continue;\n            l[d] = b.link(id,d,0);\n\
    \            r[d] = b.link(id,d,1);\n            for (int i : {l[d],id,r[d]})\
    \ if (i >= 0) change(b,i,d,false);\n        }\n        b.erase(id);\n        //\
    \ Surviving vertices persist. Only the two old neighbours and\n        // newly\
    \ exposed vertices in the gap need new intervals.\n        for (int d : {0,1})\
    \ if (active[d]) {\n            int i = l[d] < 0 ? b.t[0].lo : l[d];\n       \
    \     for (; i>=0; i=b.link(i,d,1)) {\n                change(b,i,d,true);\n \
    \               if (i == r[d]) break;\n            }\n        }\n    }\n    Owner\
    \ make(std::vector<Point>& points) {\n        if (points.empty()) return {};\n\
    \        std::sort(points.begin(),points.end());\n        Owner b = std::make_unique<Block>();\n\
    \        b->a.reserve(points.size());\n        for (Point p : points) {\n    \
    \        auto& slot = data.find(p)->second;\n            slot.block = b.get();\n\
    \            slot.index = int(b->a.size());\n            b->a.push_back({p});\n\
    \        }\n        b->t.resize(2*points.size()-1);\n        b->build(0,0,int(points.size()));\n\
    \        register_block(*b,true);\n        return b;\n    }\n    // End an epoch\
    \ after ceil(scale/2) distinct-coordinate changes.\n    // Base points never enter\
    \ the carry schedule during this epoch.\n    void rebuild() {\n        levels.clear();\n\
    \        base.reset();\n        changes = 0;\n        scale = std::max(1,int(data.size()));\n\
    \        unsigned bits = std::bit_width(unsigned(scale));\n        unsigned log_b\
    \ = 1;\n        while (4*log_b*log_b < bits) ++log_b;\n        radix = std::size_t(1)\
    \ << log_b;\n        levels.resize((bits+log_b-1)/log_b);\n        for (auto&\
    \ tree : index)\n            tree.reset(radix,1+levels.size()*(radix-1),scale);\n\
    \        std::vector<Point> points;\n        points.reserve(data.size());\n  \
    \      for (auto& entry : data) points.push_back(entry.first);\n        base =\
    \ make(points);\n    }\n    bool expired() { return ++changes >= scale - scale/2;\
    \ }\n    void carry(Point p) {\n        std::vector<Point> points{p};\n      \
    \  for (auto& row : levels) {\n            if (row.size()+1 < radix) {\n     \
    \           row.push_back(make(points));\n                return;\n          \
    \  }\n            for (auto& b : row) {\n                register_block(*b,false);\n\
    \                b->append(points);\n            }\n            row.clear();\n\
    \        }\n        // radix^levels.size() > scale, so the current epoch cannot\
    \ overflow.\n        rebuild();\n    }\n\n    Pair face(int d, Wide x, Wide y)\
    \ const {\n        Pair ans{};\n        bool any = false;\n        auto take =\
    \ [&](Point p) {\n            if (!any || dot(p,x,y) > dot(ans.first,x,y)) ans\
    \ = {p,p};\n            else if (dot(p,x,y) == dot(ans.first,x,y)) {\n       \
    \         ans.first = std::min(ans.first,p);\n                ans.second = std::max(ans.second,p);\n\
    \            }\n            any = true;\n        };\n        for (const Node*\
    \ v=index[d].root.get(); v; v=v->descend(x,d ? y : -y)) {\n            const Hull&\
    \ h = v->hull;\n            if (h.empty()) continue;\n            take(*h.support(x,y));\n\
    \            take(h.search(d,[=](Point p,Point q) { return dot(p,x,y) <= dot(q,x,y);\
    \ }));\n        }\n        return ans;\n    }\n    std::optional<Point> support(Wide\
    \ x, Wide y) const {\n        if (data.empty()) return std::nullopt;\n       \
    \ if (!y) return x <= 0 ? data.begin()->first : face(0,inf,-1).first;\n      \
    \  return face(y>0,x,y).first;\n    }\n\n    // Intersect (p-q).(t,sign) <= 0\
    \ over a secondary hull. At an\n    // exterior point or a vertex, two extreme\
    \ rays generate the cone.\n    static bool clip(const Hull& h, Point q, int d,\
    \ Slope& lo, Slope& hi) {\n        if (h.empty()) return true;\n        auto cut\
    \ = [&](Point p) {\n            Int x = Int(p.first)-q.first, y = (d ? 1 : -1)*(Int(q.second)-p.second);\n\
    \            if (!x) return y >= 0;\n            if (x > 0) hi = std::min(hi,Slope{y,x});\n\
    \            else lo = std::max(lo,Slope{-y,-x});\n            return !(hi < lo);\n\
    \        };\n        if (h.size() == 1) return cut(h.last);\n        if (auto\
    \ t = h.tangents(q)) return cut(t->first) && cut(t->second);\n        if (auto\
    \ n = h.neighbors(q)) return cut(n->first) && cut(n->second);\n        // A nonvertex\
    \ boundary point allows only an edge normal.\n        Point a = h.search(d,[=](Point,Point\
    \ b) { return b <= q; });\n        auto n = *h.neighbors(a);\n        Point b\
    \ = d ? n.first : n.second;\n        return a < q && q < b && a.first != b.first\
    \ && !Hull::turn(a,b,q)\n            && cut(a) && cut(b);\n    }\n    bool feasible(Point\
    \ q, int d, Slope& lo, Slope& hi) const {\n        int sign = d ? 1 : -1;\n  \
    \      for (int side : {0,1}) {\n            Slope l{-inf,1}, r{inf,1};\n    \
    \        // At every separator the path so far already contains a\n          \
    \  // global maximizer. No feasible endpoint can skip such a cut.\n          \
    \  for (const Node* v=index[d].root.get(); v;) {\n                if (!clip(v->hull,q,d,l,r))\
    \ return false;\n                Slope t = side ? r : l;\n                v =\
    \ v->descend(t.x,t.y);\n            }\n            Slope t = side ? r : l;\n \
    \           if (dot(face(d,t.x,sign*t.y).first,t.x,sign*t.y) > dot(q,t.x,sign*t.y))\n\
    \                return false;\n            (side ? hi : lo) = t;\n        }\n\
    \        return !(hi < lo);\n    }\n\n    struct View {\n        Location where\
    \ = Location::inside;\n        Pair contacts{};\n        bool vertex = false;\n\
    \    };\n    View inspect(Point q) const {\n        View z;\n        if (data.empty())\
    \ { z.where = Location::outside; return z; }\n        auto touch = [&](Pair f,\
    \ Int x, Int y) {\n            if (dot(f.first,x,y) != dot(q,x,y)) return;\n \
    \           if (z.where == Location::inside) z.where = Location::boundary;\n \
    \           for (Point p : {f.first,f.second}) if (p != q) {\n               \
    \ // For a supporting edge, retain the endpoint nearest q on\n               \
    \ // the exterior, and the other endpoint if q is a vertex.\n                Point\
    \ other = p == f.first ? f.second : f.first;\n                if (other != q &&\
    \ p != other && std::min(p,q) <= other && other <= std::max(p,q))\n          \
    \          continue;\n                Wide dir = Wide(x)*(Int(p.second)-q.second)\
    \ - Wide(y)*(Int(p.first)-q.first);\n                (dir > 0 ? z.contacts.first\
    \ : z.contacts.second) = p;\n            }\n        };\n        for (int d : {0,1})\
    \ {\n            Slope lo{-inf,1}, hi{inf,1};\n            if (!feasible(q,d,lo,hi))\
    \ continue;\n            int s = d ? 1 : -1;\n            if (lo < hi) {\n   \
    \             Int x = lo.x+hi.x, y = s*(lo.y+hi.y);\n                if (face(d,x,y).first\
    \ == q) z.vertex = true;\n                else z.where = Location::outside;\n\
    \            }\n            for (auto t : {lo,hi}) touch(face(d,t.x,s*t.y),t.x,s*t.y);\n\
    \        }\n        // All finite breakpoints have magnitude < 2^32. At the two\n\
    \        // horizontal normals the full support face can be vertical.\n      \
    \  for (int s : {-1,1}) {\n            auto p = s < 0 ? data.begin()->first :\
    \ data.rbegin()->first;\n            if (q.first == p.first)\n               \
    \ touch({face(0,s*inf,-1).first,face(1,s*inf,1).first},s,0);\n        }\n    \
    \    return z;\n    }\n\npublic:\n    int size() const { return total; }\n   \
    \ bool empty() const { return data.empty(); }\n    int count(Point p) const {\n\
    \        auto i = data.find(p);\n        return i == data.end() ? 0 : i->second.count;\n\
    \    }\n    void insert(Point p) {\n        ++total;\n        if (++data[p].count\
    \ > 1) return;\n        if (expired()) rebuild();\n        else carry(p);\n  \
    \  }\n    bool erase(Point p) {\n        auto i = data.find(p);\n        if (i\
    \ == data.end()) return false;\n        --total;\n        if (--i->second.count\
    \ == 0) {\n            auto s = i->second;\n            data.erase(i);\n     \
    \       if (expired()) rebuild();\n            else remove(*s.block,s.index);\n\
    \        }\n        return true;\n    }\n    std::optional<Point> maximum(long\
    \ long x, long long y) const { return support(x,y); }\n    std::optional<Point>\
    \ minimum(long long x, long long y) const {\n        return support(-Wide(x),-Wide(y));\n\
    \    }\n    bool intersects(long long x, long long y, Wide c) const {\n      \
    \  return !empty() && dot(*minimum(x,y),x,y) <= c && c <= dot(*maximum(x,y),x,y);\n\
    \    }\n    Location locate(Point q) const { return inspect(q).where; }\n    std::optional<Pair>\
    \ tangents(Point q) const {\n        auto v = inspect(q);\n        if (v.where\
    \ != Location::outside || empty()) return std::nullopt;\n        return v.contacts;\n\
    \    }\n    std::optional<Pair> neighbors(Point p) const {\n        if (empty()\
    \ || data.begin()->first == data.rbegin()->first) return std::nullopt;\n     \
    \   auto v = inspect(p);\n        if (!v.vertex) return std::nullopt;\n      \
    \  return Pair{v.contacts.second,v.contacts.first};\n    }\n    // For bulk output,\
    \ iterating the already sorted dictionary is linear.\n    std::vector<Point> vertices()\
    \ const {\n        std::vector<Point> p;\n        p.reserve(data.size());\n  \
    \      for (auto& entry : data) p.push_back(entry.first);\n        return Blocks::scan(p);\n\
    \    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - fast/geometry/AmortizedDynamicHull.hpp
  - fast/geometry/DynamicConvexHull.hpp
  isVerificationFile: false
  path: fast/geometry/IndexedDynamicHull.hpp
  requiredBy:
  - tests/indexed_dynamic_hull.cpp
  - tests/integer_line_envelope.cpp
  timestamp: '2026-12-22 00:03:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/IndexedDynamicHull.hpp
layout: document
title: "\u524A\u9664\u6642\u523B\u304C\u672A\u77E5\u306E\u52D5\u7684\u51F8\u5305\u3092\
  \u511F\u5374 O(log^(3/2) N) \u3067\u66F4\u65B0\u3059\u308B (IndexedDynamicHull)"
---

直前の答えに応じて点を追加・削除し、毎回、指定方向の最大点や外部点からの接点を求められます。
座標の事前登録も削除時刻の指定も不要です。例えば直線 y = ax + b を点 (a,b) として追加すれば、
`minimum(x,1)` が最小値を達成する直線を返し、その直線をすぐに削除できます。

| クラス | 更新 | 支持点・接線など | 特徴 |
| --- | --- | --- | --- |
| IndexedDynamicHull | 償却 O(log^(3/2) N) | 最悪 O(log N) | 完全オンライン。再構築あり |
| [DynamicConvexHull](https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html) | 最悪 O(log² N) | 最悪 O(log N) | 面積・頂点数・k 番目にも対応 |
| [AmortizedDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html)（既定値） | 償却 O(log N) | 最悪 O(N^(1/8) log N) | 問い合わせが少ない場合 |
| [ScheduledDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/ScheduledDynamicHull.hpp.html) | 償却 O(log N) | 最悪 O(log N) | 挿入時に失効時刻が必要 |

空間は O(N) です。本クラスは索引のために複数の凸包を持ち、1 回の更新で全点を作り直す場合があります。
計算量の上界を改善したもので、実行時間やメモリ使用量は入力に依存します。

```cpp
#include "fast/geometry/IndexedDynamicHull.hpp"
#include <cassert>

int main() {
    using Hull = eez::fast::IndexedDynamicHull;
    using P = Hull::Point;
    Hull h;
    h.insert({2,1});
    h.insert({0,5});
    h.insert({-1,7});
    P line = *h.minimum(3,1);
    assert(line == P(-1,7));
    h.erase(line);
    assert(h.minimum(3,1) == P(0,5));
    h.insert({2,1});
    assert(h.count({2,1}) == 2);
    assert(h.locate({1,3}) == Hull::Location::boundary);
}
```

## API

`eez::fast::IndexedDynamicHull`。N は現在の異なる座標数です。

- `Point` は `std::pair<std::int32_t,std::int32_t>`。問い合わせ点も同じ範囲です。
  重複込みの点数を int に収めてください。外積や内積は符号付き 128 bit の `Wide` で計算します。
- `insert(p)` は 1 個追加、`erase(p)` は 1 個削除し成功時に true。存在しない座標の削除は false。
  ともに償却 O(log^(3/2) N)。`count(p)` は多重度を O(log N)、`size()` と `empty()` は総数と空判定を O(1) で返します。
- `maximum(a,b)` と `minimum(a,b)` は ax+by の最大点と最小点を最悪 O(log N) で返します。
  同点は辞書順最小、空集合では nullopt。a,b は符号付き 64 bit です。
- `intersects(a,b,c)` は直線 ax+by=c と凸包が接触または交差するかを最悪 O(log N) で返します。
  (a,b) ≠ (0,0)、c は Wide です。
- `locate(q)` は `Location::outside`、`boundary`、`inside` のどれかを最悪 O(log N) で返します。
  点と線分ではその上が境界です。
- `tangents(q)` は外部点からの接点対 (u,v) を最悪 O(log N) で返します。
  全点 p で (u−q)×(p−q) ≥ 0、(v−q)×(p−q) ≤ 0。辺が接する場合は近い端を選びます。
  空集合、内部、境界では nullopt です。
- `neighbors(p)` は反時計回りの直前・直後の頂点を最悪 O(log N) で返します。
  頂点でない場合と 1 点以下は nullopt。線分の端ではもう一方の端を 2 回返します。
- `vertices()` は辞書順最小から反時計回りの全頂点を O(N) で返します。
  辺の途中の点と重複は除き、始点を末尾に重ねません。

## 構成と計算量

[Jacob・Brodal, Dynamic Planar Convex Hull](https://arxiv.org/abs/1902.11169) の
§3.3、§3.6、§3.7 を参考にしています。ここでは削除専用ブロックと各節点の凸包に既存の実装を使い、
分岐数を調整します。論文の更新償却 O(log N) に必要な併合構造までは実装していません。

### 削除専用ブロック

全体再構築時の N を S（最小 1）とし、この時点の点を 1 ブロックにします。
新規座標の追加と最後の 1 個の削除を合わせて ⌈S/2⌉ 回行ったら再構築します。
この間、N と S は定数倍の範囲で一致します。多重度だけの変更は辞書の更新で済みます。

L を S のビット数、b = ⌈√L / 2⌉、B = 2^b、K = ⌈L/b⌉ とします。
追加点を B 進カウンタで管理し、同じ桁に B ブロック集まると、生存点を次の桁にまとめます。
削除でカウンタは戻しません。B^K > S なので、同時に存在するブロック数は C = 1 + K(B−1) 以下です。

[AmortizedDynamicHull の削除専用木](https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html) では、m 点の構築と廃棄までの全削除に
合計 O(m log m) 時間かかります。削除により一度凸鎖に現れた点は自身の削除まで残ります。
削除点が鎖上なら、両隣と新たに現れた点の区間だけを更新します。従って、各ブロックで
構築・廃棄も含めた区間の登録・解除は合計 O(m) 回です。

### 支持方向の区間木

符号 s = ±1 ごとに、各ブロックで tx + sy を最大にする点を t の区間で管理します。
隣り合う頂点で値が一致する t が切り替わりの境界です。縦辺では有利な端だけを採用し、
有限の境界はすべて絶対値が 2^32 未満なので、両端に ±2^32 を使えます。これを越える方向も
同じ端の葉に降ります。各ブロックの区間は内部が互いに素で、境界では両方の端点を候補にします。

区間 [l,r] は、l < u ≤ r を満たす分割値 u を持つ最初の節点に置きます。
該当しなければ両端が属する同じ子に降り、最後は葉に置きます。分割値と等しいときは右に降ります。
各節点は自身の登録点の [DynamicConvexHull](https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html) を持ちます。
t を含む区間はすべて探索路上にあります。他の区間の点も生存点なので、経路上の凸包で
最大値を取れば正解です。同点の両端を得るには、同値のときに進む側を変えて 2 回探索します。

- 葉が 4C 点を超えたら左端の中央値で分割します。同じ左端は高々 C 個なので、
  分割直後の各葉は高々 3C 点です。次に分割するまで Ω(C) 件の追加が必要です。
- 内部節点の子が 2B 個を超えたら中央の分割値を親に移します。各分割値をまたぐ区間は
  1 ブロックにつき高々 1 個なので、内部節点の登録点は O(BC) 個です。
  分割時に再配置するのは分割した節点自身の登録点だけです。子孫の区間は分割値をまたぎません。
- 空いた節点は残し、各索引で 3S 件の登録ごとに生存区間だけを再登録します。
  この再登録は O(S) 件なので、登録総数を定数倍しか増やしません。葉の数と空間は O(S) です。

空の木から R 件の登録に対し、葉の分割は O(R/C) 回です。根以外の内部節点は B 個以上の子を持ち、
内部節点の分割ごとに内部節点数が増えるため、内部の分割は O(R/(BC)) 回です。
従って分割に伴う再配置は合計 O(R) 件です。中央値のソートも 1 件あたり O(log C) で賄えます。

木の高さは O(log_B S) = O(√L)、各節点の探索は O(log(BC)) = O(√L) です。
索引への登録・解除では探索路と 1 個の凸包の更新 O(log²(BC)) を合わせて償却 O(L)、
支持点探索は最悪 O(L) です。各追加点は K = O(√L) 段の構築に参加するため、
ブロックの大きさの総和は O(S√L) です。各ブロックの削除費用も構築時に計上し、
次の全体再構築費用を直前の期間に課すと、1 更新あたり償却 O(L√L) を得ます。

### 接線・内外判定・隣接頂点

問い合わせ点 q に対し、全点 p で (p−q)·(t,s) ≤ 0 を満たす t の区間を求めます。
節点ごとにその凸包の制約で区間を狭めます。q が外部なら 2 接点、頂点なら両隣が
q からの方向の両端を決めます。辺の途中ならその辺の外向き法線だけが候補で、内部なら空です。

左右の端を独立に求めます。左端を求めるときは、現在の左端を含む子に降ります。
各分割値では、その値のすぐ左で最適な点が分割値でも最適なので、現在の節点までに
全体の最大値が分かっています。真の区間が空でなければ、現在の左端と真の左端の間に
分割値があると、そこでも全制約を満たしてしまいます。従って真の左端を飛び越えません。
右端も同様です。最後に両端を支持点探索で検証すれば、空区間も判定できます。

区間に幅があれば内側の方向で q 自身が支持点になるかを調べ、頂点と外部を区別します。
端の方向で同点となる頂点から接点や隣接点を復元します。水平法線は別に左右の極端な x で調べます。
各節点で定数回の凸包探索、全体で定数本の経路をたどるので最悪 O(log N) です。
