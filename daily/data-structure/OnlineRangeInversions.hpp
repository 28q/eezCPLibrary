#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeInversions.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeInversions.hpp.html
#include "RegisteredFenwick2D.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class OnlineRangeInversions {
public:
    using Key = long long;
    using Count = std::uint64_t;
    using Assignment = std::pair<std::size_t,Key>;

private:
    using Pos = RegisteredFenwick2D<long long>;
    std::vector<Key> a_;
    std::size_t width_, blocks_, stride_;
    Pos positions_;
    std::vector<std::vector<Key>> sorted_;
    // Differences are modulo 2^64. The final nonnegative inversion count fits.
    std::vector<Count> baseline_, rows_, columns_;

    static std::size_t choose_width(std::size_t n, std::size_t b) {
        if (n > std::numeric_limits<std::int32_t>::max() || n == std::numeric_limits<std::size_t>::max())
            throw std::length_error("inversion array size");
        if (b) return std::min(b,std::max(std::size_t{1},n));
        return n < 2 ? 1 : std::size_t(1) << ((std::bit_width(n-1)+1)/2);
    }
    static std::size_t table_size(std::size_t n, std::size_t stride) {
        if (n > std::vector<Count>().max_size()/stride)
            throw std::length_error("inversion block table");
        return n*stride;
    }
    static std::vector<Pos::Point> support(const std::vector<Key>& a,
                                          std::span<const Assignment> allowed) {
        std::vector<Pos::Point> nodes;
        for (std::size_t i = 0; i < a.size(); ++i) nodes.emplace_back(Key(i),a[i]);
        for (auto [i,x] : allowed) {
            if (i >= a.size()) throw std::out_of_range("inversion registered position");
            nodes.emplace_back(Key(i),x);
        }
        return nodes;
    }
    std::size_t end(std::size_t b) const {
        const auto begin = b*width_;
        return begin + std::min(width_,size()-begin);
    }
    static std::size_t lowbit(std::size_t i) { return i&(0-i); }
    void delta(std::vector<Count>& t, std::size_t row, std::size_t at, Count v) {
        for (auto j = at+1; j <= blocks_; j += lowbit(j)) t[row*stride_+j] += v;
    }
    Count offset(const std::vector<Count>& t, std::size_t row, std::size_t at) const {
        Count v = 0;
        for (auto j = at+1; j; j -= lowbit(j)) v += t[row*stride_+j];
        return v;
    }
    Count rank_less(std::size_t l, std::size_t r, Key x) const {
        return Count(positions_.prefix(Key(r),x)-positions_.prefix(Key(l),x));
    }
    Count rank_leq(std::size_t l, std::size_t r, Key x) const {
        return x == std::numeric_limits<Key>::max() ? r-l : rank_less(l,r,x+1);
    }
    static Count less(const std::vector<Key>& a, Key x) {
        return Count(std::lower_bound(a.begin(),a.end(),x)-a.begin());
    }
    static Count greater(const std::vector<Key>& a, Key x) {
        return Count(a.end()-std::upper_bound(a.begin(),a.end(),x));
    }
    static Count cross(const std::vector<Key>& a, const std::vector<Key>& b) {
        Count v = 0;
        auto p = b.begin();
        for (const auto x : a) {
            while (p != b.end() && *p < x) ++p;
            v += Count(p-b.begin());
        }
        return v;
    }

public:
    explicit OnlineRangeInversions(std::vector<Key> a, std::span<const Assignment> allowed = {},
                                  std::size_t block_width = 0)
        : a_(std::move(a)), width_(choose_width(a_.size(),block_width)),
          blocks_(a_.size()/width_ + (a_.size()%width_ != 0)), stride_(blocks_+1),
          positions_(support(a_,allowed)), sorted_(blocks_),
          baseline_(table_size(blocks_,stride_)), rows_(baseline_.size()), columns_(baseline_.size()) {
        for (std::size_t b = 0; b < blocks_; ++b) {
            auto& v = sorted_[b];
            v.assign(a_.begin()+b*width_,a_.begin()+end(b));
            std::sort(v.begin(),v.end());
        }
        for (auto l = blocks_; l != 0;) {
            --l;
            Count partial = 0;
            for (std::size_t i = l*width_; i < end(l); ++i)
                for (std::size_t j = i+1; j < end(l); ++j) partial += a_[i] > a_[j];
            baseline_[l*stride_+l] = partial;
            for (auto r = l+1; r < blocks_; ++r) {
                partial += cross(sorted_[l],sorted_[r]);
                baseline_[l*stride_+r] = baseline_[(l+1)*stride_+r]+partial;
            }
        }
        for (std::size_t i = 0; i < size(); ++i) (void)positions_.add(Key(i),a_[i],1);
    }

    std::size_t size() const { return a_.size(); }
    Key get(std::size_t i) const { return a_.at(i); }

    bool set(std::size_t i, Key x) {
        const auto old = a_.at(i);
        if (old == x) return true;
        if (!positions_.add(Key(i),x,1)) return false;
        (void)positions_.add(Key(i),old,-1);
        const auto b = i/width_;
        Count prefix = 0;
        for (std::size_t j = b*width_; j < i; ++j) prefix += Count(a_[j]>x)-Count(a_[j]>old);
        for (auto j = i+1; j < end(b); ++j) prefix += Count(x>a_[j])-Count(old>a_[j]);
        delta(rows_,b,b,prefix);
        for (auto l = b; l != 0;) {
            --l;
            prefix += greater(sorted_[l],x)-greater(sorted_[l],old);
            delta(rows_,l,b,prefix);
        }
        Count suffix = 0;
        for (auto r = b+1; r < blocks_; ++r) {
            suffix += less(sorted_[r],x)-less(sorted_[r],old);
            delta(columns_,r,0,suffix);
            delta(columns_,r,b+1,Count{0}-suffix);
        }
        auto& v = sorted_[b];
        v.erase(std::lower_bound(v.begin(),v.end(),old));
        v.insert(std::lower_bound(v.begin(),v.end(),x),x);
        a_[i] = x;
        return true;
    }

    Count count(std::size_t l, std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("inversion query range");
        if (r-l < 2) return 0;
        const auto a = l/width_ + (l%width_ != 0);
        const auto b = r == size() ? blocks_ : r/width_;
        Count v = 0;
        if (a >= b) {
            for (auto i = l; i < r; ++i) v += rank_less(i+1,r,a_[i]);
        } else {
            const auto mid_l = a*width_, mid_r = end(b-1);
            v = baseline_[a*stride_+b-1]+offset(rows_,a,b-1)+offset(columns_,b-1,a);
            for (auto i = l; i < mid_l; ++i) v += rank_less(i+1,r,a_[i]);
            for (auto i = mid_r; i < r; ++i) v += (i-mid_l)-rank_leq(mid_l,i,a_[i]);
        }
        return v;
    }
};

}  // namespace eez::daily
