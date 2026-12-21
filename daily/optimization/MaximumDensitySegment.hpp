#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaximumDensitySegment.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumDensitySegment.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct DensitySegment {
    std::int64_t numerator, denominator;
    std::size_t left,right;
};

inline std::optional<DensitySegment> maximum_density_segment(
    std::span<const std::int64_t> a, std::size_t minimum_length) {
    using I=std::int64_t;
    if (!minimum_length) throw std::invalid_argument("empty density segment");
    if (a.size()>1'000'000) throw std::length_error("density segment size");
    if (minimum_length>a.size()) return std::nullopt;
    const I n=a.size();
    std::vector<I> p(n+1);
    for (I i=0;i<n;++i) {
        if (a[i]<-1'000'000 || a[i]>1'000'000)
            throw std::out_of_range("density segment value");
        p[i+1]=p[i]+a[i];
    }
    const auto cross=[&](I x,I y,I z) {
        return (y-x)*(p[z]-p[y])-(z-y)*(p[y]-p[x]);
    };
    const auto less=[&](I x,I y,I r) {
        return (p[r]-p[x])*(r-y)<(p[r]-p[y])*(r-x);
    };
    std::vector<I> hull;
    std::optional<DensitySegment> ans;
    for (I r=I(minimum_length);r<=n;++r) {
        const I l=r-I(minimum_length);
        while (hull.size()>1 && cross(hull[hull.size()-2],hull.back(),l)<=0) hull.pop_back();
        hull.push_back(l);
        std::size_t lo=0,hi=hull.size()-1;
        while (lo<hi) {
            const auto m=(lo+hi)/2;
            if (less(hull[m],hull[m+1],r)) lo=m+1;
            else hi=m;
        }
        const I v=hull[lo];
        DensitySegment c{p[r]-p[v],r-v,std::size_t(v),std::size_t(r)};
        if (!ans || c.numerator*ans->denominator>ans->numerator*c.denominator ||
            (c.numerator*ans->denominator==ans->numerator*c.denominator &&
             std::tie(c.left,c.right)<std::tie(ans->left,ans->right))) ans=c;
    }
    return ans;
}

} // namespace eez::daily
