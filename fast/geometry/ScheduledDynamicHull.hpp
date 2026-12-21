#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/ScheduledDynamicHull.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/ScheduledDynamicHull.hpp.html
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Each insertion or empty step advances the clock once. Expiry is known
// at insertion; future points and queries need not be known.
// Amortized O(log n) updates, worst-case O(log n) queries, O(n) space.
class ScheduledDynamicHull {
public:
    using Point = std::pair<std::int32_t,std::int32_t>;
    using Pair = std::pair<Point,Point>;
    using Wide = __int128_t;
    enum class Location { outside, boundary, inside };
    static constexpr int forever = std::numeric_limits<int>::max();

private:
    using Time = long long;
    using Item = std::pair<Point,int>; // point, exclusive end
    using List = std::vector<Item>;
    static constexpr int stride = 8;
    static constexpr Time inf = 1LL << 32;
    struct Slope {
        Time x, y; // rational x/y, y > 0
        bool operator<(Slope b) const { return Wide(x)*b.y < Wide(b.x)*y; }
    };
    struct Cell {
        Slope start;
        Point p;
        int up; // last sampled key in the parent, or zero
    };
    using Catalog = std::vector<Cell>;
    struct Frame {
        Time l, r;
        List pending, carry;
        Catalog cat[2];
        Frame(Time l_, Time r_) : l(l_), r(r_) {}
    };
    std::vector<Frame> path;
    std::multiset<Item> live;
    std::multimap<int,Point> expiry;
    int clock_ = -1, scale = 1;
    std::size_t leaf = 0;

    static List merge(const List& a, const List& b) {
        List out;
        out.reserve(a.size()+b.size());
        std::merge(a.begin(),a.end(),b.begin(),b.end(),std::back_inserter(out));
        return out;
    }
    static Wide dot(Point p, Wide a, Wide b) { return a*p.first + b*p.second; }
    static Slope meet(Point p, Point q, int sign) {
        return {sign*(Time(p.second)-q.second),Time(q.first)-p.first};
    }

