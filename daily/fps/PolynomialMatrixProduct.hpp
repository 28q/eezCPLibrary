#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialMatrixProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialMatrixProduct.hpp.html
#include "ConsecutiveSampleShift.hpp"
#include "MatrixSeries.hpp"
#include "PointPlan.hpp"

namespace eez::daily::fps998 {
namespace matrix_product_detail {
using Mat=std::vector<Series>;
inline Mat identity(usize d) {
    Mat r(d,Series(d));
    for (usize i=0; i<d; ++i) r[i][i]=1;
    return r;
}
inline Mat multiply(const Mat& a,const Mat& b) {
    const usize d=a.size();
    Mat r(d,Series(d));
    for (usize i=0; i<d; ++i) for (usize k=0; k<d; ++k) if (a[i][k]!=0)
        for (usize j=0; j<d; ++j) r[i][j]+=a[i][k]*b[k][j];
    return r;
}
inline Mat power(Mat a,std::uint64_t n) {
    auto r=identity(a.size());
    for (; n; n>>=1) {
        if (n&1) r=multiply(a,r);
        if (n>1) a=multiply(a,a);
    }
    return r;
}
inline Mat evaluate(const SeriesMatrix& a,mint t) {
    Mat r(a.size(),Series(a.size()));
    for (usize i=0; i<a.size(); ++i)
        for (usize j=0; j<a.size(); ++j) r[i][j]=a[i][j].eval(t);
    return r;
}
inline Series shift(std::span<const mint> y,mint offset,usize count) {
    return consecutive_sample_shift<mint>(y,offset,count,0,1,ntt998::convolution,
                                          [](mint t){ return t.inv(); });
}

inline Mat prefix(const SeriesMatrix& a,usize deg,usize n,mint first,mint step) {
    const usize d=a.size();
    Mat r=identity(d);
    if (n<=32) {
        for (usize j=0; j<n; ++j) r=multiply(evaluate(a,first+step*j),r);
        return r;
    }
    // B*deg samples suffice to cover all whole blocks.
    usize b=1;
    while (b<=(n-1)/deg/b) b*=2;
    if (deg>(ntt998::max_size/2-1)/b) throw std::length_error("matrix product block");
    const usize count=b==1 ? n : deg+1;
    Series points(count);
    for (usize i=0; i<count; ++i) points[i]=first+step*b*i;
    SeriesMatrix tab(d,std::vector<Series>(d));
    if (deg>32) {
        PointPlan plan(points);
        for (usize i=0; i<d; ++i) for (usize j=0; j<d; ++j)
            tab[i][j]=plan.evaluate(a[i][j]);
    } else {
        for (usize i=0; i<d; ++i) for (usize j=0; j<d; ++j)
            for (auto t:points) tab[i][j].push_back(a[i][j].eval(t));
    }
    // tab[i][j][t] samples a k-step block starting at index B*t.
    // Doubling needs the next block, shifted by k/B in sample coordinates.
    const auto inv_b=mint(b).inv();
    for (usize k=1; k<b; k*=2) {
        const usize len=2*k*deg+1;
        SeriesMatrix next(d,std::vector<Series>(d,Series(len)));
        for (auto& row:tab) for (auto& v:row) {
            auto tail=shift(v,mint(v.size()),len-v.size());
            v.insert(v.end(),tail.begin(),tail.end());
        }
        for (usize i=0; i<d; ++i) for (usize h=0; h<d; ++h) {
            const auto old=std::span<const mint>(tab[i][h]).first(k*deg+1);
            const auto left=shift(old,mint(k)*inv_b,len);
            for (usize j=0; j<d; ++j) for (usize t=0; t<len; ++t)
                next[i][j][t]+=left[t]*tab[h][j][t];
        }
        tab=std::move(next);
    }
    Mat block(d,Series(d));
    for (usize t=0; t<n/b; ++t) {
        for (usize i=0; i<d; ++i) for (usize j=0; j<d; ++j) block[i][j]=tab[i][j][t];
        r=multiply(block,r);
    }
    for (usize i=n/b*b; i<n; ++i) r=multiply(evaluate(a,first+step*i),r);
    return r;
}
} // namespace matrix_product_detail

// Column-vector convention: the earliest transition acts on the right.
inline std::vector<Series> polynomial_matrix_product(const SeriesMatrix& a,std::uint64_t n,
                                                     mint first=0,mint step=1) {
    namespace mp=matrix_product_detail;
    if (matrix_series_detail::columns(a)!=a.size()) throw std::invalid_argument("square matrix required");
    if (!n) return mp::identity(a.size());
    usize len=0;
    for (const auto& row:a) for (const auto& f:row) len=std::max(len,f.size());
    if (step==0 || len<=1) return mp::power(mp::evaluate(a,first),n);
    constexpr auto p=ntt998::mod;
    auto r=mp::prefix(a,len-1,n%p,first,step);
    if (n>=p) r=mp::multiply(r,mp::power(mp::prefix(a,len-1,p,first,step),n/p));
    return r;
}

// denominator(i) * u[i+r] = sum_j c[j](i)*u[i+r-1-j].
inline mint polynomial_recurrence(const Series& init,const std::vector<Series>& c,
                                  std::uint64_t n,const Series& denominator={1}) {
    const auto r=init.size();
    if (!r || c.size()!=r) throw std::invalid_argument("recurrence order");
    if (n<r) return init[n];
    const bool unit=denominator==Series{1};
    const usize d=r+!unit;
    SeriesMatrix a(d,std::vector<Series>(d));
    for (usize i=0; i<r; ++i) a[0][i]=c[i];
    for (usize i=1; i<r; ++i) a[i][i-1]=denominator;
    if (!unit) a[r][r]=denominator;
    auto m=polynomial_matrix_product(a,n-r+1);
    mint v=0;
    for (usize i=0; i<r; ++i) v+=m[0][i]*init[r-1-i];
    if (!unit) v*=m[r][r].inv();
    return v;
}
} // namespace eez::daily::fps998
