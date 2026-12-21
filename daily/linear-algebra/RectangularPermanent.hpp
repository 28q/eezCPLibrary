#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RectangularPermanent.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RectangularPermanent.hpp.html
// Rectangular permanent and optionally every formal entry derivative, division-free.

#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
struct RectangularPermanent {
    T value;
    std::vector<T> gradient; // row-major, empty if not requested
};

template<class T>
[[nodiscard]] RectangularPermanent<T> rectangular_permanent(
        std::size_t rows,std::size_t cols,std::span<const T> matrix,T zero,T one,
        bool with_gradient=false,std::uint64_t work_budget=std::uint64_t(1)<<26) {
    using U=std::uint64_t;
    using Size=std::size_t;
    if (cols && rows>std::numeric_limits<Size>::max()/cols)
        throw std::length_error("rectangular permanent shape overflow");
    const Size entries=rows*cols;
    if (matrix.size()!=entries) throw std::invalid_argument("wrong rectangular matrix size");
    if (rows==0) return {one,{}};
    if (rows>cols) return {zero,std::vector<T>(with_gradient?entries:0,zero)};
    if (cols>=std::numeric_limits<U>::digits)
        throw std::length_error("too many columns for rectangular permanent");
    const U masks=U(1)<<cols;
    if (rows>work_budget/masks)
        throw std::length_error("rectangular permanent work budget exceeded");

    // For |S|=j, use (-1)^(m-j) binom(n-j,m-j).
    std::vector<T> weights(rows+1,zero), pascal(cols+1,zero);
    pascal[0]=one;
    const Size omitted=cols-rows;
    for (Size t=0;t<=cols;++t) {
        if (t) for (Size k=t;k>0;--k) pascal[k]=pascal[k]+pascal[k-1];
        if (t>=omitted) {
            const Size j=cols-t;
            weights[j]=(rows-j)%2 ? zero-pascal[omitted] : pascal[omitted];
        }
    }

    RectangularPermanent<T> answer{zero,std::vector<T>(with_gradient?entries:0,zero)};
    std::vector<T> totals(rows,zero), prefix(with_gradient?rows:0,zero),
                   current(with_gradient?rows:0,zero), pending(with_gradient?entries:0,zero);
    for (U s=0;s<masks;++s) {
        if (s) {
            for (U change=s^(s-1);change;change&=change-1) {
                const Size j=std::countr_zero(change);
                const bool inserted=((s>>j)&1)!=0;
                for (Size i=0;i<rows;++i) {
                    const T& x=matrix[i*cols+j];
                    totals[i]=inserted ? totals[i]+x : totals[i]-x;
                }
            }
        }
        const Size used=std::popcount(s);
        if (used<=rows) {
            T all=weights[used];
            for (Size i=0;i<rows;++i) {
                if (with_gradient) prefix[i]=all;
                all=all*totals[i];
            }
            answer.value=answer.value+all;
            if (with_gradient) {
                T suffix=one;
                for (Size i=rows;i--;) {
                    current[i]=prefix[i]*suffix;
                    suffix=totals[i]*suffix;
                }
            }
        } else if (with_gradient) {
            for (auto& x:current) x=zero;
        }

        if (with_gradient) {
            // Each carry merges two adjacent groups of 2^j masks. The right
            // group alone has bit j set, before merging the saved left group.
            const Size carry=std::countr_one(s);
            for (Size j=0;j<carry;++j)
                for (Size i=0;i<rows;++i) {
                    const Size k=i*cols+j;
                    answer.gradient[k]=answer.gradient[k]+current[i];
                    current[i]=pending[j*rows+i]+current[i];
                }
            if (carry<cols)
                for (Size i=0;i<rows;++i) pending[carry*rows+i]=current[i];
        }
    }
    return answer;
}

} // namespace eez::daily
