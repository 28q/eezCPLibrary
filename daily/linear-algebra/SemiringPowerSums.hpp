#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SemiringPowerSums.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SemiringPowerSums.hpp.html
#include <cstdint>
#include <utility>

namespace eez::daily {

template<class T>
struct SemiringPowerSums {
    T power,sum,index_sum;
};

// Computes A^n, sum A^i and sum i*A^i for 0<=i<n. scale(x,k) means k-fold addition.
template<class T,class Add,class Multiply,class Scale>
SemiringPowerSums<T> semiring_power_sums(const T& base,std::uint64_t n,const T& one,const T& zero,
                                        Add add,Multiply multiply,Scale scale) {
    using S=SemiringPowerSums<T>;
    const auto append=[&](const S& a,const S& b,std::uint64_t length_a) {
        return S{multiply(a.power,b.power),
                 add(a.sum,multiply(a.power,b.sum)),
                 add(a.index_sum,multiply(a.power,add(b.index_sum,scale(b.sum,length_a))))};
    };
    S out{one,zero,zero},block{base,one,zero};
    std::uint64_t done=0,width=1;
    while(n) {
        if(n&1) { out=append(out,block,done);done+=width; }
        n>>=1;
        if(n) { block=append(block,block,width);width*=2; }
    }
    return out;
}

template<class T,class Add,class Multiply>
SemiringPowerSums<T> semiring_power_sums(const T& base,std::uint64_t n,const T& one,const T& zero,
                                        Add add,Multiply multiply) {
    auto scale=[&](T x,std::uint64_t k) {
        T result=zero;
        while(k) {
            if(k&1) result=add(result,x);
            k>>=1;
            if(k) x=add(x,x);
        }
        return result;
    };
    return semiring_power_sums(base,n,one,zero,add,multiply,scale);
}
}  // namespace eez::daily
