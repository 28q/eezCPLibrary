#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelShelfSearch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelShelfSearch.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::vector<std::size_t>> parallel_shelf_search(std::span<const std::uint32_t> w,
                                                                   std::span<const std::uint32_t> s) {
    if ((!w.empty() && s.empty()) || w.size() > 1000000 || s.size() > 1000000)
        throw std::invalid_argument("shelf count");
    using P = std::pair<std::uint64_t, std::size_t>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> q;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (!s[i])
            throw std::invalid_argument("positive lookup time");
        q.emplace(s[i], i);
    }
    std::vector<std::size_t> p(w.size());
    std::iota(p.begin(), p.end(), std::size_t{0});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return w[i] != w[j] ? w[i] > w[j] : i < j; });
    std::vector<std::vector<std::size_t>> res(s.size());
    for (auto i : p) {
        auto [t, j] = q.top();
        q.pop();
        res[j].push_back(i);
        q.emplace(t + s[j], j);
    }
    return res;
}
} // namespace eez::daily
