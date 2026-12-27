#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronousCookieExchange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousCookieExchange.hpp.html
#include <array>
#include <cstdint>
#include <optional>

namespace eez::daily {
inline std::optional<unsigned> synchronous_cookie_exchange(std::array<std::uint64_t,3> a){
    for(unsigned steps=0;;++steps){if((a[0]|a[1]|a[2])&1)return steps;if(a[0]==a[1]&&a[1]==a[2])return std::nullopt;
        auto x=a[0]/2,y=a[1]/2,z=a[2]/2;a={y+z,x+z,x+y};}
}
} // namespace eez::daily
