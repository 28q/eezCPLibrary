#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridNeighborhood.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/GridNeighborhood.hpp.html
#include "IntegerGeometry.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace eez::daily {

// Dynamic radius reporting. Query radius must be at most the fixed cell width.
class GridNeighborhood {
public:
    using Id = std::uint64_t;
private:
    struct Hash {
        std::size_t operator()(IntPoint p) const noexcept {
            auto x = (std::uint64_t(std::uint32_t(p.x)) << 32) | std::uint32_t(p.y);
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
            return static_cast<std::size_t>(x ^ (x >> 31));
        }
    };
    struct Entry { Id id; IntPoint p; };
    struct Location { IntPoint bucket; std::size_t slot; };
    std::int64_t w_;
    std::unordered_map<IntPoint,std::vector<Entry>,Hash> cells_;
    std::unordered_map<Id,Location> where_;

    IntPoint cell(IntPoint p) const {
        auto div = [&](std::int64_t x) { return x/w_ - (x%w_ < 0); };
        return {div(p.x),div(p.y)};
    }
    static void check(IntPoint p) {
        if (p.x < -1000000000LL || p.x > 1000000000LL ||
            p.y < -1000000000LL || p.y > 1000000000LL)
            throw std::out_of_range("grid point outside coordinate range");
    }
public:
    explicit GridNeighborhood(std::int64_t width) : w_(width) {
        if (width <= 0 || width > 2000000000LL) throw std::invalid_argument("invalid grid cell width");
    }
    std::size_t size() const { return where_.size(); }
    bool insert(Id id, IntPoint p) {
        check(p);
        if (where_.contains(id)) return false;
        auto c = cell(p);
        auto it = cells_.try_emplace(c).first;
        auto& bucket = it->second;
        try {
            bucket.push_back({id,p});
            try { where_.emplace(id,Location{c,bucket.size()-1}); }
            catch (...) { bucket.pop_back(); throw; }
        } catch (...) {
            if (bucket.empty()) cells_.erase(it);
            throw;
        }
        return true;
    }
    bool erase(Id id) {
        auto pos = where_.find(id);
        if (pos == where_.end()) return false;
        const auto [c,i] = pos->second;
        auto b = cells_.find(c);
        auto& bucket = b->second;
        if (i+1 < bucket.size()) {
            bucket[i] = bucket.back();
            where_.find(bucket[i].id)->second.slot = i;
        }
        bucket.pop_back();
        if (bucket.empty()) cells_.erase(b);
        where_.erase(pos);
        return true;
    }
    std::vector<Id> within_radius(IntPoint p, std::int64_t radius) const {
        check(p);
        if (radius < 0 || radius > w_) throw std::invalid_argument("invalid grid query radius");
        auto lo = cell({p.x-radius,p.y-radius}), hi = cell({p.x+radius,p.y+radius});
        const auto r2 = radius*radius;
        std::vector<Id> out;
        for (auto x=lo.x; x<=hi.x; ++x) for (auto y=lo.y; y<=hi.y; ++y) {
            auto it = cells_.find({x,y});
            if (it == cells_.end()) continue;
            for (const auto& [id,q]:it->second)
                if (squared_distance(p,q)<=r2) out.push_back(id);
        }
        return out;
    }
};

} // namespace eez::daily
