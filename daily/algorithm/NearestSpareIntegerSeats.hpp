#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestSpareIntegerSeats.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestSpareIntegerSeats.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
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
class NearestSpareIntegerSeats{
    using W=std::int64_t;using U=std::uint64_t;std::map<W,W> free_;
public:
    explicit NearestSpareIntegerSeats(std::span<const std::pair<W,W>> intervals){std::vector<std::pair<W,W>> v(intervals.begin(),intervals.end());std::sort(v.begin(),v.end());
        for(auto [l,r]:v){if(l>r)throw std::invalid_argument("invalid closed interval");if(!free_.empty()){auto& last=free_.rbegin()->second;if(l<=last||(last!=std::numeric_limits<W>::max()&&l==last+1)){last=std::max(last,r);continue;}}free_.emplace(l,r);}}
    std::optional<W> take(W x){if(free_.empty())return std::nullopt;auto after=free_.upper_bound(x),it=after;W chosen;
        if(after==free_.begin())chosen=after->first;else{auto before=std::prev(after);if(x<=before->second){it=before;chosen=x;}
            else if(after==free_.end()||U(x)-U(before->second)<=U(after->first)-U(x)){it=before;chosen=before->second;}else chosen=after->first;}
        auto [l,r]=*it;free_.erase(it);if(l<chosen)free_.emplace(l,chosen-1);if(chosen<r)free_.emplace(chosen+1,r);return chosen;}
};
} // namespace eez::daily
