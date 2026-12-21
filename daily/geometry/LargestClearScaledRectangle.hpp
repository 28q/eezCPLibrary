#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestClearScaledRectangle.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/LargestClearScaledRectangle.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct ClearRectangleBox { IntPoint low,high; };
struct LargestClearScaledRectangle { std::uint32_t scale; ClearRectangleBox rectangle; };

namespace clear_rectangle_detail {
using I=std::int64_t;
using Id=std::size_t;

inline void validate(ClearRectangleBox b) {
    constexpr I limit=1000000000;
    if (b.low.x < -limit || b.high.x > limit || b.low.x > b.high.x ||
        b.low.y < -limit || b.high.y > limit || b.low.y > b.high.y)
        throw std::invalid_argument("rectangle placement bounds outside coordinate domain");
}

inline std::optional<ClearRectangleBox>
place(ClearRectangleBox box,std::span<const ClearRectangleBox> obstacles,I w,I h) {
    if (w>box.high.x-box.low.x || h>box.high.y-box.low.y) return std::nullopt;
    const I x0=box.low.x,x1=box.high.x-w,y0=box.low.y,y1=box.high.y-h;
    struct Event { I x,low,high,delta; };
    std::vector<Event> events;
    std::vector<I> ys{y0,y1+1};
    for (const auto a:obstacles) {
        const I l=std::max(x0,a.low.x-w+1),r=std::min(x1,a.high.x-1);
        const I b=std::max(y0,a.low.y-h+1),t=std::min(y1,a.high.y-1);
        if (l>r || b>t) continue;
        events.push_back({l,b,t+1,1});
        events.push_back({r+1,b,t+1,-1});
        ys.push_back(b);
        ys.push_back(t+1);
    }
    const auto rectangle=[&](I x,I y) {return ClearRectangleBox{ {x,y},{x+w,y+h} };};
    if (events.empty()) return rectangle(x0,y0);
    std::sort(events.begin(),events.end(),[](auto a,auto b){return a.x<b.x;});
    std::sort(ys.begin(),ys.end());
    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
    const Id n=ys.size()-1;
    struct Node { I minimum=0,lazy=0; };
    std::vector<Node> tree;
    if (n>tree.max_size()/4) throw std::length_error("rectangle placement coverage storage");
    tree.resize(4*n);
    const auto add=[&](auto&& self,Id v,Id l,Id r,Id a,Id b,I delta)->void {
        if (b<=l || r<=a) return;
        if (a<=l && r<=b) {
            tree[v].lazy+=delta;
            tree[v].minimum+=delta;
            return;
        }
        const Id m=(l+r)/2;
        self(self,2*v,l,m,a,b,delta);
        self(self,2*v+1,m,r,a,b,delta);
        tree[v].minimum=tree[v].lazy+std::min(tree[2*v].minimum,tree[2*v+1].minimum);
    };

    Id at=0;
    I x=x0;
    while (true) {
        while (at<events.size() && events[at].x==x) {
            const auto e=events[at++];
            const Id a=std::lower_bound(ys.begin(),ys.end(),e.low)-ys.begin();
            const Id b=std::lower_bound(ys.begin(),ys.end(),e.high)-ys.begin();
            add(add,1,0,n,a,b,e.delta);
        }
        if (!tree[1].minimum) {
            Id v=1,l=0,r=n;
            while (r-l>1) {
                const auto m=(l+r)/2;
                if (tree[2*v].minimum<=tree[2*v+1].minimum) {v*=2;r=m;}
                else {v=2*v+1;l=m;}
            }
            return rectangle(x,ys[l]);
        }
        if (at==events.size() || events[at].x>x1) break;
        x=events[at].x;
    }
    return std::nullopt;
}
} // namespace clear_rectangle_detail

inline std::optional<ClearRectangleBox>
place_clear_rectangle(ClearRectangleBox box,std::span<const ClearRectangleBox> obstacles,
                      std::uint32_t width,std::uint32_t height) {
    using namespace clear_rectangle_detail;
    if (!width || !height) throw std::invalid_argument("rectangle placement dimensions must be positive");
    validate(box);
    for (const auto a:obstacles) validate(a);
    return place(box,obstacles,width,height);
}

// The closed obstacles must be disjoint from the open interior of the placement.
inline LargestClearScaledRectangle
largest_clear_scaled_rectangle(ClearRectangleBox box,std::span<const ClearRectangleBox> obstacles,
                               std::uint32_t unit_width=1,std::uint32_t unit_height=1) {
    using namespace clear_rectangle_detail;
    if (!unit_width || !unit_height) throw std::invalid_argument("rectangle aspect dimensions must be positive");
    validate(box);
    for (const auto a:obstacles) validate(a);
    I lo=0,hi=1+std::min((box.high.x-box.low.x)/unit_width,(box.high.y-box.low.y)/unit_height);
    ClearRectangleBox witness{box.low,box.low};
    while (hi-lo>1) {
        const I mid=(hi+lo)/2;
        if (const auto found=place(box,obstacles,mid*unit_width,mid*unit_height)) {
            lo=mid;
            witness=*found;
        } else hi=mid;
    }
    return {static_cast<std::uint32_t>(lo),witness};
}

} // namespace eez::daily
