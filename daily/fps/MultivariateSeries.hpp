#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/MultivariateSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/MultivariateSeries.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// Quotient by (x_0^shape[0],...,x_(k-1)^shape[k-1]). Last index varies fastest.
// Packing in bases 2*shape[i]-1 prevents coordinate carries in an ordinary product.
class MultivariateSeries {
    usize packed=1,limit=1;
    std::vector<usize> pos{0},degree{0};
    Series reciprocal{0};
    void check(const Series& a) const {
        if (a.size()!=size()) throw std::invalid_argument("box series length");
    }
    Series extend_inverse(const Series& f,const Series& g) const {
        auto correction=-mul(f,g);
        correction[0]+=2;
        return mul(g,correction);
    }
    // D=sum x_i d/dx_i acts diagonally by total degree.
    Series logarithm(Series f,const Series& inverse) const {
        for (usize i=1; i<size(); ++i) f[i]*=degree[i];
        f[0]=0;
        auto r=mul(f,inverse);
        for (usize i=1; i<size(); ++i) r[i]*=reciprocal[degree[i]];
        return r;
    }
public:
    explicit MultivariateSeries(const std::vector<usize>& shape) {
        for (usize d:shape) {
            if (!d || d>(ntt998::max_size/packed+1)/2)
                throw std::length_error("invalid or excessive box series shape");
            if (d==1) continue;
            packed*=2*d-1;
            limit+=d-1;
            const usize old=size();
            pos.resize(old*d);
            degree.resize(old*d);
            for (usize i=old; i--;) {
                const auto p=pos[i],t=degree[i];
                for (usize j=0; j<d; ++j) {
                    pos[i*d+j]=p*(2*d-1)+j;
                    degree[i*d+j]=t+j;
                }
            }
        }
        reciprocal.resize(limit);
        if (limit>1) reciprocal[1]=1;
        for (usize i=2; i<limit; ++i) reciprocal[i]=-mint(ntt998::mod/i)*reciprocal[ntt998::mod%i];
    }
    usize size() const { return pos.size(); }
    Series mul(const Series& a,const Series& b) const {
        check(a);
        check(b);
        Series x(packed/2+1),y(packed/2+1);
        for (usize i=0; i<size(); ++i) {
            x[pos[i]]=a[i];
            y[pos[i]]=b[i];
        }
        auto z=x*y;
        Series r(size());
        for (usize i=0; i<size(); ++i) r[i]=z[pos[i]];
        return r;
    }
    Series inv(const Series& f) const {
        check(f);
        Series g(size());
        g[0]=f[0].inv();
        for (usize m=1; m<limit; m*=2) g=extend_inverse(f,g);
        return g;
    }
    Series log(const Series& f) const {
        check(f);
        if (f[0]!=1) throw std::invalid_argument("box log constant");
        return logarithm(f,inv(f));
    }
    Series exp(const Series& f) const {
        check(f);
        if (f[0]!=0) throw std::invalid_argument("box exp constant");
        Series g(size()),h(size());
        g[0]=h[0]=1;
        for (usize m=1; m<limit; m*=2) {
            h=extend_inverse(g,h);
            auto delta=f-logarithm(g,h);
            delta[0]+=1;
            g=mul(g,delta);
            // Correct through total degree 2m-1, including the inverse for the next step.
            if (2*m<limit) h=extend_inverse(g,h);
        }
        return g;
    }
    // Root of a unit with prescribed constant term; no claim about nonunit roots.
    std::optional<Series> unit_root(const Series& f,std::uint64_t k,mint root_constant) const {
        check(f);
        if (!k) throw std::invalid_argument("box zeroth root");
        const mint inv_c=f[0].inv(),inv_k=mint(k).inv();
        if (root_constant.pow(k)!=f[0]) return std::nullopt;
        if (k==1) return f;
        return exp(log(f*inv_c)*inv_k)*root_constant;
    }
    std::optional<Series> unit_sqrt(const Series& f) const {
        check(f);
        if (f[0]==0) throw std::domain_error("box square root needs a unit");
        auto r=modular_sqrt_prime(f[0].val(),ntt998::mod);
        return r?unit_root(f,2,mint(*r)):std::nullopt;
    }
    Series pow(Series f,std::uint64_t k) const {
        check(f);
        Series g(size());
        g[0]=1;
        if (f[0]==0 && k>=limit) return Series(size());
        for (; k; k>>=1) {
            if (k&1) g=mul(g,f);
            if (k>1) f=mul(f,f);
        }
        return g;
    }
};
} // namespace eez::daily::fps998
