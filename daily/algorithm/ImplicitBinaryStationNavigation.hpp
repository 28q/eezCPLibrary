#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImplicitBinaryStationNavigation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitBinaryStationNavigation.hpp.html
#include "detail/TransportTree.hpp"
#include <string>
#include <string_view>

namespace eez::daily {
struct ImplicitBinaryStationNavigation {
    static std::uint64_t finish(std::uint64_t x,std::string_view moves){
        using namespace transport_detail;check(x>0);std::string pending;pending.reserve(moves.size());
        for(char op:moves){if(op=='U'){if(pending.empty()){check(x!=1);x>>=1;}else pending.pop_back();}
            else{check(op=='L'||op=='R');pending.push_back(op);}}
        for(char c:pending){if(x>(std::numeric_limits<U>::max()>>1))throw std::overflow_error("final station index");x=2*x+(c=='R');}return x;
    }
};
} // namespace eez::daily
