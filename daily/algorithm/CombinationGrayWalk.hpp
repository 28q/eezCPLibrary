#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CombinationGrayWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationGrayWalk.hpp.html
#include <bit>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {

struct CombinationGrayStep {
    std::uint64_t mask;
    unsigned removed,added; // Both equal n on the first combination.
};

// Consecutive k-subsets differ by exactly one removal and one insertion.
// Return false from visit to stop early.
template<class Visit>
bool combination_gray_walk(unsigned n,unsigned k,Visit visit) {
    if(n>64||k>n)throw std::invalid_argument("combination Gray walk dimensions");
    using U=std::uint64_t;
    U previous=0;
    bool first=true;
    const auto dfs=[&](auto&& self,unsigned left,unsigned need,U prefix,bool reverse)->bool {
        if(!need||need==left){
            const U low=left==64?~U{0}:(U{1}<<left)-1;
            const U mask=need?prefix|low:prefix;
            const bool keep=first ? visit(CombinationGrayStep{mask,n,n}) :
                visit(CombinationGrayStep{mask,unsigned(std::countr_zero(previous&~mask)),
                                                unsigned(std::countr_zero(mask&~previous))});
            previous=mask;first=false;
            return keep;
        }
        const U top=U{1}<<(left-1);
        if(reverse)
            return self(self,left-1,need-1,prefix|top,false)&&self(self,left-1,need,prefix,true);
        return self(self,left-1,need,prefix,false)&&self(self,left-1,need-1,prefix|top,true);
    };
    return dfs(dfs,n,k,U{0},false);
}

} // namespace eez::daily
