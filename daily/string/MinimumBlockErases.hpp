#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumBlockErases.hpp
// https://28q.github.io/eezCPLibrary/daily/string/MinimumBlockErases.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

// One operation erases any nonempty interval of the current word.
inline std::optional<std::size_t> minimum_block_erases(
        std::string_view p, std::string_view q, std::size_t cell_limit=50'000'000) {
    if(q.size()>p.size()) return std::nullopt;
    if(p==q) return 0;
    if(q.empty()) return !p.empty();
    if(p.size()>cell_limit/q.size()) throw std::length_error("block erase cell limit");
    const auto m=q.size(), inf=std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> kept(m+1,inf),cut(m+1,inf);
    kept[0]=0;
    for(auto c:p) {
        for(std::size_t j=m;;--j) {
            auto opened=kept[j]==inf ? inf : kept[j]+1;
            cut[j]=std::min(cut[j],opened);
            kept[j]=(j && q[j-1]==c) ? std::min(kept[j-1],cut[j-1]) : inf;
            if(!j) break;
        }
    }
    const auto cost=std::min(kept[m],cut[m]);
    if(cost==inf) return std::nullopt;
    return cost;
}
} // namespace eez::daily
