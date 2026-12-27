#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMachineStageQuota.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMachineStageQuota.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
struct MachineStage{std::uint32_t units_a,price_a,units_b,price_b;};
inline std::uint64_t two_machine_stage_quota(std::span<const MachineStage> stages,std::uint32_t budget){
    using U=std::uint64_t;if(stages.empty())throw std::invalid_argument("nonempty stages");U upper=std::numeric_limits<U>::max();
    for(auto [a,p,b,q]:stages){if(!a||!b||!p||!q||a>10000||b>10000)throw std::invalid_argument("positive price, bounded capacity");
        upper=std::min(upper,U(budget/std::min(p,q))*std::max(a,b));}
    auto ok=[&](U t){U left=budget;for(auto [a,p,b,q]:stages){if(U(p)*b>U(q)*a){std::swap(a,b);std::swap(p,q);}
        U best=left+1;auto bound=std::min<U>(a/std::gcd(a,b)-1,left/q);
        for(U j=0;j<=bound;++j){auto rem=t>j*b?t-j*b:0,need=(rem+a-1)/a,exp=j*q;if(need<=(left-exp)/p)best=std::min(best,exp+need*p);}
        if(best>left)return false;
        left-=best;}return true;};
    U lo=0,hi=upper;while(lo<hi){auto m=lo+(hi-lo+1)/2;if(ok(m))lo=m;else hi=m-1;}return lo;
}
} // namespace eez::daily
