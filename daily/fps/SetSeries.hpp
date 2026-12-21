#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SetSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/SetSeries.hpp.html
#include "../convolution/subset_convolution.hpp"
#include "FPS.hpp"

namespace eez::daily::fps998::sets {
using ntt998::mint;
using ntt998::usize;

inline usize variables(const Series& f) {
    if (!std::has_single_bit(f.size())) throw std::invalid_argument("expected 2^n entries");
    return std::bit_width(f.size())-1;
}
inline Series mul(const Series& f,const Series& g) {
    variables(f);
    return subset_convolution<mint>(f,g);
}

namespace detail {
// At width h, rows[j] holds the j-th derivative of the outer function
// evaluated on the first h masks. Adjoining a square-zero variable z uses
// G^(j)(a+zb)=G^(j)(a)+zb*G^(j+1)(a). Increasing j preserves row j+1.
inline Series evaluate(const Series& f,const Series& derivatives) {
    const usize n=variables(f);
    if (derivatives.size()!=n+1) throw std::invalid_argument("derivative count");
    std::vector<Series> rows;
    for (mint c:derivatives) rows.push_back({c});
    for (usize h=1; h<f.size(); h*=2) {
        Series b(f.begin()+h,f.begin()+2*h);
        for (usize j=0; j+1<rows.size(); ++j) {
            auto top=mul(b,rows[j+1]);
            rows[j].insert(rows[j].end(),top.begin(),top.end());
        }
        rows.pop_back();
    }
    return std::move(rows.front());
}

// Transpose with respect to the initial derivatives. Reversing mask order
// complements all bits and turns subset correlation into subset convolution.
inline Series transpose(const Series& f,const Series& w) {
    variables(f);
    if (f.size()!=w.size()) throw std::invalid_argument("set weights length");
    std::vector<Series> rows{w};
    for (usize h=f.size()/2; h; h/=2) {
        Series b(f.begin()+h,f.begin()+2*h);
        rows.emplace_back(h);
        for (usize j=rows.size()-1; j>0; --j) {
            auto& r=rows[j-1];
            Series high(r.rbegin(),r.rbegin()+h);
            r.resize(h);
            rows[j]+=mul(b,high).rev();
        }
    }
    Series result;
    for (const auto& row:rows) result.push_back(row[0]);
    return result;
}
inline void zero(const Series& f) {
    variables(f);
    if (f[0]!=0) throw std::invalid_argument("expected zero empty-set weight");
}
} // namespace detail

inline Series partitions(const Series& block,const Series& by_count) {
    detail::zero(block);
    return detail::evaluate(block,by_count);
}
inline Series partition_projection(const Series& block,const Series& reward) {
    detail::zero(block);
    return detail::transpose(block,reward);
}
inline Series partition_profile(const Series& block) {
    detail::zero(block);
    Series w(block.size());
    w.back()=1;
    return detail::transpose(block,w);
}
inline Series exp(const Series& f) {
    detail::zero(f);
    // Every derivative is the same. Keep just one row.
    Series r{1};
    for (usize h=1; h<f.size(); h*=2) {
        auto top=mul(r,Series(f.begin()+h,f.begin()+2*h));
        r.insert(r.end(),top.begin(),top.end());
    }
    return r;
}
inline Series log(const Series& f) {
    const usize n=variables(f);
    if (f[0]!=1) throw std::invalid_argument("expected empty-set weight one");
    Series d(n+1);
    if (n) d[1]=1;
    for (usize i=2; i<=n; ++i) d[i]=-d[i-1]*(i-1);
    return detail::evaluate(f,d);
}
inline Series inv(const Series& f) {
    const usize n=variables(f);
    Series d(n+1);
    d[0]=f[0].inv();
    for (usize i=1; i<=n; ++i) d[i]=-d[i-1]*i*d[0];
    return detail::evaluate(f,d);
}
inline Series pow(const Series& f,std::uint64_t k) {
    usize n=variables(f);
    Series d(n+1);
    mint falling=1;
    for (usize j=0; j<=n && j<=k; ++j) {
        d[j]=falling*f[0].pow(k-j);
        falling*=mint(k-j);
    }
    return detail::evaluate(f,d);
}
inline Series compose(const Series& polynomial,const Series& f) {
    const usize n=variables(f);
    Series d=f[0]==0 ? polynomial.pre(n+1) : polynomial.shift(f[0]).pre(n+1);
    mint fact=1;
    for (usize j=1; j<=n; ++j) d[j]*=(fact*=j);
    return detail::evaluate(f,d);
}
inline Series power_projection(const Series& f,const Series& reward,usize count) {
    auto p=detail::transpose(f,reward);
    if (count>ntt998::max_size/2) throw std::length_error("projection count");
    if (!count) return {};
    if (f[0]==0) {
        mint fact=1;
        for (usize j=1; j<p.size(); ++j) p[j]*=(fact*=j);
        return p.pre(count);
    }
    // For the k-th power, d[j]=k!/(k-j)! * f[0]^(k-j).
    Series tail(count,1);
    for (usize j=1; j<count; ++j) tail[j]=tail[j-1]*j;
    mint t=tail.back().inv();
    for (usize j=count-1; j>0; --j) { tail[j]=t; t*=j; }
    auto r=p.mul(tail.scale(f[0]),count);
    mint fact=1;
    for (usize j=1; j<count; ++j) r[j]*=(fact*=j);
    return r;
}
} // namespace eez::daily::fps998::sets
