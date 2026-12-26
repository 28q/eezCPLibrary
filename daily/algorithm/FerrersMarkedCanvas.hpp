// https://28q.github.io/eezCPLibrary/daily/algorithm/FerrersMarkedCanvas.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FerrersMarkedCanvas.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
struct FerrersBand{int last_row,width;};
inline std::optional<std::vector<FerrersBand>> ferrers_marked_canvas(int h,int w,const std::vector<Cell>& black,const std::vector<Cell>& white){
    if(h<=0||w<=0)throw std::invalid_argument("empty");
    std::map<int,std::pair<int,int>,std::greater<>> marks;
    auto add=[&](Cell p,bool dark){
        if(p.r<0||p.r>=h||p.c<0||p.c>=w)throw std::invalid_argument("cell bounds");
        auto& b=marks.try_emplace(p.r,-1,w).first->second;
        if(dark)b.first=std::max(b.first,p.c);else b.second=std::min(b.second,p.c);
    };
    for(auto p:black)add(p,true);
    for(auto p:white)add(p,false);
    std::vector<FerrersBand> bands;int end=-1;
    for(auto [r,b]:marks){if(b.first>end){end=b.first;bands.push_back({r,end+1});}if(b.second<=end)return std::nullopt;}
    std::reverse(bands.begin(),bands.end());return bands;
}
} // namespace eez::daily::board
