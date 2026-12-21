#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/Delaunay2.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/Delaunay2.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {
// Exact Euclidean proximity graph of integer planar points in [-10^9,10^9]^2.
class Delaunay2 {
public:
    struct Point { int x, y; };
    struct Edge { int u, v; std::int64_t squared; };
    struct Result {
        std::vector<int> representative, nearest;
        // One triangulation of distinct sites, then the canonical MST of all IDs.
        std::vector<Edge> edges, mst;
    };

private:
    using I = std::int64_t;
    using Wide = __int128_t;
    struct Vector { I x,y; };
    static Vector diff(Point a, Point b) { return {I(a.x)-b.x,I(a.y)-b.y}; }
    static I norm(Vector a) { return a.x*a.x + a.y*a.y; }
    static I cross(Vector a, Vector b) { return a.x*b.y - a.y*b.x; }
    static bool before(const Edge& a, const Edge& b) {
        return std::tie(a.squared,a.u,a.v) < std::tie(b.squared,b.u,b.v);
    }
    struct Arc { int to, prev, next; };
    std::vector<Point> point;
    std::vector<int> head, released, hull;
    std::vector<Arc> ring;

    I turn(int a, int b, int c) const {
        return cross(diff(point[b],point[a]),diff(point[c],point[a]));
    }
    // a,b,c are CCW. Each cross product is twice the area of a triangle
    // inside a square of side 2e9, hence <= 4e18 in absolute value.
    bool inside(int a, int b, int c, int d) const {
        Vector u = diff(point[a],point[d]), v = diff(point[b],point[d]);
        Vector w = diff(point[c],point[d]);
        return Wide(norm(u))*cross(v,w) + Wide(norm(v))*cross(w,u)
             + Wide(norm(w))*cross(u,v) > 0;
    }

    // Arc e and e^1 are twins; prev/next traverse the origin's CCW ring.
    void insert(int e, int u, int v, int after) {
        if (after < 0) {
            head[u] = e;
            ring[e] = {v,e,e};
        } else {
            int q = ring[after].next;
            ring[e] = {v,after,q};
            ring[after].next = ring[q].prev = e;
        }
    }
    int link(int a, int b, int prev_a, int prev_b) {
        int e;
        if (released.empty()) {
            e = int(ring.size());
            ring.resize(e+2);
        } else {
            e = released.back();
            released.pop_back();
        }
        insert(e,a,b,prev_a);
        insert(e^1,b,a,prev_b);
        return e;
    }
    void unlink(int e) {
        for (int t : {e,e^1}) {
            int u = ring[t^1].to;
            int l = ring[t].prev, r = ring[t].next;
            head[u] = r == t ? -1 : r;
            ring[l].next = r;
            ring[r].prev = l;
        }
        ring[e].to = ring[e^1].to = -1;
        released.push_back(e & ~1);
    }

    // Before inserting the common lower tangent, all neighbors are in
    // the upper closed half-plane. Find the most CCW ray of that fan.
    int last(int v) const {
        int first = head[v], best = first;
        if (first >= 0) for (int e = ring[first].next; e != first; e = ring[e].next)
            if (turn(v,ring[best].to,ring[e].to) > 0) best = e;
        return best;
    }
    void triangulate(int lo, int hi) {
        if (hi-lo <= 1) return;
        int mid = lo+(hi-lo)/2;
        triangulate(lo,mid);
        triangulate(mid,hi);
        // Keep collinear sites. The lower chain has just one crossing edge.
        hull.clear();
        for (int i = lo; i < hi; ++i) {
            while (hull.size() >= 2 && turn(hull[hull.size()-2],hull.back(),i) < 0)
                hull.pop_back();
            hull.push_back(i);
        }
        auto it = std::lower_bound(hull.begin(),hull.end(),mid);
        int a = *(it-1), b = *it;
        int e = link(a,b,last(a),last(b));
        for (;;) {
            int l = ring[e].next, r = ring[e^1].prev;
            while (turn(a,b,ring[l].to) > 0 &&
                   inside(a,b,ring[l].to,ring[ring[l].next].to)) {
                int next = ring[l].next;
                unlink(l);
                l = next;
            }
            while (turn(a,b,ring[r].to) > 0 &&
                   inside(a,b,ring[r].to,ring[ring[r].prev].to)) {
                int prev = ring[r].prev;
                unlink(r);
                r = prev;
            }
            int c = ring[l].to, d = ring[r].to;
            bool left = turn(a,b,c) > 0, right = turn(a,b,d) > 0;
            if (!left && !right) break;
            if (right && (!left || inside(a,b,c,d))) {
                // Triangle a,b,d; new upper edge a -> d.
                b = d;
                e = link(a,b,e,ring[r^1].prev);
            } else {
                // Triangle a,b,c; choose the left one on cocircular ties.
                a = c;
                e = link(a,b,l^1,ring[e^1].prev);
            }
        }
    }
    static std::vector<Edge> spanning(const std::vector<Edge>& sorted, int n) {
        std::vector<int> parent(n,-1);
        auto find = [&](int u) {
            while (parent[u] >= 0) {
                if (parent[parent[u]] >= 0) parent[u] = parent[parent[u]];
                u = parent[u];
            }
            return u;
        };
        std::vector<Edge> mst;
        for (auto e : sorted) {
            int a = find(e.u), b = find(e.v);
            if (a == b) continue;
            if (parent[a] > parent[b]) std::swap(a,b);
            parent[a] += parent[b];
            parent[b] = a;
            mst.push_back(e);
        }
        return mst;
    }
    Result run(const std::vector<Point>& p) {
        if (p.size() > INT_MAX/8) throw std::length_error("planar point count");
        int n = int(p.size());
        for (auto [x,y] : p)
            if (x < -1000000000 || x > 1000000000 || y < -1000000000 || y > 1000000000)
                throw std::out_of_range("planar coordinate");
        std::vector<int> order(n), key;
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int a,int b) {
            return std::tie(p[a].x,p[a].y,a) < std::tie(p[b].x,p[b].y,b);
        });
        Result out;
        out.representative.resize(n);
        out.nearest.assign(n,-1);
        std::vector<Edge> candidate;
        for (int i : order) {
            if (point.empty() || point.back().x != p[i].x || point.back().y != p[i].y) {
                point.push_back(p[i]);
                key.push_back(i);
            } else {
                int first = key.back();
                if (out.nearest[first] < 0) out.nearest[first] = i;
                out.nearest[i] = first;
                candidate.push_back({first,i,0});
            }
            out.representative[i] = key.back();
        }
        head.assign(key.size(),-1);
        triangulate(0,int(key.size()));
        auto update = [&](int i, int j, I distance) {
            int old = out.nearest[i];
            if (old < 0 || std::pair{distance,j} < std::pair{norm(diff(p[i],p[old])),old})
                out.nearest[i] = j;
        };
        for (int i = 0; i < int(ring.size()); i += 2) if (ring[i].to >= 0) {
            int u = key[ring[i].to], v = key[ring[i+1].to];
            if (u > v) std::swap(u,v);
            I d = norm(diff(p[u],p[v]));
            candidate.push_back({u,v,d});
            update(u,v,d);
            update(v,u,d);
        }
        std::sort(candidate.begin(),candidate.end(),before);
        out.mst = spanning(candidate,n);
        for (auto e : candidate) if (e.squared) out.edges.push_back(e);
        return out;
    }

    Delaunay2() = default;
public:
    static Result build(const std::vector<Point>& points) {
        return Delaunay2().run(points);
    }
};
} // namespace eez::fast
