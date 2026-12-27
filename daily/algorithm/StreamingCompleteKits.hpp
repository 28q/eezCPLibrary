#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StreamingCompleteKits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingCompleteKits.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> streaming_complete_kits(std::span<const std::uint32_t> need,
                                                        std::span<const std::size_t> arrivals) {
    if (need.empty() || std::find(need.begin(), need.end(), 0u) != need.end())
        throw std::invalid_argument("positive needs");
    std::vector<std::size_t> f(need.size()), h(arrivals.size() + 1), out;
    h[0] = need.size();
    std::size_t low = 0;
    for (auto c : arrivals) {
        if (c >= need.size())
            throw std::out_of_range("supply class");
        auto before = f[c] / need[c];
        auto after = ++f[c] / need[c];
        if (after != before) {
            --h[before];
            ++h[after];
            if (!h[low])
                ++low;
        }
        out.push_back(low);
    }
    return out;
}
} // namespace eez::daily
