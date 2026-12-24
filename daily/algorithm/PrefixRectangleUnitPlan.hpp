#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRectangleUnitPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRectangleUnitPlan.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct PrefixRectangleRun{int bottom,right;std::int64_t signed_count;}; // endpoints EXCLUSIVE
struct PrefixRectanglePlan{std::uint64_t moves;std::vector<PrefixRectangleRun> runs;};
// Add +1 or -1 to a top-left prefix rectangle. Values during replay are mathematical integers.
inline std::optional<PrefixRectanglePlan> prefix_rectangle_unit_plan(const Matrix& p,const Matrix& q){
    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return {};
    auto d=[&](int i,int j)->std::int64_t{return i<h&&j<w?std::int64_t(q[i][j])-p[i][j]:0;};
    PrefixRectanglePlan out{0,{}};
    for(int i=0;i<h;++i)for(int j=0;j<w;++j){auto x=d(i,j)-d(i+1,j)-d(i,j+1)+d(i+1,j+1);if(!x)continue;
        auto v=static_cast<std::uint64_t>(x<0?-x:x);
        if(v>std::numeric_limits<std::uint64_t>::max()-out.moves)throw std::overflow_error("minimum move count");
        out.moves+=v;out.runs.push_back({i+1,j+1,x});}
    return out;
}
}
