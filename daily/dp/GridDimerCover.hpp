#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/GridDimerCover.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/GridDimerCover.hpp.html
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {
enum class GridDimerPlacement { Monomer, Horizontal, Vertical };

// Blocked cells are '#'; all other cells must be covered by a weighted piece.
template<class T,class Weight>
T weighted_grid_dimer_cover(const std::vector<std::string>& grid,Weight weight,
                            const T& zero=T{0},const T& one=T{1},
                            std::size_t state_budget=1<<20) {
    using I=std::size_t;
    if(grid.empty()) return one;
    const auto h=grid.size(),w=grid.front().size();
    for(const auto& row:grid) {
        if(row.size()!=w) throw std::invalid_argument("ragged dimer grid");
        for(auto x:row) if(x!='.' && x!='#') throw std::invalid_argument("invalid dimer cell");
    }
    if(!w) return one;
    if(w>=std::numeric_limits<I>::digits || (I{1}<<w)>state_budget)
        throw std::length_error("dimer frontier budget exceeded");
    const auto count=I{1}<<w,high=count/2;
    std::vector<T> dp(count,zero),next(count,zero);
    dp[0]=one;
    using P=GridDimerPlacement;
    for(I i=0;i<h;++i) for(I j=0;j<w;++j) {
        const bool free=grid[i][j]=='.';
        const auto a=free?weight(i,j,P::Monomer):zero;
        const auto b=free && j+1<w && grid[i][j+1]=='.'?weight(i,j,P::Horizontal):zero;
        const auto c=free && i+1<h && grid[i+1][j]=='.'?weight(i,j,P::Vertical):zero;
        const bool monomer=!(a==zero),horizontal=!(b==zero),vertical=!(c==zero);
        for(auto& x:next) x=zero;
        for(I mask=0;mask<count;++mask) {
            if(dp[mask]==zero) continue;
            const auto shift=mask>>1;
            if(mask&1) { if(free) next[shift]=next[shift]+dp[mask]; }
            else if(!free) next[shift]=next[shift]+dp[mask];
            else {
                if(monomer) next[shift]=next[shift]+dp[mask]*a;
                if(horizontal && !(mask&2)) next[shift|1]=next[shift|1]+dp[mask]*b;
                if(vertical) next[shift|high]=next[shift|high]+dp[mask]*c;
            }
        }
        dp.swap(next);
    }
    return dp[0];
}

template<class T>
T count_domino_tilings(const std::vector<std::string>& grid,std::size_t state_budget=1<<20) {
    return weighted_grid_dimer_cover<T>(grid,[](std::size_t,std::size_t,GridDimerPlacement p) {
        return p==GridDimerPlacement::Monomer?T{0}:T{1};
    },T{0},T{1},state_budget);
}
}  // namespace eez::daily
