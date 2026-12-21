#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeLongPathPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeLongPathPacking.hpp.html

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class TreeLongPathPacking {
public:
    using Length = std::uint64_t;
    struct Edge { int u, v; Length length; };
    struct Path { int u, v; Length length; };
    struct Optimum { Length minimum_length; std::vector<Path> paths; };

    TreeLongPathPacking(int n, std::span<const Edge> edges) {
        if (n < 0) throw std::invalid_argument("TreeLongPathPacking: negative vertex count");
        std::vector<std::vector<std::pair<int, std::size_t>>> adj(n);
        for (std::size_t i = 0; i < edges.size(); ++i) {
            const auto [u, v, w] = edges[i];
            if (u < 0 || u >= n || v < 0 || v >= n)
                throw std::invalid_argument("TreeLongPathPacking: invalid vertex");
            if (w > std::numeric_limits<Length>::max() - total_)
                throw std::overflow_error("TreeLongPathPacking: total length overflow");
            total_ += w;
            adj[u].emplace_back(v, i);
            adj[v].emplace_back(u, i);
        }
        parent_.assign(n, -2);
        weight_.resize(n);
        std::vector<std::size_t> incoming(n, edges.size());
        for (int r = 0; r < n; ++r) if (parent_[r] == -2) {
            parent_[r] = -1;
            const auto start = order_.size();
            order_.push_back(r);
            for (auto j = start; j < order_.size(); ++j) {
                const int v = order_[j];
                for (const auto& [u, i] : adj[v]) {
                    if (i == incoming[v]) continue;
                    if (parent_[u] != -2)
                        throw std::invalid_argument("TreeLongPathPacking: input is not a forest");
                    parent_[u] = v;
                    incoming[u] = i;
                    weight_[u] = edges[i].length;
                    order_.push_back(u);
                }
            }
        }
        edge_count_ = static_cast<int>(edges.size());
    }

    int count(Length minimum_length) const { return solve(minimum_length, nullptr); }

    std::vector<Path> pack(Length minimum_length) const {
        std::vector<Path> paths;
        solve(minimum_length, &paths);
        return paths;
    }

    // Require a positive number of nonempty paths.
    std::optional<Optimum> maximize_minimum(int k) const {
        if (k <= 0) throw std::invalid_argument("TreeLongPathPacking: nonpositive path count");
        if (k > edge_count_) return std::nullopt;
        Length low = 0, high = total_ / static_cast<Length>(k);
        while (low < high) {
            const auto width = high - low;
            const auto mid = low + width / 2 + width % 2;
            if (count(mid) >= k) low = mid;
            else high = mid - 1;
        }
        auto paths = pack(low);
        paths.resize(static_cast<std::size_t>(k));
        return Optimum{low, std::move(paths)};
    }

private:
    struct Stub { Length length; int end; };
    Length total_ = 0;
    int edge_count_ = 0;
    std::vector<int> parent_, order_;
    std::vector<Length> weight_;

    int solve(Length threshold, std::vector<Path>* paths) const {
        const auto n = parent_.size();
        std::vector<std::vector<Stub>> waiting(n);
        int count = 0;
        const auto emit = [&](int u, int v, Length w) {
            ++count;
            if (paths) paths->push_back({u, v, w});
        };
        for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
            const int v = *it, p = parent_[v];
            auto& stubs = waiting[v];
            std::sort(stubs.begin(), stubs.end(), [](Stub a, Stub b) { return a.length < b.length; });
            const int size = static_cast<int>(stubs.size());
            const auto pair = [&](int skip, bool record) {
                int l = 0, r = size - 1, pairs = 0;
                while (l < r) {
                    if (l == skip) { ++l; continue; }
                    if (r == skip) { --r; continue; }
                    if (stubs[l].length + stubs[r].length < threshold) ++l;
                    else {
                        if (record) emit(stubs[l].end, stubs[r].end, stubs[l].length + stubs[r].length);
                        ++l; --r; ++pairs;
                    }
                }
                return pairs;
            };
            int skip = -1;
            if (p >= 0 && size > 0) {
                const int pairs = pair(-1, false);
                // If index i can be spared, so can every smaller index:
                // replace the smaller used length by the larger freed length.
                int lo = -1, hi = size;
                while (hi - lo > 1) {
                    const int mid = lo + (hi - lo) / 2;
                    if (pair(mid, false) == pairs) lo = mid;
                    else hi = mid;
                }
                skip = lo;
            }
            pair(skip, true);
            if (p >= 0) {
                Stub residual = skip < 0 ? Stub{0, v} : stubs[skip];
                residual.length += weight_[v];
                if (residual.length >= threshold) emit(residual.end, p, residual.length);
                else waiting[p].push_back(residual);
            }
        }
        return count;
    }
};

} // namespace eez::daily
