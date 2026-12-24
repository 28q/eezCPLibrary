#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheckerboardLineSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CheckerboardLineSwaps.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct LineSwaps {std::vector<std::pair<int,int>> rows,columns;};
inline std::optional<LineSwaps> checkerboard_line_swaps(const Bits& p){
    auto [h,w]=detail::bits(p);if(!h||!w)return LineSwaps{};
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)
        if((p[i][j]!=p[i][0])!=(p[0][j]!=p[0][0]))return {};
    using V=std::vector<std::pair<int,int>>;
    auto axis=[](int n,auto at)->std::optional<V>{std::optional<V> best;
        for(int first:{0,1}){std::vector<int> zero,one;for(int i=0;i<n;++i){
            int bit=at(i)-'0';if(bit!=(first^(i&1)))(bit?one:zero).push_back(i);}
            if(zero.size()!=one.size()||(best&&best->size()<=zero.size()))continue;
            best=V{};for(std::size_t i=0;i<one.size();++i)best->emplace_back(zero[i],one[i]);}
        return best;};
    auto r=axis(h,[&](int i){return p[i][0];}),c=axis(w,[&](int j){return p[0][j];});
    if(!r||!c)return {};
    return LineSwaps{std::move(*r),std::move(*c)};
}
}
