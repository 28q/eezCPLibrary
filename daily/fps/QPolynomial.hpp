#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/QPolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/QPolynomial.hpp.html
#include "CountingSeries.hpp"

namespace eez::daily::fps998 {

// [n]_q! = product_{i=1}^n (1-q^i)/(1-q).
// Store exponents in the denominator, truncated to q^degree.
inline Series q_factorial(std::uint64_t n,usize degree) {
    Series e(counting_detail::length(degree));
    if (degree) e[1]=n;
    for (usize i=1; i<=degree && i<=n; ++i) e[i]-=1;
    return euler_transform(e);
}
inline Series q_binomial(std::uint64_t n,std::uint64_t k,usize degree) {
    Series e(counting_detail::length(degree));
    if (k>n) return e;
    k=std::min(k,n-k);
    for (usize i=1; i<e.size() && i<=k; ++i) {
        e[i]+=1; // denominator (1-q^i)
        if (n-k+i<e.size()) e[n-k+i]-=1;
    }
    return euler_transform(e);
}

// sum counts can exceed uint64_t. Only its minimum with degree matters
// for factors (1-q^i). The linear (1-q) exponents cancel identically.
inline Series q_multinomial(std::span<const std::uint64_t> counts,usize degree) {
    Series e(counting_detail::length(degree));
    usize total=0;
    for (auto c:counts) {
        total+=std::min<std::uint64_t>(c,degree-total);
        if (degree && c) {
            e[1]+=1;
            if (c<degree) e[c+1]-=1;
        }
    }
    for (usize i=1; i<=degree; ++i) e[i]+=e[i-1];
    for (usize i=1; i<=total; ++i) e[i]-=1;
    return euler_transform(e);
}

// Standard tableaux weighted by the major index.
// q^sum(i*row[i]) [n]_q! / product_cells [hook]_q.
inline Series tableau_major_index(std::span<const usize> rows,usize degree) {
    Series e(counting_detail::length(degree));
    usize off=0;
    for (usize i=1; i<rows.size(); ++i) {
        if (rows[i]>rows[i-1]) throw std::invalid_argument("tableau row order");
        if (off>degree || rows[i]>(degree-off)/i) off=degree+1;
        else if (off<=degree) off+=i*rows[i];
    }
    if (off>degree) return e;
    // Only hooks <= degree-off can contribute. The short rows below
    // the top one bound the number of columns needing stored heights.
    const usize d=degree-off;
    e.resize(d+1);
    std::vector<usize> below(rows.size()>1 ? rows[1] : 0);
    usize total=0;
    for (usize i=rows.size(); i--;) {
        const usize w=rows[i];
        total+=std::min(d-total,w);
        for (usize j=w-std::min(w,d); j<w; ++j) {
            const usize hook=w-j+(j<below.size() ? below[j] : 0);
            if (hook<=d) e[hook]+=1;
        }
        if (i) for (usize j=0; j<w; ++j) ++below[j];
    }
    for (usize i=1; i<=total; ++i) e[i]-=1;
    return euler_transform(e)<<off;
}
} // namespace eez::daily::fps998
