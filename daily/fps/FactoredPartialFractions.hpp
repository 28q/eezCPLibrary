#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/FactoredPartialFractions.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/FactoredPartialFractions.hpp.html
#include "PolynomialTools.hpp"
#include <bit>

namespace eez::daily::fps998 {

// P / product_i B_i^e_i = polynomial + sum_i sum_{j=1}^{e_i} numerators[i][j-1]/B_i^j.
// B_i may be nonmonic or nonsquarefree; distinct B_i must be pairwise coprime.
class FactoredPartialFractionPlan {
public:
    struct Factor { Series base; usize order; };
    struct Expansion { Series polynomial; std::vector<std::vector<Series>> numerators; };
    static constexpr usize max_degree = ntt998::max_size / 4 - 1;

private:
    struct Leaf {
        usize order, degree;
        std::vector<Series> powers; // powers[b] = B^(2^b)
        Series outside_inverse;
    };
    std::vector<Leaf> leaves_;
    std::vector<Series> products_{Series{},Series{1}};

    static Series rem(const Series& f,const Series& q) {
        return f.size()<q.size() ? f : f%q;
    }
    void build(usize v,usize l,usize r) {
        if (r-l==1) {
            const auto& a=leaves_[l];
            Series q{1};
            for (usize k=a.order;k;k&=k-1) q*=a.powers[std::countr_zero(k)];
            products_[v]=std::move(q);
            return;
        }
        const usize m=l+(r-l)/2;
        build(2*v,l,m); build(2*v+1,m,r);
        products_[v]=products_[2*v]*products_[2*v+1];
    }
    void cofactors(usize v,usize l,usize r,const Series& outside) {
        if (r-l==1) {
            auto inv=inv_mod(outside,products_[v]);
            if (!inv) throw std::invalid_argument("partial fraction bases not coprime");
            leaves_[l].outside_inverse=std::move(*inv);
            return;
        }
        const usize m=l+(r-l)/2;
        for (usize bit=0;bit<2;++bit) {
            const usize u=2*v+bit;
            const auto& q=products_[u];
            const auto t=rem(rem(outside,q)*rem(products_[u^1],q),q);
            cofactors(u,bit?m:l,bit?r:m,t);
        }
    }
    // f mod B^len, coefficient of B^t goes to the pole order (order-t).
    static void digits(const Leaf& a,Series f,usize lo,usize len,std::vector<Series>& out) {
        if (f.empty()) return;
        if (len==1 || f.size()<=a.degree) { out[a.order-1-lo]=std::move(f); return; }
        const usize h=std::bit_floor(len-1);
        const auto& q=a.powers[std::countr_zero(h)];
        if (f.size()<q.size()) { digits(a,std::move(f),lo,h,out); return; }
        auto [high,low]=f.divmod(q);
        digits(a,std::move(low),lo,h,out);
        digits(a,std::move(high),lo+h,len-h,out);
    }
    void split(usize v,usize l,usize r,const Series& f,Expansion& out) const {
        if (r-l==1) {
            const auto& a=leaves_[l];
            out.numerators[l].resize(a.order);
            digits(a,rem(f*a.outside_inverse,products_[v]),0,a.order,out.numerators[l]);
            return;
        }
        const usize m=l+(r-l)/2;
        split(2*v,l,m,rem(f,products_[2*v]),out);
        split(2*v+1,m,r,rem(f,products_[2*v+1]),out);
    }

public:
    explicit FactoredPartialFractionPlan(std::span<const Factor> factors) {
        if (factors.size()>max_degree) throw std::length_error("partial fraction factor count");
        usize total=0;
        for (const auto& b:factors) {
            Series q=b.base;
            q.trim();
            if (q.size()<2 || !b.order) throw std::invalid_argument("invalid polynomial power");
            const usize d=q.size()-1;
            if (b.order>(max_degree-total)/d) throw std::length_error("partial fraction degree");
            total+=d*b.order;
            Leaf a{b.order,d,{std::move(q)},{}};
            for (usize k=1;k<=b.order/2;k*=2) {
                auto t=a.powers.back()*a.powers.back();
                a.powers.push_back(std::move(t));
            }
            leaves_.push_back(std::move(a));
        }
        if (leaves_.empty()) return;
        products_.resize(4*leaves_.size());
        build(1,0,leaves_.size());
        cofactors(1,0,leaves_.size(),Series{1});
    }
    const Series& denominator() const { return products_[1]; }
    Expansion decompose(Series p) const {
        p.trim();
        if (p.size()>max_degree+1) throw std::length_error("partial fraction numerator degree");
        if (leaves_.empty()) return {std::move(p),{}};
        auto [poly,f]=p.divmod(denominator());
        Expansion out{std::move(poly),std::vector<std::vector<Series>>(leaves_.size())};
        split(1,0,leaves_.size(),f,out);
        return out;
    }
};

} // namespace eez::daily::fps998
