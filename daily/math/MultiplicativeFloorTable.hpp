#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultiplicativeFloorTable.hpp
// https://28q.github.io/eezCPLibrary/daily/math/MultiplicativeFloorTable.hpp.html
// Summatory multiplicative functions on every floor quotient of a fixed N.

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class MultiplicativeFloorTable {
    using U = std::uint64_t;
    using Size = std::size_t;
    U n_, root_, high_;
    T zero_;
    std::vector<T> sum_;

    static U isqrt(U n) {
        U lo=0, hi=U(1)<<32;
        while (hi-lo>1) {
            const U mid=lo+(hi-lo)/2;
            if (mid<=n/mid) lo=mid;
            else hi=mid;
        }
        return lo;
    }

public:
    // prime_power(p,e,p^e) is f(p^e); prime_prefix(v) is sum_{p<=v} f(p).
    template<class Power, class Prefix>
    MultiplicativeFloorTable(U n,T zero,T one,Power prime_power,Prefix prime_prefix,
                             Size max_entries=4'000'000)
        : n_(n),root_(isqrt(n)),high_(n/(root_+1)),zero_(std::move(zero)) {
        const U total=high_+root_;
        if (total>max_entries || total>sum_.max_size())
            throw std::length_error("multiplicative floor table budget exceeded");
        sum_.reserve(Size(total));
        for (U i=1;i<=high_;++i) sum_.push_back(prime_prefix(n_/i));
        for (U v=root_;v;--v) sum_.push_back(v==1 ? zero_ : prime_prefix(v));
        if (root_<2) {
            for (auto& x:sum_) x=x+one;
            return;
        }

        std::vector<bool> composite(Size(root_)+1);
        std::vector<U> primes;
        for (U p=2;p<=root_;++p) if (!composite[p]) {
            primes.push_back(p);
            if (p<=root_/p)
                for (U x=p*p;x<=root_;x+=p) composite[x]=true;
        }

        std::vector<U> powers;
        std::vector<T> values;
        for (auto it=primes.rbegin();it!=primes.rend();++it) {
            const U p=*it, square=p*p;
            const T prefix=prime_prefix(p);
            powers.clear();
            values.clear();
            for (U w=p, e=1;;w*=p,++e) {
                powers.push_back(w);
                values.push_back(prime_power(p,e,w));
                if (w>n_/p) break;
            }
            const auto contribution=[&](U v,U i) {
                T change=zero_;
                for (Size e=0;e+1<powers.size() && powers[e+1]<=v;++e) {
                    const U q=v/powers[e];
                    // For v=floor(N/i), a high q inherits denominator i*p^e.
                    const T& tail = q<=root_ ? sum_[total-q] : sum_[i*powers[e]-1];
                    change=change+values[e]*(tail-prefix)+values[e+1];
                }
                return change;
            };
            // Only smaller keys are read; descending order keeps their old values.
            const U last=n_/square;
            for (U i=1;i<=high_ && i<=last;++i)
                sum_[i-1]=sum_[i-1]+contribution(n_/i,i);
            for (U v=root_;v>=square;--v)
                sum_[total-v]=sum_[total-v]+contribution(v,0);
        }
        for (auto& x:sum_) x=x+one;
    }

    Size size() const { return sum_.size(); }

    U quotient_at(Size i) const {
        if (i>=size()) throw std::out_of_range("multiplicative floor table index out of range");
        return i<high_ ? n_/(i+1) : high_+root_-i;
    }

    T at(U v) const {
        if (v==0) return zero_;
        if (v<=root_) return sum_[high_+root_-v];
        const U i=n_/v;
        if (i==0 || i>high_ || n_/i!=v)
            throw std::out_of_range("value is not a multiplicative floor table quotient");
        return sum_[i-1];
    }
};

} // namespace eez::daily
