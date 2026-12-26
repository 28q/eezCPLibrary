// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingHorizontalBars.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingHorizontalBars.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../data-structure/LazySegmentTree.hpp"
namespace eez::daily::board {
struct HorizontalBar {int row,left,right;};
inline std::vector<int> falling_horizontal_bars(int h,int w,const std::vector<HorizontalBar>& bars){
    if(h<=0||w<=0||bars.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()/2))throw std::invalid_argument("board or bar count");
    int n=static_cast<int>(bars.size());if(!n)return {};
    std::vector<int> x,order(n),ans(n);
    for(int i=0;i<n;++i){
        auto [r,l,b]=bars[i];if(r<0||r>=h||l<0||l>=b||b>w)throw std::invalid_argument("bar bounds");
        x.push_back(l);x.push_back(b);order[i]=i;
    }
    std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());
    std::sort(order.begin(),order.end(),[&](int i,int j){
        return bars[i].row!=bars[j].row?bars[i].row>bars[j].row:bars[i].left<bars[j].left;});
    auto mn=[](int a,int b){return std::min(a,b);};
    auto assign=[](int a,int){return a;};
    eez::daily::LazySegmentTree<int,int,decltype(mn),decltype(assign),decltype(assign)> top(x.size()-1,h,mn,assign,assign);
    int prev=-1;
    for(int i:order){
        auto [r,l,b]=bars[i];if(prev>=0&&bars[prev].row==r&&bars[prev].right>l)throw std::invalid_argument("overlapping bars");
        auto a=std::lower_bound(x.begin(),x.end(),l)-x.begin(),z=std::lower_bound(x.begin(),x.end(),b)-x.begin();
        ans[i]=top.fold(a,z)-1;top.apply(a,z,ans[i]);prev=i;
    }
    return ans;
}
} // namespace eez::daily::board
