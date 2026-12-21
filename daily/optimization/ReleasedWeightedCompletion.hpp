#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ReleasedWeightedCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/ReleasedWeightedCompletion.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct ReleasedCompletionJob { std::uint64_t release,duration,weight; };
struct ReleasedCompletionResult {
    std::uint64_t cost;
    std::vector<std::size_t> order;
    std::vector<std::uint64_t> completion;
};

inline ReleasedCompletionResult released_weighted_completion(
    std::span<const ReleasedCompletionJob> jobs) {
    using U=std::uint64_t;
    constexpr U max=std::numeric_limits<U>::max();
    const auto n=jobs.size();
    if (n>14) throw std::length_error("released weighted completion job count");
    U duration=0,release=0;
    for(auto j:jobs){
        release=std::max(release,j.release);
        if(j.duration>max-duration)throw std::overflow_error("released weighted completion horizon");
        duration+=j.duration;
    }
    if(duration>max-release)throw std::overflow_error("released weighted completion horizon");
    struct State{U finish,cost;std::size_t prev,last;};
    std::vector<State> pool{{0,0,0,0}};
    const auto size=std::size_t{1}<<n;
    std::vector<std::vector<std::size_t>> frontier(size);
    frontier[0].push_back(0);
    std::vector<State> candidates;
    for(std::size_t s=1;s<size;++s){
        candidates.clear();
        for(auto bits=s;bits;bits&=bits-1){
            const std::size_t i=std::countr_zero(bits);
            const auto j=jobs[i];
            for(auto parent:frontier[s^(std::size_t{1}<<i)]){
                auto p=pool[parent];
                const auto finish=std::max(p.finish,j.release)+j.duration;
                if(finish && j.weight>(max-p.cost)/finish)continue;
                candidates.push_back({finish,p.cost+finish*j.weight,parent,i});
            }
        }
        std::sort(candidates.begin(),candidates.end(),[](const auto& a,const auto& b){
            return std::tie(a.finish,a.cost)<std::tie(b.finish,b.cost);
        });
        std::optional<U> best;
        for(auto c:candidates)if(!best||c.cost<*best){
            best=c.cost;
            frontier[s].push_back(pool.size());pool.push_back(c);
        }
    }
    if(frontier.back().empty())throw std::overflow_error("released weighted completion objective");
    auto i=frontier.back().back();
    ReleasedCompletionResult result{pool[i].cost,{},std::vector<U>(n)};
    for(;i;i=pool[i].prev){
        const auto p=pool[i];
        result.order.push_back(p.last);result.completion[p.last]=p.finish;
    }
    std::reverse(result.order.begin(),result.order.end());
    return result;
}

} // namespace eez::daily
