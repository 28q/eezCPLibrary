#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IdenticalMachineMakespan.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/IdenticalMachineMakespan.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct MachineMakespanResult {
    std::uint64_t makespan;
    std::vector<std::vector<std::size_t>> jobs;
};

inline std::optional<MachineMakespanResult> identical_machine_makespan(
    std::span<const std::uint64_t> duration,std::size_t machines) {
    using U=std::uint64_t;
    const auto n=duration.size();
    if (!n) return MachineMakespanResult{0,{}};
    if (!machines) return std::nullopt;
    machines=std::min(machines,n);
    if (machines==n) {
        MachineMakespanResult result{*std::max_element(duration.begin(),duration.end()),{}};
        for (std::size_t i=0;i<n;++i) result.jobs.push_back({i});
        return result;
    }
    if (n>17) throw std::length_error("identical-machine subset DP size");
    U total=0;
    for(auto x:duration){
        if(x>std::numeric_limits<U>::max()-total)throw std::overflow_error("total task duration");
        total+=x;
    }
    const auto size=std::size_t{1}<<n;
    std::vector<U> load(size);
    for (std::size_t s=1;s<size;++s)
        load[s]=load[s&(s-1)]+duration[std::countr_zero(s)];
    std::vector<std::optional<U>> old(size),next(size);
    std::vector<std::vector<std::size_t>> choice(machines,std::vector<std::size_t>(size));
    old[0]=0;
    for (std::size_t t=0;t<machines;++t) {
        std::fill(next.begin(),next.end(),std::nullopt);
        for (std::size_t s=1;s<size;++s) {
            if (std::size_t(std::popcount(s))<=t) continue;
            const auto root=s&(std::size_t{0}-s),rest=s^root;
            for (auto x=rest;;x=(x-1)&rest) {
                if (old[rest^x]) {
                    const auto cost=std::max(*old[rest^x],load[x|root]);
                    if (!next[s] || cost<*next[s]) {next[s]=cost;choice[t][s]=x|root;}
                }
                if (!x) break;
            }
        }
        old.swap(next);
    }
    MachineMakespanResult result{*old.back(),{}};
    for (auto t=machines,s=size-1;t--;) {
        const auto sub=choice[t][s];
        s^=sub;
        std::vector<std::size_t> group;
        for (auto j=sub;j;j&=j-1)group.push_back(std::countr_zero(j));
        result.jobs.push_back(std::move(group));
    }
    return result;
}

} // namespace eez::daily
