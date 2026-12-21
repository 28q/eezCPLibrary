#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/DynamicConvexHull.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html
#include <algorithm>
#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace eez::fast {

// Online multiset. Leaf-oriented AVL with two implicit convex chains.
// O(log^2 n) worst-case updates, O(log n) searches, O(n) space.
// See Jacob & Brodal, arXiv:1902.11169, sec. 1.1 (Overmars--van Leeuwen).
class DynamicConvexHull {
public:
    using Point = std::pair<std::int32_t, std::int32_t>;
    using Wide = __int128_t;
    using Pair = std::pair<Point, Point>;
    enum class Location { outside, boundary, inside };

private:
    friend class IndexedDynamicHull;
    // Prefix of a chain: number of edges and sum of determinants.
    struct Prefix {
        Wide area = 0;
        int rank = 0;
        void add(const Prefix& d) { area += d.area; rank += d.rank; }
    };
    struct Bridge {
        Point a, b;
        int cut;       // rank of a in the left child
        Prefix shift;  // add to prefixes in the right child to get parent prefixes
    };
    struct Node;
    using Ptr = std::unique_ptr<Node>;
    struct Node {
        Ptr child[2];
        Point first;
        int height = 0, copies = 1;
        Bridge link[2]; // lower, upper, both in lexicographic order
        explicit Node(Point p) : first(p) {}
        bool leaf() const { return height == 0; }
        int balance() const { return child[0]->height - child[1]->height; }
    };
    Ptr root;
    int total = 0;
    Point last{};
    Prefix end[2]{};

    static Wide det(Point a, Point b) {
        return Wide(a.first)*b.second - Wide(a.second)*b.first;
    }
    static Wide turn(Point a, Point b, Point p) {
        return (Wide(b.first)-a.first)*(Wide(p.second)-a.second)
             - (Wide(b.second)-a.second)*(Wide(p.first)-a.first);
    }
    static Wide dot(Point p, Wide x, Wide y) {
        return x*p.first + y*p.second;
    }

    // x' = x + eps*y makes lexicographic order strict even on vertical edges.
    // Evaluate each candidate line at the first point of the right subtree.
    struct Line {
        long long dx, dy;
        Wide h;
        Line(const Bridge& e, Point s)
            : dx(1LL*e.b.first-e.a.first), dy(1LL*e.b.second-e.a.second),
              h(turn(e.a, s, e.b)) {}
    };
    static Bridge join(const Node* l, const Node* r, int upper) {
        const Point s = r->first;
        Prefix a, b;
        auto down = [upper](const Node*& v, Prefix& p, bool right) {
            if (right) p.add(v->link[upper].shift);
            v = v->child[right].get();
        };
        while (!l->leaf() && !r->leaf()) {
            Line x(l->link[upper], s), y(r->link[upper], s);
            Wide k = Wide(x.dy)*y.dx - Wide(y.dy)*x.dx;
            Wide h = x.h*y.dx - y.h*x.dx;
            if (!h) h = x.h*y.dy - y.h*x.dy;
            if (upper) { k = -k; h = -h; }
            // In lower-hull coordinates the left support height increases
            // with slope, the right one never increases. Discard one half.
            if (k < 0) {
                if (h < 0) down(l, a, true);
                else down(r, b, false);
            } else {
                if (h >= 0) down(l, a, false);
                else down(r, b, true);
            }
        }
        // At equality take the outer endpoints, dropping collinear interiors.
        while (!l->leaf()) {
            const auto& e = l->link[upper];
            Wide z = turn(e.a, e.b, r->first);
            down(l, a, upper ? z < 0 : z > 0);
        }
        while (!r->leaf()) {
            const auto& e = r->link[upper];
            Wide z = turn(e.a, e.b, l->first);
            down(r, b, upper ? z >= 0 : z <= 0);
        }
        return {l->first, r->first, a.rank,
                {a.area + det(l->first, r->first) - b.area, a.rank + 1 - b.rank}};
    }
    static void pull(Node& v, int mask = 3) {
        auto l = v.child[0].get(), r = v.child[1].get();
        v.first = l->first;
        v.height = 1 + std::max(l->height, r->height);
        for (int d : {0, 1}) if (mask & (1<<d)) v.link[d] = join(l, r, d);
    }
    static void rotate(Ptr& v, int side) {
        Ptr t = std::move(v->child[side]);
        v->child[side] = std::move(t->child[1-side]);
        pull(*v);
        t->child[1-side] = std::move(v);
        v = std::move(t);
        // Caller pulls the new root.
    }
    static void fix(Ptr& v, int mask) {
        int b = v->balance();
        if (b > 1 || b < -1) {
            int side = b < 0;
            if (v->child[side]->balance()*b < 0) {
                rotate(v->child[side], 1-side);
                pull(*v->child[side]);
            }
            rotate(v, side);
            mask = 3;
        }
        pull(*v, mask);
    }

