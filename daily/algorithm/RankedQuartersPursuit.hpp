#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedQuartersPursuit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedQuartersPursuit.hpp.html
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
inline std::uint64_t ranked_quarters_pursuit(std::span<const std::uint32_t> own,std::span<const std::uint32_t> rival,std::uint32_t max_score=100){
    using U=std::uint64_t;U n=own.size();if(own.size()!=rival.size()||n>std::numeric_limits<std::uint32_t>::max())throw std::invalid_argument("equal bounded score lists");
    auto prefix=[&](auto a){std::vector<std::uint32_t> s(a.begin(),a.end());std::sort(s.rbegin(),s.rend());std::vector<U> p(s.size()+1);for(std::size_t i=0;i<s.size();++i){if(s[i]>max_score)throw std::out_of_range("score");p[i+1]=p[i]+s[i];}return p;};
    auto p=prefix(own),q=prefix(rival);auto reaches=[&](U x){U keep=n+x-(n+x)/4,added=std::min(x,keep),op=q[std::min(n,keep)],old=p[std::min(n,keep-added)];return old>=op || (max_score && added>(op-old-1)/max_score);};
    U lo=0,hi=4*n;while(lo<hi){U m=lo+(hi-lo)/2;if(reaches(m))hi=m;else lo=m+1;}return lo;
}
} // namespace eez::daily
