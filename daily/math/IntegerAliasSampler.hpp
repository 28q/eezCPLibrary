#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerAliasSampler.hpp
// https://28q.github.io/eezCPLibrary/daily/math/IntegerAliasSampler.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class IntegerAliasSampler {
    using U=std::uint64_t;
    struct Mass { std::size_t units; U rest; }; // units * total_ + rest
    struct Bucket { U cut; std::size_t fallback; };
    U total_=0;
    std::vector<Bucket> buckets_;

    Mass add(Mass a,Mass b) const noexcept {
        a.units+=b.units;
        if (a.rest>=total_-b.rest) {
            a.rest-=total_-b.rest;
            ++a.units;
        } else a.rest+=b.rest;
        return a;
    }

    Mass scale(U weight,std::size_t n) const noexcept {
        // Use ordinary division whenever the scaled numerator fits.
        if (std::in_range<U>(n) &&
            (weight==0 || static_cast<U>(n)<=std::numeric_limits<U>::max()/weight)) {
            const U p=weight*static_cast<U>(n);
            return {static_cast<std::size_t>(p/total_),p%total_};
        }
        Mass ans{0,0},x{weight==total_?1U:0U,weight==total_?U{0}:weight};
        for (;n;n>>=1) {
            if (n&1) ans=add(ans,x);
            if (n>1) x=add(x,x);
        }
        return ans;
    }

public:
    explicit IntegerAliasSampler(std::span<const U> weights) {
        for (const U w:weights) {
            if (w>std::numeric_limits<U>::max()-total_)
                throw std::overflow_error("alias total weight");
            total_+=w;
        }
        if (!total_) throw std::invalid_argument("alias total weight is zero");
        const auto n=weights.size();
        buckets_.resize(n);
        std::vector<Mass> masses;
        masses.reserve(n);
        std::vector<std::size_t> small,large;
        small.reserve(n);
        large.reserve(n);
        for (std::size_t i=0;i<n;++i) {
            auto m=scale(weights[i],n);
            masses.push_back(m);
            (m.units?large:small).push_back(i);
        }
        while (!small.empty()&&!large.empty()) {
            const auto s=small.back(),l=large.back();
            small.pop_back();
            large.pop_back();
            buckets_[s]={masses[s].rest,l};
            const auto need=total_-masses[s].rest;
            auto& m=masses[l];
            if (m.rest>=need) m.rest-=need;
            else { --m.units;m.rest=total_-(need-m.rest); }
            (m.units?large:small).push_back(l);
        }
        // Conservation of integer mass implies every remaining bucket is exactly full.
        for (const auto l:large) buckets_[l]={total_,l};
    }

    std::size_t size() const noexcept { return buckets_.size(); }
    U total_weight() const noexcept { return total_; }

    // A uniform independent column and ticket yield the exact integer-weight distribution.
    std::size_t pick(std::size_t column,U ticket) const {
        if (column>=size()||ticket>=total_) throw std::out_of_range("alias column or ticket");
        const auto& b=buckets_[column];
        return ticket<b.cut?column:b.fallback;
    }

    template<class URBG>
    std::size_t sample(URBG& engine) const {
        const auto column=std::uniform_int_distribution<std::size_t>(0,size()-1)(engine);
        const auto ticket=std::uniform_int_distribution<U>(0,total_-1)(engine);
        return pick(column,ticket);
    }
};

} // namespace eez::daily
