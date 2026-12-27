#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoardParityRepair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoardParityRepair.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Minimum single-cell flips for prescribed row and column XOR totals.
inline std::optional<std::vector<Cell>> board_parity_repair(const Bits& p,const std::string& row,const std::string& col){
    auto [h,w]=detail::bits(p);if(row.size()!=static_cast<std::size_t>(h)||col.size()!=static_cast<std::size_t>(w))throw std::invalid_argument("parity shape");
    auto decode=[](char c){if(c!='0'&&c!='1')throw std::invalid_argument("invalid parity");return c-'0';};
    std::vector<int> r,c,cp(w);for(int j=0;j<w;++j)cp[j]=decode(col[j]);
    for(int i=0;i<h;++i){int v=decode(row[i]);for(int j=0;j<w;++j){int x=p[i][j]-'0';cp[j]^=x;v^=x;}if(v)r.push_back(i);}
    for(int j=0;j<w;++j)if(cp[j])c.push_back(j);
    if(((r.size()^c.size())&1)||(!w&&!r.empty())||(!h&&!c.empty()))return {};
    std::vector<Cell> out;auto k=std::min(r.size(),c.size());for(std::size_t i=0;i<k;++i)out.push_back({r[i],c[i]});
    for(std::size_t i=k;i<r.size();++i)out.push_back({r[i],0});
    for(std::size_t j=k;j<c.size();++j)out.push_back({0,c[j]});
    return out;
}
}
