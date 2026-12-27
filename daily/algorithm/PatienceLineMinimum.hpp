#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PatienceLineMinimum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PatienceLineMinimum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <vector>

namespace eez::daily {
struct PatienceLinePlan{std::size_t joined;std::vector<std::size_t> arrival;};
inline PatienceLinePlan patience_line_minimum(std::span<const std::uint64_t> a){
    PatienceLinePlan out{0,std::vector<std::size_t>(a.size())};std::iota(out.arrival.begin(),out.arrival.end(),std::size_t(0));
    std::sort(out.arrival.begin(),out.arrival.end(),[&](auto i,auto j){return a[i]!=a[j]?a[i]>a[j]:i<j;});for(auto i:out.arrival)if(a[i]>=out.joined)++out.joined;return out;
}
} // namespace eez::daily
