#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/RollbackSubsetSum.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/RollbackSubsetSum.hpp.html
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class RollbackSubsetSum {
    using U = std::uint64_t;
    std::size_t limit_;
    std::vector<U> words_;
    std::vector<std::pair<std::size_t,U>> changed_;
    std::vector<std::size_t> starts_;
public:
    explicit RollbackSubsetSum(std::size_t limit) : limit_(limit), words_(limit/64 + 1) {
        words_[0] = 1;
    }
    bool contains(std::size_t value) const noexcept {
        return value <= limit_ && ((words_[value/64] >> (value%64)) & U{1});
    }
    std::size_t snapshot() const noexcept { return starts_.size(); }
    void push(std::size_t value) {
        starts_.push_back(changed_.size());
        if (!value || value > limit_) return;
        const auto offset = value/64, shift = value%64;
        const auto last_bit = limit_%64;
        for (std::size_t i = words_.size(); i-- > offset;) {
            auto x = words_[i - offset] << shift;
            if (shift && i > offset) x |= words_[i - offset - 1] >> (64 - shift);
            if (i + 1 == words_.size() && last_bit != 63)
                x &= (U{1} << (last_bit + 1)) - 1;
            const auto next = words_[i] | x;
            if (next != words_[i]) {
                changed_.emplace_back(i, words_[i]);
                words_[i] = next;
            }
        }
    }
    void rollback(std::size_t checkpoint) {
        if (checkpoint > snapshot()) throw std::out_of_range("subset sum rollback");
        while (starts_.size() > checkpoint) {
            while (changed_.size() > starts_.back()) {
                const auto [i, value] = changed_.back();
                words_[i] = value;
                changed_.pop_back();
            }
            starts_.pop_back();
        }
    }
};

} // namespace eez::daily
