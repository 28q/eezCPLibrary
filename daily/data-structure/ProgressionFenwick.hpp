#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ProgressionFenwick.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/ProgressionFenwick.hpp.html
#include "FenwickTree.hpp"
#include <cstddef>
#include <stdexcept>

namespace eez::daily {

// T is a commutative ring; T(i) represents i times the multiplicative identity.
template<class T>
class ProgressionFenwick {
    using S=std::size_t;
    FenwickTree<T> quadratic_,linear_,constant_;
    static T choose2(S x){
        if(!x)return T{};
        return x%2 ? T(x)*T((x-1)/2) : T(x/2)*T(x-1);
    }
    void endpoint(S i,const T& a,const T& b,const T& c){
        if(i==size())return;
        quadratic_.add(i,a);linear_.add(i,b);constant_.add(i,c);
    }

public:
    explicit ProgressionFenwick(S n):quadratic_(n),linear_(n),constant_(n){}
    S size() const{return quadratic_.size();}
    void add(S l,S r,const T& first,const T& step){
        if(l>r||r>size())throw std::out_of_range("ProgressionFenwick range");
        if(l==r)return;
        const T b=first-step*T(l);
        endpoint(l,step,b,T{}-(step*choose2(l)+b*T(l)));
        if(r<size())endpoint(r,T{}-step,T{}-b,step*choose2(r)+b*T(r));
    }
    T prefix_sum(S r) const{
        return quadratic_.prefix_sum(r)*choose2(r)+linear_.prefix_sum(r)*T(r)+constant_.prefix_sum(r);
    }
    T sum(S l,S r) const{
        if(l>r||r>size())throw std::out_of_range("ProgressionFenwick range");
        return prefix_sum(r)-prefix_sum(l);
    }
    T get(S i) const{
        if(i>=size())throw std::out_of_range("ProgressionFenwick point");
        return sum(i,i+1);
    }
};

} // namespace eez::daily
