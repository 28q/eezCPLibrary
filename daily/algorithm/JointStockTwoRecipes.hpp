#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointStockTwoRecipes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/JointStockTwoRecipes.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::uint32_t,std::uint32_t>> two_recipe_stock(std::span<const std::uint32_t> stock,std::span<const std::uint32_t> a,std::span<const std::uint32_t> b){
    using U=std::uint64_t;constexpr U inf=std::numeric_limits<U>::max();
    if(a.size()!=stock.size() || b.size()!=stock.size())throw std::invalid_argument("recipe shape");
    auto limit=[&](auto v){U c=inf;for(std::size_t i=0;i<v.size();++i)if(v[i])c=std::min<U>(c,stock[i]/v[i]);return c;};
    auto ca=limit(a),cb=limit(b);if(ca==inf || cb==inf)return std::nullopt;
    bool swap=cb<ca;if(swap){std::swap(a,b);std::swap(ca,cb);}
    U bestx=0,besty=cb;
    for(U x=1;x<=ca;++x){U y=cb;for(std::size_t i=0;i<b.size();++i)if(b[i])y=std::min<U>(y,(stock[i]-x*a[i])/b[i]);if(x+y>bestx+besty){bestx=x;besty=y;}}
    if(swap)std::swap(bestx,besty);
    return std::pair{std::uint32_t(bestx),std::uint32_t(besty)};
}
} // namespace eez::daily
