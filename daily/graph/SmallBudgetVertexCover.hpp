#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallBudgetVertexCover.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/SmallBudgetVertexCover.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Return a minimum-cardinality cover if it fits the supplied budget.
inline std::optional<std::vector<int>> minimum_vertex_cover_with_budget(
    int n, std::span<const std::pair<int,int>> input, int budget) {
    if (n < 0 || budget < 0) throw std::invalid_argument("negative vertex cover size or budget");
    budget = std::min(n,budget);
    if (budget > 64) throw std::length_error("vertex cover budget above 64");
    std::vector<std::vector<int>> rows(n);
    std::vector<int> forced;
    std::vector<bool> picked(n);
    for (auto [u,v] : input) {
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("vertex cover endpoint");
        if (u == v) {
            if (!picked[u]) { picked[u] = true; forced.push_back(u); }
        } else {
            if (u > v) std::swap(u,v);
            rows[u].push_back(v);
        }
    }
    if (static_cast<int>(forced.size()) > budget) return std::nullopt;
    std::vector<std::pair<int,int>> edges;
    std::vector<int> seen(n,-1);
    for (int u = 0; u < n; ++u) if (!picked[u]) {
        for (int v : rows[u]) if (!picked[v] && seen[v] != u) {
            seen[v] = u; edges.emplace_back(u,v);
        }
    }

    std::vector<int> degree(n);
    std::vector<bool> matched(n);
    std::vector<int> chosen = forced;
    auto search = [&](auto&& self,int left) -> bool {
        std::fill(degree.begin(),degree.end(),0);
        std::fill(matched.begin(),matched.end(),false);
        int lower = 0;
        for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {
            ++degree[u]; ++degree[v];
            if (!matched[u] && !matched[v]) {
                matched[u] = matched[v] = true;
                if (++lower > left) return false;
            }
        }
        if (!lower) return true;
        const int pivot = static_cast<int>(std::max_element(degree.begin(),degree.end())-degree.begin());
        const int d = degree[pivot];
        auto take_one = [&](int u) {
            picked[u] = true; chosen.push_back(u);
            if (self(self,left-1)) return true;
            chosen.pop_back(); picked[u] = false;
            return false;
        };
        if (d > left) return take_one(pivot);
        for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {
            if (degree[u] == 1) return take_one(v);
            if (degree[v] == 1) return take_one(u);
        }
        // Collect before the recursive branches overwrite the shared scratch degree array.
        std::vector<int> neighbors;
        for (auto [u,v] : edges) if (!picked[u] && !picked[v]) {
            if (u == pivot) neighbors.push_back(v);
            if (v == pivot) neighbors.push_back(u);
        }
        if (take_one(pivot)) return true;
        for (int v : neighbors) { picked[v] = true; chosen.push_back(v); }
        if (self(self,left-d)) return true;
        for (int v : neighbors) picked[v] = false;
        chosen.resize(chosen.size()-neighbors.size());
        return false;
    };

    const auto reset = [&] {
        for (std::size_t i = forced.size(); i < chosen.size(); ++i) picked[chosen[i]] = false;
        chosen.resize(forced.size());
    };
    int lo = static_cast<int>(forced.size()), hi = budget;
    if (!search(search,hi-lo)) return std::nullopt;
    auto answer = chosen;
    const int fixed = lo;
    hi = static_cast<int>(answer.size());
    while (lo < hi) {
        const int mid = lo+(hi-lo)/2;
        reset();
        if (search(search,mid-fixed)) {
            answer = chosen;
            hi = static_cast<int>(answer.size());
        } else {
            lo = mid+1;
        }
    }
    std::sort(answer.begin(),answer.end());
    return answer;
}

} // namespace eez::daily
