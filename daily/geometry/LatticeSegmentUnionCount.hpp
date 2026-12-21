#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LatticeSegmentUnionCount.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/LatticeSegmentUnionCount.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct LatticeSegment { IntPoint a,b; };

inline std::uint64_t lattice_segment_union_count(std::span<const LatticeSegment> input) {
    using I=std::int64_t;
    using U=std::uint64_t;
    auto det=[](IntPoint a,IntPoint b) { return a.x*b.y-a.y*b.x; };
    auto delta=[](IntPoint a,IntPoint b) { return IntPoint{b.x-a.x,b.y-a.y}; };
    auto check=[](IntPoint p) {
        constexpr I bound=1000000000;
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("lattice segment coordinate out of range");
    };
    struct Entry { IntPoint direction; I offset; LatticeSegment segment; };
    std::vector<Entry> lines;
    std::vector<IntPoint> single;
    for (auto [a,b]:input) {
        check(a); check(b);
        if (a==b) { single.push_back(a); continue; }
        if (b<a) std::swap(a,b);
        auto d=delta(a,b);
        const auto g=std::gcd(d.x,d.y);
        d.x/=g; d.y/=g;
        lines.push_back({d,det(d,a),{a,b}});
    }
    std::sort(lines.begin(),lines.end(),[](const Entry& a,const Entry& b) {
        return std::tie(a.direction,a.offset,a.segment.a,a.segment.b)
             < std::tie(b.direction,b.offset,b.segment.a,b.segment.b);
    });
    std::vector<LatticeSegment> merged;
    for (std::size_t l=0;l<lines.size();) {
        auto s=lines[l].segment;
        auto r=l+1;
        for (;r<lines.size() && lines[l].direction==lines[r].direction &&
                lines[l].offset==lines[r].offset;++r) {
            const auto next=lines[r].segment;
            if (next.a<=s.b) s.b=std::max(s.b,next.b);
            else { merged.push_back(s); s=next; }
        }
        merged.push_back(s);
        l=r;
    }
    auto common=[&](LatticeSegment a,LatticeSegment b)->std::optional<IntPoint> {
        const auto d=delta(a.a,a.b),e=delta(b.a,b.b);
        auto den=det(d,e),num=det(delta(a.a,b.a),e);
        if (!den) return std::nullopt;
        if (den<0) { den=-den; num=-num; }
        if (num<0 || num>den) return std::nullopt;
        const auto g=std::gcd(den,num);
        den/=g; num/=g;
        if (d.x%den || d.y%den) return std::nullopt;
        // Both products are bounded by the coordinate differences since 0<=num<=den.
        const IntPoint p{a.a.x+(d.x/den)*num,a.a.y+(d.y/den)*num};
        if (!on_segment(b.a,b.b,p)) return std::nullopt;
        return p;
    };

    U answer=0;
    std::vector<IntPoint> repeated;
    repeated.reserve(merged.size());
    for (std::size_t i=0;i<merged.size();++i) {
        repeated.clear();
        for (std::size_t j=0;j<i;++j)
            if (const auto p=common(merged[i],merged[j])) repeated.push_back(*p);
        std::sort(repeated.begin(),repeated.end());
        const auto repeats=std::unique(repeated.begin(),repeated.end())-repeated.begin();
        const auto d=delta(merged[i].a,merged[i].b);
        answer+=U(std::gcd(d.x,d.y))+1-U(repeats);
    }
    std::sort(single.begin(),single.end());
    single.erase(std::unique(single.begin(),single.end()),single.end());
    for (auto p:single)
        if (std::none_of(merged.begin(),merged.end(),[&](auto s){return on_segment(s.a,s.b,p);}))
            ++answer;
    return answer;
}

} // namespace eez::daily
