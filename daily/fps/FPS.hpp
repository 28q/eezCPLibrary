#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/FPS.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/FPS.hpp.html
#include "../convolution/ntt998.hpp"
#include "../math/ModularSquareRoots.hpp"
#include "FormalPowerSeries.hpp"
#include "SparseFormalPowerSeries.hpp"
#include "TaylorShift.hpp"
#include "RationalFunctionCoefficient.hpp"
#include <array>
#include <concepts>
#include <string_view>
#include <utility>

namespace eez::daily {

// Low coefficients first. Explicit precision is a length, including any zero padding.
template<class F = ntt998::mint, auto Conv = ntt998::convolution>
class FPS : public std::vector<F> {
    using Vec = std::vector<F>;
    using Size = std::size_t;
    using Sparse = SparseFormalPowerSeries<F>;
    static auto dense() { return FormalPowerSeries<F,decltype(Conv)>(Conv); }

    std::optional<Sparse> sparse(Size n) const {
        std::vector<typename Sparse::Term> terms;
        for (Size i=0; i<std::min(n,this->size()); ++i) if ((*this)[i]!=F(0)) {
            if (terms.size()==16) return std::nullopt;
            terms.emplace_back(i,(*this)[i]);
        }
        return Sparse(terms);
    }
    struct Support {
        std::array<Size,16> index{};
        Size count=0;
    };
    // Stop at the seventeenth term, so dense inputs usually cost just a short scan.
    static std::optional<Support> support(std::span<const F> f) {
        Support s;
        for (Size i=0; i<f.size(); ++i) if (f[i]!=F(0)) {
            if (s.count==s.index.size()) return std::nullopt;
            s.index[s.count++]=i;
        }
        return s;
    }
    FPS parity(Size bit) const {
        FPS r;
        r.reserve((size()+1-bit)/2);
        for (Size i=bit; i<size(); i+=2) r.push_back((*this)[i]);
        return r;
    }
public:
    using Vec::Vec;
    using Vec::size;
    using Vec::begin;
    using Vec::end;
    FPS() = default;
    FPS(Vec v) : Vec(std::move(v)) {}

