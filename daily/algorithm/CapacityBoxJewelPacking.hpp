#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityBoxJewelPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityBoxJewelPacking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CapacityBoxPacking{std::uint64_t value=0;std::vector<std::optional<std::size_t>> item_at_box;};
inline CapacityBoxPacking capacity_box_jewel_packing(std::span<const std::pair<std::uint32_t,std::uint32_t>> items,std::span<const std::uint32_t> capacity){
    if(items.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("item count");
    std::vector<std::size_t> ix(items.size()),bx(capacity.size());std::iota(ix.begin(),ix.end(),std::size_t(0));std::iota(bx.begin(),bx.end(),std::size_t(0));
    std::sort(ix.begin(),ix.end(),[&](auto i,auto j){return items[i].first<items[j].first;});std::sort(bx.begin(),bx.end(),[&](auto i,auto j){return capacity[i]<capacity[j];});
    std::priority_queue<std::pair<std::uint32_t,std::size_t>> q;std::size_t k=0;CapacityBoxPacking out;out.item_at_box.resize(bx.size());
    for(auto b:bx){while(k<ix.size()&&items[ix[k]].first<=capacity[b]){auto j=ix[k++];q.emplace(items[j].second,j);}if(!q.empty()){auto [v,j]=q.top();q.pop();out.item_at_box[b]=j;out.value+=v;}}return out;
}
} // namespace eez::daily
