#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullPartialGardenScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FullPartialGardenScore.hpp.html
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
inline std::uint64_t full_partial_garden_score(std::span<const std::uint32_t> gardens,std::uint64_t extra,std::uint32_t target,std::uint32_t full,std::uint32_t partial){
    using U=std::uint64_t;if(!target)throw std::invalid_argument("positive target");if(gardens.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("garden count");
    std::vector<std::uint32_t> a;for(auto v:gardens)if(v<target)a.push_back(v);std::sort(a.begin(),a.end());std::vector<U> pref(a.size()+1);for(std::size_t i=0;i<a.size();++i)pref[i+1]=pref[i]+a[i];
    U best=0;for(std::size_t keep=a.size();;--keep){U complete=U(gardens.size()-keep)*full,v=0;if(keep){U hi=target-1;
            while(v<hi){auto dif=hi-v,mid=v+dif/2+dif%2;auto count=std::size_t(std::lower_bound(a.begin(),a.begin()+std::ptrdiff_t(keep),mid)-a.begin());if(mid*count-pref[count]<=extra)v=mid;else hi=mid-1;}}
        U rest=v*partial;if(rest>std::numeric_limits<U>::max()-complete)throw std::overflow_error("garden score");best=std::max(best,complete+rest);if(!keep)break;U cost=target-a[keep-1];if(cost>extra)break;extra-=cost;}
    return best;
}
} // namespace eez::daily
