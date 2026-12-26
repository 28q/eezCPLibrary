#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedColorLineTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedColorLineTour.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <utility>

namespace eez::daily {
struct LineColorItem{std::int32_t coordinate,color;};
inline std::uint64_t ordered_color_line_tour(std::span<const LineColorItem>items,std::int32_t start,std::int32_t finish){
    using namespace transport_detail;size(items.size());using I=std::int32_t;std::map<I,std::pair<I,I>> ext;
    for(auto [x,c]:items){auto [it,fresh]=ext.emplace(c,std::pair{x,x});if(!fresh){auto& [l,r]=it->second;l=std::min(l,x);r=std::max(r,x);}}
    auto gap=[](I a,I b)->U{return a<b?std::int64_t(b)-a:std::int64_t(a)-b;};I from_l=start,from_r=start;U x=0,y=0;
    for(auto [color,p]:ext){(void)color;auto [l,r]=p;U width=gap(l,r);
        U end_l=std::min(x+gap(from_l,r),y+gap(from_r,r))+width;
        U end_r=std::min(x+gap(from_l,l),y+gap(from_r,l))+width;
        x=end_l;y=end_r;from_l=l;from_r=r;}
    return std::min(x+gap(from_l,finish),y+gap(from_r,finish));
}
} // namespace eez::daily
