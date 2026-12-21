---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/DynamicConvexHull.hpp
    title: "\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3068\u51F8\u5305\u306E\u9762\
      \u7A4D\u30FB\u63A5\u7DDA\u30FB\u652F\u6301\u70B9 (DynamicConvexHull)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \   }\n};\n\n} // namespace eez::fast\n#line 2 \"tests/dynamic_convex_hull.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <random>\n#include <set>\n\n\
    using Hull = eez::fast::DynamicConvexHull;\nusing P = Hull::Point;\nusing W =\
    \ Hull::Wide;\nusing V = std::vector<P>;\nusing L = Hull::Location;\n\nW cross(P\
    \ a, P b, P c) {\n    return (W(b.first)-a.first)*(W(c.second)-a.second)\n   \
    \      - (W(b.second)-a.second)*(W(c.first)-a.first);\n}\nW dot(P a, long long\
    \ x, long long y) { return W(x)*a.first + W(y)*a.second; }\nW dist(P a, P b) {\n\
    \    W x = W(a.first)-b.first, y = W(a.second)-b.second;\n    return x*x+y*y;\n\
    }\n\n// Rebuild a strict hull independently with Andrew's scan.\nV rebuild(const\
    \ std::multiset<P>& s) {\n    V a(s.begin(),s.end()), h;\n    a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    if (a.size() <= 1) return a;\n    for (int i = 0; i < 2; ++i) {\n       \
    \ auto begin = h.size();\n        for (P p : a) {\n            while (h.size()\
    \ >= begin+2 && cross(h[h.size()-2],h.back(),p) <= 0) h.pop_back();\n        \
    \    h.push_back(p);\n        }\n        h.pop_back();\n        std::reverse(a.begin(),a.end());\n\
    \    }\n    return h;\n}\n\nvoid queries(const Hull& h, const V& a, P q, long\
    \ long x, long long y) {\n    int n = int(a.size());\n    L loc = n >= 3 ? L::inside\
    \ : L::outside;\n    std::optional<Hull::Pair> nei;\n    for (int i=0; i<n; ++i)\
    \ {\n        P p = a[i], r = a[(i+1)%n];\n        W z = cross(p,r,q);\n      \
    \  if (z < 0) loc = L::outside;\n        if (z == 0 && std::min(p,r) <= q && q\
    \ <= std::max(p,r)) loc = L::boundary;\n        if (q == p && n >= 2) nei = {a[(i+n-1)%n],r};\n\
    \    }\n    assert(h.locate(q) == loc);\n    assert(h.neighbors(q) == nei);\n\
    \    auto t = h.tangents(q);\n    assert(bool(t) == (n && loc == L::outside));\n\
    \    if (t) {\n        auto [l,r] = *t;\n        assert(std::find(a.begin(),a.end(),l)\
    \ != a.end());\n        assert(std::find(a.begin(),a.end(),r) != a.end());\n \
    \       for (auto p : a) {\n            assert(cross(q,l,p) >= 0 && cross(q,r,p)\
    \ <= 0);\n            if (!cross(q,l,p)) assert(dist(q,l) <= dist(q,p));\n   \
    \         if (!cross(q,r,p)) assert(dist(q,r) <= dist(q,p));\n        }\n    }\n\
    \    std::optional<P> lo,hi;\n    for (P p : a) {\n        W z = dot(p,x,y);\n\
    \        if (!lo || z < dot(*lo,x,y) || (z == dot(*lo,x,y) && p < *lo)) lo = p;\n\
    \        if (!hi || z > dot(*hi,x,y) || (z == dot(*hi,x,y) && p < *hi)) hi = p;\n\
    \    }\n    assert(h.minimum(x,y) == lo && h.maximum(x,y) == hi);\n    if (x ||\
    \ y) {\n        W c = dot(q,x,y);\n        assert(h.intersects(x,y,c) == (n &&\
    \ dot(*lo,x,y) <= c && c <= dot(*hi,x,y)));\n    }\n}\n\nvoid verify(const Hull&\
    \ h, const std::multiset<P>& s, P q) {\n    V a = rebuild(s);\n    int n = int(a.size());\n\
    \    assert(int(s.size()) == h.size() && h.empty() == s.empty());\n    assert(h.count(q)\
    \ == int(s.count(q)));\n    assert(h.vertices() == a && h.hull_size() == n);\n\
    \    assert(!h.kth(-1) && !h.kth(n));\n    W area = 0;\n    for (int i=0; i<n;\
    \ ++i) {\n        assert(h.kth(i) == a[i]);\n        P p = a[i], r = a[(i+1)%n];\n\
    \        area += cross({0,0},p,r);\n        auto nei = h.neighbors(p);\n     \
    \   if (n == 1) assert(!nei);\n        else assert(nei && nei->first == a[(i+n-1)%n]\
    \ && nei->second == r);\n        assert(h.locate(p) == L::boundary && !h.tangents(p));\n\
    \    }\n    assert(h.area2() == area);\n    queries(h,a,q,q.first,q.second);\n\
    \    queries(h,a,{0,0},LLONG_MIN,LLONG_MAX);\n}\n\nint main() {\n    Hull h;\n\
    \    std::multiset<P> s;\n    auto change = [&](P p, bool add) {\n        if (add)\
    \ { h.insert(p); s.insert(p); }\n        else {\n            auto it = s.find(p);\n\
    \            assert(h.erase(p) == (it != s.end()));\n            if (it != s.end())\
    \ s.erase(it);\n        }\n        assert(h.count(p) == int(s.count(p)));\n  \
    \  };\n    verify(h,s,{0,0});\n    // Visit every subset of a grid, including\
    \ all vertical and flat cases.\n    int previous = 0;\n    for (int mask=1; mask<=4096;\
    \ ++mask) {\n        int g = mask == 4096 ? 0 : mask ^ (mask>>1);\n        int\
    \ k = __builtin_ctz(unsigned(g ^ previous));\n        change({k/3-2,k%3-1},(g>>k)&1);\n\
    \        previous = g;\n        verify(h,s,{1,0});\n        V a = rebuild(s);\n\
    \        for (int x=-4; x<=3; ++x)\n            for (int y=-3; y<=3; ++y) queries(h,a,{x,y},x,y);\n\
    \    }\n    std::mt19937 rng(190211169);\n    for (int mode=0; mode<5; ++mode)\
    \ {\n        auto coord = [&]() -> int {\n            if (mode == 0) return int(rng()%15)-7;\n\
    \            if (mode == 1) return int(rng());\n            if (mode == 2) return\
    \ rng()%2 ? INT_MIN+int(rng()%3) : INT_MAX-int(rng()%3);\n            return int(rng()%301)-150;\n\
    \        };\n        V bag;\n        for (int i=0; i<8000; ++i) {\n          \
    \  P p{coord(),coord()};\n            if (mode == 3) p.second = p.first*p.first;\n\
    \            if (mode == 4) p.first = 0;\n            bool add = bag.empty() ||\
    \ (bag.size()<120 && rng()%2);\n            if (!add && rng()%10) {\n        \
    \        auto& item = bag[rng()%bag.size()];\n                p = item;\n    \
    \            item = bag.back();\n                bag.pop_back();\n           \
    \ } else add = true;\n            if (add) bag.push_back(p);\n            change(p,add);\n\
    \            verify(h,s,{coord(),coord()});\n        }\n        for (P p : bag)\
    \ change(p,false);\n        verify(h,s,{0,0});\n        change({3,4},false);\n\
    \    }\n    // Repeatedly expose and hide an entire chain after ordered insertions.\n\
    \    for (int i=-10000; i<=10000; ++i) h.insert({i,i*i});\n    for (int i=0; i<2000;\
    \ ++i) {\n        h.insert({0,-200000000});\n        assert(h.hull_size() == 3);\n\
    \        assert(h.erase({0,-200000000}));\n        assert(h.hull_size() == 20001);\n\
    \    }\n    for (int i=-10000; i<=10000; ++i) assert(h.erase({i,i*i}));\n    assert(h.empty());\n\
    }\n"
  code: "#include \"../fast/geometry/DynamicConvexHull.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <random>\n#include <set>\n\nusing Hull = eez::fast::DynamicConvexHull;\n\
    using P = Hull::Point;\nusing W = Hull::Wide;\nusing V = std::vector<P>;\nusing\
    \ L = Hull::Location;\n\nW cross(P a, P b, P c) {\n    return (W(b.first)-a.first)*(W(c.second)-a.second)\n\
    \         - (W(b.second)-a.second)*(W(c.first)-a.first);\n}\nW dot(P a, long long\
    \ x, long long y) { return W(x)*a.first + W(y)*a.second; }\nW dist(P a, P b) {\n\
    \    W x = W(a.first)-b.first, y = W(a.second)-b.second;\n    return x*x+y*y;\n\
    }\n\n// Rebuild a strict hull independently with Andrew's scan.\nV rebuild(const\
    \ std::multiset<P>& s) {\n    V a(s.begin(),s.end()), h;\n    a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    if (a.size() <= 1) return a;\n    for (int i = 0; i < 2; ++i) {\n       \
    \ auto begin = h.size();\n        for (P p : a) {\n            while (h.size()\
    \ >= begin+2 && cross(h[h.size()-2],h.back(),p) <= 0) h.pop_back();\n        \
    \    h.push_back(p);\n        }\n        h.pop_back();\n        std::reverse(a.begin(),a.end());\n\
    \    }\n    return h;\n}\n\nvoid queries(const Hull& h, const V& a, P q, long\
    \ long x, long long y) {\n    int n = int(a.size());\n    L loc = n >= 3 ? L::inside\
    \ : L::outside;\n    std::optional<Hull::Pair> nei;\n    for (int i=0; i<n; ++i)\
    \ {\n        P p = a[i], r = a[(i+1)%n];\n        W z = cross(p,r,q);\n      \
    \  if (z < 0) loc = L::outside;\n        if (z == 0 && std::min(p,r) <= q && q\
    \ <= std::max(p,r)) loc = L::boundary;\n        if (q == p && n >= 2) nei = {a[(i+n-1)%n],r};\n\
    \    }\n    assert(h.locate(q) == loc);\n    assert(h.neighbors(q) == nei);\n\
    \    auto t = h.tangents(q);\n    assert(bool(t) == (n && loc == L::outside));\n\
    \    if (t) {\n        auto [l,r] = *t;\n        assert(std::find(a.begin(),a.end(),l)\
    \ != a.end());\n        assert(std::find(a.begin(),a.end(),r) != a.end());\n \
    \       for (auto p : a) {\n            assert(cross(q,l,p) >= 0 && cross(q,r,p)\
    \ <= 0);\n            if (!cross(q,l,p)) assert(dist(q,l) <= dist(q,p));\n   \
    \         if (!cross(q,r,p)) assert(dist(q,r) <= dist(q,p));\n        }\n    }\n\
    \    std::optional<P> lo,hi;\n    for (P p : a) {\n        W z = dot(p,x,y);\n\
    \        if (!lo || z < dot(*lo,x,y) || (z == dot(*lo,x,y) && p < *lo)) lo = p;\n\
    \        if (!hi || z > dot(*hi,x,y) || (z == dot(*hi,x,y) && p < *hi)) hi = p;\n\
    \    }\n    assert(h.minimum(x,y) == lo && h.maximum(x,y) == hi);\n    if (x ||\
    \ y) {\n        W c = dot(q,x,y);\n        assert(h.intersects(x,y,c) == (n &&\
    \ dot(*lo,x,y) <= c && c <= dot(*hi,x,y)));\n    }\n}\n\nvoid verify(const Hull&\
    \ h, const std::multiset<P>& s, P q) {\n    V a = rebuild(s);\n    int n = int(a.size());\n\
    \    assert(int(s.size()) == h.size() && h.empty() == s.empty());\n    assert(h.count(q)\
    \ == int(s.count(q)));\n    assert(h.vertices() == a && h.hull_size() == n);\n\
    \    assert(!h.kth(-1) && !h.kth(n));\n    W area = 0;\n    for (int i=0; i<n;\
    \ ++i) {\n        assert(h.kth(i) == a[i]);\n        P p = a[i], r = a[(i+1)%n];\n\
    \        area += cross({0,0},p,r);\n        auto nei = h.neighbors(p);\n     \
    \   if (n == 1) assert(!nei);\n        else assert(nei && nei->first == a[(i+n-1)%n]\
    \ && nei->second == r);\n        assert(h.locate(p) == L::boundary && !h.tangents(p));\n\
    \    }\n    assert(h.area2() == area);\n    queries(h,a,q,q.first,q.second);\n\
    \    queries(h,a,{0,0},LLONG_MIN,LLONG_MAX);\n}\n\nint main() {\n    Hull h;\n\
    \    std::multiset<P> s;\n    auto change = [&](P p, bool add) {\n        if (add)\
    \ { h.insert(p); s.insert(p); }\n        else {\n            auto it = s.find(p);\n\
    \            assert(h.erase(p) == (it != s.end()));\n            if (it != s.end())\
    \ s.erase(it);\n        }\n        assert(h.count(p) == int(s.count(p)));\n  \
    \  };\n    verify(h,s,{0,0});\n    // Visit every subset of a grid, including\
    \ all vertical and flat cases.\n    int previous = 0;\n    for (int mask=1; mask<=4096;\
    \ ++mask) {\n        int g = mask == 4096 ? 0 : mask ^ (mask>>1);\n        int\
    \ k = __builtin_ctz(unsigned(g ^ previous));\n        change({k/3-2,k%3-1},(g>>k)&1);\n\
    \        previous = g;\n        verify(h,s,{1,0});\n        V a = rebuild(s);\n\
    \        for (int x=-4; x<=3; ++x)\n            for (int y=-3; y<=3; ++y) queries(h,a,{x,y},x,y);\n\
    \    }\n    std::mt19937 rng(190211169);\n    for (int mode=0; mode<5; ++mode)\
    \ {\n        auto coord = [&]() -> int {\n            if (mode == 0) return int(rng()%15)-7;\n\
    \            if (mode == 1) return int(rng());\n            if (mode == 2) return\
    \ rng()%2 ? INT_MIN+int(rng()%3) : INT_MAX-int(rng()%3);\n            return int(rng()%301)-150;\n\
    \        };\n        V bag;\n        for (int i=0; i<8000; ++i) {\n          \
    \  P p{coord(),coord()};\n            if (mode == 3) p.second = p.first*p.first;\n\
    \            if (mode == 4) p.first = 0;\n            bool add = bag.empty() ||\
    \ (bag.size()<120 && rng()%2);\n            if (!add && rng()%10) {\n        \
    \        auto& item = bag[rng()%bag.size()];\n                p = item;\n    \
    \            item = bag.back();\n                bag.pop_back();\n           \
    \ } else add = true;\n            if (add) bag.push_back(p);\n            change(p,add);\n\
    \            verify(h,s,{coord(),coord()});\n        }\n        for (P p : bag)\
    \ change(p,false);\n        verify(h,s,{0,0});\n        change({3,4},false);\n\
    \    }\n    // Repeatedly expose and hide an entire chain after ordered insertions.\n\
    \    for (int i=-10000; i<=10000; ++i) h.insert({i,i*i});\n    for (int i=0; i<2000;\
    \ ++i) {\n        h.insert({0,-200000000});\n        assert(h.hull_size() == 3);\n\
    \        assert(h.erase({0,-200000000}));\n        assert(h.hull_size() == 20001);\n\
    \    }\n    for (int i=-10000; i<=10000; ++i) assert(h.erase({i,i*i}));\n    assert(h.empty());\n\
    }\n"
  dependsOn:
  - fast/geometry/DynamicConvexHull.hpp
  isVerificationFile: false
  path: tests/dynamic_convex_hull.cpp
  requiredBy: []
  timestamp: '2026-12-22 00:03:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_convex_hull.cpp
layout: document
redirect_from:
- /library/tests/dynamic_convex_hull.cpp
- /library/tests/dynamic_convex_hull.cpp.html
title: tests/dynamic_convex_hull.cpp
---
