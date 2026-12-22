#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/MinimumWeightedEnclosingRectangle.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/MinimumWeightedEnclosingRectangle.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

struct EnclosingRectanglePoint {
    std::int64_t x, y;
    std::uint64_t weight = 1;
};

enum class EnclosingRectangleObjective { area, perimeter };

struct WeightedEnclosingRectangle {
    std::int64_t xl = 0, yl = 0, xr = 0, yr = 0;
    __uint128_t objective = 0;
    std::uint64_t covered_weight = 0;
};

namespace enclosing_rectangle_detail {
using I = std::int64_t;
using U = std::uint64_t;
using W = __uint128_t;

inline W score(I xl, I yl, I xr, I yr, EnclosingRectangleObjective mode) {
    const U dx = U(xr)-U(xl), dy = U(yr)-U(yl);
    return mode == EnclosingRectangleObjective::area ? W(dx)*dy : 2*(W(dx)+dy);
}

struct Core {
    I xl=0, yl=0, xr=0, yr=0;
    U weight=0;
    void add(EnclosingRectanglePoint p) {
        if (!weight) {
            xl=xr=p.x;
            yl=yr=p.y;
        } else {
            xl=std::min(xl,p.x);
            xr=std::max(xr,p.x);
            yl=std::min(yl,p.y);
            yr=std::max(yr,p.y);
        }
        weight+=p.weight;
    }
};

inline std::vector<I> coordinates(const std::vector<EnclosingRectanglePoint>& p,
                                  Core c, bool swapped) {
    std::vector<I> out;
    out.reserve(p.size()+2);
    for (auto q : p) out.push_back(swapped?q.y:q.x);
    if(c.weight) {
        out.push_back(swapped?c.yl:c.xl);
        out.push_back(swapped?c.yr:c.xr);
    }
    std::sort(out.begin(),out.end());
    out.erase(std::unique(out.begin(),out.end()),out.end());
    return out;
}

inline W bands(const std::vector<I>& a, Core c, bool swapped) {
    if (!c.weight) return W(a.size())*(W(a.size())+1)/2;
    const auto l=std::upper_bound(a.begin(),a.end(),swapped?c.yl:c.xl)-a.begin();
    const auto r=a.end()-std::lower_bound(a.begin(),a.end(),swapped?c.yr:c.xr);
    return W(l)*std::size_t(r);
}
} // namespace enclosing_rectangle_detail

