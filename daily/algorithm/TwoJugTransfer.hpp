#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoJugTransfer.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoJugTransfer.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <map>
#include <utility>
#include <array>
namespace eez::daily {
enum class JugMove { fill_a, fill_b, empty_a, empty_b, pour_a_b, pour_b_a };
// Fill/empty one jug or pour until its source empties or the recipient fills.
inline std::optional<std::vector<JugMove>>
two_jug_transfer(std::pair<std::uint32_t, std::uint32_t> capacity,
                 std::pair<std::uint32_t, std::uint32_t> from,
                 std::pair<std::uint32_t, std::uint32_t> to, std::size_t max_states = 200000) {
    using namespace transport_detail;
    using P = decltype(from);
    auto [a, b] = capacity;
    check(from.first <= a && from.second <= b && to.first <= a && to.second <= b && max_states > 0);
    struct Node {
        P water;
        std::size_t prev;
        JugMove how;
    };
    std::vector<Node> queue{{from, 0, JugMove::fill_a}};
    std::map<P, std::size_t> seen{{from, 0}};
    for (std::size_t i = 0; i < queue.size(); ++i) {
        auto [x, y] = queue[i].water;
        if (queue[i].water == to) {
            std::vector<JugMove> ans;
            for (auto j = i; j; j = queue[j].prev)
                ans.push_back(queue[j].how);
            std::reverse(ans.begin(), ans.end());
            return ans;
        }
        auto ab = std::min(x, b - y), ba = std::min(y, a - x);
        std::array<P, 6> moves{P{a, y}, P{x, b},           P{0, y},
                               P{x, 0}, P{x - ab, y + ab}, P{x + ba, y - ba}};
        for (int h = 0; h < 6; ++h)
            if (!seen.count(moves[h])) {
                if (queue.size() == max_states)
                    throw std::length_error("jug transfer state budget");
                seen.emplace(moves[h], queue.size());
                queue.push_back({moves[h], i, static_cast<JugMove>(h)});
            }
    }
    return std::nullopt;
}
} // namespace eez::daily
