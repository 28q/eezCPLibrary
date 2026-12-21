#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointMultisetCongruence.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PointMultisetCongruence.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct PointMultisetCongruence {
    IntPoint source_anchor,target_anchor,source_axis,target_axis;
    bool reflected;
};

inline std::optional<PointMultisetCongruence> point_multiset_congruence(
    std::span<const IntPoint> source,std::span<const IntPoint> target,bool allow_reflection=false) {
    using I=std::int64_t;
    using Entry=std::pair<IntPoint,std::size_t>;
    using Signature=std::vector<std::tuple<I,I,std::size_t>>;
    auto group=[](std::span<const IntPoint> points) {
        std::vector<IntPoint> sorted(points.begin(),points.end());
        for (auto p:sorted) {
            constexpr I bound=1000000000;
            if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
                throw std::out_of_range("congruence coordinate out of range");
        }
        std::sort(sorted.begin(),sorted.end());
        std::vector<Entry> out;
        for (auto p:sorted) {
            if (out.empty() || out.back().first!=p) out.emplace_back(p,1);
            else ++out.back().second;
        }
        return out;
    };
    if (source.size()!=target.size()) return std::nullopt;
    const auto s=group(source),t=group(target);
    if (s.size()!=t.size()) return std::nullopt;
    if (s.empty()) return PointMultisetCongruence{ {0,0},{0,0},{1,0},{1,0},false };
    if (s.size()==1)
        return PointMultisetCongruence{s[0].first,t[0].first,{1,0},{1,0},false};

    auto diameter=[](const auto& p) {
        std::tuple<I,std::size_t,std::size_t> best{0,0,0};
        for (std::size_t i=0;i<p.size();++i)
            for (auto j=i+1;j<p.size();++j) {
                const auto v=squared_distance(p[i].first,p[j].first);
                if (v>std::get<0>(best)) best={v,i,j};
            }
        return best;
    };
    const auto [distance,si,sj]=diameter(s);
    if (std::get<0>(diameter(t))!=distance) return std::nullopt;

    auto delta=[](IntPoint b,IntPoint a){return IntPoint{b.x-a.x,b.y-a.y};};
    auto make=[](const auto& p,IntPoint a,IntPoint d,Signature& out) {
        out.clear();
        for (auto [q,multiplicity]:p) {
            const I x=q.x-a.x,y=q.y-a.y;
            out.emplace_back(d.x*x+d.y*y,d.x*y-d.y*x,multiplicity);
        }
        std::sort(out.begin(),out.end());
    };
    const auto a=s[si].first,d=delta(s[sj].first,a);
    Signature base,mirror,check;
    make(s,a,d,base);
    if (allow_reflection) {
        mirror=base;
        for (auto& q:mirror) std::get<1>(q)=-std::get<1>(q);
        std::sort(mirror.begin(),mirror.end());
    }
    check.reserve(t.size());
    auto try_axis=[&](IntPoint p,IntPoint q)->std::optional<PointMultisetCongruence> {
        const auto dir=delta(q,p);
        make(t,p,dir,check);
        if (check==base) return PointMultisetCongruence{a,p,d,dir,false};
        if (allow_reflection && check==mirror) return PointMultisetCongruence{a,p,d,dir,true};
        return std::nullopt;
    };
    for (std::size_t i=0;i<t.size();++i)
        for (auto j=i+1;j<t.size();++j) {
            const auto p=t[i].first,q=t[j].first;
            if (squared_distance(p,q)!=distance) continue;
            if (auto x=try_axis(p,q)) return x;
            if (auto x=try_axis(q,p)) return x;
        }
    return std::nullopt;
}

} // namespace eez::daily
