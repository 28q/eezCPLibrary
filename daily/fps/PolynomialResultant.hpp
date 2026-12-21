#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialResultant.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialResultant.hpp.html
#include <cstddef>
#include <utility>
#include <vector>

namespace eez::daily {

// Sylvester resultant over an exact field, using classical Euclidean reductions.
// Zero input polynomial gives zero. Nonzero constants against constants give one.
template<class T,class Inverse>
T polynomial_resultant(std::vector<T> a,std::vector<T> b,const T& zero,
                        const T& one,Inverse inverse) {
    const auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero) p.pop_back(); };
    const auto power=[&](T x,std::size_t k){
        T result=one;
        while(k) {
            if(k&1) result=result*x;
            k>>=1;
            if(k) x=x*x;
        }
        return result;
    };
    trim(a); trim(b);
    if(a.empty()||b.empty()) return zero;
    T result=one;
    if(a.size()<b.size()){
        if((a.size()%2==0)&&(b.size()%2==0)) result=zero-result;
        a.swap(b);
    }
    while (b.size()>1) {
        const auto m=a.size()-1,n=b.size()-1;
        const T lead=b.back(), z=inverse(lead);
        for(std::size_t k=m-n+1;k-- >0;){
            const T c=a[k+n]*z;
            for(std::size_t j=0;j<n;++j) a[k+j]=a[k+j]-c*b[j];
            a.pop_back();
        }
        trim(a);
        if(a.empty()) return zero;
        if((m&1)&&(n&1)) result=zero-result;
        result=result*power(lead,m-(a.size()-1));
        a.swap(b);
    }
    return result*power(b[0],a.size()-1);
}

} // namespace eez::daily
