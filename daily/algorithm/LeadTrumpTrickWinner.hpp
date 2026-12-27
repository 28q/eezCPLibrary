#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeadTrumpTrickWinner.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeadTrumpTrickWinner.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>

namespace eez::daily {
inline std::optional<std::size_t>
lead_trump_trick_winner(std::span<const std::pair<std::uint32_t, std::int32_t>> cards,
                        std::optional<std::uint32_t> trump = std::nullopt) {
    if (cards.empty())
        return std::nullopt;
    auto key = [&](std::size_t i) {
        auto [s, r] = cards[i];
        return std::pair<int, std::int32_t>{trump && s == *trump ? 2 : s == cards[0].first ? 1 : 0, r};
    };
    std::size_t win = 0;
    for (std::size_t i = 1; i < cards.size(); ++i)
        if (key(i) > key(win))
            win = i;
    return win;
}
} // namespace eez::daily
