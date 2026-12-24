#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KeyDoorCourier.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/KeyDoorCourier.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
struct KeyDoorArc {
    int from, to;
    unsigned need;
};
// Unit directed corridors; entering a room permanently collects all its colored keys.
inline std::optional<std::vector<int>> key_door_courier(std::span<const unsigned> keys,
                                                        std::span<const KeyDoorArc> arcs, int colors,
                                                        int source, int target,
                                                        std::size_t max_states = 2000000) {
    using namespace transport_detail;
    const int n = size(keys.size());
    int m = size(arcs.size());
    check(colors >= 0 && colors <= 20);
    auto valid = [n](int x) { return x >= 0 && x < n; };
    check(valid(source) && valid(target));
    const int masks = 1 << colors;
    if (std::size_t(n) >
        std::min(max_states, std::size_t(std::numeric_limits<int>::max())) / std::size_t(masks))
        throw std::length_error("key states");
    for (unsigned k : keys)
        check(k < unsigned(masks));
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        auto [u, v, k] = arcs[i];
        check(valid(u) && valid(v) && k < unsigned(masks));
        adj[u].push_back(i);
    }
    std::vector<int> parent(n * masks, -1), via(n * masks), queue{source * masks + int(keys[source])};
    parent[queue[0]] = queue[0];
    for (std::size_t i = 0; i < queue.size(); ++i) {
        int z = queue[i], u = z / masks;
        unsigned have = unsigned(z % masks);
        if (u == target) {
            std::vector<int> w;
            for (; parent[z] != z; z = parent[z])
                w.push_back(via[z]);
            std::reverse(w.begin(), w.end());
            return w;
        }
        for (int id : adj[u]) {
            auto [a, b, k] = arcs[id];
            (void)a;
            if ((have & k) != k)
                continue;
            int y = b * masks + int(have | keys[b]);
            if (parent[y] < 0) {
                parent[y] = z;
                via[y] = id;
                queue.push_back(y);
            }
        }
    }
    return std::nullopt;
}
} // namespace eez::daily
