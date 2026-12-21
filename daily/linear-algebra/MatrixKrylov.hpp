#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/MatrixKrylov.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixKrylov.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class MatrixKrylov {
    T zero_,one_;
    std::size_t dimension_;
    std::vector<std::vector<T>> terms_;
    std::vector<T> recurrence_;

    std::vector<T> reduce_product(const std::vector<T>& a,const std::vector<T>& b) const {
        const auto d=a.size();
        std::vector<T> c(d+d-1,zero_);
        for(std::size_t i=0;i<d;++i)
            for(std::size_t j=0;j<d;++j)c[i+j]=c[i+j]+a[i]*b[j];
        for(std::size_t i=c.size();i-- >d;) {
            const T x=c[i];
            for(std::size_t j=0;j<d;++j)c[i-d+j]=c[i-d+j]+x*recurrence_[j];
        }
        return std::vector<T>(c.begin(),c.begin()+d);
    }
public:
    template<class Apply,class Inverse>
    MatrixKrylov(std::span<const T> start,const T& zero,const T& one,Apply apply,Inverse inv)
        :zero_(zero),one_(one),dimension_(start.size()) {
        const auto n=dimension_;
        if(n>std::numeric_limits<std::size_t>::max()/2)
            throw std::length_error("Krylov dimension too large");
        std::vector<std::vector<T>> basis(n),proof(n);
        std::vector<T> current(start.begin(),start.end());
        for(std::size_t k=0;k<=n;++k){
            auto r=current;
            std::vector<T> c(k+1,zero_);
            c[k]=one_;
            for(std::size_t j=0;j<n;++j)
                if(!basis[j].empty()&&!(r[j]==zero_)) {
                    const T t=r[j];
                    for(std::size_t i=j;i<n;++i)r[i]=r[i]-t*basis[j][i];
                    for(std::size_t i=0;i<proof[j].size();++i)c[i]=c[i]-t*proof[j][i];
                }
            std::size_t j=0;
            while(j<n&&r[j]==zero_)++j;
            if(j==n) {
                for(std::size_t i=0;i<k;++i)recurrence_.push_back(zero_-c[i]);
                return;
            }
            const T scale=inv(r[j]);
            for(std::size_t i=j;i<n;++i)r[i]=r[i]*scale;
            for(auto& t:c)t=t*scale;
            basis[j]=std::move(r);
            proof[j]=std::move(c);
            terms_.push_back(std::move(current));
            current=apply(std::span<const T>(terms_.back()));
            if(current.size()!=n)throw std::invalid_argument("Krylov map dimension");
        }
        throw std::invalid_argument("Krylov requires a linear map over an exact field");
    }
    const std::vector<T>& recurrence() const { return recurrence_; }
    std::vector<T> power(std::uint64_t k) const {
        const auto d=terms_.size();
        if(!d)return std::vector<T>(dimension_,zero_);
        if(k<d)return terms_[k];
        std::vector<T> p(d,zero_),q(d,zero_);
        p[0]=one_;
        if(d==1)q[0]=recurrence_[0];else q[1]=one_;
        while(k){
            if(k&1)p=reduce_product(p,q);
            k>>=1;
            if(k)q=reduce_product(q,q);
        }
        std::vector<T> result(dimension_,zero_);
        for(std::size_t i=0;i<d;++i)
            for(std::size_t j=0;j<dimension_;++j)result[j]=result[j]+p[i]*terms_[i][j];
        return result;
    }
};

} // namespace eez::daily
