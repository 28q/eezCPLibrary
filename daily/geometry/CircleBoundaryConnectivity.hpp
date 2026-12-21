#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircleBoundaryConnectivity.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/CircleBoundaryConnectivity.hpp.html
#include "../data-structure/UnionFind.hpp"
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct IntegerBoundaryCircle { IntPoint center; std::uint32_t radius; };

class CircleBoundaryConnectivity {
public:
    explicit CircleBoundaryConnectivity(std::span<const IntegerBoundaryCircle> circles) {
        const Id n=circles.size();
        if (n>Id(std::numeric_limits<std::int32_t>::max()))
            throw std::length_error("too many circles for boundary connectivity");
        for (const auto c:circles) validate(c.center);
        circles_.assign(circles.begin(),circles.end());
        std::vector<Id> order(n);
        std::iota(order.begin(),order.end(),Id(0));
        const auto left=[&](Id i){return circles_[i].center.x-I(circles_[i].radius);};
        const auto right=[&](Id i){return circles_[i].center.x+I(circles_[i].radius);};
        std::sort(order.begin(),order.end(),[&](Id a,Id b){return left(a)<left(b);});

        std::set<std::pair<I,Id>> active;
        UnionFind group(static_cast<std::uint32_t>(n));
        std::vector<std::vector<Id>> tree(n);
        for (const auto i:order) {
            while (!active.empty() && active.begin()->first<left(i)) active.erase(active.begin());
            for (const auto& e:active) {
                const auto j=e.second;
                if (intersect(circles_[i],circles_[j]) &&
                    group.merge(static_cast<std::int32_t>(i),static_cast<std::int32_t>(j))) {
                    tree[i].push_back(j);
                    tree[j].push_back(i);
                }
            }
            active.emplace(right(i),i);
        }

        parent_.resize(n);
        depth_.resize(n);
        component_.assign(n,n);
        std::vector<Id> queue;
        for (Id i=0;i<n;++i) if (component_[i]==n) {
            ++components_;
            component_[i]=parent_[i]=i;
            queue.clear();
            queue.push_back(i);
            for (Id k=0;k<queue.size();++k) {
                const auto v=queue[k];
                for (const auto u:tree[v]) if (component_[u]==n) {
                    component_[u]=i;
                    parent_[u]=v;
                    depth_[u]=depth_[v]+1;
                    queue.push_back(u);
                }
            }
        }
    }

    std::size_t size() const {return circles_.size();}
    std::size_t component_count() const {return components_;}
    std::size_t representative(std::size_t i) const {return component_.at(i);}

    std::optional<std::size_t> containing_circle(IntPoint p) const {
        validate(p);
        for (Id i=0;i<circles_.size();++i) {
            const U r=circles_[i].radius;
            if (U(squared_distance(p,circles_[i].center))==r*r) return i;
        }
        return std::nullopt;
    }

    bool connected(std::size_t i,std::size_t j) const {return representative(i)==representative(j);}
    bool connected(IntPoint a,IntPoint b) const {
        const auto i=containing_circle(a),j=containing_circle(b);
        return i && j && connected(*i,*j);
    }

    std::optional<std::vector<std::size_t>> route(std::size_t i,std::size_t j) const {
        if (!connected(i,j)) return std::nullopt;
        std::vector<Id> a,b;
        while (i!=j) {
            if (depth_[i]>=depth_[j]) {a.push_back(i);i=parent_[i];}
            else {b.push_back(j);j=parent_[j];}
        }
        a.push_back(i);
        a.insert(a.end(),b.rbegin(),b.rend());
        return a;
    }
    std::optional<std::vector<std::size_t>> route(IntPoint a,IntPoint b) const {
        const auto i=containing_circle(a),j=containing_circle(b);
        if (!i || !j) return std::nullopt;
        return route(*i,*j);
    }

private:
    using Id=std::size_t;
    using U=std::uint64_t;
    using I=std::int64_t;
    std::vector<IntegerBoundaryCircle> circles_;
    std::vector<Id> component_,parent_,depth_;
    Id components_=0;

    static void validate(IntPoint p) {
        constexpr I bound=1000000000;
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::invalid_argument("circle boundary connectivity coordinate outside [-1e9,1e9]");
    }
    static bool intersect(IntegerBoundaryCircle a,IntegerBoundaryCircle b) {
        const U d=squared_distance(a.center,b.center);
        const U lo=std::max(a.radius,b.radius)-std::min(a.radius,b.radius),hi=U(a.radius)+b.radius;
        return lo*lo<=d && (hi>std::numeric_limits<std::uint32_t>::max() || d<=hi*hi);
    }
};

} // namespace eez::daily
