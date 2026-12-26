// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDiamondFacilities.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDiamondFacilities.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FacilityPair{int covered;Cell first,second;};
inline std::optional<FacilityPair> two_diamond_facilities(const Bits& g,int d){
    if(d<0)throw std::invalid_argument("negative radius");
    auto [h,w]=detail::shape(g);std::vector<Cell> p;
    for(int r=0;r<h;++r)for(int c=0;c<w;++c){if(g[r][c]=='.')p.push_back({r,c});else if(g[r][c]!='#')throw std::invalid_argument("floor");}
    int n=static_cast<int>(p.size());if(n<2)return std::nullopt;
    std::size_t words=(p.size()+63)/64;
    std::vector<std::vector<std::uint64_t>> cover(n,std::vector<std::uint64_t>(words));
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)
        if(std::int64_t(std::abs(p[i].r-p[j].r))+std::abs(p[i].c-p[j].c)<=d)cover[i][j/64]|=std::uint64_t(1)<<(j%64);
    FacilityPair best{-1,p[0],p[1]};
    for(int i=0;i<n;++i)for(int j=0;j<i;++j){int cnt=0;
        for(std::size_t k=0;k<words;++k)cnt+=std::popcount(cover[i][k]|cover[j][k]);
        if(cnt>best.covered)best={cnt,p[j],p[i]};}
    return best;
}
} // namespace eez::daily::board
