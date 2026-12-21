---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/AmortizedDynamicHull.hpp
    title: "\u66F4\u65B0\u304C\u591A\u3044\u52D5\u7684\u51F8\u5305\u3092\u511F\u5374\
      \ O(log N) \u3067\u66F4\u65B0\u3059\u308B (AmortizedDynamicHull)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \n} // namespace eez::fast\n#line 2 \"tests/amortized_dynamic_hull.cpp\"\n#include\
    \ <cassert>\n#include <climits>\n#include <random>\n#include <set>\n\nusing Hull\
    \ = eez::fast::AmortizedDynamicHull<>;\nusing P = Hull::Point;\nusing W = Hull::Wide;\n\
    using V = std::vector<P>;\nusing L = Hull::Location;\n\nW cross(P a, P b, P c)\
    \ {\n    return (W(b.first)-a.first)*(W(c.second)-a.second)\n         - (W(b.second)-a.second)*(W(c.first)-a.first);\n\
    }\nW dot(P a, long long x, long long y) { return W(x)*a.first + W(y)*a.second;\
    \ }\nW dist(P a, P b) {\n    W x = W(a.first)-b.first, y = W(a.second)-b.second;\n\
    \    return x*x+y*y;\n}\n\n// Rebuild a strict hull independently with Andrew's\
    \ scan.\nV rebuild(const std::multiset<P>& s) {\n    V a(s.begin(),s.end()), h;\n\
    \    a.erase(std::unique(a.begin(),a.end()),a.end());\n    if (a.size() <= 1)\
    \ return a;\n    for (int i = 0; i < 2; ++i) {\n        auto begin = h.size();\n\
    \        for (P p : a) {\n            while (h.size() >= begin+2 && cross(h[h.size()-2],h.back(),p)\
    \ <= 0) h.pop_back();\n            h.push_back(p);\n        }\n        h.pop_back();\n\
    \        std::reverse(a.begin(),a.end());\n    }\n    return h;\n}\n\ntemplate<class\
    \ H>\nvoid queries(const H& h, const V& a, P q, long long x, long long y) {\n\
    \    int n = int(a.size());\n    L loc = n >= 3 ? L::inside : L::outside;\n  \
    \  std::optional<Hull::Pair> nei;\n    for (int i=0; i<n; ++i) {\n        P p\
    \ = a[i], r = a[(i+1)%n];\n        W z = cross(p,r,q);\n        if (z < 0) loc\
    \ = L::outside;\n        if (z == 0 && std::min(p,r) <= q && q <= std::max(p,r))\
    \ loc = L::boundary;\n        if (q == p && n >= 2) nei = {a[(i+n-1)%n],r};\n\
    \    }\n    assert(int(h.locate(q)) == int(loc));\n    assert(h.neighbors(q) ==\
    \ nei);\n    auto t = h.tangents(q);\n    assert(bool(t) == (n && loc == L::outside));\n\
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
    \ == int(s.count(q)));\n    assert(h.vertices() == a);\n    for (int i=0; i<n;\
    \ ++i) {\n        P p = a[i];\n        auto nei = h.neighbors(p);\n        if\
    \ (n == 1) assert(!nei);\n        else assert(nei && nei->first == a[(i+n-1)%n]\
    \ && nei->second == a[(i+1)%n]);\n        assert(h.locate(p) == L::boundary &&\
    \ !h.tangents(p));\n    }\n    queries(h,a,q,q.first,q.second);\n    queries(h,a,{0,0},LLONG_MIN,LLONG_MAX);\n\
    }\n\ntemplate<int K>\nvoid carries() {\n    eez::fast::AmortizedDynamicHull<K>\
    \ h;\n    std::multiset<P> s;\n    std::mt19937 rng(20261221);\n    V points;\n\
    \    for (int i=-800; i<=800; ++i) {\n        points.emplace_back(i,i*i);\n  \
    \      points.emplace_back(i,-i*i);\n        points.emplace_back(i,0);\n    }\n\
    \    std::shuffle(points.begin(),points.end(),rng);\n    for (P p:points) { h.insert(p);\
    \ s.insert(p); }\n    std::shuffle(points.begin(),points.end(),rng);\n    for\
    \ (int i=0; i<int(points.size()); ++i) {\n        P p=points[i];\n        assert(h.erase(p));\n\
    \        s.erase(s.find(p));\n        if (i%37 == 0) {\n            V a = rebuild(s);\n\
    \            assert(a == h.vertices());\n            for (int j=0; j<24; ++j)\n\
    \                queries(h,a,{int(rng()%2001)-1000,int(rng()%2000001)-1000000},\n\
    \                        int(rng()),int(rng()));\n        }\n    }\n    assert(h.empty());\n\
    }\n\nint main() {\n    carries<1>();\n    carries<3>();\n    carries<8>();\n \
    \   Hull h;\n    std::multiset<P> s;\n    auto change = [&](P p, bool add) {\n\
    \        if (add) { h.insert(p); s.insert(p); }\n        else {\n            auto\
    \ it = s.find(p);\n            assert(h.erase(p) == (it != s.end()));\n      \
    \      if (it != s.end()) s.erase(it);\n        }\n        assert(h.count(p) ==\
    \ int(s.count(p)));\n    };\n    verify(h,s,{0,0});\n    // Visit every subset\
    \ of a grid, including all vertical and flat cases.\n    int previous = 0;\n \
    \   for (int mask=1; mask<=4096; ++mask) {\n        int g = mask == 4096 ? 0 :\
    \ mask ^ (mask>>1);\n        int k = __builtin_ctz(unsigned(g ^ previous));\n\
    \        change({k/3-2,k%3-1},(g>>k)&1);\n        previous = g;\n        verify(h,s,{1,0});\n\
    \        V a = rebuild(s);\n        for (int x=-4; x<=3; ++x)\n            for\
    \ (int y=-3; y<=3; ++y) queries(h,a,{x,y},x,y);\n    }\n    std::mt19937 rng(190211169);\n\
    \    for (int mode=0; mode<5; ++mode) {\n        auto coord = [&]() -> int {\n\
    \            if (mode == 0) return int(rng()%15)-7;\n            if (mode == 1)\
    \ return int(rng());\n            if (mode == 2) return rng()%2 ? INT_MIN+int(rng()%3)\
    \ : INT_MAX-int(rng()%3);\n            return int(rng()%301)-150;\n        };\n\
    \        V bag;\n        for (int i=0; i<8000; ++i) {\n            P p{coord(),coord()};\n\
    \            if (mode == 3) p.second = p.first*p.first;\n            if (mode\
    \ == 4) p.first = 0;\n            bool add = bag.empty() || (bag.size()<120 &&\
    \ rng()%2);\n            if (!add && rng()%10) {\n                auto& item =\
    \ bag[rng()%bag.size()];\n                p = item;\n                item = bag.back();\n\
    \                bag.pop_back();\n            } else add = true;\n           \
    \ if (add) bag.push_back(p);\n            change(p,add);\n            verify(h,s,{coord(),coord()});\n\
    \        }\n        for (P p : bag) change(p,false);\n        verify(h,s,{0,0});\n\
    \        change({3,4},false);\n    }\n    // Repeatedly expose and hide an entire\
    \ chain after ordered insertions.\n    for (int i=-10000; i<=10000; ++i) h.insert({i,i*i});\n\
    \    for (int i=0; i<2000; ++i) {\n        h.insert({0,-200000000});\n       \
    \ assert(h.minimum(0,1) == P(0,-200000000));\n        assert(h.erase({0,-200000000}));\n\
    \        assert(h.minimum(0,1) == P(0,0));\n    }\n    for (int i=-10000; i<=10000;\
    \ ++i) assert(h.erase({i,i*i}));\n    assert(h.empty());\n}\n"
  code: "#include \"../fast/geometry/AmortizedDynamicHull.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <random>\n#include <set>\n\nusing Hull = eez::fast::AmortizedDynamicHull<>;\n\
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
    \    }\n    return h;\n}\n\ntemplate<class H>\nvoid queries(const H& h, const\
    \ V& a, P q, long long x, long long y) {\n    int n = int(a.size());\n    L loc\
    \ = n >= 3 ? L::inside : L::outside;\n    std::optional<Hull::Pair> nei;\n   \
    \ for (int i=0; i<n; ++i) {\n        P p = a[i], r = a[(i+1)%n];\n        W z\
    \ = cross(p,r,q);\n        if (z < 0) loc = L::outside;\n        if (z == 0 &&\
    \ std::min(p,r) <= q && q <= std::max(p,r)) loc = L::boundary;\n        if (q\
    \ == p && n >= 2) nei = {a[(i+n-1)%n],r};\n    }\n    assert(int(h.locate(q))\
    \ == int(loc));\n    assert(h.neighbors(q) == nei);\n    auto t = h.tangents(q);\n\
    \    assert(bool(t) == (n && loc == L::outside));\n    if (t) {\n        auto\
    \ [l,r] = *t;\n        assert(std::find(a.begin(),a.end(),l) != a.end());\n  \
    \      assert(std::find(a.begin(),a.end(),r) != a.end());\n        for (auto p\
    \ : a) {\n            assert(cross(q,l,p) >= 0 && cross(q,r,p) <= 0);\n      \
    \      if (!cross(q,l,p)) assert(dist(q,l) <= dist(q,p));\n            if (!cross(q,r,p))\
    \ assert(dist(q,r) <= dist(q,p));\n        }\n    }\n    std::optional<P> lo,hi;\n\
    \    for (P p : a) {\n        W z = dot(p,x,y);\n        if (!lo || z < dot(*lo,x,y)\
    \ || (z == dot(*lo,x,y) && p < *lo)) lo = p;\n        if (!hi || z > dot(*hi,x,y)\
    \ || (z == dot(*hi,x,y) && p < *hi)) hi = p;\n    }\n    assert(h.minimum(x,y)\
    \ == lo && h.maximum(x,y) == hi);\n    if (x || y) {\n        W c = dot(q,x,y);\n\
    \        assert(h.intersects(x,y,c) == (n && dot(*lo,x,y) <= c && c <= dot(*hi,x,y)));\n\
    \    }\n}\n\nvoid verify(const Hull& h, const std::multiset<P>& s, P q) {\n  \
    \  V a = rebuild(s);\n    int n = int(a.size());\n    assert(int(s.size()) ==\
    \ h.size() && h.empty() == s.empty());\n    assert(h.count(q) == int(s.count(q)));\n\
    \    assert(h.vertices() == a);\n    for (int i=0; i<n; ++i) {\n        P p =\
    \ a[i];\n        auto nei = h.neighbors(p);\n        if (n == 1) assert(!nei);\n\
    \        else assert(nei && nei->first == a[(i+n-1)%n] && nei->second == a[(i+1)%n]);\n\
    \        assert(h.locate(p) == L::boundary && !h.tangents(p));\n    }\n    queries(h,a,q,q.first,q.second);\n\
    \    queries(h,a,{0,0},LLONG_MIN,LLONG_MAX);\n}\n\ntemplate<int K>\nvoid carries()\
    \ {\n    eez::fast::AmortizedDynamicHull<K> h;\n    std::multiset<P> s;\n    std::mt19937\
    \ rng(20261221);\n    V points;\n    for (int i=-800; i<=800; ++i) {\n       \
    \ points.emplace_back(i,i*i);\n        points.emplace_back(i,-i*i);\n        points.emplace_back(i,0);\n\
    \    }\n    std::shuffle(points.begin(),points.end(),rng);\n    for (P p:points)\
    \ { h.insert(p); s.insert(p); }\n    std::shuffle(points.begin(),points.end(),rng);\n\
    \    for (int i=0; i<int(points.size()); ++i) {\n        P p=points[i];\n    \
    \    assert(h.erase(p));\n        s.erase(s.find(p));\n        if (i%37 == 0)\
    \ {\n            V a = rebuild(s);\n            assert(a == h.vertices());\n \
    \           for (int j=0; j<24; ++j)\n                queries(h,a,{int(rng()%2001)-1000,int(rng()%2000001)-1000000},\n\
    \                        int(rng()),int(rng()));\n        }\n    }\n    assert(h.empty());\n\
    }\n\nint main() {\n    carries<1>();\n    carries<3>();\n    carries<8>();\n \
    \   Hull h;\n    std::multiset<P> s;\n    auto change = [&](P p, bool add) {\n\
    \        if (add) { h.insert(p); s.insert(p); }\n        else {\n            auto\
    \ it = s.find(p);\n            assert(h.erase(p) == (it != s.end()));\n      \
    \      if (it != s.end()) s.erase(it);\n        }\n        assert(h.count(p) ==\
    \ int(s.count(p)));\n    };\n    verify(h,s,{0,0});\n    // Visit every subset\
    \ of a grid, including all vertical and flat cases.\n    int previous = 0;\n \
    \   for (int mask=1; mask<=4096; ++mask) {\n        int g = mask == 4096 ? 0 :\
    \ mask ^ (mask>>1);\n        int k = __builtin_ctz(unsigned(g ^ previous));\n\
    \        change({k/3-2,k%3-1},(g>>k)&1);\n        previous = g;\n        verify(h,s,{1,0});\n\
    \        V a = rebuild(s);\n        for (int x=-4; x<=3; ++x)\n            for\
    \ (int y=-3; y<=3; ++y) queries(h,a,{x,y},x,y);\n    }\n    std::mt19937 rng(190211169);\n\
    \    for (int mode=0; mode<5; ++mode) {\n        auto coord = [&]() -> int {\n\
    \            if (mode == 0) return int(rng()%15)-7;\n            if (mode == 1)\
    \ return int(rng());\n            if (mode == 2) return rng()%2 ? INT_MIN+int(rng()%3)\
    \ : INT_MAX-int(rng()%3);\n            return int(rng()%301)-150;\n        };\n\
    \        V bag;\n        for (int i=0; i<8000; ++i) {\n            P p{coord(),coord()};\n\
    \            if (mode == 3) p.second = p.first*p.first;\n            if (mode\
    \ == 4) p.first = 0;\n            bool add = bag.empty() || (bag.size()<120 &&\
    \ rng()%2);\n            if (!add && rng()%10) {\n                auto& item =\
    \ bag[rng()%bag.size()];\n                p = item;\n                item = bag.back();\n\
    \                bag.pop_back();\n            } else add = true;\n           \
    \ if (add) bag.push_back(p);\n            change(p,add);\n            verify(h,s,{coord(),coord()});\n\
    \        }\n        for (P p : bag) change(p,false);\n        verify(h,s,{0,0});\n\
    \        change({3,4},false);\n    }\n    // Repeatedly expose and hide an entire\
    \ chain after ordered insertions.\n    for (int i=-10000; i<=10000; ++i) h.insert({i,i*i});\n\
    \    for (int i=0; i<2000; ++i) {\n        h.insert({0,-200000000});\n       \
    \ assert(h.minimum(0,1) == P(0,-200000000));\n        assert(h.erase({0,-200000000}));\n\
    \        assert(h.minimum(0,1) == P(0,0));\n    }\n    for (int i=-10000; i<=10000;\
    \ ++i) assert(h.erase({i,i*i}));\n    assert(h.empty());\n}\n"
  dependsOn:
  - fast/geometry/AmortizedDynamicHull.hpp
  isVerificationFile: false
  path: tests/amortized_dynamic_hull.cpp
  requiredBy: []
  timestamp: '2026-12-22 00:03:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/amortized_dynamic_hull.cpp
layout: document
redirect_from:
- /library/tests/amortized_dynamic_hull.cpp
- /library/tests/amortized_dynamic_hull.cpp.html
title: tests/amortized_dynamic_hull.cpp
---
