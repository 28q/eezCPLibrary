#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformPlateDepletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPlateDepletion.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline long double expected_plate_draws(std::span<const std::uint8_t> plates,std::size_t max_nonempty=350){
    std::array<std::size_t,4> count{};for(auto x:plates){if(x>3)throw std::invalid_argument("at most three per plate");++count[x];}
    const auto m=plates.size()-count[0];if(!m)return 0;
    if(m>max_nonempty || m>=std::vector<long double>().max_size() || m+1>std::vector<long double>().max_size()/(m+1))throw std::length_error("plate states");
    const auto stride=m+1;std::vector<long double> prev(stride*stride),cur(prev);
    for(std::size_t c=0;c<=count[3];++c){
        for(std::size_t b=0;b<=m-c;++b)for(std::size_t a=0;a<=m-b-c;++a){
            const auto t=b*stride+a;auto num=static_cast<long double>(plates.size());
            if(a)num+=a*cur[t-1];
            if(b)num+=b*cur[t-stride+1];
            if(c)num+=c*prev[t+stride];
            cur[t]=a+b+c?num/(a+b+c):0;
        }
        prev.swap(cur);
    }
    return prev[count[2]*stride+count[1]];
}
} // namespace eez::daily
