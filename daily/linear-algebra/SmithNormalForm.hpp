#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SmithNormalForm.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SmithNormalForm.hpp.html
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Int>
struct SmithNormalForm {
    std::vector<Int> diagonal;
    std::optional<std::vector<std::vector<Int>>> left,right;
};

// Integer Euclidean division and exact arithmetic. With witnesses U*A*V=D.
template<class Int>
SmithNormalForm<Int> smith_normal_form(std::vector<std::vector<Int>> a,
                                      std::size_t columns,bool witnesses=false) {
    const auto n=a.size(),m=columns;
    for(const auto& row:a)if(row.size()!=m)throw std::invalid_argument("Smith matrix shape");
    const Int zero=0,one=1;
    SmithNormalForm<Int> result;
    const auto identity=[&](std::size_t k){
        std::vector<std::vector<Int>> z(k,std::vector<Int>(k,zero));
        for(std::size_t i=0;i<k;++i)z[i][i]=one;
        return z;
    };
    if(witnesses){result.left=identity(n);result.right=identity(m);}
    const auto swap_rows=[&](std::size_t i,std::size_t j){
        a[i].swap(a[j]);
        if(witnesses)(*result.left)[i].swap((*result.left)[j]);
    };
    const auto swap_cols=[&](std::size_t i,std::size_t j){
        for(auto& row:a)std::swap(row[i],row[j]);
        if(witnesses)for(auto& row:*result.right)std::swap(row[i],row[j]);
    };
    const auto row_sub=[&](std::size_t i,std::size_t j,const Int& q){
        for(std::size_t l=0;l<m;++l)a[i][l]-=q*a[j][l];
        if(witnesses)
            for(std::size_t l=0;l<n;++l)(*result.left)[i][l]-=q*(*result.left)[j][l];
    };
    const auto col_sub=[&](std::size_t i,std::size_t j,const Int& q){
        for(auto& row:a)row[i]-=q*row[j];
        if(witnesses)for(auto& row:*result.right)row[i]-=q*row[j];
    };
    for(std::size_t k=0;k<n&&k<m;++k){
        std::size_t pi=n,pj=m;
        for(std::size_t i=k;i<n&&pi==n;++i)
            for(std::size_t j=k;j<m;++j)if(a[i][j]!=zero){pi=i;pj=j;break;}
        if(pi==n)break;
        swap_rows(k,pi);swap_cols(k,pj);
        while(true){
            bool retry=false;
            for(std::size_t i=k+1;i<n;++i)if(a[i][k]!=zero){
                const Int q=a[i][k]/a[k][k];
                row_sub(i,k,q);
                if(a[i][k]!=zero){swap_rows(i,k);retry=true;break;}
            }
            if(retry)continue;
            for(std::size_t j=k+1;j<m;++j)if(a[k][j]!=zero){
                const Int q=a[k][j]/a[k][k];
                col_sub(j,k,q);
                if(a[k][j]!=zero){swap_cols(j,k);retry=true;break;}
            }
            if(retry)continue;
            // A nondivisible trailing entry can be brought into the pivot row.
            for(std::size_t i=k+1;i<n&&!retry;++i)
                for(std::size_t j=k+1;j<m;++j)if(a[i][j]%a[k][k]!=zero){
                    const Int minus_one=zero-one;
                    row_sub(k,i,minus_one);retry=true;break;
                }
            if(!retry)break;
        }
        if(a[k][k]<zero){
            for(auto& x:a[k])x=-x;
            if(witnesses)for(auto& x:(*result.left)[k])x=-x;
        }
        result.diagonal.push_back(a[k][k]);
    }
    result.diagonal.resize(n<m?n:m,zero);
    return result;
}

} // namespace eez::daily
