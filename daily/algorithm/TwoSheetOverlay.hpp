#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSheetOverlay.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSheetOverlay.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct SheetOverlay {Cell first_offset,second_offset;};
// Translate each binary shape once. Filled cells may overlap, but may not lie outside the target.
inline std::optional<SheetOverlay> two_sheet_overlay(const Bits& a,const Bits& b,const Bits& q){
    auto [h,w]=detail::bits(q);detail::bits(a);detail::bits(b);
    auto cells=[](const Bits& g){std::vector<Cell> v;for(int i=0;i<static_cast<int>(g.size());++i)for(int j=0;j<static_cast<int>(g[i].size());++j)if(g[i][j]=='1')v.push_back({i,j});return v;};
    auto A=cells(a),B=cells(b),Q=cells(q);
    auto placements=[&](const std::vector<Cell>& s){std::vector<Cell> offsets;if(s.empty()){offsets.push_back({0,0});return offsets;}
        for(auto anchor:Q){Cell d{anchor.r-s[0].r,anchor.c-s[0].c};bool ok=true;for(auto x:s){
            const auto i=std::int64_t(x.r)+d.r,j=std::int64_t(x.c)+d.c;if(i<0||i>=h||j<0||j>=w||q[i][j]!='1'){ok=false;break;}}
            if(ok)offsets.push_back(d);}
        return offsets;};
    auto va=placements(A),vb=placements(B);if(va.empty()||vb.empty())return {};
    std::vector<char> marked(h*w);
    for(auto u:va){for(auto x:A)marked[(x.r+u.r)*w+(x.c+u.c)]=1;
        for(auto v:vb){std::size_t count=A.size();for(auto x:B)if(!marked[(x.r+v.r)*w+(x.c+v.c)])++count;if(count==Q.size())return SheetOverlay{u,v};}
        for(auto x:A)marked[(x.r+u.r)*w+(x.c+u.c)]=0;}
    return {};
}
}
