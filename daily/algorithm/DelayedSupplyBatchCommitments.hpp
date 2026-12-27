#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DelayedSupplyBatchCommitments.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DelayedSupplyBatchCommitments.hpp.html
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BatchCommitment {
    bool filled;
    std::uint64_t closing_stock;
};
inline std::vector<BatchCommitment>
delayed_supply_batch_commitments(std::uint64_t stock,
                                 std::span<const std::pair<std::uint32_t, std::uint32_t>> periods) {
    std::vector<BatchCommitment> result;
    for (auto [arrive, demand] : periods) {
        bool ok = stock >= demand;
        if (ok)
            stock -= demand;
        if (arrive > std::numeric_limits<std::uint64_t>::max() - stock)
            throw std::overflow_error("closing stock");
        stock += arrive;
        result.push_back({ok, stock});
    }
    return result;
}
} // namespace eez::daily
