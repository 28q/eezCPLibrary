#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/AmortizedDynamicHull.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/AmortizedDynamicHull.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace eez::fast {

// Fully online. Fixed K: amortized O(log n) updates, O(n^(1/K) log n)
// support, tangent, location and neighbor queries, linear space.
// See docs/geometry/AmortizedDynamicHull.md for the tradeoff and proof.
template<int K = 8>
class AmortizedDynamicHull {
    static_assert(K >= 1 && K <= 64);
public:
    using Point = std::pair<std::int32_t, std::int32_t>;
    using Pair = std::pair<Point, Point>;
    using Wide = __int128_t;
    enum class Location { outside, boundary, inside };

private:
    friend class IndexedDynamicHull;
    static Wide turn(Point a, Point b, Point c) {
        return (Wide(b.first)-a.first)*(Wide(c.second)-a.second)
             - (Wide(b.second)-a.second)*(Wide(c.first)-a.first);
    }
    static Wide dot(Point p, Wide x, Wide y) {
        return x*p.first + y*p.second;
    }
    // Both chains run from lexicographic minimum to maximum.
    struct Links { int to[2] = {-1,-1}; }; // predecessor, successor
    struct Bridge {
        int at[2] = {-1,-1};  // left and right endpoint
        int old[2] = {-1,-1}; // links overwritten when splicing
    };
    struct Node {
        int lo = -1, hi = -1;
        Bridge e[2];
    };
    struct Block {
        struct Item {
            Point p;
            Links chain[2]{};
            bool live = true;
        };
        std::vector<Item> a;
        std::vector<Node> t; // preorder, 2m-1 nodes

        int& link(int i, int d, int side) { return a[i].chain[d].to[side]; }
        int link(int i, int d, int side) const { return a[i].chain[d].to[side]; }
        Wide orient(int i, int j, int k, int d) const {
            Wide z = turn(a[i].p,a[j].p,a[k].p);
            return d ? -z : z;
        }
        void splice(Bridge& e, int d, int x, int y) {
            e = {{x,y},{link(x,d,1),link(y,d,0)}};
            link(x,d,1) = y;
            link(y,d,0) = x;
        }
        void build(int v, int l, int r) {
            Node& u = t[v];
            u.lo = l;
            u.hi = r-1;
            if (r-l == 1) return;
            int m = l+(r-l)/2;
            build(v+1,l,m);
            build(v+2*(m-l),m,r);
            for (int d : {0,1}) {
                int x = m-1, y = m;
                for (;;) {
                    int i = link(x,d,0), j = link(y,d,1);
                    if (i >= 0 && orient(x,y,i,d) <= 0) x = i;
                    else if (j >= 0 && orient(x,y,j,d) <= 0) y = j;
                    else break;
                }
                splice(u.e[d],d,x,y);
            }
        }

        // Undo the two splices on descent. A bridge needs repair only when
        // one of its endpoints is removed. Empty children are bypassed.
        void remove(int v, int l, int r, int id) {
            Node& u = t[v];
            if (r-l == 1) {
                u.lo = u.hi = -1;
                a[id].live = false;
                return;
            }
            int m = l+(r-l)/2, c[2] = {v+1,v+2*(m-l)}, s = id >= m;
            Node& left = t[c[0]];
            Node& right = t[c[1]];
            if (left.lo >= 0 && right.lo >= 0) {
                for (int d : {0,1}) {
                    const Bridge& e = u.e[d];
                    link(e.at[0],d,1) = e.old[0];
                    link(e.at[1],d,0) = e.old[1];
                }
            }
            remove(c[s],s ? m : l,s ? r : m,id);
            if (left.lo < 0 || right.lo < 0) {
                const Node& rest = left.lo < 0 ? right : left;
                u.lo = rest.lo;
                u.hi = rest.hi;
                return;
            }
            u.lo = left.lo;
            u.hi = right.hi;
            for (int d : {0,1}) {
                Bridge& e = u.e[d];
                int x = e.at[s], y = e.at[1-s];
                if (id == x) {
                    // In scan order the affected child comes first. Start
                    // just past the gap, then both cursors move backwards.
                    x = e.old[s];
                    if (x < 0) x = s ? right.lo : left.hi;
                    for (;;) {
                        int i = link(x,d,s), j = link(y,d,s);
                        if (i >= 0 && orient(x,y,i,d^s) <= 0) x = i;
                        else if (j >= 0 && orient(x,y,j,d^s) < 0) y = j;
                        else break;
                    }
                }
                splice(e,d,s ? y : x,s ? x : y);
            }
        }
        void erase(int id) { remove(0,0,int(a.size()),id); }
        void append(std::vector<Point>& out) const {
            for (const auto& item : a) if (item.live) out.push_back(item.p);
        }

