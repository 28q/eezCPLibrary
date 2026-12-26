#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteDeckDigitDuel.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteDeckDigitDuel.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t,std::uint64_t> finite_deck_digit_duel(std::uint32_t k,const std::array<std::uint8_t,4>& first,const std::array<std::uint8_t,4>&second){
    using U=std::uint64_t;if(k>100000000)throw std::out_of_range("copies");
    std::array<std::uint32_t,10> left{};left.fill(k);std::array<U,10>a{},b{};a.fill(1);b.fill(1);
    auto take=[&](auto const& hand,auto& powers){for(auto v:hand){if(v<1||v>9||!left[v])throw std::invalid_argument("invalid digit hand");--left[v];powers[v]*=10;}};take(first,a);take(second,b);
    U n=U(k)*9-8;if(n<2)throw std::invalid_argument("two cards required");U x=0,y=0,won=0,total=n*(n-1);
    for(unsigned d=1;d<=9;++d){x+=a[d]*d;y+=b[d]*d;}
    for(unsigned i=1;i<=9;++i)if(left[i])for(unsigned j=1;j<=9;++j)if(left[j] && x+9*i*a[i]>y+9*j*b[j])won+=U(left[i])*(left[j]-(i==j));
    U g=std::gcd(won,total);return {won/g,total/g};
}
} // namespace eez::daily