    // Bits 0 and 1 indicate which geometric chains may have changed.
    // A different AVL shape alone does not affect a parent's bridge.
    static int update(Ptr& v, Point p, int delta) {
        if (!v || v->leaf()) {
            if (v && v->first == p) {
                if ((v->copies += delta) != 0) return 0;
                v.reset();
            } else {
                if (delta < 0) return -1;
                Ptr t = std::make_unique<Node>(p);
                if (v) {
                    Ptr parent = std::make_unique<Node>(p);
                    int side = v->first < p;
                    parent->child[side] = std::move(t);
                    parent->child[1-side] = std::move(v);
                    pull(*parent);
                    t = std::move(parent);
                }
                v = std::move(t);
            }
            return 3;
        }
        int side = p >= v->child[1]->first;
        int height = v->child[side]->height;
        int mask = update(v->child[side], p, delta);
        if (mask < 0 || (!mask && height == v->child[side]->height)) return mask;
        if (!v->child[side]) {
            Ptr sibling = std::move(v->child[1-side]);
            v = std::move(sibling);
            return 3;
        }
        int changed = mask;
        for (int d : {0, 1}) if (mask & (1<<d)) {
            const auto& e = v->link[d];
            if (e.a < p && p < e.b) {
                Wide z = turn(e.a,e.b,p);
                if (delta < 0 || (d ? z <= 0 : z >= 0)) changed ^= 1<<d;
            }
        }
        // Hidden points in the right child can still alter the prefix
        // subtracted at b. On the left even the prefix at a is unchanged.
        fix(v, side ? mask : changed);
        return changed;
    }
    void refresh() {
        end[0] = end[1] = {};
        if (!root) return;
        auto v = root.get();
        while (!v->leaf()) {
            for (int d : {0, 1}) end[d].add(v->link[d].shift);
            v = v->child[1].get();
        }
        last = v->first;
    }

