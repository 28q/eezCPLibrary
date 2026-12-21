#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/EulerProduct.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/EulerProduct.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Capped Euler products G=product_i (1+z+...+z^cap)^multiplicity,
// z=x^weight, in an exact field with n! nonzero, modulo x^(n+1).
// Conv computes a full linear convolution of nonempty vectors.
template<class F,class Conv>
class EulerProduct {
public:
    struct Factor { int weight; std::uint64_t cap; F multiplicity; };
    struct Response { F multiplicity, usage; };

private:
    using V=std::vector<F>;
    int n_;
    std::vector<Factor> factors_;
    Conv conv_;
    V inv_, g_;

    static V inverses(int n) {
        if (n<0) throw std::invalid_argument("EulerProduct negative degree");
        if (n>INT_MAX/4) throw std::length_error("EulerProduct degree");
        V a(n+1,F(1));
        for (int i=1;i<=n;++i) a[i]=a[i-1]*F(i);
        if (a[n]==F(0)) throw std::domain_error("EulerProduct characteristic");
        F x=a[n].inv();
        for (int i=n;i>0;--i) {
            a[i]=a[i-1]*x;
            x=x*F(i);
        }
        return a;
    }
    static V product(const V& a,const V& b,const Conv& conv) {
        V c=conv(a,b);
        if (c.size()!=a.size()+b.size()-1)
            throw std::invalid_argument("EulerProduct convolution length");
        return c;
    }
    // Extend g*h=1 mod x^k to precision s<=2k.
    static void extend(const V& g,V& h,int s,const Conv& conv) {
        int k=int(h.size());
        V r=product(V(g.begin(),g.begin()+s),h,conv);
        V t=product(V(r.begin()+k,r.begin()+s),h,conv);
        for (int i=0;i<s-k;++i) h.push_back(F(0)-t[i]);
    }
    // Return 0 for a cutoff outside the truncation, without overflowing cap+1.
    int cutoff(const Factor& f) const {
        if (f.cap>=std::uint64_t(n_/f.weight)) return 0;
        return f.weight*(int(f.cap)+1);
    }
    void build() {
        V logd(n_+1,F(0));
        for (const auto& f : factors_) {
            if (f.weight<=0) throw std::invalid_argument("EulerProduct weight");
            if (f.weight>n_) continue;
            int b=cutoff(f);
            logd[f.weight]=logd[f.weight]+f.multiplicity;
            if (b) logd[b]=logd[b]-f.multiplicity;
        }
        // Turn unbounded exponents into x G'/G by a divisor sum.
        for (int d=n_;d>0;--d) {
            F z=F(d)*logd[d];
            logd[d]=z;
            for (int i=d+d;i<=n_;i+=d) logd[i]=logd[i]+z;
        }
        g_.assign(1,F(1));
        V inverse(1,F(1));
        for (int k=1;k<=n_;) {
            int s=std::min(2*k,n_+1);
            // Residual H*g-x*g' vanishes below k. Above k, g is
            // truncated, so the residual is exactly the tail of H*g.
            V r=product(V(logd.begin(),logd.begin()+s),g_,conv_);
            V delta=product(V(r.begin()+k,r.begin()+s),inverse,conv_);
            delta.resize(s-k,F(0));
            for (int i=k;i<s;++i) delta[i-k]=delta[i-k]*inv_[i];
            V tail=product(delta,g_,conv_);
            g_.insert(g_.end(),tail.begin(),tail.begin()+(s-k));
            if (s<=n_) extend(g_,inverse,s,conv_);
            k=s;
        }
    }

public:
    EulerProduct(int n,std::vector<Factor> factors,Conv conv)
        : n_(n), factors_(std::move(factors)), conv_(std::move(conv)), inv_(inverses(n)) {
        build();
    }

    const V& coefficients() const { return g_; }

    // Derivatives of reward dot G w.r.t. each multiplicity and each
    // marking variable z -> t_i z evaluated at t_i=1, respectively.
    std::vector<Response> pullback(const V& reward) const {
        if (reward.size()!=g_.size()) throw std::invalid_argument("EulerProduct reward size");
        V corr=product(V(reward.rbegin(),reward.rend()),g_,conv_);
        V count(n_+1,F(0)), log(n_+1,F(0));
        for (int d=1;d<=n_;++d) {
            for (int j=1,i=d;i<=n_;i+=d,++j) {
                const F& z=corr[n_-i];
                count[d]=count[d]+z;
                log[d]=log[d]+z*inv_[j];
            }
        }
        std::vector<Response> result;
        result.reserve(factors_.size());
        for (const auto& f : factors_) {
            int w=f.weight;
            if (w>n_) {
                result.push_back({F(0),F(0)});
                continue;
            }
            int b=cutoff(f);
            result.push_back({log[w]-log[b],f.multiplicity*(count[w]-F(b/w)*count[b])});
        }
        return result;
    }

    // Normalized inverse transform: G=product_d (1-x^d)^(-a[d]).
    // Returns n+1 entries, including a[0]=0, not the original capped list.
    static V factorize(const V& g,const Conv& conv) {
        if (g.empty() || !(g[0]==F(1))) throw std::invalid_argument("EulerProduct constant");
        if (g.size()-1>INT_MAX/4) throw std::length_error("EulerProduct degree");
        int n=int(g.size())-1;
        V inv=inverses(n);
        V h(1,F(1));
        for (int k=1;k<=n;k*=2) extend(g,h,std::min(2*k,n+1),conv);
        V a=g;
        for (int i=0;i<=n;++i) a[i]=a[i]*F(i);
        a=product(a,h,conv);
        a.resize(n+1,F(0));
        for (int d=1;d<=n;++d) {
            for (int j=d+d;j<=n;j+=d) a[j]=a[j]-a[d];
            a[d]=a[d]*inv[d];
        }
        return a;
    }
};

} // namespace eez::fast
