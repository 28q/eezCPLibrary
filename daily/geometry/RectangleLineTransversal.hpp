#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleLineTransversal.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleLineTransversal.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct TransversalRectangle { IntPoint low, high; };
struct RectangleTransversalLine { std::int64_t a,b,c; }; // a*x+b*y+c=0

inline std::optional<RectangleTransversalLine>
rectangle_line_transversal(std::span<const TransversalRectangle> boxes) {
    using I=std::int64_t;
    using Id=std::size_t;
    constexpr I lim=1000000000;
    I xl=-lim,xr=lim;
    const auto valid=[](IntPoint p) {
        return p.x>=-lim && p.x<=lim && p.y>=-lim && p.y<=lim;
    };
    for (const auto r:boxes) {
        if (!valid(r.low) || !valid(r.high) || r.low.x>r.high.x || r.low.y>r.high.y)
            throw std::invalid_argument("invalid rectangle line transversal bounds");
        xl=std::max(xl,r.low.x);
        xr=std::min(xr,r.high.x);
    }
    if (boxes.empty()) return RectangleTransversalLine{0,1,0};
    if (xl<=xr) return RectangleTransversalLine{1,0,-xl};

    struct Frac { I num,den; }; // positive denominator
    struct Line { I slope,intercept; };
    struct Piece { Line line; Frac start; };
    const auto less=[](Frac a,Frac b) {return a.num*b.den<b.num*a.den;};
    const auto envelope=[&](std::vector<Line>& lines) {
        std::sort(lines.begin(),lines.end(),[](Line a,Line b) {
            return std::tie(a.slope,a.intercept)<std::tie(b.slope,b.intercept);
        });
        std::vector<Piece> h;
        h.reserve(lines.size());
        for (Id i=0;i<lines.size();++i) {
            const auto f=lines[i];
            if (i+1<lines.size() && lines[i+1].slope==f.slope) continue;
            const auto intersect=[&]() {
                const auto g=h.back().line;
                return Frac{g.intercept-f.intercept,f.slope-g.slope};
            };
            while (h.size()>1 && !less(h.back().start,intersect())) h.pop_back();
            h.push_back({f,h.empty() ? Frac{0,1} : intersect()});
        }
        return h;
    };

    const auto search=[&](I sign)->std::optional<RectangleTransversalLine> {
        std::vector<Line> lower,negative_upper;
        lower.reserve(boxes.size());
        negative_upper.reserve(boxes.size());
        for (const auto r:boxes) {
            const I left=sign>0 ? r.low.x : -r.high.x;
            const I right=sign>0 ? r.high.x : -r.low.x;
            lower.push_back({-right,r.low.y});
            negative_upper.push_back({left,-r.high.y});
        }
        const auto x=envelope(lower), y=envelope(negative_upper);
        const auto witness=[&](Frac s,Line low) {
            I a=-sign*s.num,b=s.den,c=-(low.slope*s.num+low.intercept*s.den);
            const auto g=std::gcd(std::gcd(a,b),c);
            return RectangleTransversalLine{a/g,b/g,c/g};
        };
        Id i=0,j=0;
        Frac current{0,1};
        while (i+1<x.size() && !less(current,x[i+1].start)) ++i;
        while (j+1<y.size() && !less(current,y[j+1].start)) ++j;
        while (true) {
            const auto f=x[i].line,g=y[j].line;
            const I slope=f.slope+g.slope, constant=f.intercept+g.intercept;
            if (slope*current.num<=-constant*current.den) return witness(current,f);
            std::optional<Frac> end;
            if (i+1<x.size()) end=x[i+1].start;
            if (j+1<y.size() && (!end || less(y[j+1].start,*end))) end=y[j+1].start;
            if (slope<0) {
                const Frac zero{constant,-slope};
                if (!end || !less(*end,zero)) return witness(zero,f);
            }
            if (!end) return std::nullopt;
            current=*end;
            if (i+1<x.size() && !less(current,x[i+1].start)) ++i;
            if (j+1<y.size() && !less(current,y[j+1].start)) ++j;
        }
    };

    if (auto line=search(1)) return line;
    return search(-1);
}

} // namespace eez::daily
