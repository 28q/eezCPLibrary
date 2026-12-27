#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedFrequencyReplacement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedFrequencyReplacement.hpp.html
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RepeatedFrequencyReplacement {
    std::vector<std::vector<std::int64_t>> rows_;

  public:
    explicit RepeatedFrequencyReplacement(std::span<const std::int64_t> v) {
        if (v.size() > 1000000)
            throw std::length_error("frequency history size");
        rows_.emplace_back(v.begin(), v.end());
        std::map<std::int64_t, int> counts;
        for (auto x : v)
            ++counts[x];
        std::vector<std::int64_t> next;
        for (auto x : v)
            next.push_back(counts.at(x));
        while (next != rows_.back()) {
            rows_.push_back(next);
            std::vector<int> f(v.size() + 1);
            for (auto x : next)
                ++f[static_cast<std::size_t>(x)];
            for (auto &x : next)
                x = f[static_cast<std::size_t>(x)];
        }
    }
    std::int64_t at(std::size_t i, std::uint64_t t) const {
        return rows_[t < rows_.size() ? static_cast<std::size_t>(t) : rows_.size() - 1].at(i);
    }
};
} // namespace eez::daily
