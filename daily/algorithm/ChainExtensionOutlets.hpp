#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChainExtensionOutlets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ChainExtensionOutlets.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
inline std::optional<std::size_t> minimum_extension_strips(std::span<const std::uint32_t> sockets,std::uint32_t initial,std::uint64_t need){
    if(need<=initial) return 0;
    if(!initial) return std::nullopt;
    std::vector<std::uint32_t> a(sockets.begin(),sockets.end());
    std::sort(a.begin(),a.end(),std::greater<>{});
    need-=initial;
    for(std::size_t i=0;i<a.size()&&a[i]>1;++i){
        const auto gain=a[i]-1;
        if(need<=gain) return i+1;
        need-=gain;
    }
    return std::nullopt;
}
} // namespace eez::daily
