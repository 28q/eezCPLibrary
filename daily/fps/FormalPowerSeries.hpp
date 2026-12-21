#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/FormalPowerSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Convolution accepts two spans and returns their ordinary product.
template<class F,class Convolution>
class FormalPowerSeries {
public:
    using Poly=std::vector<F>;
private:
    Convolution conv_;
    static std::size_t grow(std::size_t m,std::size_t n) { return m+std::min(m,n-m); }

    static F inv_unit(F a) {
        if(a==F{0}) throw std::domain_error("zero FPS denominator");
        const F inv=[&] {
            if constexpr(requires { a.inv(); }) return a.inv();
            else return F{1}/a;
        }();
        if(!(a*inv==F{1})) throw std::domain_error("FPS denominator is not a unit");
        return inv;
    }

    static F scalar_power(F a,std::uint64_t k) {
        F r{1};
        while(k) {
            if(k&1) r=r*a;
            k>>=1;
            if(k) a=a*a;
        }
        return r;
    }

    static Poly integer_inverses(std::size_t n) {
        Poly r(n,F{1});
        if(n<=1) return r;
        for(std::size_t i=1;i<n;++i) r[i]=r[i-1]*static_cast<F>(i);
        auto inv=inv_unit(r.back());
        for(auto i=n-1;i>0;--i) {
            r[i]=r[i-1]*inv;
            inv=inv*static_cast<F>(i);
        }
        return r;
    }

    Poly log_with(std::span<const F> a,std::span<const F> divisions,std::size_t n) {
        Poly result(n,F{0});
        if(n<=1) return result;
        Poly derivative(std::min(n,a.size())-1,F{0});
        for(std::size_t i=1;i<=derivative.size();++i) derivative[i-1]=a[i]*static_cast<F>(i);
        const auto prod=multiply(derivative,inverse(a,n-1),n-1);
        for(std::size_t i=1;i<n;++i) result[i]=prod[i-1]*divisions[i];
        return result;
    }

    Poly exp_with(std::span<const F> a,std::span<const F> divisions,std::size_t n) {
        Poly g{F{1}},h{F{1}};
        while(g.size()<n) {
            const auto m=g.size(),next=grow(m,n),len=next-m;
            // g = exp(a) mod x^m. Only the low len coefficients of 1/g
            // are needed. Reuse the previous inverse and lift its high half.
            if(h.size()<len) {
                const auto k=h.size();
                auto gh=multiply(g,h,m);
                auto high=multiply(h,std::span<const F>(gh).subspan(k),m-k);
                for(const auto& x:high) h.push_back(F{0}-x);
            }
            // D=x*d/dx. g*Da-Dg vanishes below x^m, and Dg has degree <m.
            // The high block times h is D(a-log g), shifted right by m.
            Poly da(std::min(next,a.size()),F{0});
            for(std::size_t i=1;i<da.size();++i) da[i]=a[i]*static_cast<F>(i);
            auto residual=multiply(g,da,next);
            auto correction=multiply(h,std::span<const F>(residual).subspan(m),len);
            for(std::size_t i=0;i<len;++i) correction[i]=correction[i]*divisions[m+i];
            auto high=multiply(g,correction,len);
            g.insert(g.end(),high.begin(),high.end());
        }
        return g;
    }

    static std::size_t valuation(std::span<const F> a,std::size_t n) {
        std::size_t i=0;
        for(;i<std::min(a.size(),n) && a[i]==F{0};++i) {}
        return i==std::min(a.size(),n)?n:i;
    }

public:
    explicit FormalPowerSeries(Convolution conv) : conv_(std::move(conv)) {}

    Poly multiply(std::span<const F> a,std::span<const F> b,std::size_t n) {
        if(!n || a.empty() || b.empty()) return Poly(n,F{0});
        auto c=conv_(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));
        c.resize(n,F{0});
        return c;
    }

    Poly inverse(std::span<const F> a,std::size_t n) {
        if(!n) return {};
        if(a.empty()) throw std::invalid_argument("FPS inverse needs a unit constant");
        Poly g{inv_unit(a[0])};
        while(g.size()<n) {
            const auto k=g.size(),m=grow(k,n);
            // ag = 1 + x^k e. The low k coefficients of g stay unchanged.
            auto ag=multiply(a,g,m);
            auto high=multiply(g,std::span<const F>(ag).subspan(k),m-k);
            for(const auto& x:high) g.push_back(F{0}-x);
        }
        return g;
    }

    Poly logarithm(std::span<const F> a,std::size_t n) {
        if(!n) return {};
        if(a.empty() || !(a[0]==F{1})) throw std::invalid_argument("FPS log needs constant one");
        return log_with(a,integer_inverses(n),n);
    }

    Poly exponential(std::span<const F> a,std::size_t n) {
        if(!n) return {};
        if(!a.empty() && !(a[0]==F{0})) throw std::invalid_argument("FPS exp needs constant zero");
        return exp_with(a,integer_inverses(n),n);
    }

    Poly power(std::span<const F> a,std::uint64_t k,std::size_t n) {
        Poly result(n,F{0});
        if(!n) return result;
        if(!k) { result[0]=F{1};return result; }
        if(k==1) { std::copy_n(a.begin(),std::min(n,a.size()),result.begin());return result; }
        const auto v=valuation(a,n);
        if(v==n || (v && k>(n-1)/v)) return result;
        const auto shift=v?std::size_t(k)*v:0, len=n-shift;
        const auto lead=a[v],scale=inv_unit(lead);
        const auto src=a.subspan(v,std::min(a.size()-v,len));
        Poly normalized(src.begin(),src.end());
        for(auto& x:normalized) x=x*scale;
        const auto div=integer_inverses(len);
        auto log=log_with(normalized,div,len);
        for(auto& x:log) x=x*static_cast<F>(k);
        const auto g=exp_with(log,div,len);
        const auto c=scalar_power(lead,k);
        for(std::size_t i=0;i<len;++i) result[i+shift]=g[i]*c;
        return result;
    }

    // ChooseRoot returns an optional scalar square root; either sign is valid.
    template<class ChooseRoot>
    std::optional<Poly> square_root(std::span<const F> a,std::size_t n,ChooseRoot choose) {
        Poly result(n,F{0});
        const auto v=valuation(a,n);
        if(v==n) return result;
        if(v&1) return std::nullopt;
        const auto c=choose(a[v]);
        if(!c || !((*c) * (*c)==a[v])) return std::nullopt;
        const auto half=inv_unit(F{2});
        const auto len=n-v;
        const auto src=a.subspan(v,std::min(a.size()-v,len));
        Poly g{*c};
        while(g.size()<len) {
            const auto m=grow(g.size(),len);
            auto t=multiply(src,inverse(g,m),m);
            for(std::size_t i=0;i<m;++i) t[i]=(t[i]+(i<g.size()?g[i]:F{0}))*half;
            g=std::move(t);
        }
        std::copy(g.begin(),g.end(),result.begin()+v/2);
        return result;
    }
};
}  // namespace eez::daily
