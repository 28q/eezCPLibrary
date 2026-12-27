#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingEmptyBottleCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RisingEmptyBottleCost.hpp.html
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {
struct BottleExchangeTotal{std::uint64_t drinks,exchanges;};
inline std::optional<BottleExchangeTotal> rising_empty_bottle_cost(std::uint32_t initial,std::uint32_t fee,std::uint32_t step){
    if(!fee)throw std::invalid_argument("positive redemption price");
    using U=std::uint64_t;if(!initial)return BottleExchangeTotal{0,0};if(!step&&fee==1)return std::nullopt;
    auto ok=[&](U k){if(!k)return true;U rem=initial-1;if(U(fee-1)>rem/k)return false;rem-=k*(fee-1);U a=k,b=k-1;if(a%2==0)a/=2;else b/=2;auto tri=a*b;return !tri||step<=rem/tri;};
    U lo=0,hi=U(initial)+1;while(lo<hi){auto m=lo+(hi-lo+1)/2;if(ok(m))lo=m;else hi=m-1;}return BottleExchangeTotal{initial+lo,lo};
}
} // namespace eez::daily
