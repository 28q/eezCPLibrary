#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LevelEqualizingWaterContainers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LevelEqualizingWaterContainers.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>

namespace eez::daily {
class LevelEqualizingWaterContainers {
    std::vector<int> levels_;
public:
    explicit LevelEqualizingWaterContainers(const std::vector<int>& parent) {
        transport_detail::Tree t(parent);levels_.resize(std::size_t(*std::max_element(t.depth.begin(),t.depth.end()))+1);
        for(int d:t.depth)++levels_[d];
        std::partial_sum(levels_.begin(),levels_.end(),levels_.begin());
    }
    int full(std::uint64_t total) const {
        if(total>=static_cast<unsigned>(levels_.back()))return levels_.back();
        auto it=std::upper_bound(levels_.begin(),levels_.end(),static_cast<int>(total));return it==levels_.begin()?0:*--it;
    }
};
} // namespace eez::daily
