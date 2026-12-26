#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProcessorStartupGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProcessorStartupGroups.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct StartupSlotPlan{std::uint64_t finish;std::vector<std::size_t> owner;};
inline std::optional<StartupSlotPlan> assign_startup_slots(std::span<const std::pair<std::uint32_t,std::uint32_t>> processors,std::span<const std::uint32_t> durations){
    std::vector<std::size_t> proc(processors.size()),jobs(durations.size());std::iota(proc.begin(),proc.end(),std::size_t{0});std::iota(jobs.begin(),jobs.end(),std::size_t{0});
    std::sort(proc.begin(),proc.end(),[&](auto i,auto j){return processors[i].first<processors[j].first;});
    std::sort(jobs.begin(),jobs.end(),[&](auto i,auto j){return durations[i]>durations[j];});
    StartupSlotPlan result{0,std::vector<std::size_t>(jobs.size())};std::size_t pos=0;
    for(auto p:proc){auto [start,cap]=processors[p];while(cap-- && pos<jobs.size()){
        auto j=jobs[pos++];result.owner[j]=p;result.finish=std::max(result.finish,std::uint64_t(start)+durations[j]);}}
    if(pos!=jobs.size())return std::nullopt;
    return result;
}
} // namespace eez::daily
