#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReferenceCopyErrorReduction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReferenceCopyErrorReduction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct ReferenceCopyPlan{std::uint64_t error;std::vector<std::pair<std::size_t,std::int32_t>> copies;};
inline ReferenceCopyPlan reduce_by_reference_copy(std::span<const std::pair<std::int32_t,std::int32_t>> pairs,std::span<const std::int32_t> references,std::size_t k){
    using I=std::int32_t;using U=std::uint64_t;std::vector<I> catalog(references.begin(),references.end());std::sort(catalog.begin(),catalog.end());
    std::vector<std::tuple<U,std::size_t,I>> gains;ReferenceCopyPlan plan{0,{}};
    auto distance=[](I x,I y)->U{auto s=std::int64_t(x)-y;return s<0?-s:s;};
    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];U loss=distance(a,b);
        if(loss>std::numeric_limits<U>::max()-plan.error)throw std::overflow_error("initial error");
        plan.error+=loss;I best=a;auto it=std::lower_bound(catalog.begin(),catalog.end(),b);
        if(it!=catalog.end() && distance(*it,b)<distance(best,b))best=*it;
        if(it!=catalog.begin() && distance(*(it-1),b)<distance(best,b))best=*(it-1);
        U gain=loss-distance(best,b);if(gain)gains.emplace_back(gain,i,best);
    }
    std::sort(gains.rbegin(),gains.rend());
    for(std::size_t j=0;j<std::min(k,gains.size());++j){auto [gain,i,v]=gains[j];plan.error-=gain;plan.copies.emplace_back(i,v);}
    return plan;
}
} // namespace eez::daily
