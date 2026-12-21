#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SegmentedMultiplicativeValues.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SegmentedMultiplicativeValues.hpp.html
#include "IntegerKthRoot.hpp"
#include "SegmentedPrimeSieve.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class SegmentedMultiplicativeValues {
    using U=std::uint64_t;
    std::uint32_t root_;
    std::vector<std::uint32_t> primes_;

    std::size_t length(U lo,U hi) const {
        if(lo>hi) return 0;
        if(!lo) throw std::invalid_argument("zero has no finite factorization");
        const U next=U(root_)+1,delta=hi-lo;
        if(hi/next>=next) throw std::out_of_range("base factor sieve limit is too small");
        if(delta>=std::vector<U>().max_size()) throw std::length_error("factor interval too large");
        return static_cast<std::size_t>(delta+1);
    }

public:
    // Enough base primes for any requested interval with floor(sqrt(hi)) <= root_limit.
    explicit SegmentedMultiplicativeValues(std::uint32_t root_limit):root_(root_limit) {
        const SegmentedPrimeSieve sieve(static_cast<std::uint32_t>(integer_kth_root(root_,2)));
        const auto flags=sieve.flags(0,root_);
        for(std::size_t i=2;i<flags.size();++i) if(flags[i]) primes_.push_back(static_cast<std::uint32_t>(i));
    }

    // visit(value, prime, exponent); factors of an individual value arrive ascending.
    template<class Visitor>
    void for_each_prime_power(U lo,U hi,Visitor&& visit) const {
        const auto size=length(lo,hi);
        if(!size) return;
        std::vector<U> rem(size);
        for(std::size_t i=0;i<size;++i) rem[i]=lo+i;
        for(const U p:primes_) {
            if(p>hi/p) break;
            const auto r=lo%p,offset=r?p-r:0;
            if(offset>hi-lo) continue;
            for(U v=lo+offset;;) {
                auto& q=rem[static_cast<std::size_t>(v-lo)];
                unsigned e=0;
                while(q%p==0) { q/=p;++e; }
                if(e) visit(v,p,e);
                if(hi-v<p) break;
                v+=p;
            }
        }
        for(std::size_t i=0;i<size;++i) if(rem[i]>1) visit(lo+i,rem[i],1U);
    }

    template<class T,class PrimePower>
    std::vector<T> evaluate(U lo,U hi,const T& one,PrimePower&& prime_power) const {
        std::vector<T> out(length(lo,hi),one);
        for_each_prime_power(lo,hi,[&](U v,U p,unsigned e) {
            auto& x=out[static_cast<std::size_t>(v-lo)];
            x=x*prime_power(p,e);
        });
        return out;
    }
};
}  // namespace eez::daily
