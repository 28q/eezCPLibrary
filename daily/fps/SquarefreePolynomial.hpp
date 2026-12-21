#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SquarefreePolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/SquarefreePolynomial.hpp.html
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct SquarefreePolynomial {
    T leading;
    // Each nonconstant monic factor is squarefree and paired with its multiplicity.
    std::vector<std::pair<std::vector<T>,std::size_t>> factors;
};

template<class T,class Inverse,class FrobeniusRoot>
SquarefreePolynomial<T> squarefree_polynomial(std::vector<T> f,std::size_t p,
    const T& zero,const T& one,Inverse inv,FrobeniusRoot frobenius_root) {
    if(p<2) throw std::invalid_argument("prime characteristic required");
    const auto trim=[&](auto& a){while(!a.empty()&&a.back()==zero)a.pop_back();};
    trim(f);
    if(f.empty()) throw std::invalid_argument("squarefree decomposition of zero polynomial");
    SquarefreePolynomial<T> result{f.back(),{}};
    const T unit=inv(f.back());
    for(auto& x:f)x=x*unit;

    const auto div=[&](std::vector<T> a,const std::vector<T>& b){
        std::vector<T> q(a.size()>=b.size() ? a.size()-b.size()+1 : 0,zero);
        const T z=(b.back()==one ? one : inv(b.back()));
        for(std::size_t i=q.size();i-- >0;){
            q[i]=a.back()*z;
            for(std::size_t j=0;j+1<b.size();++j)a[i+j]=a[i+j]-q[i]*b[j];
            a.pop_back();
        }
        trim(a);
        return std::pair{std::move(q),std::move(a)};
    };
    const auto gcd=[&](std::vector<T> a,std::vector<T> b){
        while(!b.empty()){
            auto r=div(std::move(a),b).second;
            a=std::move(b);b=std::move(r);
        }
        const T z=inv(a.back());
        for(auto& x:a)x=x*z;
        return a;
    };
    const auto exact=[&](std::vector<T> a,const std::vector<T>& b){
        auto [q,r]=div(std::move(a),b);
        if(!r.empty())throw std::invalid_argument("inexact division in squarefree decomposition");
        return q;
    };
    std::size_t multiplier=1;
    while(f.size()>1){
        std::vector<T> derivative(f.size()-1,zero);
        T i_ring=one;
        for(std::size_t i=1;i<f.size();++i){
            derivative[i-1]=f[i]*i_ring;i_ring=i_ring+one;
        }
        trim(derivative);
        auto common=gcd(f,std::move(derivative));
        auto w=exact(std::move(f),common);
        for(std::size_t i=1;w.size()>1;++i){
            auto y=gcd(w,common);
            auto z=exact(std::move(w),y);
            if(z.size()>1)result.factors.emplace_back(std::move(z),i*multiplier);
            common=exact(std::move(common),y);
            w=std::move(y);
        }
        if(common.size()<=1)break;
        std::vector<T> next((common.size()-1)/p+1,zero);
        for(std::size_t i=0;i<common.size();++i){
            if(i%p==0)next[i/p]=frobenius_root(common[i]);
            else if(!(common[i]==zero))throw std::invalid_argument("wrong field characteristic");
        }
        trim(next);
        if(next.empty())throw std::invalid_argument("invalid Frobenius root");
        multiplier*=p;
        f=std::move(next);
    }
    return result;
}

} // namespace eez::daily
