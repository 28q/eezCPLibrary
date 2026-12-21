#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoordinateCompression.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateCompression.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Less = std::less<>>
class CoordinateCompression {
    std::vector<T> keys_;
    Less less_;
public:
    explicit CoordinateCompression(std::vector<T> keys, Less less = {})
        : keys_(std::move(keys)), less_(std::move(less)) {
        std::sort(keys_.begin(), keys_.end(), less_);
        keys_.erase(std::unique(keys_.begin(), keys_.end(), [&](const T& a, const T& b) {
            return !less_(a,b) && !less_(b,a);
        }), keys_.end());
    }
    std::size_t size() const { return keys_.size(); }
    const std::vector<T>& values() const { return keys_; }
    auto lower(const T& x) const -> std::size_t {
        return std::lower_bound(keys_.begin(), keys_.end(), x, less_) - keys_.begin();
    }
    auto upper(const T& x) const -> std::size_t {
        return std::upper_bound(keys_.begin(), keys_.end(), x, less_) - keys_.begin();
    }
    bool contains(const T& x) const {
        auto i = lower(x);
        return i < size() && !less_(x, keys_[i]);
    }
    std::size_t rank(const T& x) const {
        auto i = lower(x);
        if (i == size() || less_(x, keys_[i])) throw std::out_of_range("unregistered coordinate");
        return i;
    }
    template<class Range>
    std::vector<std::size_t> encode(const Range& a) const {
        std::vector<std::size_t> out;
        for (const auto& x : a) out.push_back(rank(x));
        return out;
    }
};

} // namespace eez::daily
