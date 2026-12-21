#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RadixHeap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RadixHeap.hpp.html
#include <array>
#include <bit>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::unsigned_integral Key, class Value>
requires (!std::is_same_v<Key, bool> && std::is_same_v<Key, std::remove_cv_t<Key>>)
class RadixHeap {
    using Entry = std::pair<Key, Value>;
    static constexpr auto bits = std::numeric_limits<Key>::digits;
    std::array<std::vector<Entry>, bits + 1> buckets_;
    Key last_;
    std::size_t size_ = 0;

    std::size_t bucket(Key k) const {
        using Bits = std::make_unsigned_t<Key>;
        return std::bit_width(static_cast<Bits>(k ^ last_));
    }

    void refill() {
        if (!buckets_[0].empty()) return;
        std::size_t i = 1;
        while (buckets_[i].empty()) ++i;
        std::vector<Entry> src;
        src.swap(buckets_[i]);
        last_ = src.front().first;
        for (const auto& entry : src) if (entry.first < last_) last_ = entry.first;
        for (auto& entry : src) buckets_[bucket(entry.first)].push_back(std::move(entry));
    }

public:
    explicit RadixHeap(Key lower = 0) : last_(lower) {}
    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    Key lower_bound() const { return last_; }

    void push(Key k, Value value) {
        assert(k >= last_);
        buckets_[bucket(k)].emplace_back(k, std::move(value));
        ++size_;
    }

    Entry pop() {
        assert(!empty());
        refill();
        auto& b = buckets_[0];
        auto entry = std::move(b.back());
        b.pop_back();
        --size_;
        return entry;
    }
};

} // namespace eez::daily
