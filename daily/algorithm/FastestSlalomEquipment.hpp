#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FastestSlalomEquipment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FastestSlalomEquipment.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct FastestSlalomEquipment {
    struct Gate{int left,height;};
    static std::optional<int> choose(const std::vector<Gate>& gates,int width,int horizontal,std::vector<int> speeds){
        using transport_detail::check;using I=std::int64_t;check(width>=0&&width<=100000000&&horizontal>=0&&horizontal<=1000000);
        for(std::size_t j=0;j<gates.size();++j){auto g=gates[j];check(g.left>=-100000000&&g.left<=100000000&&g.height>=-100000000&&g.height<=100000000&&(!j||g.height>gates[j-1].height));}
        for(int x:speeds)check(x>0&&x<=1000000);
        std::sort(speeds.begin(),speeds.end());
        auto valid=[&](int speed){if(gates.empty())return true;I lo=I(speed)*gates[0].left,hi=lo+I(speed)*width;
            for(std::size_t j=1;j<gates.size();++j){I move=I(horizontal)*(gates[j].height-gates[j-1].height),a=I(speed)*gates[j].left;
                lo=std::max(lo-move,a);hi=std::min(hi+move,a+I(speed)*width);if(lo>hi)return false;}return true;};
        auto it=std::partition_point(speeds.begin(),speeds.end(),valid);if(it==speeds.begin())return std::nullopt;return *--it;
    }
};
} // namespace eez::daily
