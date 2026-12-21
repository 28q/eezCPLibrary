#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FloorWordFold.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FloorWordFold.hpp.html

#include <cstdint>
#include <stdexcept>

namespace eez::daily {

// Fold Y^y(0) and then (X * Y^(y(i+1)-y(i))) for i in [0,n),
// where y(i)=floor((a*i+b)/m). Operation order is significant.
template<class T,class Op>
T floor_word_fold(std::uint64_t n,std::uint64_t m,std::uint64_t a,std::uint64_t b,
                  const T& x,const T& y,const T& identity,Op op) {
    using U=__uint128_t;
    if (m==0) throw std::invalid_argument("floor_word_fold modulus");
    auto power=[&](T base,U exp) {
        T acc=identity;
        while (exp) {
            if (exp&1) acc=op(acc,base);
            exp>>=1;
            if (exp) base=op(base,base);
        }
        return acc;
    };
    auto fold=[&](auto&& self,U n0,U m0,U a0,U b0,const T& x0,const T& y0) -> T {
        T prefix=power(y0,b0/m0);
        b0%=m0;
        if (!n0) return prefix;
        T step=op(x0,power(y0,a0/m0));
        a0%=m0;
        const U rises=(a0*n0+b0)/m0;
        if (!rises) return op(prefix,power(step,n0));
        // x_last is the first x at the last integer vertical level.
        // Swap the two axes to aggregate the runs before this final rise.
        const U intercept=m0-b0+a0-1;
        const U x_last=(rises*m0-b0+a0-1)/a0;
        T before=self(self,rises-1,a0,m0,intercept,y0,step);
        return op(op(op(prefix,before),y0),power(step,n0-x_last));
    };
    return fold(fold,n,m,a,b,x,y);
}

} // namespace eez::daily
