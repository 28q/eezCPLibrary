#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PolynomialMatrixDeterminant.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PolynomialMatrixDeterminant.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Entry polynomials and the determinant have coefficients in ascending order.
template<class T,class Inverse>
std::vector<T> polynomial_matrix_determinant(
    const std::vector<std::vector<std::vector<T>>>& a,const T& zero,
    const T& one,Inverse inv) {
    const auto n=a.size();
    if(!n)return {one};
    if(n>std::numeric_limits<std::size_t>::max()/n)
        throw std::length_error("polynomial determinant matrix too large");
    std::vector<std::size_t> rows(n),cols(n);
    for(std::size_t i=0;i<n;++i){
        if(a[i].size()!=n)throw std::invalid_argument("polynomial determinant needs a square matrix");
        for(std::size_t j=0;j<n;++j){
            auto count=a[i][j].size();
            while(count&&a[i][j][count-1]==zero)--count;
            rows[i]=std::max(rows[i],count);
            cols[j]=std::max(cols[j],count);
        }
    }
    if(std::find(rows.begin(),rows.end(),0)!=rows.end()||
       std::find(cols.begin(),cols.end(),0)!=cols.end())return {};
    const auto bound=[](const auto& lens){
        std::size_t s=0;
        for(auto k:lens){
            if(k-1>=std::numeric_limits<std::size_t>::max()-s)
                throw std::length_error("polynomial determinant degree overflow");
            s+=k-1;
        }
        return s;
    };
    const auto d=std::min(bound(rows),bound(cols));
    std::vector<T> sample(d+1,zero),inv_integer(d+1,zero), work(n*n,zero);
    T point=zero;
    for(std::size_t k=0;k<=d;++k,point=point+one){
        if(k){
            if(point==zero)throw std::invalid_argument("determinant interpolation nodes repeat");
            inv_integer[k]=inv(point);
        }
        for(std::size_t i=0;i<n;++i)
            for(std::size_t j=0;j<n;++j){
                T s=zero;
                for(auto t=a[i][j].size();t-- >0;)s=s*point+a[i][j][t];
                work[i*n+j]=s;
            }
        T determinant=one;
        for(std::size_t j=0;j<n;++j){
            auto i=j;
            while(i<n&&work[i*n+j]==zero)++i;
            if(i==n){determinant=zero;break;}
            if(i!=j){
                for(auto c=j;c<n;++c)std::swap(work[j*n+c],work[i*n+c]);
                determinant=zero-determinant;
            }
            const auto pivot=work[j*n+j];
            determinant=determinant*pivot;
            if(j+1==n)break;
            const T r=inv(pivot);
            for(auto row=j+1;row<n;++row){
                const T t=work[row*n+j]*r;
                if(t==zero)continue;
                for(auto c=j+1;c<n;++c)work[row*n+c]=work[row*n+c]-t*work[j*n+c];
            }
        }
        sample[k]=determinant;
    }
    // Newton forward basis: binom(x,k+1)=binom(x,k)*(x-k)/(k+1).
    std::vector<T> out(d+1,zero),basis{one};
    T k_ring=zero;
    for(std::size_t k=0;k<=d;++k,k_ring=k_ring+one){
        for(std::size_t i=0;i<=k;++i)out[i]=out[i]+sample[0]*basis[i];
        if(k==d)break;
        for(std::size_t i=0;i<d-k;++i)sample[i]=sample[i+1]-sample[i];
        basis.push_back(zero);
        for(std::size_t i=basis.size();i-- >0;)
            basis[i]=((i?basis[i-1]:zero)-k_ring*basis[i])*inv_integer[k+1];
    }
    while(!out.empty()&&out.back()==zero)out.pop_back();
    return out;
}

} // namespace eez::daily
