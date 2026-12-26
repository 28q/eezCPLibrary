// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseMarginTable.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseMarginTable.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MarginEntry {std::size_t row,col;std::uint64_t value;};
inline std::optional<std::vector<MarginEntry>> sparse_margin_table(std::vector<std::uint64_t> rows,std::vector<std::uint64_t> cols){
    std::vector<MarginEntry> ans;std::size_t r=0,c=0;
    for(;;){
        while(r<rows.size()&&rows[r]==0)++r;
        while(c<cols.size()&&cols[c]==0)++c;
        if(r==rows.size()||c==cols.size())break;
        auto v=std::min(rows[r],cols[c]);ans.push_back({r,c,v});rows[r]-=v;cols[c]-=v;
    }
    if(r!=rows.size()||c!=cols.size())return std::nullopt;
    return ans;
}
} // namespace eez::daily::board
