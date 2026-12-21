#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestCommonSupersequenceIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSupersequenceIndex.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Compare = std::less<>>
class ShortestCommonSupersequenceIndex {
public:
    struct Count {
        std::uint64_t value;
        bool saturated; // true only when the exact count is greater than UINT64_MAX
    };

    ShortestCommonSupersequenceIndex(std::vector<T> a, std::vector<T> b, Compare cmp = {})
        : a_(std::move(a)), b_(std::move(b)), cmp_(std::move(cmp)), width_(b_.size() + 1) {
        if (a_.size() + 1 > table_.max_size() / width_)
            throw std::length_error("shortest common supersequence table too large");
        table_.resize((a_.size() + 1) * width_);
        for (std::size_t i = a_.size() + 1; i-- > 0;) {
            for (std::size_t j = b_.size() + 1; j-- > 0;) {
                auto& here = state(i, j);
                if (i == a_.size() || j == b_.size())
                    here = {a_.size() - i + b_.size() - j, {1, false}};
                else if (equivalent(i, j)) {
                    here = state(i + 1, j + 1);
                    ++here.length;
                } else {
                    const auto& x = state(i + 1, j);
                    const auto& y = state(i, j + 1);
                    here = x.length <= y.length ? x : y;
                    if (x.length == y.length) here.count = add(x.count, y.count);
                    ++here.length;
                }
            }
        }
    }

    std::size_t length(std::size_t i = 0, std::size_t j = 0) const {
        validate(i, j);
        return state(i, j).length;
    }

    Count count(std::size_t i = 0, std::size_t j = 0) const {
        validate(i, j);
        return state(i, j).count;
    }

    std::optional<std::vector<T>> kth(std::uint64_t k, std::size_t i = 0, std::size_t j = 0) const {
        validate(i, j);
        const auto root = state(i, j);
        if (!root.count.saturated && k >= root.count.value) return std::nullopt;
        std::vector<T> out;
        out.reserve(root.length);
        while (i < a_.size() && j < b_.size()) {
            if (equivalent(i, j)) {
                out.push_back(a_[i++]);
                ++j;
                continue;
            }
            const auto& x = state(i + 1, j);
            const auto& y = state(i, j + 1);
            bool use_a = x.length < y.length;
            if (x.length == y.length) {
                const bool a_first = cmp_(a_[i], b_[j]);
                const auto first = a_first ? x.count : y.count;
                const bool take_first = first.saturated || k < first.value;
                if (!take_first) k -= first.value;
                use_a = take_first == a_first;
            }
            if (use_a) out.push_back(a_[i++]);
            else out.push_back(b_[j++]);
        }
        while (i < a_.size()) out.push_back(a_[i++]);
        while (j < b_.size()) out.push_back(b_[j++]);
        return out;
    }

private:
    struct State {
        std::size_t length;
        Count count;
    };

    std::vector<T> a_, b_;
    Compare cmp_;
    std::size_t width_;
    std::vector<State> table_;

    State& state(std::size_t i, std::size_t j) { return table_[i * width_ + j]; }
    const State& state(std::size_t i, std::size_t j) const { return table_[i * width_ + j]; }
    bool equivalent(std::size_t i, std::size_t j) const {
        return !cmp_(a_[i], b_[j]) && !cmp_(b_[j], a_[i]);
    }
    void validate(std::size_t i, std::size_t j) const {
        if (i > a_.size() || j > b_.size())
            throw std::out_of_range("shortest common supersequence suffix");
    }
    static Count add(Count a, Count b) {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        if (a.saturated || b.saturated || a.value > max - b.value)
            return {max, true};
        return {a.value + b.value, false};
    }
};

} // namespace eez::daily
