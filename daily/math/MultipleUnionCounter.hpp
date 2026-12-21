#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultipleUnionCounter.hpp
// https://28q.github.io/eezCPLibrary/daily/math/MultipleUnionCounter.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Sparse inclusion-exclusion for the union of positive multiples.
template<class T>
class MultipleUnionCounter {
    using U=std::uint64_t;
    U limit_;
    std::map<U,T> coeff_;

public:
    MultipleUnionCounter(std::vector<U> divisors,U max_query,std::size_t state_budget=100000)
        : limit_(max_query) {
        if(!state_budget) throw std::invalid_argument("multiple union budget must be positive");
        std::sort(divisors.begin(),divisors.end());
        if(!divisors.empty() && !divisors.front()) throw std::invalid_argument("divisor must be positive");
        const T zero{0};
        std::vector<U> kept;
        for(const auto d:divisors) {
            if(d>limit_) break;
            if(std::any_of(kept.begin(),kept.end(),[&](U c){return d%c==0;})) continue;
            kept.push_back(d);
            std::map<U,T> delta;
            delta.emplace(d,T{1});
            for(const auto& [l,w]:coeff_) {
                const auto a=l/std::gcd(l,d);
                if(a>limit_/d) continue;
                auto [it,fresh]=delta.try_emplace(a*d,zero);
                (void)fresh;
                it->second=it->second-w;
            }
            for(const auto& [l,w]:delta) {
                if(w==zero) continue;
                auto [it,fresh]=coeff_.try_emplace(l,zero);
                (void)fresh;
                it->second=it->second+w;
                if(it->second==zero) coeff_.erase(it);
            }
            if(coeff_.size()>state_budget) throw std::length_error("multiple union state budget exceeded");
        }
    }

    std::size_t states() const { return coeff_.size(); }

    T count_leq(U x) const {
        if(x>limit_) throw std::out_of_range("multiple union query exceeds indexed bound");
        T result{0};
        for(const auto& [l,w]:coeff_) {
            if(l>x) break;
            result=result+w*T(x/l);
        }
        return result;
    }

    T sum_leq(U x) const {
        if(x>limit_) throw std::out_of_range("multiple union query exceeds indexed bound");
        T result{0};
        for(const auto& [l,w]:coeff_) {
            if(l>x) break;
            const auto q=x/l;
            const T triangular=q%2?T(q)*T(q/2+1):T(q/2)*(T(q)+T{1});
            result=result+w*T(l)*triangular;
        }
        return result;
    }
};
}  // namespace eez::daily
