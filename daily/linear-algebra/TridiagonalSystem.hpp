#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/TridiagonalSystem.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/TridiagonalSystem.hpp.html
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Exact field. Reuse a factorization for multiple right-hand sides.
template<class T>
class TridiagonalSystem {
    std::vector<T> lower_,diag_,upper_,second_,invdiag_;
    std::vector<bool> swapped_;
    T determinant_;
    bool singular_=false;
public:
    template<class Inverse>
    TridiagonalSystem(std::vector<T> lower,std::vector<T> diag,std::vector<T> upper,
                      const T& zero,const T& one,Inverse inv)
        :lower_(std::move(lower)),diag_(std::move(diag)),upper_(std::move(upper)),
         determinant_(one) {
        const auto n=diag_.size(),adj=n?n-1:0;
        if(lower_.size()!=adj||upper_.size()!=adj)
            throw std::invalid_argument("tridiagonal diagonal lengths do not match");
        second_.assign(n>=2?n-2:0,zero);
        invdiag_.assign(n,zero);
        swapped_.assign(adj,false);
        for(std::size_t i=0;i<n;++i){
            if(diag_[i]==zero){
                if(i==adj||lower_[i]==zero){
                    singular_=true;determinant_=zero;return;
                }
                // With a zero diagonal pivot, swapping adjacent rows creates
                // a second superdiagonal but no nonzero multiplier at this step.
                swapped_[i]=true;
                diag_[i]=lower_[i];
                std::swap(diag_[i+1],upper_[i]);
                if(i+1<adj) {
                    second_[i]=upper_[i+1];
                    upper_[i+1]=zero;
                }
                determinant_=zero-determinant_;
            }else if(i<adj){
                invdiag_[i]=inv(diag_[i]);
                lower_[i]=lower_[i]*invdiag_[i];
                diag_[i+1]=diag_[i+1]-lower_[i]*upper_[i];
                determinant_=determinant_*diag_[i];
                continue;
            }
            invdiag_[i]=inv(diag_[i]);
            determinant_=determinant_*diag_[i];
        }
    }
    std::size_t size() const{return diag_.size();}
    bool singular() const{return singular_;}
    T determinant() const{return determinant_;}
    std::optional<std::vector<T>> solve(std::vector<T> b) const {
        const auto n=size();
        if(b.size()!=n)throw std::invalid_argument("tridiagonal RHS length");
        if(singular_)return std::nullopt;
        for(std::size_t i=0;i+1<n;++i)
            if(swapped_[i])std::swap(b[i],b[i+1]);
            else b[i+1]=b[i+1]-lower_[i]*b[i];
        for(std::size_t i=n;i-- >0;){
            if(i+1<n)b[i]=b[i]-upper_[i]*b[i+1];
            if(i+2<n)b[i]=b[i]-second_[i]*b[i+2];
            b[i]=b[i]*invdiag_[i];
        }
        return b;
    }
};

} // namespace eez::daily