    std::optional<Point> support(Wide x, Wide y) const {
        if (!root) return std::nullopt;
        auto v = root.get();
        while (!v->leaf()) {
            const auto& e = v->link[y > 0];
            v = v->child[dot(e.a,x,y) < dot(e.b,x,y)].get();
        }
        return v->first;
    }
    // Each retained child interval is contiguous. A bridge hidden by an
    // ancestor lies completely to one side of the current search interval.
    template<class Right>
    Point search(int d, Right right) const {
        auto v = root.get();
        Point lo = v->first, hi = last;
        while (lo != hi) {
            const auto& e = v->link[d];
            if (hi <= e.a) v = v->child[0].get();
            else if (e.b <= lo) v = v->child[1].get();
            else if (right(e.a, e.b)) {
                lo = e.b;
                v = v->child[1].get();
            } else {
                hi = e.a;
                v = v->child[0].get();
            }
        }
        return lo;
    }
    // Sign relative to a chain at the projected abscissa of p.
    Wide side(Point p, int d) const {
        auto v = root.get();
        while (!v->leaf()) {
            const auto& e = v->link[d];
            if (p < e.a) v = v->child[0].get();
            else if (p > e.b) v = v->child[1].get();
            else return turn(e.a, e.b, p);
        }
        return 0;
    }
    Point contact(Point q, int d, bool rightmost) const {
        return search(d, [=](Point a, Point b) {
            Wide z = turn(a,b,q);
            bool visible = d ? z > 0 : z < 0;
            return rightmost ? (b <= q || visible) : (b <= q && !visible);
        });
    }
    int rank_on(Point p, int d) const {
        auto v = root.get();
        int rank = 0;
        while (!v->leaf()) {
            const auto& e = v->link[d];
            if (p <= e.a) v = v->child[0].get();
            else if (p >= e.b) {
                rank += e.shift.rank;
                v = v->child[1].get();
            } else return -1;
        }
        return v->first == p ? rank : -1;
    }
    static void emit(const Node* v, int d, Point lo, Point hi, std::vector<Point>& out) {
        if (lo == hi) { out.push_back(lo); return; }
        const auto& e = v->link[d];
        if (lo <= e.a) emit(v->child[0].get(), d, lo, std::min(hi,e.a), out);
        if (hi >= e.b) emit(v->child[1].get(), d, std::max(lo,e.b), hi, out);
    }

public:
    int size() const { return total; }
    bool empty() const { return !root; }
    int count(Point p) const {
        auto v = root.get();
        if (!v) return 0;
        while (!v->leaf()) v = v->child[p >= v->child[1]->first].get();
        return p == v->first ? v->copies : 0;
    }
    void insert(Point p) {
        if (update(root, p, 1)) refresh();
        ++total;
    }
    bool erase(Point p) {
        int mask = update(root, p, -1);
        if (mask < 0) return false;
        if (mask) refresh();
        --total;
        return true;
    }
    int hull_size() const {
        return root && !root->leaf() ? end[0].rank + end[1].rank : int(bool(root));
    }
    Wide area2() const { return end[0].area - end[1].area; }
    std::optional<Point> maximum(long long a, long long b) const { return support(a,b); }
    std::optional<Point> minimum(long long a, long long b) const {
        return support(-Wide(a), -Wide(b));
    }
    // Nonzero normal (a,b). Touching the hull counts as intersection.
    bool intersects(long long a, long long b, Wide c) const {
        return root && dot(*minimum(a,b),a,b) <= c && c <= dot(*maximum(a,b),a,b);
    }
    Location locate(Point p) const {
        if (!root || p < root->first || p > last) return Location::outside;
        Wide l = side(p,0), r = side(p,1);
        if (l < 0 || r > 0) return Location::outside;
        return l && r ? Location::inside : Location::boundary;
    }
    // For an exterior q, all points p satisfy turn(q,first,p) >= 0 and
    // turn(q,second,p) <= 0. Choose the nearer endpoint of a tangent edge.
    std::optional<Pair> tangents(Point q) const {
        if (!root) return std::nullopt;
        if (q < root->first) return Pair{contact(q,0,true), contact(q,1,true)};
        if (q > last) return Pair{contact(q,1,false), contact(q,0,false)};
        if (side(q,0) < 0) return Pair{contact(q,0,true), contact(q,0,false)};
        if (side(q,1) > 0) return Pair{contact(q,1,false), contact(q,1,true)};
        return std::nullopt;
    }
    // Zero-based CCW, starting at the lexicographic minimum.
    std::optional<Point> kth(int k) const {
        int n = hull_size();
        if (k < 0 || k >= n) return std::nullopt;
        int d = k > end[0].rank;
        if (d) k = n-k;
        auto v = root.get();
        while (!v->leaf()) {
            const auto& e = v->link[d];
            bool right = k > e.cut;
            if (right) k -= e.shift.rank;
            v = v->child[right].get();
        }
        return v->first;
    }
    std::optional<Pair> neighbors(Point p) const {
        int n = hull_size();
        if (n < 2) return std::nullopt;
        int k = rank_on(p,0);
        if (k < 0) {
            int j = rank_on(p,1);
            if (j < 0) return std::nullopt;
            k = n-j;
        }
        return Pair{*kth(k ? k-1 : n-1), *kth(k+1 == n ? 0 : k+1)};
    }
    std::vector<Point> vertices() const {
        std::vector<Point> out;
        if (!root) return out;
        out.reserve(hull_size()+std::size_t(2));
        emit(root.get(), 0, root->first, last, out);
        if (end[1].rank > 1) {
            auto n = out.size();
            emit(root.get(), 1, root->first, last, out);
            out.pop_back();
            std::reverse(out.begin()+n, out.end());
            out.pop_back();
        }
        return out;
    }
};

} // namespace eez::fast
