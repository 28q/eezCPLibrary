// https://28q.github.io/eezCPLibrary/daily/algorithm/CutPointPortions.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CutPointPortions.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::pair<std::size_t,std::size_t> cut_point_portions(int h,int w,std::vector<int> rows,std::vector<int> cols,const std::vector<Cell>& points){
    auto prep=[](int n,auto& cuts){if(n<=0)throw std::invalid_argument("nonpositive side");std::sort(cuts.begin(),cuts.end());
        if((!cuts.empty()&&(cuts.front()<=0||cuts.back()>=n))||std::adjacent_find(cuts.begin(),cuts.end())!=cuts.end())throw std::invalid_argument("bad cut");};
    prep(h,rows);prep(w,cols);
    std::map<std::pair<int,int>,std::size_t> count;
    auto bin=[](int x,int side,const auto& cuts){if(x<=0||x>=side)throw std::invalid_argument("point out of bounds");
        auto it=std::lower_bound(cuts.begin(),cuts.end(),x);if(it!=cuts.end()&&*it==x)throw std::invalid_argument("point lies on cut");
        return static_cast<int>(it-cuts.begin());};
    for(auto [r,c]:points)++count[{bin(r,h,rows),bin(c,w,cols)}];
    auto total=(std::uint64_t(rows.size())+1)*(std::uint64_t(cols.size())+1);
    std::size_t lo=count.size()==total?points.size():0,hi=0;
    for(auto [_,v]:count){lo=std::min(lo,v);hi=std::max(hi,v);}return {lo,hi};
}
} // namespace eez::daily::board
