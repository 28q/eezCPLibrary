#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/IndexedDynamicHull.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/IndexedDynamicHull.hpp.html
#include "AmortizedDynamicHull.hpp"
#include "DynamicConvexHull.hpp"
#include <bit>
#include <map>
#include <memory>
#include <vector>

namespace eez::fast {

// Fully online, including arbitrary erasures. Amortized O(log^(3/2) n)
// updates, worst-case O(log n) geometric queries, O(n) space.
// See docs/geometry/IndexedDynamicHull.md for the interval index.
class IndexedDynamicHull {
    using Hull = DynamicConvexHull;
    using Blocks = AmortizedDynamicHull<>;
    using Block = Blocks::Block;
    using Owner = Blocks::Owner;
    using Int = long long;
public:
    using Point = Hull::Point;
    using Pair = Hull::Pair;
    using Wide = Hull::Wide;
    using Location = Hull::Location;

private:
    static Wide dot(Point p, Wide a, Wide b) { return Hull::dot(p,a,b); }
    static constexpr Int inf = 1LL << 32;
    struct Slope {
        Int x, y;
        bool operator<(Slope b) const { return Wide(x)*b.y < Wide(b.x)*y; }
    };
    struct Range {
        Slope l{-inf,1}, r{inf,1};
    };
    struct Node {
        std::vector<Slope> cuts;
        std::vector<std::unique_ptr<Node>> kids;
        std::map<Point,Range> items;
        Hull hull;

        int child(Slope s) const {
            return int(std::upper_bound(cuts.begin(),cuts.end(),s)-cuts.begin());
        }
        const Node* descend(Wide x, Wide den) const {
            if (kids.empty()) return nullptr;
            auto it = std::upper_bound(cuts.begin(),cuts.end(),x,
                [den](Wide a, Slope b) { return a*b.y < Wide(b.x)*den; });
            return kids[it-cuts.begin()].get();
        }
        // Stop at the first separator in (l,r], otherwise at a leaf.
        int route(Range a) const {
            if (kids.empty()) return -1;
            int i = child(a.l);
            return i == child(a.r) ? i : -1;
        }
        void put(Point p, Range a) {
            items.emplace(p,a);
            hull.insert(p);
        }
        void erase(Point p, Range a) {
            int i = route(a);
            if (i >= 0) kids[i]->erase(p,a);
            else {
                items.erase(p);
                hull.erase(p);
            }
        }
        // Only ranges owned by the splitting node can change owner.
        void split(int i) {
            Node& left = *kids[i];
            auto right = std::make_unique<Node>();
            Slope s;
            if (left.kids.empty()) {
                std::vector<Slope> keys;
                keys.reserve(left.items.size());
                for (const auto& e : left.items) keys.push_back(e.second.l);
                std::sort(keys.begin(),keys.end());
                s = keys[keys.size()/2];
            } else {
                int m = int(left.cuts.size()/2);
                s = left.cuts[m];
                right->cuts.assign(left.cuts.begin()+m+1,left.cuts.end());
                left.cuts.resize(m);
                for (int j=m+1; j<int(left.kids.size()); ++j)
                    right->kids.push_back(std::move(left.kids[j]));
                left.kids.resize(m+1);
            }
            for (auto it=left.items.begin(); it!=left.items.end();) {
                auto [p,a] = *it;
                if (a.r < s) { ++it; continue; }
                (a.l < s ? *this : *right).put(p,a);
                left.hull.erase(p);
                it = left.items.erase(it);
            }
            cuts.insert(cuts.begin()+i,s);
            kids.insert(kids.begin()+i+1,std::move(right));
        }
        bool add(Point p, Range a, std::size_t degree, std::size_t limit) {
            int i = route(a);
            if (i < 0) put(p,a);
            else if (kids[i]->add(p,a,degree,limit)) split(i);
            return kids.empty() ? items.size() > limit : kids.size() > 2*degree;
        }
    };
    struct Index {
        std::unique_ptr<Node> root;
        std::size_t degree = 0, limit = 0, budget = 0, used = 0;
        void reset(std::size_t b, std::size_t blocks, int scale) {
            root = std::make_unique<Node>();
            degree = b;
            limit = 4*blocks;
            budget = 3*std::size_t(scale);
            used = 0;
        }
        void add(Point p, Range a) {
            if (root->add(p,a,degree,limit)) {
                auto top = std::make_unique<Node>();
                top->kids.push_back(std::move(root));
                top->split(0);
                root = std::move(top);
            }
        }
        void copy_from(const Node& v) {
            for (const auto& [p,a] : v.items) add(p,a);
            for (const auto& c : v.kids) copy_from(*c);
        }
        void insert(Point p, Range a) {
            // Discard obsolete cuts, keeping the tree linear in current n.
            if (++used > budget) {
                auto old = std::move(root);
                root = std::make_unique<Node>();
                copy_from(*old);
                used = 1;
            }
            add(p,a);
        }
    } index[2];

