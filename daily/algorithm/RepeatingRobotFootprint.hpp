#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingRobotFootprint.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingRobotFootprint.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <string_view>

namespace eez::daily {
struct RobotFootprint {std::int64_t xmin=0,xmax=0,ymin=0,ymax=0;};
inline std::optional<RobotFootprint> repeating_robot_footprint(std::string_view commands) {
    transport_detail::size(commands.size());
    RobotFootprint rect;std::int64_t x=0,y=0;int d=0;
    constexpr int dx[]{0,1,0,-1},dy[]{1,0,-1,0};
    for(int k=0;k<4;++k) {
        for(char c:commands){
            if(c=='G'){
                x+=dx[d];y+=dy[d];
                rect.xmin=std::min(rect.xmin,x);rect.xmax=std::max(rect.xmax,x);
                rect.ymin=std::min(rect.ymin,y);rect.ymax=std::max(rect.ymax,y);
            } else if(c=='L')d=(d+3)%4;
            else if(c=='R')d=(d+1)%4;
            else throw std::invalid_argument("unknown robot command");
        }
        if(d==0){
            if(x==0&&y==0)return rect;
            return std::nullopt;
        }
    }
    throw std::logic_error("unreachable rotation");
}
} // namespace eez::daily
