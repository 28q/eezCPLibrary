#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloorInstallmentRepayment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FloorInstallmentRepayment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct InstallmentLimit{enum class Kind{impossible,finite,unlimited};Kind kind;std::uint64_t divisor;};
inline InstallmentLimit floor_installment_repayment(std::uint64_t principal,std::uint64_t days,std::uint64_t minimum){
    using U=std::uint64_t;using K=InstallmentLimit::Kind;if(!principal)return {K::unlimited,0};if(!days)return {K::impossible,0};
    if(minimum && (principal-1)/minimum<days)return {K::unlimited,0};
    auto possible=[&](U x){U r=principal,left=days;
        while(r&&left){U y=r/x;if(y<=minimum)return minimum&&(r-1)/minimum<left;
            U chunk=std::min(left,(r-x*y)/y+1);r-=chunk*y;left-=chunk;}return r==0;};
    U lo=1,hi=principal;while(lo<hi){U d=hi-lo,m=lo+d/2+d%2;if(possible(m))lo=m;else hi=m-1;}return {K::finite,lo};
}
} // namespace eez::daily
