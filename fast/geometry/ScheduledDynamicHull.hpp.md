---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/scheduled_dynamic_hull.cpp
    title: tests/scheduled_dynamic_hull.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/ScheduledDynamicHull.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/ScheduledDynamicHull.hpp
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
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/ScheduledDynamicHull.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/ScheduledDynamicHull.hpp.html\n\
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
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/ScheduledDynamicHull.hpp
  requiredBy:
  - tests/scheduled_dynamic_hull.cpp
  timestamp: '2026-12-21 21:27:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/ScheduledDynamicHull.hpp
layout: document
title: "\u5931\u52B9\u6642\u523B\u3092\u6307\u5B9A\u3057\u3066\u52D5\u7684\u51F8\u5305\
  \u306E\u66F4\u65B0\u3068\u554F\u3044\u5408\u308F\u305B\u3092 O(log N) \u3067\u884C\
  \u3046 (ScheduledDynamicHull)"
---

各点を追加するとき、その点がいつ消えるか分かる場合に使います。
更新は償却 O(log N)、支持点・接線・隣接頂点・内外判定・直線交差は最悪 O(log N)、
空間は O(N) です。N は現在有効な点の個数です。将来の座標、質問、操作数は不要です。

例えば直近 W ステップだけの凸包なら、時刻 t に追加する点の失効時刻を t + W にします。
直線 y = ax + b を点 (a,b) として登録すれば、指定した期間だけ有効な直線のうち
x で最も低い直線を `minimum(x,1)` で探せます。

```cpp
#include "fast/geometry/ScheduledDynamicHull.hpp"
#include <cassert>

int main() {
    using H = eez::fast::ScheduledDynamicHull;
    using P = H::Point;
    H h;
    h.insert({0,0});     // 時刻 0、期限なし
    h.insert({4,0}, 4);  // 時刻 1,2,3 だけ有効
    h.insert({0,4}, 4);  // 時刻 2,3 だけ有効
    assert(h.locate({1,1}) == H::Location::inside);
    auto [u,v] = *h.tangents({4,4});
    assert(u == P(0,4) && v == P(4,0));
    auto p = *h.maximum(0,1);
    h.insert({1,p.second/4});  // 時刻 3、直前の答えを利用
    assert(h.neighbors({0,0})->second == P(4,0));
    h.advance();          // 時刻 4、2 点が同時に失効
    assert(h.size() == 2 && h.maximum(1,1) == P(1,1));
}
```

## API

`eez::fast::ScheduledDynamicHull`。点は `Point = std::pair<std::int32_t,std::int32_t>`。
同じ座標に別々の期限を設定できます。内積・外積・有理数比較は符号付き 128 bit で計算します。

| 操作 | 動作 | 時間 |
| --- | --- | --- |
| `insert(p, until = H::forever)` | 時計を 1 進め、点をその時刻から until 未満まで有効にする | 償却 O(log N) |
| `advance()` | 時計を 1 進める。点の追加はない | 償却 O(log N) |
| `time()` / `size()` / `empty()` | 時刻（初期値 −1）/ 重複込みの点数 / 空判定 | O(1) |
| `maximum(a,b)` / `minimum(a,b)` | ax+by の最大点 / 最小点。同点なら辞書順最小、空なら nullopt | O(log N) |
| `intersects(a,b,c)` | 直線 ax+by=c と凸包の交差。接触も含む | O(log N) |
| `locate(q)` | `Location::outside`、`boundary`、`inside`。点・線分上は境界 | O(log N) |
| `tangents(q)` | 外部点からの接点対。内部・境界・空なら nullopt | O(log N) |
| `neighbors(q)` | 頂点 q の反時計回りでの直前・直後。頂点でないか 1 頂点以下なら nullopt | O(log N) |

- 時刻は更新ごとに進み、問い合わせでは進みません。最初の挿入または空ステップが時刻 0 です。
  until は更新後の時刻より大きい int です。条件違反は `invalid_argument`、
  INT_MAX 回を超える更新は `length_error` です。例外時には時計も進みません。
- a,b は符号付き 64 bit、c は `Wide`。直線は (a,b) ≠ (0,0) を仮定します。
- 接点対 (u,v) は全点 p で (u−q)×(p−q) ≥ 0、(v−q)×(p−q) ≤ 0 となる順です。
  辺に重なる接線は近い端を取ります。線分の端の隣接頂点は他方の端を 2 回返します。