// Closed rectangles, including zero width/height. target==0 returns {0,0,0,0}
// with its actual weight. Returns nullopt only if the target exceeds total.
// work_budget bounds (candidate bands)*(retained point count + 1).
inline std::optional<WeightedEnclosingRectangle> minimum_weighted_enclosing_rectangle(
    std::span<const EnclosingRectanglePoint> input, std::uint64_t target,
    EnclosingRectangleObjective mode=EnclosingRectangleObjective::area,
    std::size_t work_budget=60'000'000
) {
    using namespace enclosing_rectangle_detail;
    if (mode!=EnclosingRectangleObjective::area && mode!=EnclosingRectangleObjective::perimeter)
        throw std::invalid_argument("invalid rectangle objective");
    U total=0, at_origin=0;
    Core all;
    U on_xl=0,on_xr=0,on_yl=0,on_yr=0;
    for (auto q : input) if (q.weight) {
        if (q.weight>std::numeric_limits<U>::max()-total)
            throw std::overflow_error("enclosing rectangle total weight");
        total+=q.weight;
        if(q.x==0&&q.y==0) at_origin+=q.weight;
        if(!all.weight||q.x<all.xl) on_xl=q.weight;
        else if(q.x==all.xl) on_xl+=q.weight;
        if(!all.weight||q.x>all.xr) on_xr=q.weight;
        else if(q.x==all.xr) on_xr+=q.weight;
        if(!all.weight||q.y<all.yl) on_yl=q.weight;
        else if(q.y==all.yl) on_yl+=q.weight;
        if(!all.weight||q.y>all.yr) on_yr=q.weight;
        else if(q.y==all.yr) on_yr+=q.weight;
        all.add(q);
    }
    if(!target) return WeightedEnclosingRectangle{0,0,0,0,0,at_origin};
    if(target>total) return std::nullopt;
    const U discard=total-target;
    if(on_xl>discard&&on_xr>discard&&on_yl>discard&&on_yr>discard) return WeightedEnclosingRectangle{
        all.xl,all.yl,all.xr,all.yr,score(all.xl,all.yl,all.xr,all.yr,mode),all.weight
    };
    std::vector<EnclosingRectanglePoint> p;
    p.reserve(input.size());
    for (auto q : input) if (q.weight) p.push_back(q);
    std::vector<std::size_t> order(p.size());
    std::iota(order.begin(),order.end(),std::size_t(0));
    std::vector<bool> fringe(p.size());
    const auto mark_axis = [&](bool y) {
        const U low_mass=y?on_yl:on_xl, high_mass=y?on_yr:on_xr;
        if(low_mass>discard&&high_mass>discard) return;
        const auto v = [&](std::size_t i) { return y?p[i].y:p[i].x; };
        std::sort(order.begin(),order.end(),[&](auto a,auto b){return v(a)<v(b);});
        const auto scan = [&](bool backwards) {
            U used=0;
            const auto at = [&](std::size_t j) {return order[backwards?order.size()-1-j:j];};
            for (std::size_t i=0;i<order.size();) {
                const I coord=v(at(i));
                std::size_t j=i;
                U mass=0;
                do {mass+=p[at(j++)].weight;} while (j<order.size()&&v(at(j))==coord);
                if (mass>discard-used) break;
                used+=mass;
                while(i<j) fringe[at(i++)]=true;
            }
        };
        if(low_mass<=discard) scan(false);
        if(high_mass<=discard) scan(true);
    };
    mark_axis(false);
    mark_axis(true);
    Core core;
    std::size_t keep=0;
    for(std::size_t i=0;i<p.size();++i) {
        if(fringe[i]) p[keep++]=p[i];
        else core.add(p[i]);
    }
    p.resize(keep);
    auto result=WeightedEnclosingRectangle{};
    const auto actual = [&](WeightedEnclosingRectangle r) {
        for (const auto& q : input) if (r.xl<=q.x&&q.x<=r.xr&&r.yl<=q.y&&q.y<=r.yr)
            r.covered_weight+=q.weight;
        return r;
    };
    if(core.weight>=target) return actual(WeightedEnclosingRectangle{
        core.xl,core.yl,core.xr,core.yr,score(core.xl,core.yl,core.xr,core.yr,mode),0
    });

    const U needed=target-core.weight;
    auto xx=coordinates(p,core,false), yy=coordinates(p,core,true);
    const bool swapped=bands(yy,core,true)<bands(xx,core,false);
    const auto& a=swapped?yy:xx;
    if(bands(a,core,swapped)>W(work_budget)/(W(p.size())+1))
        throw std::length_error("enclosing rectangle work budget");
    if(swapped) {
        for(auto& q:p) std::swap(q.x,q.y);
        std::swap(core.xl,core.yl);
        std::swap(core.xr,core.yr);
    }
    std::sort(p.begin(),p.end(),[](auto a,auto b){return a.y<b.y;});
    const auto left_end=core.weight?std::upper_bound(a.begin(),a.end(),core.xl):a.end();
    const auto right_begin=core.weight?std::lower_bound(a.begin(),a.end(),core.xr):a.begin();
    std::vector<std::pair<I,U>> active;
    active.reserve(p.size());
    bool found=false;
    for(auto l=a.begin();l!=left_end;++l) {
        for(auto r=std::max(l,right_begin);r!=a.end();++r) {
            U mass=0;
            active.clear();
            for(auto q:p) if(*l<=q.x&&q.x<=*r) {
                if(!active.empty()&&active.back().first==q.y) active.back().second+=q.weight;
                else active.emplace_back(q.y,q.weight);
                mass+=q.weight;
            }
            if(mass<needed) continue;
            U sum=0;
            std::size_t j=0;
            for(std::size_t i=0;i<active.size();++i) {
                while(j<active.size()&&sum<needed) sum+=active[j++].second;
                if(sum<needed) break;
                const auto y0=core.weight?std::min(core.yl,active[i].first):active[i].first;
                const auto y1=core.weight?std::max(core.yr,active[j-1].first):active[j-1].first;
                const W value=score(*l,y0,*r,y1,mode);
                if(!found||value<result.objective) {
                    found=true;
                    result=swapped?WeightedEnclosingRectangle{y0,*l,y1,*r,value,0}
                                  :WeightedEnclosingRectangle{*l,y0,*r,y1,value,0};
                    if(!value) return actual(result);
                }
                sum-=active[i].second;
            }
        }
    }
    return found?std::optional{actual(result)}:std::nullopt;
}

} // namespace eez::fast
