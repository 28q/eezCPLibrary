#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/PolygonWeights.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/PolygonWeights.hpp.html
#include <algorithm>
#include <array>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::fast {

// Queries use registered vertex IDs. Samples and vertices are independent
// multisets; equal sample coordinates do not merge their input weights.
class PolygonWeights {
public:
    using Wide = __int128_t;
    struct Point { std::int64_t x, y; };
    struct Sample { Point p; std::int64_t weight; };
    struct Result { Wide inside, boundary, outside; };

private:
    struct Arc { Wide left = 0, open = 0; };
    std::vector<Point> v_;
    std::vector<Wide> at_;
    std::vector<Arc> edge_;
    Wide total_ = 0;

    static bool less(Point a, Point b) {
        return a.y != b.y ? a.y < b.y : a.x < b.x;
    }
    static bool same(Point a, Point b) { return a.x == b.x && a.y == b.y; }
    static __uint128_t mag(Wide x) { return x < 0 ? -x : x; }
    static int turn(Point a, Point b, Point c) {
        Wide x = Wide(b.x)-a.x, y = Wide(b.y)-a.y;
        Wide u = Wide(c.x)-a.x, v = Wide(c.y)-a.y;
        auto p = mag(x)*mag(v), q = mag(y)*mag(u);
        bool negp = p && ((x < 0) != (v < 0));
        bool negq = q && ((y < 0) != (u < 0));
        if (negp != negq) return negp ? -1 : 1;
        int d = int(p > q)-int(p < q);
        return negp ? -d : d;
    }
    static std::size_t index(int i, int j) {
        if (i < j) std::swap(i,j);
        return std::size_t(std::uint64_t(i)*(i-1)/2+j);
    }
    void check(int i) const {
        if (i < 0 || i >= int(v_.size())) throw std::out_of_range("polygon vertex");
    }

    // Height is y + infinitesimal*x, preserving orientation. Sweep taller
    // endpoints in height order; all rays lie in the same open half-plane.
    void build(const std::vector<Sample>& samples) {
        const int n = int(v_.size()), m = int(samples.size());
        auto pt = [&](int i) { return i < n ? v_[i] : samples[i-n].p; };
        std::vector<int> order(n+m), rank(n+m), rays;
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int i,int j) {
            if (same(pt(i),pt(j))) return i < j; // queries before insertions
            return less(pt(i),pt(j));
        });
        std::vector<Wide> tree;
        for (int a = 0; a < n; ++a) {
            rays.clear();
            for (int i : order) {
                if (less(v_[a],pt(i))) rays.push_back(i);
                if (i >= n && same(v_[a],pt(i))) at_[a] += samples[i-n].weight;
            }
            auto before = [&](int i,int j) { return turn(v_[a],pt(i),pt(j)) > 0; };
            std::sort(rays.begin(),rays.end(),before);
            int classes = 0, prev = -1;
            for (int i : rays) {
                if (prev == -1 || before(prev,i)) ++classes;
                rank[i] = classes;
                prev = i;
            }
            tree.assign(classes+1,0);
            auto prefix = [&](int k) {
                Wide s = 0;
                for (; k; k &= k-1) s += tree[k];
                return s;
            };
            Wide sum = 0;
            for (int i : order) if (less(v_[a],pt(i))) {
                int k = rank[i];
                if (i < n) {
                    Wide through = prefix(k);
                    edge_[index(a,i)] = {sum-through,through-prefix(k-1)};
                } else {
                    Wide w = samples[i-n].weight;
                    for (; k <= classes; k += k & -k) tree[k] += w;
                    sum += w;
                }
            }
        }
    }

    template<class IDs>
    Result simple(const IDs& id, int orientation) const {
        const int n = int(id.size());
        Wide winding = 0, boundary = 0, perturb = 0;
        for (int i = 0; i < n; ++i) {
            const int u = id[i ? i-1 : n-1], a = id[i], b = id[i+1 == n ? 0 : i+1];
            const auto& arc = edge_[index(a,b)];
            const bool up = less(v_[a],v_[b]), incoming = less(v_[u],v_[a]);
            winding += up ? arc.left : -arc.left;
            boundary += at_[a]+arc.open;
            // Our half-open ray test equals winding after shifting the
            // sample infinitesimally to the right at fixed sheared height.
            bool into = up != (orientation > 0);
            if (into) perturb += arc.open;
            if (incoming == up ? into : turn(v_[u],v_[a],v_[b]) == -orientation)
                perturb += at_[a];
        }
        Wide inside = orientation*winding-perturb;
        return {inside,boundary,total_-inside-boundary};
    }

public:
    PolygonWeights(const std::vector<Point>& vertices, const std::vector<Sample>& samples,
                   std::size_t pair_budget = 8'000'000) {
        if (vertices.size() > INT_MAX/4 || samples.size() > INT_MAX/4)
            throw std::length_error("polygon size");
        std::uint64_t n = vertices.size(), pairs = n ? n*(n-1)/2 : 0;
        if (pairs > pair_budget) throw std::length_error("polygon pair budget");
        v_ = vertices;
        at_.resize(n);
        edge_.resize(pairs);
        for (const auto& s : samples) total_ += s.weight;
        if (n) build(samples);
    }

    Result triangle(int a,int b,int c) const {
        check(a); check(b); check(c);
        std::array<int,3> id{a,b,c};
        int t = turn(v_[a],v_[b],v_[c]);
        if (t) return simple(id,t);
        auto lt = [&](int i,int j) { return less(v_[i],v_[j]); };
        int i = *std::min_element(id.begin(),id.end(),lt);
        int j = *std::max_element(id.begin(),id.end(),lt);
        Wide s = at_[i];
        if (!same(v_[i],v_[j])) s += at_[j]+edge_[index(i,j)].open;
        return {0,s,total_-s};
    }

    // Precondition: simple, nondegenerate polygon. The first vertex is
    // not repeated at the end. We do not test simplicity.
    Result polygon(const std::vector<int>& id) const {
        if (id.size() < 3) throw std::invalid_argument("short polygon");
        if (id.size() > INT_MAX/4) throw std::length_error("polygon length");
        int n = int(id.size()), p = 0;
        for (int i : id) check(i);
        for (int i = 0; i < n; ++i) {
            if (same(v_[id[i]],v_[id[(i+1)%n]]))
                throw std::invalid_argument("zero edge");
            if (less(v_[id[i]],v_[id[p]])) p = i;
        }
        int t = turn(v_[id[(p+n-1)%n]],v_[id[p]],v_[id[(p+1)%n]]);
        if (!t) throw std::invalid_argument("degenerate polygon");
        return simple(id,t);
    }
};
} // namespace eez::fast
