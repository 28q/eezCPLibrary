#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LineArrangementRegions.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/LineArrangementRegions.hpp.html
#include <cstdint>
#include <limits>
#include <numeric>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct IntegerPlaneLine {std::int64_t a,b,c;}; // ax+by+c = 0
struct LineArrangementRegionCounts {
    std::uint64_t total;
    std::vector<std::uint64_t> added;
};

inline LineArrangementRegionCounts line_arrangement_regions(std::span<const IntegerPlaneLine> lines){
    using I=std::int64_t;
    using U=std::uint64_t;
    using Key=std::tuple<I,I,I>;
    std::set<Key> unique;
    LineArrangementRegionCounts out{1,{}};
    out.added.reserve(lines.size());
    for(auto [a,b,c]:lines){
        constexpr I lim=1'000'000'000;
        if(a<-lim||a>lim||b<-lim||b>lim||c<-lim||c>lim||(!a&&!b))
            throw std::invalid_argument("invalid integer plane line");
        const auto g=std::gcd(std::gcd(a,b),c);
        a/=g;b/=g;c/=g;
        if(a<0||(!a&&b<0)){a=-a;b=-b;c=-c;}
        auto [it,inserted]=unique.emplace(a,b,c);
        if(!inserted){out.added.push_back(0);continue;}
        std::set<Key> points;
        for(auto jt=unique.begin();jt!=unique.end();++jt){
            if(jt==it)continue;
            auto [p,q,r]=*jt;
            auto d=a*q-b*p;
            if(!d)continue;
            auto x=b*r-c*q,y=c*p-a*r;
            auto gcd=std::gcd(std::gcd(x,y),d);
            if(d<0)gcd=-gcd;
            points.emplace(x/gcd,y/gcd,d/gcd);
        }
        if(points.size()>=std::numeric_limits<U>::max()-out.total)
            throw std::overflow_error("line arrangement region count");
        const U n=U(points.size())+1;
        out.total+=n;
        out.added.push_back(n);
    }
    return out;
}

} // namespace eez::daily
