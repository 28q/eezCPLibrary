#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RowHermiteNormalForm.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RowHermiteNormalForm.hpp.html
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class Int>
struct RowHermiteNormalForm {
    std::vector<std::vector<Int>> form;
    std::vector<std::size_t> pivot_columns;
    std::optional<std::vector<std::vector<Int>>> left;
};

// Nonzero rows are at the top, with positive pivots and reduced entries above them.
template<class Int>
RowHermiteNormalForm<Int> row_hermite_normal_form(
        std::vector<std::vector<Int>> a, std::size_t cols, bool witness=false) {
    const auto n=a.size();
    for (const auto& row:a)
        if (row.size()!=cols) throw std::invalid_argument("Hermite matrix shape");
    RowHermiteNormalForm<Int> out;
    out.form.swap(a);
    auto& h=out.form;
    if (witness) {
        out.left.emplace(n,std::vector<Int>(n));
        for (std::size_t i=0;i<n;++i) (*out.left)[i][i]=1;
    }
    const auto swap_rows=[&](std::size_t i,std::size_t j) {
        h[i].swap(h[j]);
        if (witness) (*out.left)[i].swap((*out.left)[j]);
    };
    const auto subtract=[&](std::size_t i,std::size_t j,std::size_t begin,const Int& q) {
        for (std::size_t c=begin;c<cols;++c) h[i][c]-=q*h[j][c];
        if (witness)
            for (std::size_t c=0;c<n;++c) (*out.left)[i][c]-=q*(*out.left)[j][c];
    };
    std::size_t rank=0;
    for (std::size_t c=0;c<cols&&rank<n;++c) {
        std::size_t p=rank;
        while (p<n&&h[p][c]==0) ++p;
        if (p==n) continue;
        swap_rows(p,rank);
        for (std::size_t i=rank+1;i<n;++i) {
            while (h[i][c]!=0) {
                const Int q=h[rank][c]/h[i][c];
                subtract(rank,i,c,q);
                swap_rows(rank,i);
            }
        }
        if (h[rank][c]<0) {
            for (std::size_t j=c;j<cols;++j) h[rank][j]=-h[rank][j];
            if (witness) for (auto& z:(*out.left)[rank]) z=-z;
        }
        for (std::size_t i=0;i<rank;++i) {
            Int q=h[i][c]/h[rank][c];
            if (h[i][c]%h[rank][c]<0) --q;
            if (q!=0) subtract(i,rank,c,q);
        }
        out.pivot_columns.push_back(c);
        ++rank;
    }
    return out;
}

} // namespace eez::daily
