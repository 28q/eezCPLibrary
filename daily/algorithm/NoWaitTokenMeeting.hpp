#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitTokenMeeting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitTokenMeeting.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
struct NoWaitMeeting {
    int rounds, vertex;
};
// Every marked walker MUST traverse an edge each tick; sharing vertices/edges is allowed.
inline std::optional<NoWaitMeeting>
no_wait_token_meeting(int n, std::span<const std::pair<int, int>> edges, std::span<const int> starts) {
    using namespace transport_detail;
    check(n > 0);
    auto valid = [n](int x) { return x >= 0 && x < n; };
    if (n > std::numeric_limits<int>::max() / 2)
        throw std::length_error("parity layer size");
    std::vector<std::vector<int>> adj(n);
    for (auto [u, v] : edges) {
        check(valid(u) && valid(v));
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    std::vector<int> distinct;
    std::vector<bool> seen(n);
    for (int v : starts) {
        check(valid(v));
        if (!seen[v]) {
            seen[v] = true;
            distinct.push_back(v);
        }
    }
    if (distinct.empty())
        return NoWaitMeeting{0, 0};
    if (distinct.size() == 1)
        return NoWaitMeeting{0, distinct[0]};
    std::vector<int> worst(2 * n);
    int inf = std::numeric_limits<int>::max();
    for (int s : distinct) {
        if (adj[s].empty())
            return std::nullopt;
        std::vector<int> dist(2 * n, inf), queue{2 * s};
        dist[2 * s] = 0;
        for (std::size_t i = 0; i < queue.size(); ++i) {
            int z = queue[i];
            for (int v : adj[z / 2]) {
                int w = 2 * v + (1 - z % 2);
                if (dist[w] == inf) {
                    dist[w] = dist[z] + 1;
                    queue.push_back(w);
                }
            }
        }
        for (int i = 0; i < 2 * n; ++i)
            worst[i] = std::max(worst[i], dist[i]);
    }
    int z = int(std::min_element(worst.begin(), worst.end()) - worst.begin());
    if (worst[z] == inf)
        return std::nullopt;
    return NoWaitMeeting{worst[z], z / 2};
}
} // namespace eez::daily
