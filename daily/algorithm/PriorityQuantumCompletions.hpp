#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityQuantumCompletions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityQuantumCompletions.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> priority_quantum_completions(std::span<const std::uint64_t> work,std::uint64_t k){
    if(!k)throw std::invalid_argument("positive quantum");
    std::vector<std::uint64_t> rem;rem.reserve(work.size());for(auto w:work){if(!w)throw std::invalid_argument("positive work");rem.push_back((w-1)%k);}
    std::vector<std::size_t> p(work.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto i,auto j){return rem[i]!=rem[j]?rem[i]>rem[j]:i<j;});return p;
}
} // namespace eez::daily
