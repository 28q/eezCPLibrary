#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/LehmerPrimeCounter.hpp
// https://28q.github.io/eezCPLibrary/daily/math/LehmerPrimeCounter.hpp.html
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace eez::daily {

class LehmerPrimeCounter {
    using U=std::uint64_t;
    using P=std::uint32_t;
    static constexpr std::size_t phi_width=32768, phi_rows=64;
    static constexpr std::array<U,7> period{1,2,6,30,210,2310,30030};
    U max_;
    std::size_t cache_limit_;
    std::vector<P> primes_,prefix_,small_phi_;
    std::unordered_map<U,U> memo_;

    static U isqrt(U x) {
        U z=static_cast<U>(std::sqrt(static_cast<long double>(x)));
        while (z&&z>x/z) --z;
        while (z+1<=x/(z+1)) ++z;
        return z;
    }
    static U icbrt(U x) {
        U z=static_cast<U>(std::cbrt(static_cast<long double>(x)));
        while (z&&z>x/z/z) --z;
        while (z+1<=x/(z+1)/(z+1)) ++z;
        return z;
    }

    U table_phi(U x,std::size_t a) const { return small_phi_[a*phi_width+x]; }

    U phi(U x,std::size_t a) const {
        if (!a||!x) return x;
        if (x<phi_width&&a<phi_rows) return table_phi(x,a);
        if (a<period.size()) {
            const auto p=period[a];
            return (x/p)*table_phi(p,a)+table_phi(x%p,a);
        }
        if (x<prefix_.size()) {
            const U pi=prefix_[x];
            if (a>=pi) return 1;
            const U p=primes_[a-1];
            if (p>x/p) return pi-a+1;
        }
        return phi(x,a-1)-phi(x/primes_[a-1],a-1);
    }

    U count_impl(U x) {
        if (x<prefix_.size()) return prefix_[x];
        if (const auto it=memo_.find(x);it!=memo_.end()) return it->second;
        const auto a=count_impl(isqrt(isqrt(x))),b=count_impl(isqrt(x)),c=count_impl(icbrt(x));
        const auto v=b-a+1,w=b+a-2;
        const U triangular=v%2?v*(w/2):(v/2)*w;
        U ans=phi(x,a)+triangular;
        for (U i=a;i<b;++i) {
            const U q=x/primes_[i];
            ans-=count_impl(q);
            if (i<c) {
                const U stop=count_impl(isqrt(q));
                for (U j=i;j<stop;++j) ans-=count_impl(q/primes_[j])-j;
            }
        }
        if (memo_.size()<cache_limit_) memo_.emplace(x,ans);
        return ans;
    }

public:
    // All queries use a common upper bound; max_sieve caps initialization memory.
    explicit LehmerPrimeCounter(U max_value,std::size_t max_sieve=4000000,
                                std::size_t max_cache=65536):max_(max_value),cache_limit_(max_cache) {
        const U limit=std::min(max_,std::max<U>(512,isqrt(max_)));
        if (limit>max_sieve || limit>=prefix_.max_size())
            throw std::length_error("prime count sieve budget");
        prefix_.resize(static_cast<std::size_t>(limit)+1);
        std::vector<bool> composite(prefix_.size());
        for (U p=2;p<=limit;++p) {
            if (!composite[p]) {
                primes_.push_back(static_cast<P>(p));
                if (p<=limit/p)
                    for (U x=p*p;x<=limit;x+=p) composite[x]=true;
            }
            prefix_[p]=static_cast<P>(primes_.size());
        }
        if (max_==limit) return;
        small_phi_.resize(phi_width*phi_rows);
        for (std::size_t x=0;x<phi_width;++x) small_phi_[x]=static_cast<P>(x);
        for (std::size_t a=1;a<phi_rows;++a)
            for (std::size_t x=0;x<phi_width;++x)
                small_phi_[a*phi_width+x]=static_cast<P>(table_phi(x,a-1)-table_phi(x/primes_[a-1],a-1));
    }

    U count(U x) {
        if (x>max_) throw std::out_of_range("prime count outside universe");
        return count_impl(x);
    }

    U count_range(U first,U last) {
        if (last<first) return 0;
        return count(last)-(first?count(first-1):0);
    }
};

} // namespace eez::daily