- 途中で予定を変えて削除する操作には [DynamicConvexHull](https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html) または
  [AmortizedDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html) が使えます。
  [Jacob・Brodal の定理 1](https://arxiv.org/abs/1902.11169) は削除時刻を仮定しない完全オンラインの結果です。
  この実装は時刻の分割と fractional cascading を組み合わせた期限指定版です。

## 時刻の木を左から右に進む

区間の開始時に有効な点数を S（最小 1）とし、次の S ステップを二分する木を考えます。
現在時刻を含む根から葉までの経路だけを持ち、区間を離れたらその節点を破棄します。
期間が終わったとき、または失効で点数が S/2 未満になったときは、現在の点を辞書順に取り出して新しい木を始めます。

節点 [l,r) に入るとき、前から渡された点のうち期限が r 以上なら、この節点で全期間有効です。
途中で消える点は左の子へ渡し、右の子でも有効なら右用にも残します。
左半分で新たに追加されて右半分でも残る点は、左半分を抜けるときにソート済みで返します。
これを右用の列にマージします。節点自身を抜けるときも、内部で追加されて r より先まで残る点だけを
子からの列のマージで返します。1 点の有効期間は各深さで定数個の区間に関係するため、
この処理の総時間は 1 期間で O(S log S) 以下です。

## 各段を定数時間で移動する仕組み

符号 s = ±1 ごとに、各点 (x,y) を一次関数 tx + sy とみなし、節点ごとに最大値を与える点を
t の昇順に並べます。傾き x がソート済みなので、交点の順序をスタックで直しながら線形時間で作れます。
最大点が切り替わる位置をキーと呼びます。

1. 親のキーのうち 8 個ごとに 1 個を子に渡します。各キーで最大値を実現する点も子の集合に加えます。
   親の点は子の全期間で有効なので、重ねて使えます。子の最大点がその位置で変わらなくてもキーは残します。
2. 子の各区間に、そこまでに受け取った最後の親キーの番号を保存します。
   子で t の位置が分かれば、親ではそこから高々 8 区間を調べるだけです。
3. 時刻の葉にも多数の点が集まり得ます。最下段が 8 区間以下になるまで、その下に標本だけの段を追加します。
   これで最下段から根へ、すべての段で定数時間で位置を求められます。

支持点は各段の候補を比較して決めます。ちょうど切り替わる位置なら両側の点を調べ、同点の両端も取得します。

## 接線で探索方向が変わっても速い理由

q を通り全点を片側に置ける法線 (t,s) を探します。条件はすべての p について
`(p.x−q.x)t + (p.y−q.y)s ≤ 0` です。一次不等式の共通部分なので、可能な t は区間になります。
最下段から根に向かい、この区間の左右端を更新します。

現在の区間内にある親の標本キーでは、親の最大点をすでに子で調べています。
従って親の不等式はそのキーで必ず成立します。2 個の標本キーで成立すれば、その間の全域で
各一次不等式が成立します。親で新たに削れるのは両端から最初の標本キーまでの部分だけです。
標本が 1 個もなければ区間全体が 1 つの隙間に収まります。よって左右それぞれ最大 8 区間の
直線を調べれば十分で、更新後の端の位置も定数時間で追跡できます。

正の長さを持つ区間があれば、その内部方向の支持点が q 自身なら頂点、そうでなければ外部です。
支持線があるだけなら境界、1 本もなければ内部です。区間の端で支持面の両端を取り、外部なら近い接点、
頂点なら隣接点を求めます。有限の交点の絶対値は整数座標から 2³² 未満なので、探索は ±2³² で打ち切れます。
法線が水平な支持面は最小・最大 x 上で別に調べます。

## 計算量

親の表が m 区間なら子へ移す点とキーは合計で高々 2⌊(m−1)/8⌋ 個です。
子 2 個でも親の半分以下なので、子孫への追加分を幾何級数で足しても元の総量の定数倍です。
木全体の構築費は O(S log S) 以下、現在の経路上では各点の元の登録先は高々 1 か所です。
右の子用に保留する点は、期限を含む部分木の手前で一時的に残る 1 コピーだけです。
左の子から返った点を祖先用に保持するのも、その点が右の子全体を覆うときの 1 コピーだけです。
従って現在の経路と辞書で O(S) 空間を使います。

再構築の間に S ステップ進むか、少なくとも S/2 個の点が失効します。
期間中の構築および辞書操作をステップと失効に配分すると 1 件 O(log S) です。
失効 1 件の辞書コストは、点数 n に対するポテンシャル log(n!) の減少で支払えます。
一斉失効で途中から点数が小さくなる場合も、期間を打ち切る直前の点数が S/2 以上なので、
まとめて k 個失効するときのポテンシャル減少と O(k) の和は Ω(k log S) です。
挿入時のポテンシャル増加は O(log N) です。以上から更新は償却 O(log N)。
経路と追加の標本列の高さはいずれも O(log N) で、問い合わせは最悪 O(log N) です。
