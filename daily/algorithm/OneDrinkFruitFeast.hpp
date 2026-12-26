#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDrinkFruitFeast.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDrinkFruitFeast.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t one_drink_feast(std::uint32_t cap,std::uint32_t a,std::uint32_t b){
    if(!a||!b)throw std::invalid_argument("positive fruit needed");
    if(std::uint64_t(cap)+1>std::vector<bool>().max_size())throw std::length_error("fullness table");
    std::vector<bool> before(std::size_t(cap)+1),after(before);before[0]=true;
    auto closure=[&](std::vector<bool>& state){for(std::uint64_t x=0;x<=cap;++x)if(state[x]){if(a<=cap-x)state[x+a]=true;if(b<=cap-x)state[x+b]=true;}};
    closure(before);for(std::uint64_t x=0;x<=cap;++x)if(before[x])after[x/2]=true;
    closure(after);for(std::uint32_t x=cap;;--x)if(before[x]||after[x])return x;
}
} // namespace eez::daily
