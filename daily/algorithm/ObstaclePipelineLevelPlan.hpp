#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ObstaclePipelineLevelPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ObstaclePipelineLevelPlan.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <optional>
#include <string_view>

namespace eez::daily {
inline std::optional<std::uint64_t> obstacle_pipeline_level_cost(std::string_view blocked,std::uint32_t a,std::uint32_t b){
    using namespace transport_detail;
    // An attainable overflowing candidate must not suppress a smaller finite path.
    struct Cost{bool reachable=false,overflow=false;U v=0;};
    std::array<Cost,2> dp{};dp[0]={true,false,b};
    for(char x:blocked){
        check(x=='0' || x=='1');std::array<Cost,2> nd{};
        for(int i=0;i<2;++i)for(int j=0;j<2;++j){
            if(!dp[i].reachable || (x=='1' && (i!=1 || j!=1)))continue;
            U inc=U(a)*(1+(i!=j))+U(b)*(1+j);
            Cost y=dp[i];if(!y.overflow){if(inc>std::numeric_limits<U>::max()-y.v)y.overflow=true;else y.v+=inc;}
            if(!nd[j].reachable || (nd[j].overflow && !y.overflow) || (!y.overflow && y.v<nd[j].v))nd[j]=y;
        }
        dp=nd;
    }
    if(!dp[0].reachable)return std::nullopt;
    if(dp[0].overflow)throw std::overflow_error("pipeline cost");
    return dp[0].v;
}
} // namespace eez::daily
