#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SmallPrimeStirling.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SmallPrimeStirling.hpp.html
#include "PrimeCombinatorics.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

enum class StirlingPrimeTables { first,second,both };

class SmallPrimeStirling {
    using U=std::uint64_t;
    using W=std::uint32_t;
    using Table=std::vector<std::uint16_t>;
    W p_;
    PrimeCombinatorics choose_;
    Table first_,second_;

    static W table_limit(W p) {
        if (p<2||p>65535) throw std::invalid_argument("Stirling prime outside range");
        return p-1;
    }
    static std::size_t at(W n,W k) {
        return static_cast<std::size_t>(n)*(n+1)/2+k;
    }
    W product(W x,W y) const noexcept { return static_cast<W>(U(x)*y%p_); }
    W negative(W x) const noexcept { return x?p_-x:0; }

    W lucas(U n,U k) const {
        if (k>n) return 0;
        W out=1;
        for (;k;n/=p_,k/=p_) {
            out=product(out,choose_.choose(n%p_,k%p_));
            if (!out) break;
        }
        return out;
    }
    W signed_choose(U n,U k) const {
        if (k>n) return 0;
        const auto x=lucas(n,k);
        return (n-k)%2?negative(x):x;
    }

public:
    explicit SmallPrimeStirling(W prime,StirlingPrimeTables tables=StirlingPrimeTables::both,
                                std::size_t max_cells=25000000):
        p_(prime),choose_(p_,table_limit(p_)) {
        const bool first=tables==StirlingPrimeTables::first||tables==StirlingPrimeTables::both;
        const bool second=tables==StirlingPrimeTables::second||tables==StirlingPrimeTables::both;
        const unsigned count=static_cast<unsigned>(first)+static_cast<unsigned>(second);
        if (!count) throw std::invalid_argument("invalid Stirling table choice");
        const auto cells=at(p_,0);
        if (cells>max_cells/count) throw std::length_error("Stirling cell budget");
        if (first) { first_.resize(cells);first_[0]=1; }
        if (second) { second_.resize(cells);second_[0]=1; }
        for (W n=1;n<p_;++n) {
            const auto row=at(n,0),prev=at(n-1,0);
            for (W k=1;k<=n;++k) {
                if (first) {
                    const auto previous=k<n?first_[prev+k]:0;
                    first_[row+k]=(first_[prev+k-1]+p_-product(n-1,previous))%p_;
                }
                if (second) {
                    const auto previous=k<n?second_[prev+k]:0;
                    second_[row+k]=(second_[prev+k-1]+product(k,previous))%p_;
                }
            }
        }
    }

    W modulus() const noexcept { return p_; }

    W signed_first(U n,U k) const {
        if (first_.empty()) throw std::logic_error("first-kind Stirling table not constructed");
        const U blocks=n/p_;
        if (k>n||k<blocks) return 0;
        const W tail=n%p_,residue=(k-blocks)%(p_-1);
        const U q=(k-blocks)/(p_-1);
        W ans=residue<=tail?product(first_[at(tail,residue)],signed_choose(blocks,q)):0;
        // A tail of degree p-1 can contribute a second exponent with residue zero.
        if (tail==p_-1&&residue==0&&q) ans=(ans+signed_choose(blocks,q-1))%p_;
        return ans;
    }

    W unsigned_first(U n,U k) const {
        const auto x=signed_first(n,k);
        return k<=n&&(n-k)%2?negative(x):x;
    }

    W second(U n,U k) const {
        if (second_.empty()) throw std::logic_error("second-kind Stirling table not constructed");
        if (k>n) return 0;
        if (!k) return n==0?1:0;
        const U blocks=k/p_,q=(n-k)/(p_-1);
        const W tail=k%p_,residue=(n-k)%(p_-1);
        if (!tail) return residue==0?lucas(blocks+q-1,q):0;
        if (tail+residue>=p_) return 0;
        return product(second_[at(tail+residue,tail)],lucas(blocks+q,q));
    }
};

} // namespace eez::daily
