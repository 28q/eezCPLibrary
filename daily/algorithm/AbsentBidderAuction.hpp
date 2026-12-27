#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsentBidderAuction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsentBidderAuction.hpp.html
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class AbsentBidderAuction {
    using U = std::uint32_t;
    using B = std::pair<U, std::uint64_t>;
    std::map<U, std::vector<std::uint64_t>> history;
    std::vector<B> order;

  public:
    explicit AbsentBidderAuction(std::span<const B> bids) {
        std::optional<std::uint64_t> last;
        for (auto [id, amt] : bids) {
            if (last && amt <= *last)
                throw std::invalid_argument("bids not increasing");
            last = amt;
            history[id].push_back(amt);
        }
        for (const auto &[id, row] : history)
            order.emplace_back(id, row.back());
        std::sort(order.begin(), order.end(), [](auto a, auto b) { return a.second > b.second; });
    }
    std::optional<B> query(std::span<const U> absent) const {
        std::set<U> gone(absent.begin(), absent.end());
        std::optional<U> winner;
        std::optional<std::uint64_t> runner;
        for (auto [id, amt] : order)
            if (!gone.count(id)) {
                if (winner) {
                    runner = amt;
                    break;
                }
                winner = id;
            }
        if (!winner)
            return std::nullopt;
        const auto &b = history.at(*winner);
        auto it = runner ? std::upper_bound(b.begin(), b.end(), *runner) : b.begin();
        return B{*winner, *it};
    }
};
} // namespace eez::daily
