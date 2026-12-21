#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeRecordIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeRecordIndex.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <functional>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// With std::less, a record exceeds the running maximum (or equals it in weak mode).
template<class T, class Less = std::less<>>
class OnlineRangeRecordIndex {
public:
    enum class Direction { forward, backward };
    enum class Ties { strict, weak };
    struct Profile {
        std::size_t count = 0;
        std::optional<std::size_t> last;
        friend bool operator==(const Profile&, const Profile&) = default;
    };

private:
    using List = std::vector<std::size_t>;
    std::vector<T> values_;
    [[no_unique_address]] Less less_;
    std::size_t width_;
    std::vector<std::array<List,4>> records_;

    static std::size_t default_width(std::size_t n) {
        return n < 2 ? 1 : std::size_t(1) << ((std::bit_width(n-1)+1)/2);
    }
    bool qualifies(std::size_t i, std::size_t best, bool weak) const {
        return best == size() || (weak ? !less_(values_[i], values_[best])
                                     : less_(values_[best], values_[i]));
    }
    void rebuild(std::size_t b) {
        const auto l = b*width_, len = std::min(width_,size()-l);
        for (int d = 0; d < 2; ++d) {
            auto& strict = records_[b][2*d];
            auto& weak = records_[b][2*d+1];
            strict.clear();
            weak.clear();
            auto best = size();
            for (std::size_t t = 0; t < len; ++t) {
                const auto i = l + (d != 0 ? len-1-t : t);
                if (qualifies(i,best,false)) strict.push_back(i);
                if (qualifies(i,best,true)) { weak.push_back(i); best = i; }
            }
        }
    }

    // If kth is engaged, stop once it is found and use result.last to return it.
    Profile run(std::size_t l, std::size_t r, Direction dir, Ties ties,
                std::optional<std::size_t> kth) const {
        if (l > r || r > size()) throw std::out_of_range("record index range");
        const bool reverse = dir == Direction::backward, weak = ties == Ties::weak;
        auto best = size();
        std::size_t count = 0;
        while (l < r) {
            const auto i = reverse ? r-1 : l, b = i/width_, begin = b*width_;
            const auto end = begin + std::min(width_,size()-begin);
            const bool whole = reverse ? r == end && l <= begin : l == begin && end <= r;
            if (whole) {
                const auto& a = records_[b][2*reverse+weak];
                const auto it = std::partition_point(a.begin(),a.end(),
                    [&](std::size_t j) { return !qualifies(j,best,weak); });
                const auto add = std::size_t(a.end()-it);
                if (kth && *kth-count < add) return {0,it[*kth-count]};
                if (add != 0) best = a.back();
                count += add;
                if (reverse) r = begin;
                else l = end;
            } else {
                if (qualifies(i,best,weak)) {
                    if (kth && *kth == count) return {0,i};
                    best = i;
                    ++count;
                }
                if (reverse) --r;
                else ++l;
            }
        }
        if (kth || best == size()) return {count,std::nullopt};
        return {count,best};
    }

public:
    explicit OnlineRangeRecordIndex(std::vector<T> values, Less less = {},
                                    std::size_t block_width = 0)
        : values_(std::move(values)), less_(std::move(less)),
          width_(block_width ? block_width : default_width(values_.size())),
          records_(values_.size()/width_ + (values_.size()%width_ != 0)) {
        for (std::size_t b = 0; b < records_.size(); ++b) rebuild(b);
    }
    std::size_t size() const { return values_.size(); }
    decltype(auto) get(std::size_t i) const { return values_.at(i); }

    void set(std::size_t i, T value) {
        values_.at(i) = std::move(value);
        rebuild(i/width_);
    }
    Profile profile(std::size_t l, std::size_t r, Direction d = Direction::forward,
                    Ties t = Ties::strict) const {
        return run(l,r,d,t,std::nullopt);
    }
    std::optional<std::size_t> kth(std::size_t l, std::size_t r, std::size_t k,
                                  Direction d = Direction::forward, Ties t = Ties::strict) const {
        return run(l,r,d,t,k).last;
    }
};

}  // namespace eez::daily
