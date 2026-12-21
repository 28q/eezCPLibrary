#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BoundedCounterTransitionIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/BoundedCounterTransitionIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class BoundedCounterTransitionIndex {
public:
    using Value = std::int64_t;
    struct Bounds {
        Value lo,hi;
        bool contains(Value v) const { return lo <= v && v <= hi; }
        friend bool operator==(const Bounds&,const Bounds&) = default;
    };
    struct Step {
        Bounds delta;
        Bounds before{0,std::numeric_limits<Value>::max()};
        Bounds after{0,std::numeric_limits<Value>::max()};
    };
    class Relation {
        friend BoundedCounterTransitionIndex;
        Bounds from_{1,0},to_{1,0},delta_{1,0};
        Relation(Bounds f,Bounds t,Bounds d) : from_(f),to_(t),delta_(d) {}

    public:
        Relation() = default;
        bool empty() const { return from_.lo > from_.hi; }
        std::optional<Bounds> inputs() const { if (empty()) return std::nullopt; return from_; }
        std::optional<Bounds> outputs() const { if (empty()) return std::nullopt; return to_; }
        std::optional<Bounds> deltas() const { if (empty()) return std::nullopt; return delta_; }
        bool reachable(Value x,Value y) const {
            return from_.contains(x) && to_.contains(y) && delta_.contains(y-x);
        }
        std::optional<Bounds> forward(Value x) const {
            if (!from_.contains(x)) return std::nullopt;
            return Bounds{std::max(to_.lo,x+delta_.lo),std::min(to_.hi,x+delta_.hi)};
        }
        std::optional<Bounds> inverse(Value y) const {
            if (!to_.contains(y)) return std::nullopt;
            return Bounds{std::max(from_.lo,y-delta_.hi),std::min(from_.hi,y-delta_.lo)};
        }
    };

private:
    std::size_t n_,base_ = 1;
    Value cap_;
    std::vector<Relation> tree_;

    static bool empty(Bounds b) { return b.lo > b.hi; }
    static Bounds intersect(Bounds a,Bounds b) {
        return {std::max(a.lo,b.lo),std::min(a.hi,b.hi)};
    }
    static Relation normalize(Bounds a,Bounds b,Bounds d) {
        if (empty(a) || empty(b)) return {};
        d = intersect(d,{b.lo-a.hi,b.hi-a.lo});
        if (empty(d)) return {};
        return Relation(intersect(a,{b.lo-d.hi,b.hi-d.lo}),
                        intersect(b,{a.lo+d.lo,a.hi+d.hi}),d);
    }
    static Relation join(Relation a,Relation b) {
        if (a.empty() || b.empty()) return {};
        const auto middle = intersect(a.to_,b.from_);
        if (empty(middle)) return {};
        const auto x = intersect(a.from_,{middle.lo-a.delta_.hi,middle.hi-a.delta_.lo});
        const auto z = intersect(b.to_,{middle.lo+b.delta_.lo,middle.hi+b.delta_.hi});
        return normalize(x,z,{a.delta_.lo+b.delta_.lo,a.delta_.hi+b.delta_.hi});
    }
    Relation identity() const { return Relation({0,cap_},{0,cap_},{0,0}); }
    Relation leaf(Step s) const {
        if (empty(s.delta) || empty(s.before) || empty(s.after))
            throw std::invalid_argument("reversed counter interval");
        return normalize(intersect(s.before,{0,cap_}),intersect(s.after,{0,cap_}),
                         intersect(s.delta,{-cap_,cap_}));
    }
    void bounds(std::size_t l,std::size_t r) const {
        if (l > r || r > n_) throw std::out_of_range("counter step range");
    }

public:
    explicit BoundedCounterTransitionIndex(Value capacity,std::span<const Step> steps)
        : n_(steps.size()),cap_(capacity) {
        if (cap_ < 0 || cap_ > std::numeric_limits<Value>::max()/2)
            throw std::invalid_argument("counter capacity");
        while (base_ < n_) {
            if (base_ > tree_.max_size()/4) throw std::length_error("counter steps");
            base_ *= 2;
        }
        tree_.resize(2*base_,identity());
        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = leaf(steps[i]);
        for (auto p = base_; p > 1;) { --p; tree_[p] = join(tree_[2*p],tree_[2*p+1]); }
    }
    std::size_t size() const { return n_; }
    Value capacity() const { return cap_; }

    void set(std::size_t i,Step s) {
        if (i >= n_) throw std::out_of_range("counter step");
        auto p = base_+i;
        tree_[p] = leaf(s);
        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);
    }
    Relation relation(std::size_t l,std::size_t r) const {
        bounds(l,r);
        Relation a = identity(), b = identity();
        for (l += base_,r += base_; l < r; l /= 2,r /= 2) {
            if (l%2) a = join(a,tree_[l++]);
            if (r%2) b = join(tree_[--r],b);
        }
        return join(a,b);
    }
    // Returns the lexicographically first state trace (including both endpoints).
    std::optional<std::vector<Value>> restore(std::size_t l,std::size_t r,Value x,Value y) const {
        bounds(l,r);
        if (x < 0 || x > cap_ || y < 0 || y > cap_) return std::nullopt;
        const auto n = r-l;
        std::vector<Bounds> can(n+1);
        can[n] = {y,y};
        for (auto i = n; i != 0; --i) {
            const auto& t = tree_[base_+l+i-1];
            const auto after = intersect(t.to_,can[i]);
            if (empty(after)) return std::nullopt;
            can[i-1] = intersect(t.from_,{after.lo-t.delta_.hi,after.hi-t.delta_.lo});
            if (empty(can[i-1])) return std::nullopt;
        }
        if (!can[0].contains(x)) return std::nullopt;
        std::vector<Value> path(n+1,x);
        for (std::size_t i = 1; i <= n; ++i) {
            const auto& t = tree_[base_+l+i-1];
            path[i] = std::max({can[i].lo,t.to_.lo,path[i-1]+t.delta_.lo});
        }
        return path;
    }
};

}  // namespace eez::daily
