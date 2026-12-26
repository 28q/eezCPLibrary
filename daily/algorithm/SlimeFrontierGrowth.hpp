// https://28q.github.io/eezCPLibrary/daily/algorithm/SlimeFrontierGrowth.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlimeFrontierGrowth.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
struct SlimeGrowth{std::uint64_t volume;std::vector<Cell> order;};
inline SlimeGrowth slime_frontier_growth(const std::vector<std::vector<std::uint64_t>>& a,Cell start,std::uint64_t x){
    auto [h,w]=detail::shape(a);if(!x||start.r<0||start.r>=h||start.c<0||start.c>=w)throw std::invalid_argument("seed or factor");
    for(const auto& row:a)for(auto v:row)if(!v)throw std::invalid_argument("zero volume");
    using Item=std::pair<std::uint64_t,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pq;
    std::vector<char> seen(h*w);seen[start.r*w+start.c]=1;
    auto expose=[&](int r,int c){for(int d=0;d<4;++d){int i=r+detail::dr[d],j=c+detail::dc[d];
        if(i>=0&&i<h&&j>=0&&j<w&&!seen[i*w+j]){seen[i*w+j]=1;pq.emplace(a[i][j],i*w+j);}}};
    SlimeGrowth out{a[start.r][start.c],{}};expose(start.r,start.c);
    while(!pq.empty()){auto [v,k]=pq.top();if(v>(out.volume-1)/x)break;pq.pop();
        if(v>std::numeric_limits<std::uint64_t>::max()-out.volume)throw std::overflow_error("volume");
        out.volume+=v;out.order.push_back({k/w,k%w});expose(k/w,k%w);}
    return out;
}
} // namespace eez::daily::board
