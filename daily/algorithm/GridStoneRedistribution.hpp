#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GridStoneRedistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GridStoneRedistribution.hpp.html
#include "detail/grid_operation_base.inc"
#include "../optimization/RectangularAssignment.hpp"
namespace eez::daily::board {
enum class StoneVerdict{solved,impossible,unit_limit};
struct StonePlan{StoneVerdict verdict;std::int64_t steps;std::vector<std::pair<Cell,Cell>> routes;};
// Move one available stone to a 4-neighbour. Costs are unit and there are no walls.
inline StonePlan grid_stone_redistribution(const Matrix& p,const Matrix& q,int unit_limit=128){
    if(unit_limit<0||unit_limit>2000)throw std::invalid_argument("unit_limit outside [0,2000]");
    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return {StoneVerdict::impossible,0,{}};
    std::int64_t plus=0,minus=0;for(int i=0;i<h;++i)for(int j=0;j<w;++j){if(p[i][j]<0||q[i][j]<0)throw std::invalid_argument("negative stock");
        auto d=std::int64_t(p[i][j])-q[i][j];if(d>0)plus+=d;else minus-=d;}
    if(plus!=minus)return {StoneVerdict::impossible,0,{}};
    if(plus>unit_limit)return {StoneVerdict::unit_limit,0,{}};
    int k=static_cast<int>(plus);std::vector<Cell>a,b;for(int i=0;i<h;++i)for(int j=0;j<w;++j){int d=p[i][j]-q[i][j];if(d>0)a.insert(a.end(),d,Cell{i,j});else b.insert(b.end(),-d,Cell{i,j});}
    std::vector<std::vector<std::int64_t>> cost(k,std::vector<std::int64_t>(k));
    for(int i=0;i<k;++i)for(int j=0;j<k;++j)cost[i][j]=std::int64_t(std::abs(a[i].r-b[j].r))+std::abs(a[i].c-b[j].c);
    auto x=eez::daily::rectangular_assignment(cost);StonePlan plan{StoneVerdict::solved,x.cost,{}};
    for(int i=0;i<k;++i)plan.routes.emplace_back(a[i],b[x.column[i]]);
    return plan;
}
}
