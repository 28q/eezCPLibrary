#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BasketMinimumExchange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BasketMinimumExchange.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_basket_exchange_cost_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace minimum_basket_exchange_cost_detail

inline std::optional<std::uint64_t> minimum_basket_exchange_cost(std::span<const std::uint32_t> a, std::span<const std::uint32_t> b) {
    using namespace minimum_basket_exchange_cost_detail;
    check(a.size()); check(b.size()); if(a.size()!=b.size()) return std::nullopt;
    if(a.empty()) return 0;
    std::map<std::uint32_t,std::int64_t> net;
    for(auto x:a) ++net[x];
    for(auto x:b) --net[x];
    U total=0,m=net.begin()->first;
    for(auto [x,d]:net) {
        (void)x; if(d%2) return std::nullopt; total+=U(d<0?-d:d)/2;
    }
    U left=total/2,cost=0;
    for(auto [x,d]:net) {
        U take=std::min(left,U(d<0?-d:d)/2);
        cost+=take*std::min<U>(x,2*m); left-=take;
        if(!left) break;
    }
    return cost;
}
} // namespace eez::daily
