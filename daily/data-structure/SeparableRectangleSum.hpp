#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SeparableRectangleSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html

#include <algorithm>
#include <array>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class Coord>
struct HalfOpenRectangle { Coord left,bottom,right,top; };
template<class Coord,class T>
struct WeightedRectangle { HalfOpenRectangle<Coord> box; T weight; };

// Sum over the intersection of every update and each query, measured by
// (F(right)-F(left)) * (G(top)-G(bottom)). T is a commutative ring.
template<class Coord,class T,class F,class G>
std::vector<T> separable_rectangle_sum(
    std::span<const WeightedRectangle<Coord,T>> updates,
    std::span<const HalfOpenRectangle<Coord>> queries,
    F x_prefix,G y_prefix,T zero=T{}) {
    enum Kind { query_left,query_right,add_left,add_right };
    struct Event { Coord x; std::size_t index; Kind kind; };
    using Moments=std::array<T,4>;
    std::vector<Event> events;
    std::vector<Coord> ys;
    auto nonempty=[](const HalfOpenRectangle<Coord>& b) {
        if(b.right<b.left || b.top<b.bottom)
            throw std::invalid_argument("inverted rectangle");
        return b.left<b.right && b.bottom<b.top;
    };
    for(std::size_t i=0;i<updates.size();++i) {
        const auto& b=updates[i].box;
        if(!nonempty(b)) continue;
        events.push_back({b.left,i,add_left});
        events.push_back({b.right,i,add_right});
        ys.push_back(b.bottom); ys.push_back(b.top);
    }
    for(std::size_t i=0;i<queries.size();++i) {
        const auto& b=queries[i];
        if(!nonempty(b)) continue;
        events.push_back({b.left,i,query_left});
        events.push_back({b.right,i,query_right});
    }
    std::sort(events.begin(),events.end(),[](const Event& a,const Event& b) {
        if(a.x<b.x) return true;
        if(b.x<a.x) return false;
        return a.kind<b.kind; // query uses only updates at strictly smaller x
    });
    std::sort(ys.begin(),ys.end());
    ys.erase(std::unique(ys.begin(),ys.end(),[](const Coord& a,const Coord& b) {
        return !(a<b) && !(b<a);
    }),ys.end());
    Moments empty{zero,zero,zero,zero};
    std::vector<Moments> bit(ys.size()+1,empty);
    std::vector<T> answer(queries.size(),zero);
    auto rank=[&](const Coord& y) {
        return std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());
    };
    auto add=[&](const Coord& y,const T& x,const T& w) {
        const T z=y_prefix(y), wx=w*x, wz=w*z;
        const Moments m{w,wx,wz,wx*z};
        for(auto i=rank(y)+1;i<bit.size();i+=i&-i)
            for(int j=0;j<4;++j) bit[i][j]=bit[i][j]+m[j];
    };
    auto corner=[&](const Coord& y,const T& x) {
        auto m=empty;
        for(auto i=rank(y);i;i-=i&-i)
            for(int j=0;j<4;++j) m[j]=m[j]+bit[i][j];
        const T z=y_prefix(y);
        return (x*m[0]-m[1])*z-x*m[2]+m[3];
    };
    for(const auto& e:events) {
        const T x=x_prefix(e.x);
        if(e.kind==query_left || e.kind==query_right) {
            const auto& b=queries[e.index];
            const T delta=corner(b.top,x)-corner(b.bottom,x);
            auto& a=answer[e.index];
            a=e.kind==query_left ? a-delta : a+delta;
        } else {
            const auto& item=updates[e.index];
            const T w=e.kind==add_left ? item.weight : zero-item.weight;
            add(item.box.bottom,x,w);
            add(item.box.top,x,zero-w);
        }
    }
    return answer;
}

} // namespace eez::daily
