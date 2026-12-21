#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/RationalQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/RationalQueries.hpp.html
#include "PolynomialTools.hpp"

namespace eez::daily::fps998 {

// Bostan-Mori. Denominators depend on depth only. A batch also shares
// numerator products between queries with equal low bits.
class RationalQueries {
    using U=std::uint64_t;
    struct Query { U index; usize id; };
    Series numerator,denominator;
    std::vector<Series> reflected;

    const Series& kernel(usize depth) {
        while (reflected.size()<=depth) {
            Series q=denominator;
            if (!reflected.empty()) {
                const auto& prev=reflected.back();
                q=(prev*prev.scale(-1)).even();
            }
            reflected.push_back(q.scale(-1));
        }
        return reflected[depth];
    }
    Series level(usize depth) {
        return depth ? kernel(depth).scale(-1) : denominator;
    }
    void solve(Series p,std::span<Query> work,usize depth,Series& result) {
        if (work.empty()) return;
        p.trim();
        if (p.empty()) return;
        if (denominator.size()==1) {
            for (auto [k,id]:work) if (k<p.size()) result[id]=p[usize(k)];
            return;
        }
        U high=0;
        for (auto [k,id]:work) high=std::max(high,k);
        if (!high) {
            for (auto q:work) result[q.id]=p[0];
            return;
        }
        // Near the leaves a single prefix is cheaper than further splitting.
        if (high<=ntt998::max_size/2-1 &&
            (high<64 || (work.size()>=4 && high<=std::max(p.size(),denominator.size())))) {
            const auto prefix=p.div(level(depth),usize(high)+1);
            for (auto [k,id]:work) result[id]=prefix[usize(k)];
            return;
        }
        auto mid=std::partition(work.begin(),work.end(),[](Query q){ return !(q.index&1); });
        const usize cut=usize(mid-work.begin());
        for (auto& q:work) q.index>>=1;
        p*=kernel(depth);
        if (cut) solve(p.even(),work.first(cut),depth+1,result);
        if (cut<work.size()) solve(p.odd(),work.subspan(cut),depth+1,result);
    }
public:
    RationalQueries(Series p,Series q) : numerator(std::move(p)),denominator(std::move(q)) {
        numerator.trim();
        denominator.trim();
        if (!denominator.coeff(0).val()) throw std::invalid_argument("zero denominator constant");
        const mint inv=denominator[0].inv();
        numerator*=inv;
        denominator*=inv;
    }

    Series batch(std::span<const U> indices) {
        Series result(indices.size());
        if (indices.empty()) return result;
        std::vector<Query> work;
        work.reserve(indices.size());
        for (usize i=0; i<indices.size(); ++i) work.push_back({indices[i],i});
        solve(numerator,work,0,result);
        return result;
    }
    mint nth(U k) { return batch(std::span<const U>(&k,1))[0]; }

    // Return the generating function with coefficients a[2^bits*i+offset].
    Fraction section(unsigned bits,U offset) {
        if (bits>64 || (bits<64 && (offset>>bits)))
            throw std::invalid_argument("offset outside section");
        auto p=numerator;
        for (unsigned i=0; i<bits && !p.empty(); ++i) {
            p*=kernel(i);
            p=offset&1 ? p.odd() : p.even();
            p.trim();
            offset>>=1;
        }
        if (p.empty()) return {{},{1}};
        return {std::move(p),level(bits)};
    }
    Series window(U start,usize count) const {
        return rational_window(numerator,denominator,start,count);
    }
};

inline Series rational_coefficients(Series p,Series q,std::span<const std::uint64_t> indices) {
    return RationalQueries(std::move(p),std::move(q)).batch(indices);
}

// a[t] = sum_j c[j]*a[t-1-j] once t >= c.size().
inline RationalQueries recurrence_queries(const Series& initial,const Series& c) {
    if (c.empty() || initial.size()!=c.size())
        throw std::invalid_argument("recurrence length");
    const Series q=Series{1}-(c<<1);
    return RationalQueries(initial.mul(q,c.size()),q);
}
} // namespace eez::daily::fps998
