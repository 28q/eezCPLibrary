#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CampaignSpeakerSwings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CampaignSpeakerSwings.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::size_t>> campaign_speaker_swings(std::span<const std::pair<std::uint32_t,std::uint32_t>> regions){
    if(regions.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("region count");
    using U=std::uint64_t;U deficit=0;std::vector<std::pair<U,std::size_t>> gain;for(std::size_t i=0;i<regions.size();++i){auto [a,b]=regions[i];deficit+=a;gain.emplace_back(U(2)*a+b,i);}
    std::sort(gain.begin(),gain.end(),[](auto x,auto y){return x.first!=y.first?x.first>y.first:x.second<y.second;});
    std::vector<std::size_t> path;for(auto [g,i]:gain){path.push_back(i);if(g>deficit)return path;deficit-=g;}return std::nullopt;
}
} // namespace eez::daily
