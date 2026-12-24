#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatinRectangleCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LatinRectangleCompletion.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/BipartiteMatching.hpp"
namespace eez::daily::board {
// Append full rows to a valid r-by-n Latin rectangle on symbols 0..n-1.
inline std::optional<Matrix> latin_rectangle_completion(int n, const Matrix &prefix) {
    if (n < 0 || std::int64_t(n) * n > std::numeric_limits<int>::max() - 1)
        throw std::length_error("Latin square index limit");
    auto [r, w] = detail::shape(prefix);
    if (r > n || (r && w != n))
        return {};
    std::vector<std::vector<bool>> used(n, std::vector<bool>(n));
    for (auto const &row : prefix) {
        std::vector<bool> seen(n);
        for (int j = 0; j < n; ++j) {
            auto x = row[j];
            if (x < 0 || x >= n || seen[x] || used[j][x])
                return {};
            seen[x] = true;
            used[j][x] = true;
        }
    }
    Matrix out = prefix;
    while (static_cast<int>(out.size()) < n) {
        std::vector<std::pair<int, int>> e;
        for (int j = 0; j < n; ++j)
            for (int x = 0; x < n; ++x)
                if (!used[j][x])
                    e.emplace_back(j, x);
        auto matching = eez::daily::bipartite_matching(n, n, e);
        if (matching.edge_ids.size() != static_cast<std::size_t>(n))
            throw std::logic_error("Latin rectangle extension failed");
        std::vector<std::int32_t> row(n);
        for (int k : matching.edge_ids) {
            auto [j, x] = e[k];
            row[j] = x;
            used[j][x] = true;
        }
        out.push_back(std::move(row));
    }
    return out;
}
} // namespace eez::daily::board
