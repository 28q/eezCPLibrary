#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReservedTeamPeerProbability.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedTeamPeerProbability.hpp.html
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::optional<long double> reserved_team_peer_probability(std::span<const std::uint32_t> g,
                                                                 std::size_t h, std::uint64_t team) {
    using U = std::uint64_t;
    if (g.size() > 1000000 || h >= g.size() || !g[h] || !team)
        throw std::invalid_argument("team");
    auto total = std::accumulate(g.begin(), g.end(), U{});
    if (team > total)
        return std::nullopt;
    U T = total - 1, H = g[h] - 1, K = team - 1;
    if (K > T - H)
        return 1.L;
    if (H > K)
        std::swap(H, K);
    if (H > 1000000)
        throw std::length_error("exact ratio span");
    long double s = 0;
    for (U i = 0; i < H; ++i)
        s += std::log1p(-static_cast<long double>(K) / (T - i));
    return -std::expm1(s);
}
} // namespace eez::daily
