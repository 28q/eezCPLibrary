#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/UnionFind.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

struct UnionFind {
    explicit UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}

    std::int32_t leader(std::int32_t x) noexcept {
        while (parent_[x] >= 0) {
            const auto p = parent_[x];
            if (parent_[p] >= 0) parent_[x] = parent_[p];
            x = p;
        }
        return x;
    }
    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x) == leader(y); }
    bool merge(std::int32_t x, std::int32_t y) noexcept {
        x = leader(x); y = leader(y);
        if (x == y) return false;
        if (parent_[x] > parent_[y]) std::swap(x, y);
        parent_[x] += parent_[y];
        parent_[y] = x;
        --components_;
        return true;
    }
    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)]; }
    std::uint32_t component_count() const noexcept { return components_; }

    std::vector<std::vector<std::int32_t>> groups() {
        std::vector<std::vector<std::int32_t>> result;
        result.reserve(components_);
        std::vector<std::int32_t> id(parent_.size(), -1);
        for (std::int32_t v = 0; std::size_t(v) < parent_.size(); ++v) {
            const auto r = leader(v);
            if (id[r] < 0) {
                id[r] = static_cast<std::int32_t>(result.size());
                result.emplace_back().reserve(-parent_[r]);
            }
            result[id[r]].push_back(v);
        }
        return result;
    }

private:
    static std::size_t checked(std::uint32_t n) {
        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))
            throw std::length_error("UnionFind size");
        return n;
    }
    std::vector<std::int32_t> parent_;
    std::uint32_t components_;
};

namespace eez::daily { using ::UnionFind; }
