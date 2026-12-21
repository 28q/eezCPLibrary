#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/LowRankFactorization.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LowRankFactorization.hpp.html
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct LowRankFactorization {
    std::vector<std::size_t> columns; // Independent original column indices.
    std::vector<std::vector<T>> left,right; // A=left*right.
};

template<class T,class Inverse>
LowRankFactorization<T> low_rank_factorization(
    const std::vector<std::vector<T>>& a,std::size_t columns,
    const T& zero,const T& one,Inverse inv) {
    const auto rows=a.size();
    for(const auto& row:a)if(row.size()!=columns)throw std::invalid_argument("low-rank matrix shape");
    LowRankFactorization<T> out;
    out.left.resize(rows);
    std::vector<std::vector<T>> basis(rows),repr(rows);
    std::vector<T> v(rows,zero);
    for(std::size_t j=0;j<columns;++j){
        for(std::size_t i=0;i<rows;++i)v[i]=a[i][j];
        std::vector<T> coefficients(out.columns.size(),zero);
        std::size_t k=0;
        for(;k<rows;++k){
            if(v[k]==zero)continue;
            if(basis[k].empty())break;
            const T scale=v[k];
            for(auto i=k;i<rows;++i)v[i]=v[i]-scale*basis[k][i];
            for(std::size_t i=0;i<repr[k].size();++i)
                coefficients[i]=coefficients[i]+scale*repr[k][i];
        }
        if(k==rows){
            for(std::size_t i=0;i<coefficients.size();++i)out.right[i][j]=coefficients[i];
            continue;
        }
        const T z=inv(v[k]);
        basis[k].assign(rows,zero);
        for(auto i=k;i<rows;++i)basis[k][i]=z*v[i];
        repr[k]=std::move(coefficients);
        for(auto& x:repr[k])x=zero-z*x;
        repr[k].push_back(z);
        out.columns.push_back(j);
        out.right.emplace_back(columns,zero)[j]=one;
        for(std::size_t i=0;i<rows;++i)out.left[i].push_back(a[i][j]);
    }
    return out;
}

} // namespace eez::daily
