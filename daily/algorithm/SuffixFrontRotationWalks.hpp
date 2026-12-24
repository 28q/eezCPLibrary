// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixFrontRotationWalks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixFrontRotationWalks.hpp.html
#pragma once
#include "../string/PrefixFunction.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>

namespace eez::daily {
class SuffixFrontRotationWalks {
    using U=std::uint64_t;
    std::size_t n_, other_=0, smallest_=0;
    bool same_=false;
    static U add(U a,U b,U m) { return a>=m-b ? a-(m-b) : a+b; } // a,b < m
    static U mul(U a,U b,U m) {
        if (!b || a<=std::numeric_limits<U>::max()/b) return a*b%m;
        U c=0;
        while(b){if(b&1)c=add(c,a,m);a=add(a,a,m);b>>=1;}return c;
    }
public:
    // Only equality is used. Matches are indexed offsets, including duplicates under periodicity.
    template<class P,class Q>
    SuffixFrontRotationWalks(const P& p,const Q& q) : n_(p.size()) {
        if(n_!=q.size())return;
        if(n_==0){same_=true;return;}
        const auto pi=eez::daily::prefix_function(q);
        std::size_t k=0;
        auto feed=[&](std::size_t i) {
            while(k && !(p[i]==q[k]))k=pi[k-1];
            if(p[i]==q[k])++k;
            if(k<n_)return false;
            k=pi[k-1];return true;
        };
        // Stream P followed by its first N-1 elements, avoiding 2*N arithmetic.
        for(std::size_t i=0;i<n_;++i)if(feed(i))same_=true;
        for(std::size_t i=0;i<n_-1;++i)if(feed(i)){
            ++other_;smallest_=n_-1-i; // right shift = N minus the starting index
        }
    }
    std::size_t matching_offsets() const { return other_+same_; } // empty pair has one identity offset
    // 0 denotes the empty shortest sequence; a positive value is the single suffix length to move.
    std::optional<std::size_t> shortest_suffix() const {
        if(same_)return 0;
        if(other_)return smallest_;
        return std::nullopt;
    }
    bool reachable_exactly(U k) const {
        if(!k)return same_;
        if(n_<=1)return false;
        if(n_==2)return (k&1) ? other_!=0 : same_;
        return k==1 ? other_!=0 : matching_offsets()!=0;
    }
    // Count ordered sequences of suffix lengths, not distinct intermediate words; mod may be composite.
    U ways_exactly(U k,U mod=1000000007) const {
        if(!mod)throw std::invalid_argument("rotation walk modulus must be positive");
        if(mod==1 || !reachable_exactly(k))return 0;
        if(k==0 || n_==2)return 1;
        const U z=(n_-1)%mod;
        // B[k] is the count per given nonzero offset. For even k:
        // B[k+2] = (N-1)^2 B[k] + (N-2). Iterate the affine map by squaring.
        U scale=mul(z,z,mod), offset=(n_-2)%mod, b=0;
        for(U r=k/2;r;r>>=1){
            if(r&1)b=add(mul(scale,b,mod),offset,mod);
            offset=add(mul(scale,offset,mod),offset,mod);
            scale=mul(scale,scale,mod);
        }
        if(k&1)b=add(mul(z,b,mod),1,mod);
        U answer=mul(matching_offsets()%mod,b,mod);
        // At offset zero the per-offset count satisfies A[k]-B[k]=(-1)^k.
        if(same_)answer=add(answer,(k&1)?mod-1:1,mod);
        return answer;
    }
};
} // namespace eez::daily
