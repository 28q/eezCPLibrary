#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBagProductTriples.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBagProductTriples.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t ordered_bag_product_triples(std::span<const std::uint32_t> a,std::uint32_t dense_limit=2000000){
    using U=std::uint64_t;if(a.empty())return 0;if(a.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("item count");
    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max())throw std::length_error("dense value limit");
    std::vector<std::uint32_t> f(std::size_t(mx)+1);for(auto x:a){if(x==0)throw std::invalid_argument("positive values");++f[x];}
    U out=0;for(U u=1;u<=mx;++u)if(f[u])for(U v=1;v<=mx/u;++v){U prod=U(f[u])*f[v],z=f[u*v];if(z&&prod>(std::numeric_limits<U>::max()-out)/z)throw std::overflow_error("triple count");
        out+=prod*z;}
    return out;
}
} // namespace eez::daily
