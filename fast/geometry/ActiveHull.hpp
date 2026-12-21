#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/ActiveHull.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html
#include <algorithm>
#include <climits>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Pre-register points, then toggle each ID. Exact even on vertical sides:
// the internal horizontal axis is x + epsilon*y for positive infinitesimal epsilon.
class ActiveHull {
public:
    using Point = std::pair<std::int32_t,std::int32_t>;

private:
    using Wide = __int128_t;
    struct Bridge { int a,b; };
    struct Node {
        int jump = 0, first = 0;
        Bridge link[2]{};
    };
    struct Sample { long long dx,dy; Wide h; };

    std::vector<Node> t_;
    std::vector<Point> p_;
    std::vector<int> group_;
    std::vector<unsigned char> active_;
    std::vector<std::set<int>> ids_;
    int base_ = 1, count_ = 0;

    void check(int id) const {
        if (id < 0 || id >= int(group_.size())) throw std::out_of_range("ActiveHull id");
    }
    int below(int x, bool right) const { return t_[2*x+right].jump; }
    Wide height(int i, int split, long long dx, long long dy) const {
        const auto [x,y] = p_[i];
        const auto [s,h] = p_[split];
        return (Wide(y)-h)*dx + (Wide(s)-x)*dy;
    }
    Sample sample(int x, int split, int upper) const {
        auto [a,b] = t_[x].link[upper];
        long long dx = 1LL*p_[b].first-p_[a].first;
        long long dy = 1LL*p_[b].second-p_[a].second;
        return {dx,dy,height(a,split,dx,dy)};
    }
    // Find the common tangent across a split. Keep the INNER endpoint
    // on each side on equality, so all collinear points survive.
    Bridge bridge(int l, int r, int upper) const {
        int split = t_[r].first;
        for (;;) {
            if (l >= base_) {
                if (r >= base_) return {l-base_,r-base_};
                auto b = sample(r,split,upper);
                Wide h = height(l-base_,split,b.dx,b.dy)-b.h;
                r = below(r,upper ? h>0 : h<0);
            } else if (r >= base_) {
                auto a = sample(l,split,upper);
                Wide h = a.h-height(r-base_,split,a.dx,a.dy);
                l = below(l,upper ? h>=0 : h<=0);
            } else {
                auto a = sample(l,split,upper), b = sample(r,split,upper);
                Wide k = Wide(a.dy)*b.dx-Wide(b.dy)*a.dx;
                Wide h = a.h*b.dx-b.h*a.dx;
                if (!h) h = a.h*b.dy-b.h*a.dy;
                if (!k && !h) {
                    l = below(l,true);
                    r = below(r,false);
                } else {
                    bool steeper = upper ? k<=0 : k>=0;
                    bool lower = upper ? h>0 : h<0;
                    if (steeper != lower) l = below(l,lower);
                    else r = below(r,lower);
                }
            }
        }
    }
    void pull(int x) {
        int l = below(x,false), r = below(x,true);
        if (!l || !r) {
            t_[x].jump = l ? l : r;
            return;
        }
        t_[x].jump = x;
        t_[x].first = t_[l].first;
        for (int d=0; d<2; ++d) t_[x].link[d] = bridge(l,r,d);
    }
    void emit(int x, int d, int lo, int hi, std::vector<int>& out) const {
        if (x >= base_) {
            out.push_back(x-base_);
            return;
        }
        auto [a,b] = t_[x].link[d];
        if (lo <= a) emit(below(x,false),d,lo,std::min(a,hi),out);
        if (hi >= b) emit(below(x,true),d,std::max(b,lo),hi,out);
    }
public:
    explicit ActiveHull(const std::vector<Point>& points, bool initially_active=true) {
        if (points.size() > INT_MAX/4) throw std::length_error("ActiveHull size");
        int n = int(points.size());
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int a,int b) {
            return points[a] == points[b] ? a<b : points[a]<points[b];
        });
        group_.resize(n);
        active_.assign(n,initially_active);
        for (int i : order) {
            if (p_.empty() || p_.back() != points[i]) p_.push_back(points[i]);
            group_[i] = int(p_.size())-1;
        }
        ids_.resize(p_.size());
        while (base_ < int(p_.size())) base_ *= 2;
        t_.resize(2*base_);
        for (int i=0; i<int(p_.size()); ++i) t_[base_+i].first = i;
        if (initially_active) {
            count_ = n;
            for (int i : order) {
                int g = group_[i];
                ids_[g].insert(ids_[g].end(),i);
                t_[base_+g].jump = base_+g;
            }
            for (int i=base_-1; i; --i) pull(i);
        }
    }
    int size() const { return count_; }
    bool is_active(int id) const { check(id); return active_[id]; }
    bool set_active(int id, bool enabled) {
        check(id);
        if (active_[id] == enabled) return false;
        int g = group_[id];
        if (enabled) ids_[g].insert(id);
        else ids_[g].erase(id);
        active_[id] = enabled;
        count_ += enabled ? 1 : -1;
        int x = base_+g;
        if (bool(t_[x].jump) == !ids_[g].empty()) return true;
        t_[x].jump = enabled ? x : 0;
        for (x/=2; x; x/=2) pull(x);
        return true;
    }

    // Minimize a*x+b*y; ties in increasing (x,y,id).
    std::optional<int> minimum(long long a, long long b) const {
        int x = t_[1].jump;
        if (!x) return std::nullopt;
        auto cost = [&](int g) { return Wide(a)*p_[g].first+Wide(b)*p_[g].second; };
        while (x < base_) {
            auto [l,r] = t_[x].link[b<0];
            x = below(x,cost(r)<cost(l));
        }
        return *ids_[x-base_].begin();
    }

    // CCW starting with the lexicographic minimum. All collinear: ascending.
    std::vector<int> boundary() const {
        int root = t_[1].jump;
        if (!root) return {};
        std::vector<int> lower,upper,answer;
        emit(root,0,0,int(p_.size())-1,lower);
        emit(root,1,0,int(p_.size())-1,upper);
        auto append = [&](int g) {
            for (int i : ids_[g]) answer.push_back(i);
        };
        for (int g : lower) append(g);
        if (lower != upper)
            for (int i=int(upper.size())-2; i>0; --i) append(upper[i]);
        return answer;
    }

    // Remove one entire layer. Touch each affected internal node only once.
    std::vector<int> peel_boundary() {
        auto answer = boundary();
        std::vector<int> dirty;
        dirty.reserve(answer.size());
        for (int id : answer) {
            int g = group_[id], x = base_+g;
            active_[id] = 0;
            if (t_[x].jump) {
                t_[x].jump = 0;
                ids_[g].clear();
                dirty.push_back(x);
            }
        }
        count_ -= int(answer.size());
        std::sort(dirty.begin(),dirty.end());
        while (!dirty.empty() && dirty[0] > 1) {
            int used = 0;
            for (int x : dirty) {
                int p = x/2;
                if (used && dirty[used-1] == p) continue;
                dirty[used++] = p;
                pull(p);
            }
            dirty.resize(used);
        }
        return answer;
    }
};

inline std::vector<int> convex_layers(const std::vector<ActiveHull::Point>& points) {
    ActiveHull hull(points);
    std::vector<int> layer(points.size());
    for (int d=1; hull.size(); ++d) {
        for (int i : hull.peel_boundary()) layer[i] = d;
    }
    return layer;
}

} // namespace eez::fast
