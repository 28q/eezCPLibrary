#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformDominoFace.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformDominoFace.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>

namespace eez::daily {
inline std::optional<std::size_t> minimum_uniform_domino_rotations(std::span<const std::pair<std::uint32_t,std::uint32_t>> bones){
    if(bones.empty())return 0;
    std::optional<std::size_t> best;
    for(auto label:{bones.front().first,bones.front().second}){
        std::size_t top=0,bottom=0;bool ok=true;
        for(auto [x,y]:bones){if(x!=label&&y!=label){ok=false;break;}top+=x!=label;bottom+=y!=label;}
        const auto c=std::min(top,bottom);if(ok&&(!best||c<*best))best=c;
    }return best;
}
} // namespace eez::daily
