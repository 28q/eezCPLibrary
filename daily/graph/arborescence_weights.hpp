#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/arborescence_weights.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/arborescence_weights.hpp.html
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>
#include "../math/maximal_minors.hpp"

namespace eez::daily {
// Sum of products of edge weights over spanning trees directed toward each root.
template<class F>
std::vector<F> arborescence_weights(int n, const std::vector<std::tuple<int, int, F>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    // Transposed out-Laplacian without its last row.
    std::vector<std::vector<F>> a(n ? n - 1 : 0, std::vector<F>(n, F(0)));
    for (const auto& [u, v, w] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n) throw std::invalid_argument("invalid endpoint");
        if (u == v) continue;
        if (u < n - 1) a[u][u] += w;
        if (v < n - 1) a[v][u] -= w;
    }
    if (!n) return {};
    return signed_maximal_minors(std::move(a));
}
} // namespace eez::daily
