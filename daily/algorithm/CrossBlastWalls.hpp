// https://28q.github.io/eezCPLibrary/daily/algorithm/CrossBlastWalls.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossBlastWalls.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <iterator>
namespace eez::daily::board {
namespace detail {
struct BlastIntervals {
    std::map<int,int> run;
    auto containing(int x) const {
        auto it=run.upper_bound(x);
        if(it==run.begin()) return run.end();
        --it;
        return it->second>=x?it:run.end();
    }
    void erase_wall(int x) {
        int l=x,r=x;
        auto it=run.lower_bound(x);
        if(it!=run.end() && it->first==x+1) {r=it->second;it=run.erase(it);}
        if(it!=run.begin()) {auto prev=std::prev(it);if(prev->second==x-1){l=prev->first;run.erase(prev);}}
        run.emplace(l,r);
    }
};
}
inline std::vector<std::int64_t> cross_blast_walls(int h,int w,const std::vector<Cell>& queries){
    if(h<=0||w<=0) throw std::invalid_argument("empty board");
    std::map<int,detail::BlastIntervals> rows,cols;
    std::vector<std::int64_t> answer;
    std::int64_t left=std::int64_t(h)*w;
    auto destroy=[&](int i,int j){rows[i].erase_wall(j);cols[j].erase_wall(i);--left;};
    for(auto [i,j]:queries){
        if(i<0||i>=h||j<0||j>=w) throw std::invalid_argument("query out of board");
        auto a=rows[i].containing(j);
        if(a==rows[i].run.end()) destroy(i,j);
        else {
            const auto [l,r]=*a;const auto [u,d]=*cols[j].containing(i);
            if(l>0) destroy(i,l-1);
            if(r+1<w) destroy(i,r+1);
            if(u>0) destroy(u-1,j);
            if(d+1<h) destroy(d+1,j);
        }
        answer.push_back(left);
    }
    return answer;
}
} // namespace eez::daily::board
