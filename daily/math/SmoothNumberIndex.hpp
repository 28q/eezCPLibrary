#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SmoothNumberIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SmoothNumberIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class SmoothNumberIndex {
    using U=std::uint64_t;
    U limit_;
    std::vector<U> left_,right_;

    static void append_prime(std::vector<U>& products,U prime,U limit,std::size_t max_products) {
        const auto n=products.size();
        for (std::size_t i=0;i<n;++i)
            for (U x=products[i];x<=limit/prime;) {
                x*=prime;
                if (products.size()==max_products) throw std::length_error("smooth product budget");
                products.push_back(x);
            }
    }

public:
    // All supplied generators must be prime; testing primality is the caller's responsibility.
    SmoothNumberIndex(std::vector<U> primes,U limit,std::size_t max_products=1000000):limit_(limit) {
        std::sort(primes.begin(),primes.end());
        primes.erase(std::unique(primes.begin(),primes.end()),primes.end());
        if (!primes.empty()&&primes.front()<2) throw std::invalid_argument("invalid prime factor");
        if (!limit_) return;
        if (!max_products) throw std::length_error("smooth product budget");
        left_.push_back(1);
        right_.push_back(1);
        for (std::size_t i=0;i<primes.size()&&primes[i]<=limit;++i)
            append_prime(i%2?right_:left_,primes[i],limit,max_products);
        std::sort(left_.begin(),left_.end());
        std::sort(right_.begin(),right_.end());
    }

    // Count admissible positive integers <= x within the constructed universe.
    U count_leq(U x) const noexcept {
        x=std::min(x,limit_);
        auto j=right_.size();
        U count=0;
        for (const auto a:left_) {
            const auto cut=x/a;
            while (j&&right_[j-1]>cut) --j;
            if (!j) break;
            count+=j;
        }
        return count;
    }

    U count_range(U first,U last) const noexcept {
        if (last<first) return 0;
        return count_leq(last)-(first?count_leq(first-1):0);
    }

    // Zero-based order statistic. Empty when rank >= total.
    std::optional<U> kth(U rank) const noexcept {
        if (rank>=count_leq(limit_)) return std::nullopt;
        U l=1,r=limit_;
        while (l<r) {
            const auto m=l+(r-l)/2;
            if (count_leq(m)>rank) r=m;
            else l=m+1;
        }
        return l;
    }
};

} // namespace eez::daily
