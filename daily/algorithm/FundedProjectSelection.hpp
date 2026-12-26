#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FundedProjectSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FundedProjectSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct FundedProjectPlan{std::uint64_t capital;std::vector<std::size_t> order;};
inline FundedProjectPlan select_funded_projects(std::span<const std::pair<std::uint64_t,std::uint64_t>> projects,std::uint64_t capital,std::size_t k){
    std::vector<std::size_t> ids(projects.size());std::iota(ids.begin(),ids.end(),std::size_t{0});
    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return projects[i].first<projects[j].first;});
    std::priority_queue<std::pair<std::uint64_t,std::size_t>> pq;std::size_t i=0;FundedProjectPlan out{capital,{}};
    while(k--){
        while(i<ids.size() && projects[ids[i]].first<=out.capital){pq.emplace(projects[ids[i]].second,ids[i]);++i;}
        if(pq.empty()||!pq.top().first)break;
        auto [gain,j]=pq.top();pq.pop();
        if(gain>std::numeric_limits<std::uint64_t>::max()-out.capital)throw std::overflow_error("project capital");
        out.capital+=gain;out.order.push_back(j);
    }return out;
}
} // namespace eez::daily
