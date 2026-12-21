---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/ScheduledDynamicHull.hpp
    title: "\u5931\u52B9\u6642\u523B\u3092\u6307\u5B9A\u3057\u3066\u52D5\u7684\u51F8\
      \u5305\u306E\u66F4\u65B0\u3068\u554F\u3044\u5408\u308F\u305B\u3092 O(log N)\
      \ \u3067\u884C\u3046 (ScheduledDynamicHull)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/ScheduledDynamicHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/ScheduledDynamicHull.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <iterator>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Each insertion or\
    \ empty step advances the clock once. Expiry is known\n// at insertion; future\
    \ points and queries need not be known.\n// Amortized O(log n) updates, worst-case\
    \ O(log n) queries, O(n) space.\nclass ScheduledDynamicHull {\npublic:\n    using\
    \ Point = std::pair<std::int32_t,std::int32_t>;\n    using Pair = std::pair<Point,Point>;\n\
    \    using Wide = __int128_t;\n    enum class Location { outside, boundary, inside\
    \ };\n    static constexpr int forever = std::numeric_limits<int>::max();\n\n\
    private:\n    using Time = long long;\n    using Item = std::pair<Point,int>;\
    \ // point, exclusive end\n    using List = std::vector<Item>;\n    static constexpr\
    \ int stride = 8;\n    static constexpr Time inf = 1LL << 32;\n    struct Slope\
    \ {\n        Time x, y; // rational x/y, y > 0\n        bool operator<(Slope b)\
    \ const { return Wide(x)*b.y < Wide(b.x)*y; }\n    };\n    struct Cell {\n   \
    \     Slope start;\n        Point p;\n        int up; // last sampled key in the\
    \ parent, or zero\n    };\n    using Catalog = std::vector<Cell>;\n    struct\
    \ Frame {\n        Time l, r;\n        List pending, carry;\n        Catalog cat[2];\n\
    \        Frame(Time l_, Time r_) : l(l_), r(r_) {}\n    };\n    std::vector<Frame>\
    \ path;\n    std::multiset<Item> live;\n    std::multimap<int,Point> expiry;\n\
    \    int clock_ = -1, scale = 1;\n    std::size_t leaf = 0;\n\n    static List\
    \ merge(const List& a, const List& b) {\n        List out;\n        out.reserve(a.size()+b.size());\n\
    \        std::merge(a.begin(),a.end(),b.begin(),b.end(),std::back_inserter(out));\n\
    \        return out;\n    }\n    static Wide dot(Point p, Wide a, Wide b) { return\
    \ a*p.first + b*p.second; }\n    static Slope meet(Point p, Point q, int sign)\
    \ {\n        return {sign*(Time(p.second)-q.second),Time(q.first)-p.first};\n\
    \    }\n\n    // Maximize t*x + sign*y. Merge two sorted streams of points and\n\
    \    // retain every stride-th parent breakpoint, even if it is redundant.\n \
    \   static Catalog build(const List& full, const Catalog& parent, int sign) {\n\
    \        Catalog h;\n        auto push = [&](Point p) {\n            if (!h.empty()\
    \ && h.back().p.first == p.first) {\n                if (sign*(Time(h.back().p.second)-p.second)\
    \ >= 0) return;\n                h.pop_back();\n            }\n            while\
    \ (h.size() > 1 && !(h.back().start < meet(h.back().p,p,sign)))\n            \
    \    h.pop_back();\n            h.push_back({h.empty() ? Slope{0,1} : meet(h.back().p,p,sign),p,0});\n\
    \        };\n        std::size_t k = stride;\n        for (const auto& z : full)\
    \ {\n            while (k < parent.size() && parent[k].p.first < z.first.first)\
    \ {\n                push(parent[k].p);\n                k += stride;\n      \
    \      }\n            push(z.first);\n        }\n        for (; k < parent.size();\
    \ k += stride) push(parent[k].p);\n        if (parent.size() <= stride) return\
    \ h;\n        Catalog out;\n        out.reserve(h.size()+parent.size()/stride);\n\
    \        out.push_back(h[0]);\n        k = stride;\n        std::size_t j = 1;\n\
    \        while (j < h.size() || k < parent.size()) {\n            bool use_h =\
    \ j < h.size() && (k >= parent.size() || !(parent[k].start < h[j].start));\n \
    \           bool use_k = k < parent.size() && (j >= h.size() || !(h[j].start <\
    \ parent[k].start));\n            Slope s = use_h ? h[j].start : parent[k].start;\n\
    \            if (use_h) ++j;\n            if (use_k) k += stride;\n          \
    \  out.push_back({s,h[j-1].p,int(k-stride)});\n        }\n        return out;\n\
    \    }\n    void catalog(const List& full) {\n        std::size_t v = path.size()-1;\n\
    \        const Catalog empty;\n        for (int d : {0,1})\n            path[v].cat[d]\
    \ = build(full,v ? path[v-1].cat[d] : empty,d ? 1 : -1);\n    }\n    // Enter\
    \ the leftmost unvisited leaf of [l,r). Incoming items come\n    // from earlier\
    \ ticks. A partially covered interval follows its end.\n    void enter(Time l,\
    \ Time r, List incoming, const std::optional<Item>& fresh) {\n        while (true)\
    \ {\n            auto& u = path.emplace_back(l,r);\n            List full, left;\n\
    \            Time mid = (l+r)/2;\n            for (const auto& z : incoming) {\n\
    \                if (z.second >= r) full.push_back(z);\n                else {\n\
    \                    left.push_back(z);\n                    if (z.second > mid)\
    \ u.pending.push_back(z);\n                }\n            }\n            if (r-l\
    \ == 1 && fresh) {\n                full.insert(std::lower_bound(full.begin(),full.end(),*fresh),*fresh);\n\
    \                if (fresh->second > r) u.carry.push_back(*fresh);\n         \
    \   }\n            catalog(full);\n            if (r-l == 1) break;\n        \
    \    incoming = std::move(left);\n            r = mid;\n        }\n        leaf\
    \ = path.size();\n        // Finish sampling under a potentially large time leaf.\
    \ Thus even\n        // the first step of a bottom-up query examines only O(1)\
    \ cells.\n        while (std::max(path.back().cat[0].size(),path.back().cat[1].size())\
    \ > stride) {\n            path.emplace_back(l,r);\n            catalog({});\n\
    \        }\n    }\n    void step(std::optional<Item> fresh) {\n        if (clock_\
    \ == forever-1) throw std::length_error(\"ScheduledDynamicHull clock\");\n   \
    \     if (fresh && fresh->second <= clock_+1) throw std::invalid_argument(\"expired\
    \ point\");\n        ++clock_;\n        while (!expiry.empty() && expiry.begin()->first\
    \ <= clock_) {\n            auto i = expiry.begin();\n            live.erase(live.find({i->second,i->first}));\n\
    \            expiry.erase(i);\n        }\n        if (path.empty() || path.front().r\
    \ == clock_ || live.size()*2 < std::size_t(scale)) {\n            std::vector<Frame>().swap(path);\n\
    \            scale = std::max(1,int(live.size()));\n            enter(clock_,Time(clock_)+scale,List(live.begin(),live.end()),fresh);\n\
    \        } else {\n            while (path.size() > leaf) path.pop_back();\n \
    \           List out;\n            while (path.back().r == clock_) {\n       \
    \         out = merge(path.back().carry,out);\n                path.pop_back();\n\
    \            }\n            auto& u = path.back();\n            for (const auto&\
    \ z : out) if (z.second > u.r) u.carry.push_back(z);\n            List right =\
    \ merge(u.pending,out);\n            List().swap(u.pending);\n            enter(clock_,u.r,std::move(right),fresh);\n\
    \        }\n        if (fresh) {\n            live.insert(*fresh);\n         \
    \   expiry.emplace(fresh->second,fresh->first);\n        }\n    }\n\n    // The\
    \ child supplies the preceding sampled parent index. All remaining\n    // comparisons\
    \ are inside a single gap of the sample.\n    Pair face(int d, Wide x, Wide y)\
    \ const {\n        Pair ans{};\n        bool any = false;\n        int i = 0;\n\
    \        auto take = [&](Point p) {\n            if (!any || dot(p,x,y) > dot(ans.first,x,y))\
    \ ans = {p,p};\n            else if (dot(p,x,y) == dot(ans.first,x,y)) {\n   \
    \             ans.first = std::min(ans.first,p);\n                ans.second =\
    \ std::max(ans.second,p);\n            }\n            any = true;\n        };\n\
    \        Wide den = d ? y : -y;\n        for (auto v = path.rbegin(); v != path.rend();\
    \ ++v) {\n            const auto& c = v->cat[d];\n            if (c.empty()) {\
    \ i = 0; continue; }\n            while (i+1 < int(c.size()) && Wide(c[i+1].start.x)*den\
    \ <= x*c[i+1].start.y) ++i;\n            take(c[i].p);\n            if (i && Wide(c[i].start.x)*den\
    \ == x*c[i].start.y) take(c[i-1].p);\n            i = c[i].up;\n        }\n  \
    \      return ans;\n    }\n    std::optional<Point> support(Wide x, Wide y) const\
    \ {\n        if (live.empty()) return std::nullopt;\n        if (!y) return x\
    \ <= 0 ? live.begin()->first : face(0,inf,-1).first;\n        return face(y>0,x,y).first;\n\
    \    }\n\n    // Intersect all (p-q).(t,sign) <= 0. The current interval is already\n\
    \    // feasible at every sampled parent key it contains. Only the two\n    //\
    \ boundary gaps can shrink; recompute their indices after clipping.\n    bool\
    \ feasible(Point q, int d, Slope& lo, Slope& hi) const {\n        int i = 0, j\
    \ = 0, sign = d ? 1 : -1;\n        for (auto v = path.rbegin(); v != path.rend();\
    \ ++v) {\n            const auto& c = v->cat[d];\n            if (c.empty()) {\
    \ i = j = 0; continue; }\n            auto seek = [&](int& k, Slope s) {\n   \
    \             while (k && s < c[k].start) --k;\n                while (k+1 < int(c.size())\
    \ && !(s < c[k+1].start)) ++k;\n            };\n            seek(i,lo);\n    \
    \        seek(j,hi);\n            auto clip = [&](int k) {\n                Point\
    \ p = c[k].p;\n                Time x = Time(p.first)-q.first, y = sign*(Time(q.second)-p.second);\n\
    \                if (!x) return y >= 0;\n                if (x > 0) hi = std::min(hi,Slope{y,x});\n\
    \                else lo = std::max(lo,Slope{-y,-x});\n                return\
    \ !(hi < lo);\n            };\n            for (int k = i; k <= j && k-i < stride;\
    \ ++k) if (!clip(k)) return false;\n            for (int k = j; k-i >= stride\
    \ && j-k < stride; --k) if (!clip(k)) return false;\n            seek(i,lo);\n\
    \            seek(j,hi);\n            i = c[i].up;\n            j = c[j].up;\n\
    \        }\n        return true;\n    }\n\n    struct View {\n        Location\
    \ where = Location::inside;\n        Pair contacts{};\n        bool vertex = false;\n\
    \    };\n    View inspect(Point q) const {\n        View z;\n        if (live.empty())\
    \ { z.where = Location::outside; return z; }\n        auto touch = [&](Pair f,\
    \ Time x, Time y) {\n            if (dot(f.first,x,y) != dot(q,x,y)) return;\n\
    \            if (z.where == Location::inside) z.where = Location::boundary;\n\
    \            for (Point p : {f.first,f.second}) if (p != q) {\n              \
    \  // For a supporting edge, retain the endpoint nearest q on\n              \
    \  // the exterior, and the other endpoint if q is a vertex.\n               \
    \ Point other = p == f.first ? f.second : f.first;\n                if (other\
    \ != q && p != other && std::min(p,q) <= other && other <= std::max(p,q))\n  \
    \                  continue;\n                Wide dir = Wide(x)*(Time(p.second)-q.second)\
    \ - Wide(y)*(Time(p.first)-q.first);\n                (dir > 0 ? z.contacts.first\
    \ : z.contacts.second) = p;\n            }\n        };\n        for (int d : {0,1})\
    \ {\n            Slope lo{-inf,1}, hi{inf,1};\n            if (!feasible(q,d,lo,hi))\
    \ continue;\n            int s = d ? 1 : -1;\n            if (lo < hi) {\n   \
    \             Time x = lo.x+hi.x, y = s*(lo.y+hi.y);\n                if (face(d,x,y).first\
    \ == q) z.vertex = true;\n                else z.where = Location::outside;\n\
    \            }\n            for (auto t : {lo,hi}) touch(face(d,t.x,s*t.y),t.x,s*t.y);\n\
    \        }\n        // All finite breakpoints have magnitude < 2^32. At the two\n\
    \        // horizontal normals the full support face can be vertical.\n      \
    \  for (int s : {-1,1}) {\n            auto p = s < 0 ? live.begin()->first :\
    \ live.rbegin()->first;\n            if (q.first == p.first)\n               \
    \ touch({face(0,s*inf,-1).first,face(1,s*inf,1).first},s,0);\n        }\n    \
    \    return z;\n    }\n\npublic:\n    int time() const { return clock_; }\n  \
    \  int size() const { return int(live.size()); }\n    bool empty() const { return\
    \ live.empty(); }\n    // First tick is 0. Active on [time of insertion, until).\n\
    \    void insert(Point p, int until = forever) { step(Item{p,until}); }\n    void\
    \ advance() { step(std::nullopt); }\n    std::optional<Point> maximum(long long\
    \ a, long long b) const { return support(a,b); }\n    std::optional<Point> minimum(long\
    \ long a, long long b) const {\n        return support(-Wide(a),-Wide(b));\n \
    \   }\n    bool intersects(long long a, long long b, Wide c) const {\n       \
    \ return !empty() && dot(*minimum(a,b),a,b) <= c && c <= dot(*maximum(a,b),a,b);\n\
    \    }\n    Location locate(Point q) const { return inspect(q).where; }\n    std::optional<Pair>\
    \ tangents(Point q) const {\n        auto v = inspect(q);\n        if (v.where\
    \ != Location::outside || empty()) return std::nullopt;\n        return v.contacts;\n\
    \    }\n    std::optional<Pair> neighbors(Point p) const {\n        if (empty()\
    \ || live.begin()->first == live.rbegin()->first) return std::nullopt;\n     \
    \   auto v = inspect(p);\n        if (!v.vertex) return std::nullopt;\n      \
    \  return Pair{v.contacts.second,v.contacts.first};\n    }\n};\n\n} // namespace\
    \ eez::fast\n#line 2 \"tests/scheduled_dynamic_hull.cpp\"\n#include <cassert>\n\
    #include <climits>\n#include <random>\n#line 6 \"tests/scheduled_dynamic_hull.cpp\"\
    \n\nusing Hull = eez::fast::ScheduledDynamicHull;\nusing P = Hull::Point;\nusing\
    \ W = Hull::Wide;\nusing V = std::vector<P>;\nusing L = Hull::Location;\n\nW cross(P\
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
    \ dot(*lo,x,y) <= c && c <= dot(*hi,x,y)));\n    }\n}\n\nint main() {\n    Hull\
    \ h;\n    assert(h.empty() && h.time() == -1);\n    queries(h,{},{2,3},1,1);\n\
    \    try { h.insert({1,1},0); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    assert(h.time() == -1);\n    // Build each grid subset, then compare\
    \ all lattice queries nearby.\n    for (int mask=0; mask<512; ++mask) {\n    \
    \    Hull g;\n        std::multiset<P> points;\n        for (int i=0; i<9; ++i)\
    \ if ((mask>>i)&1) {\n            P p{i/3-1,i%3-1};\n            g.insert(p);\n\
    \            points.insert(p);\n        }\n        V a = rebuild(points);\n  \
    \      for (int x=-3; x<=3; ++x)\n            for (int y=-3; y<=3; ++y) queries(g,a,{x,y},x,y);\n\
    \    }\n\n    std::mt19937 rng(190211169);\n    for (int mode=0; mode<6; ++mode)\
    \ {\n        auto coord = [&]() -> int {\n            if (mode == 0) return int(rng()%11)-5;\n\
    \            if (mode == 1) return int(rng());\n            if (mode == 2) return\
    \ rng()%2 ? INT_MIN+int(rng()%5) : INT_MAX-int(rng()%5);\n            return int(rng()%2001)-1000;\n\
    \        };\n        Hull g;\n        std::multiset<P> s;\n        const int steps\
    \ = 3000;\n        std::vector<V> out(steps+1);\n        for (int t=0; t<=steps;\
    \ ++t) {\n            for (auto p : out[t]) s.erase(s.find(p));\n            if\
    \ (t == steps || rng()%7 == 0) g.advance();\n            else {\n            \
    \    P p{coord(),coord()};\n                if (mode == 3) p.second = p.first*p.first;\n\
    \                if (mode == 4) p.first = 5;\n                if (mode == 5) p.second\
    \ = 3*p.first;\n                int end = std::min(steps,t+1+int(rng()%360));\n\
    \                if (t%31 == 0) end = steps;\n                g.insert(p,end);\n\
    \                out[end].push_back(p);\n                s.insert(p);\n      \
    \      }\n            assert(g.time() == t && g.size() == int(s.size()) && g.empty()\
    \ == s.empty());\n            V a = rebuild(s);\n            queries(g,a,{coord(),coord()},coord(),coord());\n\
    \            queries(g,a,{0,0},LLONG_MIN,LLONG_MAX);\n            if (!a.empty())\
    \ {\n                int k = int(rng()%a.size());\n                P p = a[k],\
    \ q = a[(k+1)%a.size()];\n                queries(g,a,p,1LL*p.second-q.second,1LL*q.first-p.first);\n\
    \            }\n        }\n        assert(g.empty());\n    }\n    // Many expirations\
    \ at once, repeated support ties, and answers\n    // used to choose the subsequent\
    \ input.\n    for (int x=-10000; x<=10000; ++x) h.insert({x,x*x},20001);\n   \
    \ for (int x=-10000; x<=10000; ++x) {\n        assert(h.minimum(-2*x,1) == P(x,x*x));\n\
    \        auto t = h.tangents({x,x*x-1});\n        assert(t);\n        if (x >\
    \ -10000 && x < 10000) {\n            auto n = h.neighbors({x,x*x});\n       \
    \     assert(n && n->first.first == x-1 && n->second.first == x+1);\n        }\n\
    \    }\n    h.advance();\n    assert(h.empty());\n    h.insert({3,7});\n    h.insert({h.maximum(0,1)->second,8});\n\
    \    assert(h.maximum(1,0) == P(7,8));\n}\n"
  code: "#include \"../fast/geometry/ScheduledDynamicHull.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <random>\n#include <set>\n\nusing Hull = eez::fast::ScheduledDynamicHull;\n\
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
    \ dot(*lo,x,y) <= c && c <= dot(*hi,x,y)));\n    }\n}\n\nint main() {\n    Hull\
    \ h;\n    assert(h.empty() && h.time() == -1);\n    queries(h,{},{2,3},1,1);\n\
    \    try { h.insert({1,1},0); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    assert(h.time() == -1);\n    // Build each grid subset, then compare\
    \ all lattice queries nearby.\n    for (int mask=0; mask<512; ++mask) {\n    \
    \    Hull g;\n        std::multiset<P> points;\n        for (int i=0; i<9; ++i)\
    \ if ((mask>>i)&1) {\n            P p{i/3-1,i%3-1};\n            g.insert(p);\n\
    \            points.insert(p);\n        }\n        V a = rebuild(points);\n  \
    \      for (int x=-3; x<=3; ++x)\n            for (int y=-3; y<=3; ++y) queries(g,a,{x,y},x,y);\n\
    \    }\n\n    std::mt19937 rng(190211169);\n    for (int mode=0; mode<6; ++mode)\
    \ {\n        auto coord = [&]() -> int {\n            if (mode == 0) return int(rng()%11)-5;\n\
    \            if (mode == 1) return int(rng());\n            if (mode == 2) return\
    \ rng()%2 ? INT_MIN+int(rng()%5) : INT_MAX-int(rng()%5);\n            return int(rng()%2001)-1000;\n\
    \        };\n        Hull g;\n        std::multiset<P> s;\n        const int steps\
    \ = 3000;\n        std::vector<V> out(steps+1);\n        for (int t=0; t<=steps;\
    \ ++t) {\n            for (auto p : out[t]) s.erase(s.find(p));\n            if\
    \ (t == steps || rng()%7 == 0) g.advance();\n            else {\n            \
    \    P p{coord(),coord()};\n                if (mode == 3) p.second = p.first*p.first;\n\
    \                if (mode == 4) p.first = 5;\n                if (mode == 5) p.second\
    \ = 3*p.first;\n                int end = std::min(steps,t+1+int(rng()%360));\n\
    \                if (t%31 == 0) end = steps;\n                g.insert(p,end);\n\
    \                out[end].push_back(p);\n                s.insert(p);\n      \
    \      }\n            assert(g.time() == t && g.size() == int(s.size()) && g.empty()\
    \ == s.empty());\n            V a = rebuild(s);\n            queries(g,a,{coord(),coord()},coord(),coord());\n\
    \            queries(g,a,{0,0},LLONG_MIN,LLONG_MAX);\n            if (!a.empty())\
    \ {\n                int k = int(rng()%a.size());\n                P p = a[k],\
    \ q = a[(k+1)%a.size()];\n                queries(g,a,p,1LL*p.second-q.second,1LL*q.first-p.first);\n\
    \            }\n        }\n        assert(g.empty());\n    }\n    // Many expirations\
    \ at once, repeated support ties, and answers\n    // used to choose the subsequent\
    \ input.\n    for (int x=-10000; x<=10000; ++x) h.insert({x,x*x},20001);\n   \
    \ for (int x=-10000; x<=10000; ++x) {\n        assert(h.minimum(-2*x,1) == P(x,x*x));\n\
    \        auto t = h.tangents({x,x*x-1});\n        assert(t);\n        if (x >\
    \ -10000 && x < 10000) {\n            auto n = h.neighbors({x,x*x});\n       \
    \     assert(n && n->first.first == x-1 && n->second.first == x+1);\n        }\n\
    \    }\n    h.advance();\n    assert(h.empty());\n    h.insert({3,7});\n    h.insert({h.maximum(0,1)->second,8});\n\
    \    assert(h.maximum(1,0) == P(7,8));\n}\n"
  dependsOn:
  - fast/geometry/ScheduledDynamicHull.hpp
  isVerificationFile: false
  path: tests/scheduled_dynamic_hull.cpp
  requiredBy: []
  timestamp: '2026-12-21 21:27:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/scheduled_dynamic_hull.cpp
layout: document
redirect_from:
- /library/tests/scheduled_dynamic_hull.cpp
- /library/tests/scheduled_dynamic_hull.cpp.html
title: tests/scheduled_dynamic_hull.cpp
---
