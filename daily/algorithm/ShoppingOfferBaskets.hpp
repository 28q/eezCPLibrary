#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShoppingOfferBaskets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ShoppingOfferBaskets.hpp.html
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
struct BasketOffer{std::vector<std::uint32_t> quantities;std::uint32_t price;};
inline std::uint64_t shopping_offer_baskets(std::span<const std::uint32_t> unit,std::span<const std::uint32_t> needs,std::span<const BasketOffer> offers,std::size_t state_limit=2000000){
    using U=std::uint64_t;if(unit.size()!=needs.size())throw std::invalid_argument("price and need dimensions");if(!state_limit)throw std::length_error("state limit");
    auto n=needs.size();std::vector<std::size_t> stride(n);U states=1;for(std::size_t i=0;i<n;++i){stride[i]=std::size_t(states);U radix=U(needs[i])+1;if(radix>std::min<U>(state_limit,std::numeric_limits<std::uint32_t>::max())/states)throw std::length_error("purchase states");states*=radix;}
    std::vector<std::pair<std::size_t,std::size_t>> valid;for(std::size_t o=0;o<offers.size();++o){auto const& v=offers[o].quantities;if(v.size()!=n)throw std::invalid_argument("offer dimensions");bool ok=true;std::size_t offset=0;
        for(std::size_t i=0;i<n;++i){if(v[i]>needs[i]){ok=false;break;}offset+=stride[i]*v[i];}if(ok&&offset)valid.emplace_back(o,offset);}
    std::vector<U> dp(states);std::vector<std::uint32_t> q(n);for(std::size_t s=1;s<states;++s){U price=0;for(std::size_t i=0;i<n;++i){q[i]=std::uint32_t(s/stride[i]%(U(needs[i])+1));price+=U(q[i])*unit[i];}
        for(auto [j,offset]:valid){bool fits=true;for(std::size_t i=0;i<n;++i)if(q[i]<offers[j].quantities[i]){fits=false;break;}if(fits)price=std::min(price,dp[s-offset]+offers[j].price);}dp[s]=price;}
    return dp.back();
}
} // namespace eez::daily
