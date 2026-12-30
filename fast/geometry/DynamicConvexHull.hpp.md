---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: fast/geometry/IndexedDynamicHull.hpp
    title: "\u5B8C\u5168\u30AA\u30F3\u30E9\u30A4\u30F3\u52D5\u7684\u51F8\u5305\u306E\
      \u652F\u6301\u70B9\u30FB\u63A5\u7DDA\uFF08\u66F4\u65B0\u511F\u5374 O(log^(3/2)\
      \ N)\uFF09"
  - icon: ':warning:'
    path: tests/dynamic_convex_hull.cpp
    title: tests/dynamic_convex_hull.cpp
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
    - https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/DynamicConvexHull.hpp
  bundledCode: "#line 2 \"fast/geometry/DynamicConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <memory>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Online multiset.\
    \ Leaf-oriented AVL with two implicit convex chains.\n// O(log^2 n) worst-case\
    \ updates, O(log n) searches, O(n) space.\n// See Jacob & Brodal, arXiv:1902.11169,\
    \ sec. 1.1 (Overmars--van Leeuwen).\nclass DynamicConvexHull {\npublic:\n    using\
    \ Point = std::pair<std::int32_t, std::int32_t>;\n    using Wide = __int128_t;\n\
    \    using Pair = std::pair<Point, Point>;\n    enum class Location { outside,\
    \ boundary, inside };\n\nprivate:\n    friend class IndexedDynamicHull;\n    //\
    \ Prefix of a chain: number of edges and sum of determinants.\n    struct Prefix\
    \ {\n        Wide area = 0;\n        int rank = 0;\n        void add(const Prefix&\
    \ d) { area += d.area; rank += d.rank; }\n    };\n    struct Bridge {\n      \
    \  Point a, b;\n        int cut;       // rank of a in the left child\n      \
    \  Prefix shift;  // add to prefixes in the right child to get parent prefixes\n\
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
    \   }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/DynamicConvexHull.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <memory>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Online multiset.\
    \ Leaf-oriented AVL with two implicit convex chains.\n// O(log^2 n) worst-case\
    \ updates, O(log n) searches, O(n) space.\n// See Jacob & Brodal, arXiv:1902.11169,\
    \ sec. 1.1 (Overmars--van Leeuwen).\nclass DynamicConvexHull {\npublic:\n    using\
    \ Point = std::pair<std::int32_t, std::int32_t>;\n    using Wide = __int128_t;\n\
    \    using Pair = std::pair<Point, Point>;\n    enum class Location { outside,\
    \ boundary, inside };\n\nprivate:\n    friend class IndexedDynamicHull;\n    //\
    \ Prefix of a chain: number of edges and sum of determinants.\n    struct Prefix\
    \ {\n        Wide area = 0;\n        int rank = 0;\n        void add(const Prefix&\
    \ d) { area += d.area; rank += d.rank; }\n    };\n    struct Bridge {\n      \
    \  Point a, b;\n        int cut;       // rank of a in the left child\n      \
    \  Prefix shift;  // add to prefixes in the right child to get parent prefixes\n\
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
    \   }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/DynamicConvexHull.hpp
  requiredBy:
  - fast/geometry/IndexedDynamicHull.hpp
  - tests/indexed_dynamic_hull.cpp
  - tests/dynamic_convex_hull.cpp
  - tests/integer_line_envelope.cpp
  timestamp: '2026-12-22 00:03:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/DynamicConvexHull.hpp
layout: document
title: "\u52D5\u7684\u51F8\u5305\u306E\u9762\u7A4D\u30FB\u63A5\u7DDA\u30FB\u652F\u6301\
  \u70B9\uFF08\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\uFF09"
---

空集合に整数点を 1 個ずつ追加・削除し、その場で凸包を調べます。座標の事前登録は不要です。
例えば、各操作後に面積を出力する問題では `area2()` だけで済みます。
外部の点から見える辺の両端は `tangents(q)`、直線の集合からある x で最小の直線を探すには
係数 (a,b) を点として登録して `minimum(x,1)` を使えます。
整数区間でどの直線が最適になるかまとめて列挙するには [IntegerLineEnvelope](https://28q.github.io/eezCPLibrary/fast/geometry/IntegerLineEnvelope.hpp.html) を使えます。

更新が多い場合は、[AmortizedDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html) で挿入・削除を償却 O(log N) にできます。既定の支持点・接線は O(N^(1/8) log N) です。

```cpp
#include "fast/geometry/DynamicConvexHull.hpp"
#include <cassert>

int main() {
    using Hull = eez::fast::DynamicConvexHull;
    using P = Hull::Point;
    Hull h;
    h.insert({0,0});
    h.insert({4,0});
    h.insert({0,4});
    h.insert({1,1});
    assert(h.area2() == 16 && h.hull_size() == 3);
    assert(h.locate({1,1}) == Hull::Location::inside);
    assert(h.maximum(1,1) == P(0,4));  // x+y = 4 の同点は辞書順
    auto [a,b] = *h.tangents({4,4});
    assert(a == P(0,4) && b == P(4,0));
    assert(h.intersects(1,1,4));
    h.erase({4,0});                   // 内部にあった (1,1) が頂点になる
    assert(h.area2() == 4 && h.kth(1) == P(1,1));
    auto [prev,next] = *h.neighbors({1,1});
    assert(prev == P(0,0) && next == P(0,4));
}
```

## API

`eez::fast::DynamicConvexHull` の `Point` は `std::pair<std::int32_t,std::int32_t>`、
`Wide` は符号付き 128 bit 整数です。点は問い合わせも含めて符号付き 32 bit 全域を使えます。
同一座標を何個でも登録でき、総数は int に収めてください。N は現在の異なる座標数、
H は辺の途中の点を除く頂点数。空間は O(N) です。

| 操作 | 結果 | 最悪時間 |
| --- | --- | --- |
| `insert(p)` / `erase(p)` | 1 個追加 / 1 個削除。削除できたときだけ true | O(log² N) |
| `count(p)` | p の多重度 | O(log N) |
| `size()` / `empty()` | 重複込みの点数 / 空か | O(1) |
| `area2()` / `hull_size()` | 面積の 2 倍 (Wide) / 頂点数 | O(1) |
| `maximum(a,b)` / `minimum(a,b)` | ax+by を最大 / 最小にする点。同点は辞書順最小、空なら nullopt | O(log N) |
| `intersects(a,b,c)` | 直線 ax+by=c と凸包に共有点があるか。接触を含む | O(log N) |
| `locate(q)` | `Location::outside`、`boundary`、`inside` のいずれか | O(log N) |
| `tangents(q)` | 外部点 q からの接点対。空集合・内部・境界なら nullopt | O(log N) |
| `kth(k)` | 辞書順最小から反時計回りで 0 始まりの第 k 頂点。範囲外なら nullopt | O(log N) |
| `neighbors(p)` | 反時計回りで p の直前・直後の頂点。頂点でないか H < 2 なら nullopt | O(log N) |
| `vertices()` | kth と同じ順の頂点列。末尾に始点を繰り返さない | O(H log N) |

凸包の頂点列挙は $N\le1$ なら定数時間。

- a,b は符号付き 64 bit、c は Wide。`intersects` では (a,b) ≠ (0,0) とします。
- 接点対 (u,v) は全点 p に対して外積 (u−q)×(p−q) ≥ 0、(v−q)×(p−q) ≤ 0 を満たします。
  接線が辺に重なる場合は q に近い端を選びます。
- 1 点や線分の内部判定は境界までです。全点が共線なら両端だけを残し、各端の前後はともに他方の端です。
  外部点も同じ直線上なら接点対は同じ端を 2 回返します。空集合の面積は 0 です。
- あらかじめ座標が分かり、境界上の全 ID や凸層が必要なら [ActiveHull](https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html)、
  更新がなければ [ConvexPolygonIndex](https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonIndex.hpp.html) も使えます。

## 仕組みと計算量

Jacob・Brodal の [Dynamic Planar Convex Hull](https://arxiv.org/abs/1902.11169) の問い合わせと、
§1.1 で紹介される Overmars–van Leeuwen の分割統治を参考にしています。
同論文の定理 1 は更新が償却 O(log N) です。この実装は左右を辞書順で分ける AVL 木を採用し、
更新は最悪 O(log² N) です。

### 左右の凸鎖をつなぐ辺

異なる座標を葉に置きます。下側の凸鎖を左から右にたどると、左の子の接頭部、共通接線上の辺
(a,b)、右の子の接尾部の順になります。上側も同様です。各節点にはこの橋と集計用の差分だけを持ちます。
共線の場合は最も外側の接点を採用します。

辞書順を水平座標の順にするため、正の無限小 ε で x′ = x + εy と考えます。
向きは保存され、垂直辺も同じ計算で扱えます。分割位置 s を右の子の最小点とし、傾き t に対して
各子で y − s.y + (s.x′ − x′)t の最小値を取ると、左の値 F は狭義増加、右の値 G は非増加です。
F(t) = G(t) が共通接線を与えます。

子の候補辺の傾きを u,v とすると、辺上の点から F(u),G(v) を直接計算できます。
u < v かつ F(u) < G(v) なら F(u) < G(u) なので左の子で u より大きい傾きに絞れます。
u < v かつ F(u) ≥ G(v) なら F(v) > G(v) なので右の子で v より小さい傾きに絞れます。
u ≥ v の場合も同様に片方を 1 段降り、等号では外側の端を残します。片方が葉なら外積で判定できます。
各橋の探索は O(log N)、更新経路と回転で作り直す橋は O(log N) 本です。
古い橋の両端の間で、その橋に隠れる点が変わった場合は、その鎖の変更を祖先に伝える必要がありません。

傾きと高さの比較は分母を払って行います。高さの分子は外積になり ε が消えます。
分母の dx + εdy を掛けた結果は定数項が 0 のときだけ ε の係数を比較します。
座標差は絶対値が 2³² 未満で、比較に現れる 3 次の式は絶対値が 2⁹⁸ 未満です。

### 順位と面積

鎖の先頭から点 p までの辺数と、各辺 (u,v) の外積 u×v の和を組にしたものを P(p) とします。
左の子に残る点はそのまま、右の子に残る点は P(p) に
**左の P(a) + (1, a×b) − 右の P(b)** を足すと親での値になります。
橋の探索で右に降りるたびに差分を加えれば、両端の P も同時に求まります。
根から最右点まで 1 回降りて上下の総和を保存します。辺数の和が頂点数（空・1 点は別扱い）、
下側から上側を引いた外積和が面積の 2 倍です。

### 接線と支持点

下側の鎖で外部点 q から見える辺は、左から右に向けた辺に対し q が厳密に右側にあるものです。
辺の延長を q の水平座標で評価した高さは、q の左側では増加し、右側では減少します。
このため見える辺は連続し、q の左右で境目をそれぞれ二分探索できます。
上側では符号を逆にします。q が左右の端より外にあれば両鎖から 1 点ずつ、
端の間にあれば q がはみ出す側の鎖から 2 点を取ります。
祖先で切り落とされた辺は探索区間から除きます。支持点は目的関数に応じて上下を選び、
橋の両端の値を比較して最適点のある子だけをたどります。
