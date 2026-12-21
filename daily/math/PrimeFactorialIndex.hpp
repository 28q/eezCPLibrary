#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeFactorialIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PrimeFactorialIndex.hpp.html
#include "../fps/ConsecutiveSampleShift.hpp"
#include "Factor64.hpp"
#include "IntegerKthRoot.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// The convolution callback multiplies coefficient vectors over F, of characteristic p.
template<class F>
class PrimeFactorialIndex {
    using U=std::uint32_t;
    U p_,limit_,block_=1;
    std::vector<F> prefix_;

    static F inverse(F x) {
        if constexpr(requires { x.inv(); }) return x.inv();
        else return F{1}/x;
    }

public:
    template<class Convolution>
    PrimeFactorialIndex(U prime,U max_n,Convolution multiply) : p_(prime),limit_(max_n) {
        if(!is_prime_64(p_) || max_n>=p_ || !(F(p_)==F{0}) || F{0}==F{1})
            throw std::invalid_argument("factorial needs prime field and max_n below characteristic");
        if(!max_n) { prefix_={F{1}};return; }
        block_=static_cast<U>(std::bit_ceil(integer_kth_root(max_n,2)));
        const auto chunks=max_n/block_;
        std::vector<F> samples{F{1},F(std::uint64_t(block_)+1)};
        const auto inv_block=inverse(F(block_));
        const auto shift=[&](F start,std::size_t length) {
            return consecutive_sample_shift<F>(samples,start,length,F{0},F{1},multiply,inverse);
        };
        for(U b=1;b<block_;b*=2) {
            const auto tail=shift(F(b+1),b);
            const auto other=shift(F(b)*inv_block,2*b+1);
            samples.insert(samples.end(),tail.begin(),tail.end());
            for(std::size_t i=0;i<samples.size();++i) samples[i]=samples[i]*other[i];
        }
        if(chunks>samples.size()) {
            const auto tail=shift(F(samples.size()),chunks-samples.size());
            samples.insert(samples.end(),tail.begin(),tail.end());
        }
        prefix_.assign(std::size_t(chunks)+1,F{1});
        for(U j=0;j<chunks;++j) prefix_[j+1]=prefix_[j]*samples[j];
    }

    F factorial(std::uint64_t n) const {
        if(n>=p_) return F{0};
        if(n>limit_) throw std::out_of_range("factorial beyond indexed limit");
        const auto chunks=n/block_;
        auto answer=prefix_[chunks];
        for(auto j=chunks*block_+1;j<=n;++j) answer=answer*F(j);
        return answer;
    }
};
}  // namespace eez::daily
