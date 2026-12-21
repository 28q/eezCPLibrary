#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/additive_semigroup.hpp
// https://28q.github.io/eezCPLibrary/daily/math/additive_semigroup.hpp.html
#include <algorithm>
#include <concepts>
#include <cstdint>
#include <limits>
#include <numeric>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Distinct sums of arbitrarily many copies of nonnegative generators, including 0.
class AdditiveSemigroup {
    using I = std::int64_t;
    using U = std::uint64_t;
    static constexpr U limit = std::numeric_limits<I>::max();
    static constexpr U inf = std::numeric_limits<U>::max();
    U gcd_ = 0, mod_ = 0;
    std::vector<U> dist_;

public:
    // Space O(m), where m = min positive generator / gcd of generators.
    // Choose only when m is small enough to allocate arrays of length m.
    template<std::signed_integral T = long long> requires (sizeof(T) <= sizeof(I))
    explicit AdditiveSemigroup(const std::vector<T>& generators) {
        U smallest = inf;
        for (I x : generators) {
            if (x < 0) throw std::invalid_argument("negative generator");
            if (!x) continue;
            gcd_ = std::gcd(gcd_, U(x));
            smallest = std::min(smallest, U(x));
        }
        if (!gcd_) return;
        mod_ = smallest / gcd_;
        if (mod_ > dist_.max_size()) throw std::length_error("modulus too large");
        const U cap = limit / gcd_;
        std::vector<U> step(mod_, inf);
        for (I value : generators) if (value) {
            const U x = U(value) / gcd_;
            const U r = x % mod_;
            if (r) step[r] = std::min(step[r], x);
        }
        step.erase(std::remove(step.begin(), step.end(), inf), step.end());

        dist_.assign(mod_, inf);
        dist_[0] = 0;
        std::set<std::pair<U, U>> queue{{0, 0}};
        while (!queue.empty()) {
            const U d = queue.begin()->first;
            queue.erase(queue.begin());
            for (U w : step) {
                if (w > cap - d) continue;
                const U next = d + w, to = next % mod_;
                if (next >= dist_[to]) continue;
                if (dist_[to] != inf) queue.erase({dist_[to], to});
                dist_[to] = next;
                queue.emplace(next, to);
            }
        }
    }

    bool contains(I x) const {
        if (x < 0) return false;
        if (!gcd_) return x == 0;
        if (U(x) % gcd_) return false;
        const U y = U(x) / gcd_;
        return dist_[y % mod_] <= y;
    }

    U count_leq(I x) const {
        if (x < 0) return 0;
        if (!gcd_) return 1;
        const U y = U(x) / gcd_;
        U count = 0;
        for (U d : dist_) if (d <= y) count += (y - d) / mod_ + 1;
        return count;
    }

    U count_range(I lo, I hi) const { // inclusive
        if (lo > hi) return 0;
        return count_leq(hi) - (lo > 0 ? count_leq(lo - 1) : 0);
    }
};
} // namespace eez::daily
