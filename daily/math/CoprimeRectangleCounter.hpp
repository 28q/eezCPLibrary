#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/CoprimeRectangleCounter.hpp
// https://28q.github.io/eezCPLibrary/daily/math/CoprimeRectangleCounter.hpp.html
#include "PrimeSieve.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace eez::daily {

// Z controls result arithmetic. Use an exact signed integer or a modular type.
template<class Z>
class CoprimeRectangleCounter {
    using U=std::uint64_t;
    std::vector<std::int64_t> small_;
    std::unordered_map<U,Z> memo_;

public:
    explicit CoprimeRectangleCounter(std::uint32_t cutoff=100000) {
        if(!cutoff) throw std::invalid_argument("Mertens cutoff must be positive");
        const auto mu=PrimeSieve(cutoff).mobius();
        small_.resize(mu.size());
        for(std::size_t i=1;i<mu.size();++i) small_[i]=small_[i-1]+mu[i];
    }

    Z mertens(U x) {
        if(x<small_.size()) return Z(small_[x]);
        if(const auto it=memo_.find(x);it!=memo_.end()) return it->second;
        Z answer{1};
        for(U l=2;l<=x;) {
            const auto q=x/l,r=x/q;
            answer=answer-Z(r-l+1)*mertens(q);
            if(r==x) break;
            l=r+1;
        }
        memo_.emplace(x,answer);
        return answer;
    }

    // 1<=a<=x, 1<=b<=y with gcd(a,b)=1.
    Z count_leq(U x,U y) {
        const auto end=std::min(x,y);
        Z answer{0};
        for(U l=1;l<=end;) {
            const auto a=x/l,b=y/l,r=std::min(x/a,y/b);
            const auto weight=mertens(r)-mertens(l-1);
            answer=answer+weight*Z(a)*Z(b);
            if(r==end) break;
            l=r+1;
        }
        return answer;
    }

    Z count_rectangle(U lx,U rx,U ly,U ry) {
        if(lx>rx || ly>ry) return Z{0};
        if(!lx || !ly) throw std::invalid_argument("positive coprime rectangle endpoints required");
        return count_leq(rx,ry)-count_leq(lx-1,ry)-count_leq(rx,ly-1)+count_leq(lx-1,ly-1);
    }
};
}  // namespace eez::daily