    // Maximize t*x + sign*y. Merge two sorted streams of points and
    // retain every stride-th parent breakpoint, even if it is redundant.
    static Catalog build(const List& full, const Catalog& parent, int sign) {
        Catalog h;
        auto push = [&](Point p) {
            if (!h.empty() && h.back().p.first == p.first) {
                if (sign*(Time(h.back().p.second)-p.second) >= 0) return;
                h.pop_back();
            }
            while (h.size() > 1 && !(h.back().start < meet(h.back().p,p,sign)))
                h.pop_back();
            h.push_back({h.empty() ? Slope{0,1} : meet(h.back().p,p,sign),p,0});
        };
        std::size_t k = stride;
        for (const auto& z : full) {
            while (k < parent.size() && parent[k].p.first < z.first.first) {
                push(parent[k].p);
                k += stride;
            }
            push(z.first);
        }
        for (; k < parent.size(); k += stride) push(parent[k].p);
        if (parent.size() <= stride) return h;
        Catalog out;
        out.reserve(h.size()+parent.size()/stride);
        out.push_back(h[0]);
        k = stride;
        std::size_t j = 1;
        while (j < h.size() || k < parent.size()) {
            bool use_h = j < h.size() && (k >= parent.size() || !(parent[k].start < h[j].start));
            bool use_k = k < parent.size() && (j >= h.size() || !(h[j].start < parent[k].start));
            Slope s = use_h ? h[j].start : parent[k].start;
            if (use_h) ++j;
            if (use_k) k += stride;
            out.push_back({s,h[j-1].p,int(k-stride)});
        }
        return out;
    }
    void catalog(const List& full) {
        std::size_t v = path.size()-1;
        const Catalog empty;
        for (int d : {0,1})
            path[v].cat[d] = build(full,v ? path[v-1].cat[d] : empty,d ? 1 : -1);
    }
    // Enter the leftmost unvisited leaf of [l,r). Incoming items come
    // from earlier ticks. A partially covered interval follows its end.
    void enter(Time l, Time r, List incoming, const std::optional<Item>& fresh) {
        while (true) {
            auto& u = path.emplace_back(l,r);
            List full, left;
            Time mid = (l+r)/2;
            for (const auto& z : incoming) {
                if (z.second >= r) full.push_back(z);
                else {
                    left.push_back(z);
                    if (z.second > mid) u.pending.push_back(z);
                }
            }
            if (r-l == 1 && fresh) {
                full.insert(std::lower_bound(full.begin(),full.end(),*fresh),*fresh);
                if (fresh->second > r) u.carry.push_back(*fresh);
            }
            catalog(full);
            if (r-l == 1) break;
            incoming = std::move(left);
            r = mid;
        }
        leaf = path.size();
        // Finish sampling under a potentially large time leaf. Thus even
        // the first step of a bottom-up query examines only O(1) cells.
        while (std::max(path.back().cat[0].size(),path.back().cat[1].size()) > stride) {
            path.emplace_back(l,r);
            catalog({});
        }
    }
    void step(std::optional<Item> fresh) {
        if (clock_ == forever-1) throw std::length_error("ScheduledDynamicHull clock");
        if (fresh && fresh->second <= clock_+1) throw std::invalid_argument("expired point");
        ++clock_;
        while (!expiry.empty() && expiry.begin()->first <= clock_) {
            auto i = expiry.begin();
            live.erase(live.find({i->second,i->first}));
            expiry.erase(i);
        }
        if (path.empty() || path.front().r == clock_ || live.size()*2 < std::size_t(scale)) {
            std::vector<Frame>().swap(path);
            scale = std::max(1,int(live.size()));
            enter(clock_,Time(clock_)+scale,List(live.begin(),live.end()),fresh);
        } else {
            while (path.size() > leaf) path.pop_back();
            List out;
            while (path.back().r == clock_) {
                out = merge(path.back().carry,out);
                path.pop_back();
            }
            auto& u = path.back();
            for (const auto& z : out) if (z.second > u.r) u.carry.push_back(z);
            List right = merge(u.pending,out);
            List().swap(u.pending);
            enter(clock_,u.r,std::move(right),fresh);
        }
        if (fresh) {
            live.insert(*fresh);
            expiry.emplace(fresh->second,fresh->first);
        }
    }

    // The child supplies the preceding sampled parent index. All remaining
    // comparisons are inside a single gap of the sample.
    Pair face(int d, Wide x, Wide y) const {
        Pair ans{};
        bool any = false;
        int i = 0;
        auto take = [&](Point p) {
            if (!any || dot(p,x,y) > dot(ans.first,x,y)) ans = {p,p};
            else if (dot(p,x,y) == dot(ans.first,x,y)) {
                ans.first = std::min(ans.first,p);
                ans.second = std::max(ans.second,p);
            }
            any = true;
        };
        Wide den = d ? y : -y;
        for (auto v = path.rbegin(); v != path.rend(); ++v) {
            const auto& c = v->cat[d];
            if (c.empty()) { i = 0; continue; }
            while (i+1 < int(c.size()) && Wide(c[i+1].start.x)*den <= x*c[i+1].start.y) ++i;
            take(c[i].p);
            if (i && Wide(c[i].start.x)*den == x*c[i].start.y) take(c[i-1].p);
            i = c[i].up;
        }
        return ans;
    }
    std::optional<Point> support(Wide x, Wide y) const {
        if (live.empty()) return std::nullopt;
        if (!y) return x <= 0 ? live.begin()->first : face(0,inf,-1).first;
        return face(y>0,x,y).first;
    }