    std::map<Point,Blocks::Slot> data;
    Owner base;
    std::vector<std::vector<Owner>> levels;
    int total = 0, scale = 1, changes = 0;
    std::size_t radix = 2;

    // Consecutive vertices exchange optimality at a rational normal.
    // The unfavourable endpoint of a vertical edge has no finite interval.
    void change(const Block& b, int i, int d, bool add) {
        Point p = b.a[i].p;
        int sign = d ? 1 : -1;
        Range a;
        for (int side : {0,1}) {
            int j = b.link(i,d,side);
            if (j < 0) continue;
            Point q = b.a[j].p;
            Int dx = Int(q.first)-p.first, dy = sign*(Int(p.second)-q.second);
            if (!dx) {
                if (dy < 0) return;
            } else if (side) a.r = {dy,dx};
            else a.l = {-dy,-dx};
        }
        if (add) index[d].insert(p,a);
        else index[d].root->erase(p,a);
    }
    void register_block(const Block& b, bool add) {
        for (int d : {0,1})
            for (int i=b.t[0].lo; i>=0; i=b.link(i,d,1)) change(b,i,d,add);
    }
    void remove(Block& b, int id) {
        Point p = b.a[id].p;
        int l[2]{}, r[2]{};
        bool active[2];
        for (int d : {0,1}) {
            active[d] = b.search(d,[=](Point,Point y) { return y <= p; }) == id;
            if (!active[d]) continue;
            l[d] = b.link(id,d,0);
            r[d] = b.link(id,d,1);
            for (int i : {l[d],id,r[d]}) if (i >= 0) change(b,i,d,false);
        }
        b.erase(id);
        // Surviving vertices persist. Only the two old neighbours and
        // newly exposed vertices in the gap need new intervals.
        for (int d : {0,1}) if (active[d]) {
            int i = l[d] < 0 ? b.t[0].lo : l[d];
            for (; i>=0; i=b.link(i,d,1)) {
                change(b,i,d,true);
                if (i == r[d]) break;
            }
        }
    }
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
        register_block(*b,true);
        return b;
    }
    // End an epoch after ceil(scale/2) distinct-coordinate changes.
    // Base points never enter the carry schedule during this epoch.
    void rebuild() {
        levels.clear();
        base.reset();
        changes = 0;
        scale = std::max(1,int(data.size()));
        unsigned bits = std::bit_width(unsigned(scale));
        unsigned log_b = 1;
        while (4*log_b*log_b < bits) ++log_b;
        radix = std::size_t(1) << log_b;
        levels.resize((bits+log_b-1)/log_b);
        for (auto& tree : index)
            tree.reset(radix,1+levels.size()*(radix-1),scale);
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
            for (auto& b : row) {
                register_block(*b,false);
                b->append(points);
            }
            row.clear();
        }
        // radix^levels.size() > scale, so the current epoch cannot overflow.
        rebuild();
    }

    Pair face(int d, Wide x, Wide y) const {
        Pair ans{};
        bool any = false;
        auto take = [&](Point p) {
            if (!any || dot(p,x,y) > dot(ans.first,x,y)) ans = {p,p};
            else if (dot(p,x,y) == dot(ans.first,x,y)) {
                ans.first = std::min(ans.first,p);
                ans.second = std::max(ans.second,p);
            }
            any = true;
        };
        for (const Node* v=index[d].root.get(); v; v=v->descend(x,d ? y : -y)) {
            const Hull& h = v->hull;
            if (h.empty()) continue;
            take(*h.support(x,y));
            take(h.search(d,[=](Point p,Point q) { return dot(p,x,y) <= dot(q,x,y); }));
        }
        return ans;
    }
    std::optional<Point> support(Wide x, Wide y) const {
        if (data.empty()) return std::nullopt;
        if (!y) return x <= 0 ? data.begin()->first : face(0,inf,-1).first;
        return face(y>0,x,y).first;
    }

    // Intersect (p-q).(t,sign) <= 0 over a secondary hull. At an
    // exterior point or a vertex, two extreme rays generate the cone.
    static bool clip(const Hull& h, Point q, int d, Slope& lo, Slope& hi) {
        if (h.empty()) return true;
        auto cut = [&](Point p) {
            Int x = Int(p.first)-q.first, y = (d ? 1 : -1)*(Int(q.second)-p.second);
            if (!x) return y >= 0;
            if (x > 0) hi = std::min(hi,Slope{y,x});
            else lo = std::max(lo,Slope{-y,-x});
            return !(hi < lo);
        };
        if (h.size() == 1) return cut(h.last);
        if (auto t = h.tangents(q)) return cut(t->first) && cut(t->second);
        if (auto n = h.neighbors(q)) return cut(n->first) && cut(n->second);
        // A nonvertex boundary point allows only an edge normal.
        Point a = h.search(d,[=](Point,Point b) { return b <= q; });
        auto n = *h.neighbors(a);
        Point b = d ? n.first : n.second;
        return a < q && q < b && a.first != b.first && !Hull::turn(a,b,q)
            && cut(a) && cut(b);
    }
    bool feasible(Point q, int d, Slope& lo, Slope& hi) const {
        int sign = d ? 1 : -1;
        for (int side : {0,1}) {
            Slope l{-inf,1}, r{inf,1};
            // At every separator the path so far already contains a
            // global maximizer. No feasible endpoint can skip such a cut.
            for (const Node* v=index[d].root.get(); v;) {
                if (!clip(v->hull,q,d,l,r)) return false;
                Slope t = side ? r : l;
                v = v->descend(t.x,t.y);
            }
            Slope t = side ? r : l;
            if (dot(face(d,t.x,sign*t.y).first,t.x,sign*t.y) > dot(q,t.x,sign*t.y))
                return false;
            (side ? hi : lo) = t;
        }
        return !(hi < lo);
    }

    struct View {
        Location where = Location::inside;
        Pair contacts{};
        bool vertex = false;
    };
    View inspect(Point q) const {
        View z;
        if (data.empty()) { z.where = Location::outside; return z; }
        auto touch = [&](Pair f, Int x, Int y) {
            if (dot(f.first,x,y) != dot(q,x,y)) return;
            if (z.where == Location::inside) z.where = Location::boundary;
            for (Point p : {f.first,f.second}) if (p != q) {
                // For a supporting edge, retain the endpoint nearest q on
                // the exterior, and the other endpoint if q is a vertex.
                Point other = p == f.first ? f.second : f.first;
                if (other != q && p != other && std::min(p,q) <= other && other <= std::max(p,q))
                    continue;
                Wide dir = Wide(x)*(Int(p.second)-q.second) - Wide(y)*(Int(p.first)-q.first);
                (dir > 0 ? z.contacts.first : z.contacts.second) = p;
            }
        };
        for (int d : {0,1}) {
            Slope lo{-inf,1}, hi{inf,1};
            if (!feasible(q,d,lo,hi)) continue;
            int s = d ? 1 : -1;
            if (lo < hi) {
                Int x = lo.x+hi.x, y = s*(lo.y+hi.y);
                if (face(d,x,y).first == q) z.vertex = true;
                else z.where = Location::outside;
            }
            for (auto t : {lo,hi}) touch(face(d,t.x,s*t.y),t.x,s*t.y);
        }
        // All finite breakpoints have magnitude < 2^32. At the two
        // horizontal normals the full support face can be vertical.
        for (int s : {-1,1}) {
            auto p = s < 0 ? data.begin()->first : data.rbegin()->first;
            if (q.first == p.first)
                touch({face(0,s*inf,-1).first,face(1,s*inf,1).first},s,0);
        }
        return z;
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
            else remove(*s.block,s.index);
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
    Location locate(Point q) const { return inspect(q).where; }
    std::optional<Pair> tangents(Point q) const {
        auto v = inspect(q);
        if (v.where != Location::outside || empty()) return std::nullopt;
        return v.contacts;
    }
    std::optional<Pair> neighbors(Point p) const {
        if (empty() || data.begin()->first == data.rbegin()->first) return std::nullopt;
        auto v = inspect(p);
        if (!v.vertex) return std::nullopt;
        return Pair{v.contacts.second,v.contacts.first};
    }
    // For bulk output, iterating the already sorted dictionary is linear.
    std::vector<Point> vertices() const {
        std::vector<Point> p;
        p.reserve(data.size());
        for (auto& entry : data) p.push_back(entry.first);
        return Blocks::scan(p);
    }
};

} // namespace eez::fast
