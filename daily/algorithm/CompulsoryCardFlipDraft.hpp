#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompulsoryCardFlipDraft.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CompulsoryCardFlipDraft.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::int64_t compulsory_card_flip_draft(std::span<const std::pair<std::int32_t, std::int32_t>> a) {
    if (a.size() > 1000000)
        throw std::length_error("card count");
    std::int64_t sum = 0, loss = std::numeric_limits<std::int64_t>::max();
    bool odd = false;
    for (auto [x, y] : a) {
        sum += std::max(x, y);
        auto d = std::int64_t(std::max(x, y)) - std::min(x, y);
        loss = std::min(loss, d);
        odd ^= x > y;
    }
    return odd ? sum - loss : sum;
}
} // namespace eez::daily