    // Intersect all (p-q).(t,sign) <= 0. The current interval is already
    // feasible at every sampled parent key it contains. Only the two
    // boundary gaps can shrink; recompute their indices after clipping.
    bool feasible(Point q, int d, Slope& lo, Slope& hi) const {
        int i = 0, j = 0, sign = d ? 1 : -1;
        for (auto v = path.rbegin(); v != path.rend(); ++v) {
            const auto& c = v->cat[d];
            if (c.empty()) { i = j = 0; continue; }
            auto seek = [&](int& k, Slope s) {
                while (k && s < c[k].start) --k;
                while (k+1 < int(c.size()) && !(s < c[k+1].start)) ++k;
            };
            seek(i,lo);
            seek(j,hi);
            auto clip = [&](int k) {
                Point p = c[k].p;
                Time x = Time(p.first)-q.first, y = sign*(Time(q.second)-p.second);
                if (!x) return y >= 0;
                if (x > 0) hi = std::min(hi,Slope{y,x});
                else lo = std::max(lo,Slope{-y,-x});
                return !(hi < lo);
            };
            for (int k = i; k <= j && k-i < stride; ++k) if (!clip(k)) return false;
            for (int k = j; k-i >= stride && j-k < stride; --k) if (!clip(k)) return false;
            seek(i,lo);
            seek(j,hi);
            i = c[i].up;
            j = c[j].up;
        }
        return true;
    }

    struct View {
        Location where = Location::inside;
        Pair contacts{};
        bool vertex = false;
    };
    View inspect(Point q) const {
        View z;
        if (live.empty()) { z.where = Location::outside; return z; }
        auto touch = [&](Pair f, Time x, Time y) {
            if (dot(f.first,x,y) != dot(q,x,y)) return;
            if (z.where == Location::inside) z.where = Location::boundary;
            for (Point p : {f.first,f.second}) if (p != q) {
                // For a supporting edge, retain the endpoint nearest q on
                // the exterior, and the other endpoint if q is a vertex.
                Point other = p == f.first ? f.second : f.first;
                if (other != q && p != other && std::min(p,q) <= other && other <= std::max(p,q))
                    continue;
                Wide dir = Wide(x)*(Time(p.second)-q.second) - Wide(y)*(Time(p.first)-q.first);
                (dir > 0 ? z.contacts.first : z.contacts.second) = p;
            }
        };
        for (int d : {0,1}) {
            Slope lo{-inf,1}, hi{inf,1};
            if (!feasible(q,d,lo,hi)) continue;
            int s = d ? 1 : -1;
            if (lo < hi) {
                Time x = lo.x+hi.x, y = s*(lo.y+hi.y);
                if (face(d,x,y).first == q) z.vertex = true;
                else z.where = Location::outside;
            }
            for (auto t : {lo,hi}) touch(face(d,t.x,s*t.y),t.x,s*t.y);
        }
        // All finite breakpoints have magnitude < 2^32. At the two
        // horizontal normals the full support face can be vertical.
        for (int s : {-1,1}) {
            auto p = s < 0 ? live.begin()->first : live.rbegin()->first;
            if (q.first == p.first)
                touch({face(0,s*inf,-1).first,face(1,s*inf,1).first},s,0);
        }
        return z;
    }

public:
    int time() const { return clock_; }
    int size() const { return int(live.size()); }
    bool empty() const { return live.empty(); }
    // First tick is 0. Active on [time of insertion, until).
    void insert(Point p, int until = forever) { step(Item{p,until}); }
    void advance() { step(std::nullopt); }
    std::optional<Point> maximum(long long a, long long b) const { return support(a,b); }
    std::optional<Point> minimum(long long a, long long b) const {
        return support(-Wide(a),-Wide(b));
    }
    bool intersects(long long a, long long b, Wide c) const {
        return !empty() && dot(*minimum(a,b),a,b) <= c && c <= dot(*maximum(a,b),a,b);
    }
    Location locate(Point q) const { return inspect(q).where; }
    std::optional<Pair> tangents(Point q) const {
        auto v = inspect(q);
        if (v.where != Location::outside || empty()) return std::nullopt;
        return v.contacts;
    }
    std::optional<Pair> neighbors(Point p) const {
        if (empty() || live.begin()->first == live.rbegin()->first) return std::nullopt;
        auto v = inspect(p);
        if (!v.vertex) return std::nullopt;
        return Pair{v.contacts.second,v.contacts.first};
    }
};

} // namespace eez::fast
