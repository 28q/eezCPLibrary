#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CartesianTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/CartesianTree.hpp.html
#include <cstddef>
#include <functional>
#include <vector>

namespace eez::daily {

struct CartesianTree {
    // The index n represents an absent node, including root for an empty input.
    std::size_t root;
    std::vector<std::size_t> parent, left, right;
};

template<class Seq, class Less = std::less<>>
CartesianTree cartesian_tree(const Seq& a, Less less = {}) {
    const std::size_t n = a.size();
    CartesianTree out{n, std::vector<std::size_t>(n, n),
                         std::vector<std::size_t>(n, n), std::vector<std::size_t>(n, n)};
    std::vector<std::size_t> spine;
    for (std::size_t i = 0; i < n; ++i) {
        auto last = n;
        while (!spine.empty() && less(a[i], a[spine.back()])) {
            last = spine.back();
            spine.pop_back();
        }
        if (!spine.empty()) {
            out.parent[i] = spine.back();
            out.right[spine.back()] = i;
        } else out.root = i;
        if (last != n) {
            out.left[i] = last;
            out.parent[last] = i;
        }
        spine.push_back(i);
    }
    return out;
}

} // namespace eez::daily