        // A clipped child chain is always an interval of the original one.
        template<class Right>
        int search(int d, Right go_right) const {
            int v = 0, l = 0, r = int(a.size()), lo = t[0].lo, hi = t[0].hi;
            while (lo != hi) {
                int m = l+(r-l)/2;
                bool right = lo >= m;
                if (!right && hi >= m) {
                    const auto& e = t[v].e[d];
                    int x = e.at[0], y = e.at[1];
                    right = go_right(a[x].p,a[y].p);
                    if (right) lo = y;
                    else hi = x;
                }
                if (right) { v += 2*(m-l); l = m; }
                else { ++v; r = m; }
            }
            return lo;
        }
        Point support(Wide x, Wide y) const {
            int i = search(y > 0,[=](Point p, Point q) {
                return dot(p,x,y) < dot(q,x,y);
            });
            return a[i].p;
        }

        // Keep a constant-size witness for the directions seen from q.
        // Include the far endpoint as well if a tangent follows an edge.
        void witness(Point q, std::vector<Point>& out) const {
            int lo = t[0].lo, hi = t[0].hi;
            if (lo == hi) { out.push_back(a[lo].p); return; }
            auto add = [&](int i, int d) {
                out.push_back(a[i].p);
                for (int s : {0,1}) {
                    int j = link(i,d,s);
                    if (j < 0) j = link(i,1-d,1-s);
                    if (j >= 0 && !turn(q,a[i].p,a[j].p)) out.push_back(a[j].p);
                }
            };
            auto contact = [&](int d, bool last) {
                int i = search(d,[=](Point x, Point y) {
                    Wide z = turn(x,y,q);
                    bool visible = d ? z > 0 : z < 0;
                    return last ? (y <= q || visible) : (y <= q && !visible);
                });
                add(i,d);
            };
            if (q < a[lo].p || q > a[hi].p) {
                for (int d : {0,1}) contact(d,q < a[lo].p);
                return;
            }
            // The two edges straddling q certify containment. If q is
            // outside, only the violated chain supplies tangent points.
            for (int d : {0,1}) {
                int i = search(d,[=](Point, Point y) { return y <= q; });
                int j = link(i,d,1);
                if (j < 0) j = link(i,d,0);
                Wide z = turn(a[i].p,a[j].p,q);
                if (d ? z > 0 : z < 0) {
                    contact(d,false);
                    contact(d,true);
                    return;
                }
                out.push_back(a[i].p);
                out.push_back(a[j].p);
                if (a[i].p == q) add(i,d);
            }
        }
    };

    struct Slot { Block* block = nullptr; int index = 0, count = 0; };
    using Owner = std::unique_ptr<Block>;
    std::map<Point,Slot> data;
    Owner base;
    std::array<std::vector<Owner>,K> levels;
    int total = 0, scale = 1, changes = 0;
    std::size_t radix = 2;

