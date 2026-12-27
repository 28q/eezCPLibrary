#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDominoLabelShelves.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDominoLabelShelves.hpp.html
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<unsigned>>
two_domino_label_shelves(std::span<const std::pair<std::int64_t, std::int64_t>> a) {
    std::map<std::int64_t, std::pair<std::size_t, unsigned>> seen;
    std::vector<std::vector<std::size_t>> adj(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        auto [x, y] = a[i];
        if (x == y)
            return std::nullopt;
        for (auto v : {x, y}) {
            auto &p = seen[v];
            if (p.second >= 2)
                return std::nullopt;
            if (p.second) {
                adj[i].push_back(p.first);
                adj[p.first].push_back(i);
            }
            p = {i, p.second + 1};
        }
    }
    std::vector<unsigned> col(a.size(), 2);
    for (std::size_t i = 0; i < a.size(); ++i)
        if (col[i] == 2) {
            col[i] = 0;
            std::vector<std::size_t> q{i};
            for (std::size_t k = 0; k < q.size(); ++k) {
                auto u = q[k];
                for (auto v : adj[u]) {
                    if (col[v] == col[u])
                        return std::nullopt;
                    if (col[v] == 2) {
                        col[v] = 1 - col[u];
                        q.push_back(v);
                    }
                }
            }
        }
    return col;
}
} // namespace eez::daily
