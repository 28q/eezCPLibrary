#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PipelineTransitCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PipelineTransitCompletion.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct PipelineStage{std::uint64_t seats,transit;};
inline std::optional<std::uint64_t> pipeline_completion(std::uint64_t people,std::span<const PipelineStage> stages){
    using namespace transport_detail;if(!people||stages.empty())return 0;
    U cap=std::numeric_limits<U>::max();for(auto e:stages)cap=std::min(cap,e.seats);if(!cap)return {};
    U t=(people-1)/cap;for(auto e:stages)t=add(t,e.transit);return t;
}
} // namespace eez::daily
