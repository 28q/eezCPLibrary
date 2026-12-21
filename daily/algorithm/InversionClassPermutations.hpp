#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InversionClassPermutations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionClassPermutations.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class InversionClassPermutations {
public:
    using Rank = std::uint64_t;

private:
    struct Wide { Rank hi = 0, lo = 0; };
    static Wide add(Wide a, Wide b) {
        const auto lo = a.lo+b.lo;
        return {a.hi+b.hi+(lo<a.lo),lo};
    }
    static Wide subtract(Wide a, Wide b) {
        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};
    }
    static Wide cap(Wide a) { return a.hi ? Wide{1,0} : a; }
    std::size_t n_, target_ = 0;
    bool mirror_ = false;
    std::vector<std::vector<Wide>> prefix_;

    static Rank max_inversions(std::size_t n) {
        return n ? Rank(n)*(n-1)/2 : 0;
    }
    // Count t-inversion orders on m+1 values whose first Lehmer digit is in [l,r).
    Wide digits(std::size_t m, std::size_t t, std::size_t l, std::size_t r) const {
        if (l >= r || l > t) return {};
        const auto& pref = prefix_[m];
        const auto low = t >= r ? t-r+1 : 0;
        const auto high = std::min(t-l+1,pref.size()-1);
        return low < high ? subtract(pref[high],pref[low]) : Wide{};
    }
    Wide first_digits(std::size_t m, std::size_t t, std::size_t k) const {
        return mirror_ ? digits(m,t,m+1-k,m+1) : digits(m,t,0,k);
    }
    class Available {
        std::vector<std::size_t> bit_;
        static std::size_t lowbit(std::size_t x) { return x&(0-x); }
    public:
        explicit Available(std::size_t n) : bit_(n+1) {
            for (std::size_t i = 1; i <= n; ++i) bit_[i] = lowbit(i);
        }
        std::size_t less(std::size_t x) const {
            std::size_t v = 0;
            for (; x; x -= lowbit(x)) v += bit_[x];
            return v;
        }
        void erase(std::size_t x) {
            for (auto i = x+1; i < bit_.size();) {
                --bit_[i];
                const auto step = lowbit(i);
                if (step >= bit_.size()-i) break;
                i += step;
            }
        }
        std::size_t kth(std::size_t k) const {
            std::size_t x = 0;
            for (auto d = std::bit_floor(bit_.size()-1); d; d /= 2) {
                if (d >= bit_.size()-x) continue;
                const auto y = x+d;
                if (bit_[y] <= k) { x = y; k -= bit_[y]; }
            }
            return x;
        }
    };

public:
    explicit InversionClassPermutations(std::size_t n, Rank inversions) : n_(n) {
        if (n > std::numeric_limits<std::uint32_t>::max() ||
            n == std::numeric_limits<std::size_t>::max())
            throw std::length_error("inversion-class permutation size");
        const auto total = max_inversions(n);
        if (inversions > total) throw std::invalid_argument("inversion count out of range");
        mirror_ = inversions > total-inversions;
        const auto target = mirror_ ? total-inversions : inversions;
        if (target > std::numeric_limits<std::size_t>::max()-2)
            throw std::length_error("inversion-class degree");
        target_ = static_cast<std::size_t>(target);
        prefix_.reserve(n+1);
        prefix_.push_back({Wide{},Wide{0,1}});
        for (std::size_t m = 1; m <= n; ++m) {
            const auto degree = static_cast<std::size_t>(std::min(Rank(target_),max_inversions(m)));
            std::vector<Wide> prefix(degree+2);
            for (std::size_t t = 0; t <= degree; ++t)
                prefix[t+1] = add(prefix[t],cap(digits(m-1,t,0,m)));
            prefix_.push_back(std::move(prefix));
        }
    }

    std::size_t size() const { return n_; }
    // nullopt means at least 2^64 permutations, not zero.
    std::optional<Rank> count() const {
        const auto& p = prefix_.back();
        const auto n = subtract(p[target_+1],p[target_]);
        if (n.hi) return std::nullopt;
        return n.lo;
    }

    std::optional<std::vector<std::size_t>> kth(Rank k) const {
        if (const auto c = count(); c && k >= *c) return std::nullopt;
        Available available(n_);
        std::vector<std::size_t> a;
        a.reserve(n_);
        auto remaining = target_;
        for (auto len = n_; len; --len) {
            std::size_t lo = 1, hi = len;
            while (lo < hi) {
                const auto mid = std::midpoint(lo,hi);
                const auto f = first_digits(len-1,remaining,mid);
                if (f.hi || f.lo > k) hi = mid;
                else lo = mid+1;
            }
            k -= first_digits(len-1,remaining,lo-1).lo;
            const auto d = mirror_ ? len-lo : lo-1;
            const auto v = available.kth(d);
            available.erase(v);
            a.push_back(mirror_ ? n_-1-v : v);
            remaining -= d;
        }
        return a;
    }

    // Invalid permutations (including wrong inversion class) throw.
    // A valid permutation whose lexicographic rank is at least 2^64 returns nullopt.
    std::optional<Rank> rank(std::span<const std::size_t> p) const {
        if (p.size() != n_) throw std::invalid_argument("permutation length");
        Available available(n_);
        Wide ans;
        auto remaining = target_, len = n_;
        for (auto x : p) {
            if (x >= n_) throw std::invalid_argument("permutation value");
            const auto v = mirror_ ? n_-1-x : x, d = available.less(v);
            if (available.less(v+1) == d) throw std::invalid_argument("repeated permutation value");
            if (d > remaining || remaining-d > max_inversions(len-1))
                throw std::invalid_argument("wrong inversion class");
            ans = cap(add(ans,first_digits(len-1,remaining,mirror_ ? len-1-d : d)));
            available.erase(v);
            remaining -= d;
            --len;
        }
        if (ans.hi) return std::nullopt;
        return ans.lo;
    }
};

}  // namespace eez::daily
