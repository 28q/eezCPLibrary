#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySpreadOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySpreadOrder.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// A window's spread is max(window)-min(window), compared as an unsigned integer.
class SubarraySpreadOrder {
public:
    using Value = std::int64_t;
    using Count = std::uint64_t;
    using Spread = std::uint64_t;
    struct Range {
        std::size_t left, right;
        friend bool operator==(const Range&, const Range&) = default;
    };
    struct Witness {
        Spread spread;
        Range range;
        friend bool operator==(const Witness&, const Witness&) = default;
    };

private:
    static constexpr auto unlimited = std::numeric_limits<std::size_t>::max();
    std::vector<Value> a_;
    Spread maximum_ = 0;

    struct Queues {
        std::vector<std::size_t> low,high;
        explicit Queues(std::size_t n) { low.reserve(n); high.reserve(n); }
    };
    static Spread distance(Value low, Value high) { return Spread(high)-Spread(low); }
    static void check_lengths(std::size_t lo, std::size_t hi) {
        if (!lo || lo > hi) throw std::invalid_argument("subarray spread lengths");
    }
    static Count row_count(std::size_t len, std::size_t lo, std::size_t hi) {
        return len < lo ? 0 : std::min(len,hi)-lo+1;
    }

    template<class Visit>
    void scan(Spread bound, Queues& q, Visit visit) const {
        q.low.clear();
        q.high.clear();
        std::size_t lh = 0, hh = 0, r = 0;
        for (std::size_t l = 0; l < size(); ++l) {
            while (r < size()) {
                const auto x = a_[r];
                if (l < r && distance(std::min(x,a_[q.low[lh]]),
                                      std::max(x,a_[q.high[hh]])) > bound) break;
                while (lh < q.low.size() && a_[q.low.back()] >= x) q.low.pop_back();
                while (hh < q.high.size() && a_[q.high.back()] <= x) q.high.pop_back();
                q.low.push_back(r);
                q.high.push_back(r);
                ++r;
            }
            if (!visit(l,r)) return;
            if (q.low[lh] == l) ++lh;
            if (q.high[hh] == l) ++hh;
        }
    }
    Count count(Spread bound, std::size_t lo, std::size_t hi, Queues& q) const {
        if (bound >= maximum_) return total(lo,hi);
        Count n = 0;
        scan(bound,q,[&](auto l, auto r) { n += row_count(r-l,lo,hi); return true; });
        return n;
    }
    Count total(std::size_t lo, std::size_t hi) const {
        if (lo > size()) return 0;
        hi = std::min(hi,size());
        return Count(hi-lo+1)*(Count(size()-lo+1)+Count(size()-hi+1))/2;
    }

public:
    explicit SubarraySpreadOrder(std::vector<Value> values) : a_(std::move(values)) {
        if (a_.size() > std::numeric_limits<std::uint32_t>::max())
            throw std::length_error("subarray spread size");
        if (!a_.empty()) {
            const auto [lo,hi] = std::minmax_element(a_.begin(),a_.end());
            maximum_ = distance(*lo,*hi);
        }
    }
    std::size_t size() const { return a_.size(); }

    Count count_at_most(Spread bound, std::size_t min_len = 1, std::size_t max_len = unlimited) const {
        check_lengths(min_len,max_len);
        if (min_len > size()) return 0;
        if (bound >= maximum_) return total(min_len,max_len);
        Queues q(size());
        return count(bound,min_len,max_len,q);
    }
    Count count_band(Spread lo, Spread hi, std::size_t min_len = 1,
                     std::size_t max_len = unlimited) const {
        check_lengths(min_len,max_len);
        if (lo > hi || lo > maximum_ || min_len > size()) return 0;
        if (!lo && hi >= maximum_) return total(min_len,max_len);
        Queues q(size());
        return count(hi,min_len,max_len,q) - (lo ? count(lo-1,min_len,max_len,q) : 0);
    }
    std::optional<Range> longest_at_most(Spread bound, std::size_t min_len = 1,
                                         std::size_t max_len = unlimited) const {
        check_lengths(min_len,max_len);
        if (min_len > size()) return std::nullopt;
        if (bound >= maximum_) return Range{0,std::min(size(),max_len)};
        Queues q(size());
        std::optional<Range> best;
        scan(bound,q,[&](auto l,auto r) {
            const auto len = std::min(r-l,max_len);
            if (len >= min_len && (!best || len > best->right-best->left)) best = Range{l,l+len};
            return true;
        });
        return best;
    }
    std::optional<Count> rank_of(std::size_t l, std::size_t r, std::size_t min_len = 1,
                                 std::size_t max_len = unlimited) const {
        check_lengths(min_len,max_len);
        if (l >= r || r > size()) throw std::out_of_range("subarray spread interval");
        if (r-l < min_len || r-l > max_len) return std::nullopt;
        const auto [mn,mx] = std::minmax_element(a_.begin()+l,a_.begin()+r);
        const auto w = distance(*mn,*mx);
        Queues q(size());
        std::vector<Count> previous(l+1);
        Count ans = 0;
        if (w) scan(w-1,q,[&](auto i,auto end) {
            const auto n = row_count(end-i,min_len,max_len);
            if (i <= l) previous[i] = n;
            ans += n;
            return true;
        });
        scan(w,q,[&](auto i,auto end) {
            if (i == l) return false;
            ans += row_count(end-i,min_len,max_len)-previous[i];
            return true;
        });
        return ans + (r-l-min_len)-previous[l];
    }
    std::optional<Witness> kth(Count k, std::size_t min_len = 1,
                               std::size_t max_len = unlimited) const {
        check_lengths(min_len,max_len);
        if (k >= total(min_len,max_len)) return std::nullopt;
        Queues q(size());
        Spread lo = 0, hi = maximum_;
        while (lo < hi) {
            const auto m = std::midpoint(lo,hi);
            if (count(m,min_len,max_len,q) > k) hi = m;
            else lo = m+1;
        }
        std::vector<Count> previous(size());
        if (lo) scan(lo-1,q,[&](auto l,auto r) {
            previous[l] = row_count(r-l,min_len,max_len);
            k -= previous[l];
            return true;
        });
        std::optional<Witness> ans;
        scan(lo,q,[&](auto l,auto r) {
            const auto n = row_count(r-l,min_len,max_len)-previous[l];
            if (k >= n) { k -= n; return true; }
            ans = Witness{lo,{l,l+min_len+std::size_t(previous[l]+k)}};
            return false;
        });
        return ans;
    }
};

}  // namespace eez::daily
