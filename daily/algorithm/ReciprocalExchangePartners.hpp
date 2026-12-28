#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalExchangePartners.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalExchangePartners.hpp.html
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::size_t>>
reciprocal_exchange_partners(std::span<const std::pair<std::uint32_t, std::uint32_t>> requests) {
    using T = std::pair<std::uint32_t, std::uint32_t>;
    std::map<T, std::vector<std::size_t>> pending;
    std::vector<std::size_t> mate(requests.size());
    for (std::size_t i = 0; i < requests.size(); ++i) {
        auto [a, b] = requests[i];
        auto it = pending.find({b, a});
        if (it == pending.end()) {
            pending[{a, b}].push_back(i);
        } else {
            auto j = it->second.back();
            mate[i] = j;
            mate[j] = i;
            it->second.pop_back();
            if (it->second.empty())
                pending.erase(it);
        }
    }
    if (!pending.empty())
        return std::nullopt;
    return mate;
}
} // namespace eez::daily
