#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentOrSellYield.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RentOrSellYield.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct YieldBid { std::uint32_t units,price; };
inline std::uint64_t maximum_rent_or_sell(std::span<const std::uint32_t> yields,std::span<const YieldBid> bids,std::span<const std::uint32_t> rents){
    using U=std::uint64_t; const auto size_limit=std::numeric_limits<std::uint32_t>::max();
    if(yields.size()>size_limit||bids.size()>size_limit||rents.size()>=size_limit)throw std::length_error("too many offers");
    std::vector<std::uint32_t> y(yields.begin(),yields.end()),r(rents.begin(),rents.end());
    std::vector<YieldBid> b(bids.begin(),bids.end());
    std::sort(y.begin(),y.end(),std::greater<>{});std::sort(r.begin(),r.end(),std::greater<>{});
    std::sort(b.begin(),b.end(),[](auto x,auto z){return x.price>z.price;});
    std::vector<U> prefix(r.size()+1);for(std::size_t i=0;i<r.size();++i)prefix[i+1]=prefix[i]+r[i];
    U ans=prefix[std::min(y.size(),r.size())],revenue=0;std::size_t p=0;
    auto plus=[](U x,U z){if(x>std::numeric_limits<U>::max()-z)throw std::overflow_error("rent or sale revenue");return x+z;};
    for(std::size_t i=0;i<y.size();++i){
        auto extra=y[i];
        while(extra && p<b.size()){
            auto q=std::min(extra,b[p].units);revenue=plus(revenue,U(q)*b[p].price);
            extra-=q;b[p].units-=q;if(!b[p].units)++p;
        }
        ans=std::max(ans,plus(revenue,prefix[std::min(y.size()-i-1,r.size())]));
    }return ans;
}
} // namespace eez::daily
