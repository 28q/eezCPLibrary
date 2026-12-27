#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoPassingCruiseSpeed.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingCruiseSpeed.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <optional>
#include <utility>

namespace eez::daily {
struct NoPassingCruiseSpeed {
    using U=std::uint64_t;struct Leader{std::uint32_t position,speed;};
    static std::optional<std::pair<U,U>> maximum(std::uint32_t goal,std::span<const Leader> leaders){
        using transport_detail::check;check(goal>0);U time_num=0,time_den=1;for(auto[x,s]:leaders){check(x<goal&&s>0);U d=goal-x;
            if(d*time_den>time_num*s){time_num=d;time_den=s;}}
        if(leaders.empty())return {};
        U u=U(goal)*time_den,g=std::gcd(u,time_num);return std::pair<U,U>{u/g,time_num/g};
    }
};
} // namespace eez::daily
