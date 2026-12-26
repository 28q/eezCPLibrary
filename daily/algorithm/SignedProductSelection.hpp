#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedProductSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedProductSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> max_product_indices(std::span<const std::int32_t> a,std::size_t k){
    if(k>a.size())throw std::invalid_argument("selection size");
    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t{0});
    auto mag=[&](auto id)->std::uint64_t{auto x=std::int64_t(a[id]);return x<0?-x:x;};
    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return mag(i)>mag(j);});
    bool neg=false;std::optional<std::size_t> out[2],in[2],zero;
    for(std::size_t i=0;i<ids.size();++i){
        const auto x=a[ids[i]];if(i<k){neg^=(x<0);out[x<0]=i;}
        else if(!x)zero=i;else if(!in[x<0])in[x<0]=i;
    }
    if(k && a[ids[k-1]]!=0 && neg){
        std::optional<std::pair<std::size_t,std::size_t>> best;
        for(int s=0;s<2;++s)if(out[s] && in[1-s]){
            auto i=*out[s],j=*in[1-s];
            if(!best || mag(ids[j])*mag(ids[best->first])>mag(ids[best->second])*mag(ids[i]))best=std::pair{i,j};
        }
        if(best)std::swap(ids[best->first],ids[best->second]);
        else if(zero)std::swap(ids[k-1],ids[*zero]);
        else std::reverse(ids.begin(),ids.end());
    }
    ids.resize(k);return ids;
}
} // namespace eez::daily
