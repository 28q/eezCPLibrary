#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussianBinomial.hpp
// https://28q.github.io/eezCPLibrary/daily/math/GaussianBinomial.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
std::vector<T> gaussian_binomial_row(std::size_t n,std::size_t max_k,const T& q,
                                     const T& zero,const T& one) {
    if(n==std::numeric_limits<std::size_t>::max())
        throw std::length_error("q-binomial row too large");
    const auto k=std::min(n,max_k);
    std::vector<T> row(k+1,zero), powers(k+1,one);
    for(std::size_t i=1;i<=k;++i)powers[i]=powers[i-1]*q;
    row[0]=one;
    for(std::size_t i=1;i<=n;++i)
        for(auto j=std::min(k,i);j>0;--j)row[j]=row[j-1]+powers[j]*row[j];
    return row;
}

class GaussianBinomialPrime {
    using U=std::uint32_t;
    using W=std::uint64_t;
    U p_,q_;
    std::size_t limit_,order_=0;
    std::vector<U> f_,fi_,ordinary_,ordinary_inverse_;
    U mul(U a,U b) const { return W(a)*b%p_; }
    U unit_term(U r) const { return r > 1 ? U(W(p_)+1-r) : U(1-r); }
    U pow(U x,U k) const {
        U r=1;
        for(;k;k>>=1,x=mul(x,x))if(k&1)r=mul(r,x);
        return r;
    }
    static bool prime(U x) {
        if(x<2)return false;
        for(U d=2;d<=x/d;++d)if(x%d==0)return false;
        return true;
    }
    U ordinary(std::size_t n,std::size_t k) const {
        U result=1;
        while(k) {
            const auto a=n%p_,b=k%p_;
            if(b>a)return 0;
            result=mul(result,mul(ordinary_[a],mul(ordinary_inverse_[b],ordinary_inverse_[a-b])));
            n/=p_;k/=p_;
        }
        return result;
    }
public:
    GaussianBinomialPrime(U prime_modulus,U q,std::size_t limit)
        :p_(prime_modulus),q_(0),limit_(limit) {
        if(!prime(p_))throw std::invalid_argument("q-binomial requires a prime modulus");
        if(limit_>=std::vector<U>().max_size())throw std::length_error("q-binomial table too large");
        q_=q%p_;
        if(q_==0)return;
        if(q_==1)order_=1;
        else {
            f_.push_back(1);
            U last=1;
            for(std::size_t i=1;i<=limit_;++i) {
                const U v=mul(last,q_);
                if(v==1){order_=i;break;}
                f_.push_back(mul(f_.back(),unit_term(v)));
                last=v;
            }
            fi_.resize(f_.size());
            fi_.back()=pow(f_.back(),p_-2);
            const U iq=pow(q_,p_-2);
            for(std::size_t i=f_.size()-1;i>0;--i,last=mul(last,iq))
                fi_[i-1]=mul(fi_[i],unit_term(last));
        }
        if(order_){
            const auto top=std::min(limit_/order_,std::size_t(p_-1));
            ordinary_.resize(top+1,1);ordinary_inverse_.resize(top+1,1);
            for(std::size_t i=1;i<=top;++i)ordinary_[i]=mul(ordinary_[i-1],U(i));
            ordinary_inverse_[top]=pow(ordinary_[top],p_-2);
            for(std::size_t i=top;i>0;--i)ordinary_inverse_[i-1]=mul(ordinary_inverse_[i],U(i));
        }
    }
    U choose(std::size_t n,std::size_t k) const {
        if(n>limit_)throw std::out_of_range("q-binomial exceeds table length");
        if(k>n)return 0;
        if(q_==0)return 1;
        if(q_==1)return ordinary(n,k);
        U upper=1;
        if(order_){
            upper=ordinary(n/order_,k/order_);
            n%=order_;k%=order_;
            if(k>n)return 0;
        }
        return mul(upper,mul(f_[n],mul(fi_[k],fi_[n-k])));
    }
};

} // namespace eez::daily