    F coeff(Size i) const { return i<size() ? (*this)[i] : F(0); }
    void trim() { while (size() && this->back()==F(0)) this->pop_back(); }
    FPS pre(Size n) const {
        FPS r(begin(),begin()+std::min(n,size()));
        r.resize(n);
        return r;
    }
    FPS rev() const { return FPS(this->rbegin(),this->rend()); }
    FPS even() const { return parity(0); }
    FPS odd() const { return parity(1); }
    FPS operator>>(Size k) const { return FPS(begin()+std::min(size(),k),end()); }
    FPS operator<<(Size k) const {
        FPS r(k);
        r.insert(r.end(),begin(),end());
        return r;
    }
    FPS& operator+=(const FPS& g) {
        if (size()<g.size()) this->resize(g.size());
        for (Size i=0; i<g.size(); ++i) (*this)[i]+=g[i];
        return *this;
    }
    FPS& operator-=(const FPS& g) {
        if (size()<g.size()) this->resize(g.size());
        for (Size i=0; i<g.size(); ++i) (*this)[i]-=g[i];
        return *this;
    }
    FPS& operator+=(F c) {
        if (!size()) this->resize(1);
        (*this)[0]+=c;
        return *this;
    }
    FPS& operator-=(F c) { return *this+=-c; }
    FPS& operator*=(F c) { for (F& x:*this) x*=c; return *this; }
    FPS& operator/=(F c) { return *this *= c.inv(); }
    FPS& operator*=(const FPS& g) { return *this = *this * g; }
    FPS& operator/=(const FPS& g) { return *this = div(g,size()); }
    FPS operator-() const { return *this * F(-1); }
    friend FPS operator+(FPS f,const FPS& g) { f+=g; return f; }
    friend FPS operator-(FPS f,const FPS& g) { f-=g; return f; }
    friend FPS operator+(FPS f,F c) { f+=c; return f; }
    friend FPS operator+(F c,FPS f) { f+=c; return f; }
    friend FPS operator-(FPS f,F c) { f-=c; return f; }
    friend FPS operator-(F c,FPS f) { f*=F(-1); f+=c; return f; }
    friend FPS operator/(F c,const FPS& f) { return f.inv(f.size())*c; }
    friend FPS operator*(FPS f,F c) { f*=c; return f; }
    friend FPS operator*(F c,FPS f) { f*=c; return f; }
    friend FPS operator/(FPS f,F c) { f/=c; return f; }
    friend FPS operator*(const FPS& f,const FPS& g) {
        if (!f.size() || !g.size()) return {};
        return f.mul(g,f.size()+g.size()-1);
    }
    // Series division at the precision of the numerator. Polynomial division uses divmod.
    friend FPS operator/(const FPS& f,const FPS& g) { return f.div(g,f.size()); }
    FPS mul(const FPS& g,Size n) const {
        std::span<const F> a(this->data(),std::min(n,size()));
        std::span<const F> b(g.data(),std::min(n,g.size()));
        while (!a.empty() && a.back()==F(0)) a=a.first(a.size()-1);
        while (!b.empty() && b.back()==F(0)) b=b.first(b.size()-1);
        if (a.empty() || b.empty()) return FPS(n);
        if (std::min(a.size(),b.size())>32) {
            auto s=support(a);
            const bool left=bool(s);
            if (!left) s=support(b);
            if (s) {
                FPS r(n);
                auto u=left ? a : b;
                auto v=left ? b : a;
                for (Size t=0; t<s->count; ++t) {
                    const Size i=s->index[t],len=std::min(v.size(),n-i);
                    const F x=u[i];
                    for (Size j=0; j<len; ++j) r[i+j]+=(left ? x*v[j] : v[j]*x);
                }
                return r;
            }
        }
        return dense().multiply(a,b,n);
    }
    FPS div(const FPS& g,Size n) const {
        if (!n) return {};
        if (g.coeff(0)==F(0)) throw std::domain_error("zero FPS denominator");
        if (auto s=support(std::span<const F>(g.data(),std::min(n,g.size())))) {
            // g[0] is nonzero, hence its index is the first support entry.
            const F inv0=g[0].inv();
            if (inv0*g[0]!=F(1)) throw std::domain_error("nonunit FPS denominator");
            FPS r=pre(n);
            for (Size i=0; i<n; ++i) {
                for (Size j=1; j<s->count && s->index[j]<=i; ++j) {
                    auto k=s->index[j];
                    r[i]-=g[k]*r[i-k];
                }
                r[i]*=inv0;
            }
            return r;
        }
        return mul(g.inv(n),n);
    }

    FPS diff() const {
        FPS r(size() ? size()-1 : 0);
        for (Size i=1; i<size(); ++i) r[i-1]=(*this)[i]*F(i);
        return r;
    }
    FPS integral() const {
        FPS r(size()+1);
        F fact=1;
        for (Size i=1; i<=size(); ++i) { r[i]=fact; fact*=F(i); }
        F a=fact.inv();
        for (Size i=size(); i; --i) { r[i]*=a*(*this)[i-1]; a*=F(i); }
        return r;
    }
    F eval(F x) const {
        F r=0;
        for (Size i=size(); i; --i) r=r*x+(*this)[i-1];
        return r;
    }
    FPS scale(F x) const {
        FPS r=*this;
        F p=1;
        for (auto& a:r) { a*=p; p*=x; }
        return r;
    }
    FPS shift(F c) const {
        return taylor_shift<F>(*this,c,0,1,Conv,[](F x){ return x.inv(); });
    }
    FPS substitute_power(Size k) const {
        if (!size()) return {};
        if (!k) return FPS{eval(1)};
        if (size()-1>(this->max_size()-1)/k) throw std::length_error("FPS substitution");
        FPS r((size()-1)*k+1);
        for (Size i=0; i<size(); ++i) r[i*k]=(*this)[i];
        return r;
    }

