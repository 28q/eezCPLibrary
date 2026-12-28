#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FavoriteLabelHandAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteLabelHandAllocation.hpp.html
#include <algorithm>
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t favorite_label_hand_allocation(std::span<const std::uint32_t> cards,
                                                    std::span<const std::uint32_t> favorites,
                                                    std::span<const std::uint32_t> joy) {
    using U = std::uint64_t;
    if (joy.empty() || joy.size() > 11 || favorites.size() > 500 || joy[0] ||
        !std::is_sorted(joy.begin(), joy.end()))
        throw std::invalid_argument("joy menu");
    unsigned k = static_cast<unsigned>(joy.size() - 1);
    if (cards.size() != favorites.size() * k)
        throw std::invalid_argument("total cards");
    std::map<std::uint32_t, unsigned> have, people;
    for (auto c : cards)
        ++have[c];
    for (auto c : favorites)
        ++people[c];
    std::vector<std::vector<unsigned>> query(favorites.size() + 1);
    unsigned m = 0;
    for (auto [c, n] : people) {
        query[n].push_back(std::min(have[c], n * k));
        m = std::max(m, n);
    }
    std::vector<U> d(m * k + 1);
    U ans = 0;
    for (unsigned i = 1; i <= m; ++i) {
        std::vector<U> e(m * k + 1);
        for (unsigned s = 0; s <= (i - 1) * k; ++s)
            for (unsigned j = 0; j <= k; ++j)
                e[s + j] = std::max(e[s + j], d[s] + joy[j]);
        d.swap(e);
        for (auto s : query[i])
            ans += d[s];
    }
    return ans;
}
} // namespace eez::daily
