#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FadingHappinessSelections.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FadingHappinessSelections.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct FadingSelection{std::uint64_t total=0;std::vector<std::size_t> order;};
inline FadingSelection fading_happiness_selections(std::span<const std::uint32_t>a,std::size_t k,std::uint32_t decay=1){
    if(k>a.size()||a.size()>std::numeric_limits<std::uint32_t>::max())throw std::invalid_argument("selection size");
    std::vector<std::size_t> id(a.size());std::iota(id.begin(),id.end(),std::size_t(0));std::sort(id.begin(),id.end(),[&](auto i,auto j){return a[i]!=a[j]?a[i]>a[j]:i<j;});id.resize(k);
    FadingSelection out{0,std::move(id)};for(std::size_t i=0;i<k;++i){auto loss=std::uint64_t(i)*decay;if(a[out.order[i]]>loss)out.total+=a[out.order[i]]-loss;}return out;
}
} // namespace eez::daily
