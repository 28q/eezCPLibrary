#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/LinearDiophantineBox.hpp
// https://28q.github.io/eezCPLibrary/daily/math/LinearDiophantineBox.hpp.html
#include "ExtendedGcd.hpp"
#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

class LinearDiophantineBox {
    using I=std::int64_t;
    using U=std::uint64_t;
    U count_=0, height_=0;
    I x_=0,y_=0,sx_=0,sy_=0;
    static I floor_div(I x,I d) { return x/d-(x%d<0); }
    static I ceil_div(I x,I d) { return x/d+(x%d>0); }
    static I mod(I x,I m) { const I r=x%m; return r<0?r+m:r; }
public:
    // a,b and the box endpoints must all be in [-10^9,10^9].
    LinearDiophantineBox(I a,I b,I c,I lx,I rx,I ly,I ry) {
        constexpr I limit=1'000'000'000, max_rhs=2*limit*limit;
        const auto inside=[](I z){return -limit<=z&&z<=limit;};
        if(!inside(a)||!inside(b)||!inside(lx)||!inside(rx)||!inside(ly)||!inside(ry))
            throw std::invalid_argument("LinearDiophantineBox exceeds the 1e9 coordinate bound");
        if(lx>rx||ly>ry||c<-max_rhs||c>max_rhs) return;
        if(!a&&!b){
            if(c) return;
            x_=lx;y_=ly;
            height_=U(ry-ly+1);
            count_=U(rx-lx+1)*height_;
            return;
        }
        if(!b){
            if(c%a||c/a<lx||c/a>rx)return;
            x_=c/a;y_=ly;sy_=1;count_=U(ry-ly+1);
            return;
        }
        const auto e=extended_gcd(a,b);
        if(c%e.gcd) return;
        sx_=(b<0 ? -b : b)/e.gcd;
        sy_=b<0 ? a/e.gcd : -a/e.gcd;
        const I x0=(mod(e.x,sx_)*mod(c/e.gcd,sx_))%sx_;
        const I y0=(c-a*x0)/b;
        I low=ceil_div(lx-x0,sx_),high=floor_div(rx-x0,sx_);
        if(sy_>0){
            low=std::max(low,ceil_div(ly-y0,sy_));
            high=std::min(high,floor_div(ry-y0,sy_));
        }else if(sy_<0){
            low=std::max(low,ceil_div(y0-ry,-sy_));
            high=std::min(high,floor_div(y0-ly,-sy_));
        }else if(y0<ly||y0>ry)return;
        if(low>high) return;
        x_=x0+sx_*low;y_=y0+sy_*low;
        count_=U(high-low+1);
    }
    U count() const { return count_; }
    std::optional<std::pair<I,I>> kth(U k) const {
        if(k>=count_) return std::nullopt;
        if(height_) return std::pair{x_+I(k/height_),y_+I(k%height_)};
        return std::pair{x_+I(k)*sx_,y_+I(k)*sy_};
    }
};

} // namespace eez::daily