    FPS inv(Size n) const {
        if (auto s=sparse(n)) return s->inverse(n);
        return dense().inverse(*this,n);
    }
    FPS log(Size n) const {
        if (auto s=sparse(n)) return s->logarithm(n);
        return dense().logarithm(*this,n);
    }
    FPS exp(Size n) const {
        if (auto s=sparse(n)) return s->exponential(n);
        return dense().exponential(*this,n);
    }
    template<std::integral I> requires (sizeof(I)<=8)
    FPS pow(I k,Size n) const {
        using U=std::uint64_t;
        if constexpr (std::signed_integral<I>)
            if (k<0) return inv(n).pow(U(0)-U(k),n);
        if (auto s=sparse(n)) return s->power(U(k),n);
        return dense().power(*this,U(k),n);
    }
    FPS pow(F alpha,Size n) const { return (log(n)*alpha).exp(n); }

    // Decimal exponent: valuation needs a saturated integer, leading coefficient
    // needs k mod (p-1), and the normalized logarithm needs k mod p.
    FPS pow(std::string_view k,Size n) const requires std::same_as<F,ntt998::mint> {
        const bool neg=k.starts_with('-');
        if (neg || k.starts_with('+')) k.remove_prefix(1);
        if (k.empty()) throw std::invalid_argument("missing FPS exponent");
        Size cap=0;
        std::uint64_t e=0;
        F a=0;
        for (char c:k) {
            if (c<'0' || c>'9') throw std::invalid_argument("bad FPS exponent");
            const unsigned d=c-'0';
            cap=cap>n/10 || (cap==n/10 && d>n%10) ? n : cap*10+d;
            e=(e*10+d)%(ntt998::mod-1);
            a=a*10+d;
        }
        if (!cap) return FPS{1}.pre(n);
        if (neg && coeff(0)==F(0)) throw std::domain_error("negative FPS power");
        Size v=0;
        while (v<std::min(size(),n) && (*this)[v]==F(0)) ++v;
        if (v==std::min(size(),n) || (v && cap>(n-1)/v)) return FPS(n);
        const Size off=v*cap;
        F lead=(*this)[v];
        FPS unit(begin()+v,begin()+std::min(size(),v+n-off));
        unit/=lead;
        return (unit.pow(neg ? -a : a,n-off)*(neg ? lead.inv() : lead).pow(e))<<off;
    }
    template<class Choose>
    std::optional<FPS> sqrt(Size n,Choose choose) const {
        if (auto s=sparse(n)) return s->square_root(n,choose);
        return dense().square_root(*this,n,choose);
    }
    std::optional<FPS> sqrt(Size n) const requires std::same_as<F,ntt998::mint> {
        return sqrt(n,[](F a)->std::optional<F> {
            if (auto r=modular_sqrt_prime(a.val(),ntt998::mod)) return F(*r);
            return std::nullopt;
        });
    }

    // Omitting the precision preserves the input length.
    FPS inv() const { return inv(size()); }
    FPS log() const { return log(size()); }
    FPS exp() const { return exp(size()); }
    template<class K> FPS pow(K k) const { return pow(k,size()); }
    std::optional<FPS> sqrt() const requires std::same_as<F,ntt998::mint> { return sqrt(size()); }

    std::pair<FPS,FPS> divmod(FPS g) const {
        g.trim();
        if (!g.size()) throw std::domain_error("zero polynomial divisor");
        FPS r=*this;
        r.trim();
        if (r.size()<g.size()) return {{},std::move(r)};
        Size n=r.size()-g.size()+1;
        FPS q=r.rev().div(g.rev(),n).rev();
        r-=q*g;
        r.trim();
        return {std::move(q),std::move(r)};
    }
    friend FPS operator%(const FPS& f,const FPS& g) { return f.divmod(g).second; }
    F nth(const FPS& denominator,std::uint64_t k) const {
        return rational_function_coefficient<F>(*this,denominator,k,F(0),Conv,[](F a){ return a.inv(); });
    }
};

namespace fps998 { using Series=FPS<ntt998::mint>; }
} // namespace eez::daily
