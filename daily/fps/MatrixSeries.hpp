#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/MatrixSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/MatrixSeries.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;
using SeriesMatrix=std::vector<std::vector<Series>>;

namespace matrix_series_detail {
inline usize columns(const SeriesMatrix& a) {
    if (a.empty() || a.front().empty()) throw std::invalid_argument("empty series matrix");
    for (const auto& row:a)
        if (row.size()!=a.front().size()) throw std::invalid_argument("ragged series matrix");
    return a.front().size();
}
inline SeriesMatrix identity(usize d,usize n) {
    SeriesMatrix a(d,std::vector<Series>(d,Series(n)));
    if (n) for (usize i=0; i<d; ++i) a[i][i][0]=1;
    return a;
}
inline SeriesMatrix inverse_constant(const SeriesMatrix& a) {
    const usize d=a.size();
    std::vector<Series> b(d,Series(2*d));
    for (usize i=0; i<d; ++i) {
        for (usize j=0; j<d; ++j) b[i][j]=a[i][j].coeff(0);
        b[i][d+i]=1;
    }
    for (usize i=0; i<d; ++i) {
        usize p=i;
        while (p<d && b[p][i]==0) ++p;
        if (p==d) throw std::domain_error("singular constant matrix");
        b[i].swap(b[p]);
        b[i]/=b[i][i];
        for (usize j=0; j<d; ++j) if (j!=i && b[j][i]!=0) b[j]-=b[i]*b[j][i];
    }
    auto g=identity(d,1);
    for (usize i=0; i<d; ++i)
        for (usize j=0; j<d; ++j) g[i][j][0]=b[i][j+d];
    return g;
}
} // namespace matrix_series_detail

inline SeriesMatrix matrix_mul(const SeriesMatrix& a,const SeriesMatrix& b,usize n) {
    const usize h=matrix_series_detail::columns(a),w=matrix_series_detail::columns(b);
    if (h!=b.size()) throw std::invalid_argument("incompatible matrix dimensions");
    SeriesMatrix r(a.size(),std::vector<Series>(w,Series(n)));
    for (usize i=0; i<a.size(); ++i)
        for (usize k=0; k<h; ++k) if (!a[i][k].empty())
            for (usize j=0; j<w; ++j) if (!b[k][j].empty())
                r[i][j]+=a[i][k].mul(b[k][j],n);
    return r;
}

inline SeriesMatrix matrix_inv(const SeriesMatrix& a,usize n) {
    const usize d=a.size();
    if (matrix_series_detail::columns(a)!=d) throw std::invalid_argument("square matrix required");
    if (!n) return matrix_series_detail::identity(d,0);
    auto g=matrix_series_detail::inverse_constant(a);
    // G <- G - G(AG-I). The error starts at degree m. Keep the factor order.
    for (usize m=1; m<n;) {
        const usize len=std::min(m,n-m);
        auto e=matrix_mul(a,g,m+len);
        for (auto& row:e) for (auto& f:row) f=f>>m;
        auto high=matrix_mul(g,e,len);
        for (usize i=0; i<d; ++i)
            for (usize j=0; j<d; ++j)
                for (auto x:high[i][j]) g[i][j].push_back(-x);
        m+=len;
    }
    return g;
}
inline SeriesMatrix matrix_solve(const SeriesMatrix& a,const SeriesMatrix& b,usize n) {
    return matrix_mul(matrix_inv(a,n),b,n);
}
inline SeriesMatrix matrix_pow(SeriesMatrix a,std::uint64_t k,usize n) {
    if (matrix_series_detail::columns(a)!=a.size()) throw std::invalid_argument("square matrix required");
    auto r=matrix_series_detail::identity(a.size(),n);
    for (; k; k>>=1) {
        if (k&1) r=matrix_mul(r,a,n);
        if (k>1) a=matrix_mul(a,a,n);
    }
    return r;
}
} // namespace eez::daily::fps998
