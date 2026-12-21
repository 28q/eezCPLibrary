#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexTranslationContact.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexTranslationContact.hpp.html
#include "ConvexHull.hpp"
#include "ConvexMinkowski.hpp"
#include "PlanarProjection.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class ConvexTranslationContact {
public:
    enum class Status { separated, contact, overlap };
    struct Boundary {
        Status status;
        planar::Point translation,displacement;
        long double distance;
    };
private:
    std::vector<IntPoint> obstacle_;

    static void validate(IntPoint p,std::int64_t bound) {
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("convex contact coordinate out of range");
    }
    static planar::Point real(IntPoint p) {
        return {static_cast<long double>(p.x),static_cast<long double>(p.y)};
    }
public:
    ConvexTranslationContact(std::span<const IntPoint> a,std::span<const IntPoint> b) {
        std::vector<IntPoint> p(a.begin(),a.end()),q(b.begin(),b.end());
        for (auto x:p) validate(x,500000000);
        for (auto& x:q) { validate(x,500000000); x={-x.x,-x.y}; }
        obstacle_=convex_minkowski_sum(convex_hull(std::move(p)),convex_hull(std::move(q)));
    }
    std::span<const IntPoint> collision_region() const { return obstacle_; }

    Status locate(IntPoint translation) const {
        validate(translation,1000000000);
        const auto n=obstacle_.size();
        if (!n) return Status::separated;
        const auto a=obstacle_[0];
        if (n==1) return a==translation?Status::contact:Status::separated;
        const auto b=obstacle_[1];
        if (n==2) return on_segment(a,b,translation)?Status::contact:Status::separated;
        const auto z=obstacle_.back();
        const auto first=cross(a,b,translation),last=cross(a,z,translation);
        if (first<0 || last>0) return Status::separated;
        if (!first) return on_segment(a,b,translation)?Status::contact:Status::separated;
        if (!last) return on_segment(a,z,translation)?Status::contact:Status::separated;
        std::size_t l=1,r=n-1;
        while (r-l>1) {
            const auto m=l+(r-l)/2;
            if (cross(a,obstacle_[m],translation)>=0) l=m;
            else r=m;
        }
        const auto side=cross(obstacle_[l],obstacle_[r],translation);
        if (side<0) return Status::separated;
        return side?Status::overlap:Status::contact;
    }

    std::optional<Boundary> nearest_boundary(IntPoint translation) const {
        const auto status=locate(translation);
        if (obstacle_.empty()) return std::nullopt;
        const auto p=real(translation);
        if (status==Status::contact) return Boundary{status,p,{0,0},0};
        auto best=real(obstacle_[0]);
        auto norm2=[](planar::Point q){return planar::dot(q,q);};
        auto distance2=norm2(best-p);
        const auto n=obstacle_.size(),edges=n<=2?n-1:n;
        for (std::size_t i=0;i<edges;++i) {
            const auto a=real(obstacle_[i]),b=real(obstacle_[(i+1)%n]);
            const auto q=planar::project_segment(p,a,b);
            const auto d=norm2(q-p);
            if (d<distance2) { distance2=d; best=q; }
        }
        return Boundary{status,best,best-p,std::sqrt(distance2)};
    }
};

} // namespace eez::daily
