#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPositiveSplitRepair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPositiveSplitRepair.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OrderedSplitBlock{int lower,smaller,larger;};
struct OrderedSplitRepair{std::uint64_t moves;std::vector<OrderedSplitBlock> blocks;};
// Split x into two ordered positive summands. Make the full sequence nondecreasing.
// Each block expands into smaller copies of lower, then larger copies of lower+1.
inline std::optional<OrderedSplitRepair> ordered_positive_split_repair(std::span<const int> p){
    OrderedSplitRepair out{0,std::vector<OrderedSplitBlock>(p.size())};int cap=std::numeric_limits<int>::max();
    for(auto i=p.size();i>0;){
        --i;if(p[i]<=0)return std::nullopt;
        const int k=1+(p[i]-1)/cap,r=p[i]%k;cap=p[i]/k;
        if(out.moves>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(k-1))throw std::overflow_error("split count");
        out.moves+=std::uint64_t(k-1);out.blocks[i]={cap,k-r,r};
    }
    return out;
}
}  // namespace eez::daily
