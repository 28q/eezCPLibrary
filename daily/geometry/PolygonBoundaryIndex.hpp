#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonBoundaryIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonBoundaryIndex.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily::planar {

struct BoundaryPosition {
    Point point;
    std::size_t edge;
    long double offset, distance;
};

class PolygonBoundaryIndex {
    std::vector<Point> p_;
    std::vector<long double> pref_{0};

public:
    explicit PolygonBoundaryIndex(std::span<const Point> points)
        : p_(points.begin(),points.end()) {
        for (std::size_t i=0;i<p_.size();++i) {
            auto length=std::abs(p_[(i+1)%p_.size()]-p_[i]);
            auto x=pref_.back()+length;
            if (!std::isfinite(x) || x<=pref_.back())
                throw std::invalid_argument("invalid polygon boundary edge");
            pref_.push_back(x);
        }
    }
    long double perimeter() const { return pref_.back(); }

    Point at(long double offset) const {
        if (p_.empty() || !std::isfinite(offset))
            throw std::invalid_argument("invalid boundary offset");
        offset=std::fmod(offset,perimeter());
        if (offset<0) offset+=perimeter();
        // A tiny negative offset may round to the full perimeter after wrapping.
        if (offset>=perimeter()) return p_.front();
        auto i=std::upper_bound(pref_.begin(),pref_.end(),offset)-pref_.begin()-1;
        auto v=p_[(i+1)%p_.size()]-p_[i];
        return p_[i]+v*((offset-pref_[i])/(pref_[i+1]-pref_[i]));
    }

    std::optional<BoundaryPosition> closest(Point q) const {
        std::optional<BoundaryPosition> best;
        for (std::size_t i=0;i<p_.size();++i) {
            auto a=p_[i], b=p_[(i+1)%p_.size()];
            auto foot=project_segment(q,a,b);
            auto d=std::abs(q-foot);
            if (best && best->distance<=d) continue;
            auto s=foot==b?pref_[i+1]:pref_[i]+(pref_[i+1]-pref_[i])*(std::abs(foot-a)/std::abs(b-a));
            best=BoundaryPosition{foot,i,s>=perimeter()?0:s,d};
        }
        return best;
    }
};

} // namespace eez::daily::planar