    Owner make(std::vector<Point>& points) {
        if (points.empty()) return {};
        std::sort(points.begin(),points.end());
        Owner b = std::make_unique<Block>();
        b->a.reserve(points.size());
        for (Point p : points) {
            auto& slot = data.find(p)->second;
            slot.block = b.get();
            slot.index = int(b->a.size());
            b->a.push_back({p});
        }
        b->t.resize(2*points.size()-1);
        b->build(0,0,int(points.size()));
        return b;
    }
    // End an epoch after ceil(scale/2) distinct-coordinate changes.
    // Base points never enter the carry schedule during this epoch.
    void rebuild() {
        for (auto& row : levels) std::vector<Owner>().swap(row);
        base.reset();
        changes = 0;
        scale = std::max(1,int(data.size()));
        unsigned bits = std::bit_width(unsigned(scale));
        radix = std::size_t(1) << ((bits+K-1)/K);
        std::vector<Point> points;
        points.reserve(data.size());
        for (auto& entry : data) points.push_back(entry.first);
        base = make(points);
    }
    bool expired() { return ++changes >= scale - scale/2; }
    void carry(Point p) {
        std::vector<Point> points{p};
        for (auto& row : levels) {
            if (row.size()+1 < radix) {
                row.push_back(make(points));
                return;
            }
            for (auto& b : row) b->append(points);
            row.clear();
        }
        // radix^K > scale, so the current epoch cannot overflow.
        rebuild();
    }
    template<class F> void blocks(F visit) const {
        if (base && base->t[0].lo >= 0) visit(*base);
        for (const auto& row : levels)
            for (const auto& b : row) if (b->t[0].lo >= 0) visit(*b);
    }
    std::optional<Point> support(Wide x, Wide y) const {
        std::optional<Point> best;
        blocks([&](const Block& b) {
            Point p = b.support(x,y);
            if (!best || dot(p,x,y) > dot(*best,x,y) ||
                (dot(p,x,y) == dot(*best,x,y) && p < *best)) best = p;
        });
        return best;
    }
    static std::vector<Point> scan(const std::vector<Point>& points) {
        if (points.size() < 2) return points;
        std::vector<Point> h;
        for (int d : {0,1}) {
            auto start = h.size();
            for (std::size_t k = 0; k < points.size(); ++k) {
                Point p = points[d ? points.size()-1-k : k];
                while (h.size() >= start+2 && turn(h[h.size()-2],h.back(),p) <= 0)
                    h.pop_back();
                h.push_back(p);
            }
            h.pop_back();
        }
        return h;
    }
    std::vector<Point> local(Point q) const {
        std::vector<Point> a;
        blocks([&](const Block& b) { b.witness(q,a); });
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end()),a.end());
        return scan(a);
    }

public:
    int size() const { return total; }
    bool empty() const { return data.empty(); }
    int count(Point p) const {
        auto i = data.find(p);
        return i == data.end() ? 0 : i->second.count;
    }
    void insert(Point p) {
        ++total;
        if (++data[p].count > 1) return;
        if (expired()) rebuild();
        else carry(p);
    }
    bool erase(Point p) {
        auto i = data.find(p);
        if (i == data.end()) return false;
        --total;
        if (--i->second.count == 0) {
            auto s = i->second;
            data.erase(i);
            if (expired()) rebuild();
            else s.block->erase(s.index);
        }
        return true;
    }
    std::optional<Point> maximum(long long x, long long y) const { return support(x,y); }
    std::optional<Point> minimum(long long x, long long y) const {
        return support(-Wide(x),-Wide(y));
    }
    bool intersects(long long x, long long y, Wide c) const {
        return !empty() && dot(*minimum(x,y),x,y) <= c && c <= dot(*maximum(x,y),x,y);
    }
    Location locate(Point q) const {
        auto h = local(q);
        int n = int(h.size());
        if (!n) return Location::outside;
        if (n <= 2) return h.front() <= q && q <= h.back() && !turn(h.front(),h.back(),q)
            ? Location::boundary : Location::outside;
        bool boundary = false;
        for (int i=0; i<n; ++i) {
            Wide z = turn(h[i],h[(i+1)%n],q);
            if (z < 0) return Location::outside;
            if (!z) boundary = true;
        }
        return boundary ? Location::boundary : Location::inside;
    }
    std::optional<Pair> tangents(Point q) const {
        auto h = local(q);
        int n = int(h.size());
        if (!n) return std::nullopt;
        if (n <= 2 && !turn(q,h.front(),h.back())) {
            if (h.front() <= q && q <= h.back()) return std::nullopt;
            Point p = q < h.front() ? h.front() : h.back();
            return Pair{p,p};
        }
        Pair ans{};
        bool found = false;
        auto visible = [&](int i) { return turn(h[i],h[(i+1)%n],q) < 0; };
        bool prev = visible(n-1);
        for (int i=0; i<n; ++i) {
            bool next = visible(i);
            if (prev && !next) { ans.first = h[i]; found = true; }
            if (!prev && next) ans.second = h[i];
            prev = next;
        }
        if (!found) return std::nullopt;
        return ans;
    }
    std::optional<Pair> neighbors(Point q) const {
        auto h = local(q);
        int n = int(h.size());
        for (int i=0; i<n && n>1; ++i)
            if (h[i] == q) return Pair{h[(i+n-1)%n],h[(i+1)%n]};
        return std::nullopt;
    }
    // For bulk output, iterating the already sorted dictionary is linear.
    std::vector<Point> vertices() const {
        std::vector<Point> p;
        p.reserve(data.size());
        for (auto& entry : data) p.push_back(entry.first);
        return scan(p);
    }
};

} // namespace eez::fast
