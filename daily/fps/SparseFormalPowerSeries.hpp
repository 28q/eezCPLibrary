#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SparseFormalPowerSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/SparseFormalPowerSeries.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class F>
class SparseFormalPowerSeries {
public:
    using Term=std::pair<std::size_t,F>;
    using Poly=std::vector<F>;
private:
    std::vector<Term> terms_;

    static F invert(F a) {
        if(a==F{0}) throw std::domain_error("zero sparse FPS denominator");
        const F b=[&] {
            if constexpr(requires { a.inv(); }) return a.inv();
            else return F{1}/a;
        }();
        if(!(a*b==F{1})) throw std::domain_error("nonunit sparse FPS denominator");
        return b;
    }
    static Poly inverse_integers(std::size_t n) {
        Poly t(n,F{1});
        if(n<=1) return t;
        for(std::size_t i=1;i<n;++i) t[i]=t[i-1]*static_cast<F>(i);
        auto u=invert(t.back());
        for(auto i=n-1;i>0;--i) {
            t[i]=t[i-1]*u;
            u=u*static_cast<F>(i);
        }
        return t;
    }

    F constant() const { return !terms_.empty() && !terms_.front().first ? terms_.front().second : F{0}; }

    Poly shifted_power(F alpha,F value,std::size_t n) const {
        const auto d=terms_.front().first;
        if(terms_.size()==1 || terms_[1].first-d>=n) {
            Poly g(n,F{0});g[0]=value;return g;
        }
        const auto scale=invert(terms_.front().second);
        const auto div=inverse_integers(n);
        std::vector<Term> coeff;
        std::vector<F> weighted;
        for(std::size_t j=1;j<terms_.size();++j) {
            const auto [i,x]=terms_[j];
            if(i-d>=n) break;
            coeff.push_back({i-d,x*scale});
            weighted.push_back(static_cast<F>(i-d)*(alpha+F{1}));
        }
        Poly g(n,F{0});
        g[0]=value;
        for(std::size_t i=1;i<n;++i) {
            const auto deg=static_cast<F>(i);
            F s{0};
            for(std::size_t j=0;j<coeff.size();++j) {
                const auto [q,x]=coeff[j];
                if(q>i) break;
                s=s+(weighted[j]-deg)*x*g[i-q];
            }
            g[i]=s*div[i];
        }
        return g;
    }
public:
    explicit SparseFormalPowerSeries(std::span<const Term> terms) {
        for(std::size_t i=0;i<terms.size();++i) {
            if(i && terms[i-1].first>=terms[i].first)
                throw std::invalid_argument("sparse FPS terms must strictly increase");
            if(!(terms[i].second==F{0})) terms_.push_back(terms[i]);
        }
    }

    Poly inverse(std::size_t n) const {
        if(!n) return {};
        const auto c=invert(constant());
        Poly g(n,F{0});
        g[0]=c;
        for(std::size_t i=1;i<n;++i) {
            F s{0};
            for(std::size_t j=1;j<terms_.size();++j) {
                const auto [q,x]=terms_[j];
                if(q>i) break;
                s=s+x*g[i-q];
            }
            g[i]=(F{0}-s)*c;
        }
        return g;
    }

    Poly logarithm(std::size_t n) const {
        if(!n) return {};
        if(!(constant()==F{1})) throw std::invalid_argument("sparse FPS log needs constant one");
        Poly out(n,F{0});
        if(terms_.size()==1 || terms_[1].first>=n) return out;
        const auto div=inverse_integers(n);
        Poly d(n,F{0});
        for(const auto& [q,x]:terms_) if(q && q<n) d[q]=static_cast<F>(q)*x;
        for(std::size_t i=1;i<n;++i) {
            for(std::size_t j=1;j<terms_.size();++j) {
                const auto [q,x]=terms_[j];
                if(q>=i) break;
                d[i]=d[i]-x*d[i-q];
            }
            out[i]=d[i]*div[i];
        }
        return out;
    }

    Poly exponential(std::size_t n) const {
        if(!n) return {};
        if(!(constant()==F{0})) throw std::invalid_argument("sparse FPS exp needs constant zero");
        if(terms_.empty() || terms_.front().first>=n) {
            Poly g(n,F{0});g[0]=F{1};return g;
        }
        const auto div=inverse_integers(n);
        auto coeff=terms_;
        for(auto& [q,x]:coeff) x=x*static_cast<F>(q);
        Poly g(n,F{0});
        g[0]=F{1};
        for(std::size_t i=1;i<n;++i) {
            F s{0};
            for(const auto& [q,x]:coeff) {
                if(q>i) break;
                s=s+x*g[i-q];
            }
            g[i]=s*div[i];
        }
        return g;
    }

    Poly power(std::uint64_t k,std::size_t n) const {
        if(!n) return {};
        Poly out(n,F{0});
        if(!k) { out[0]=F{1};return out; }
        if(k==1) {
            for(const auto& [q,x]:terms_) if(q<n) out[q]=x;
            return out;
        }
        if(terms_.empty()) return out;
        const auto v=terms_.front().first;
        if(v && k>(n-1)/v) return out;
        const auto shift=v?std::size_t(k)*v:0;
        F c{1},x=terms_.front().second;
        const auto alpha=static_cast<F>(k);
        while(k) {
            if(k&1) c=c*x;
            k>>=1;
            if(k) x=x*x;
        }
        auto g=shifted_power(alpha,c,n-shift);
        std::copy(g.begin(),g.end(),out.begin()+shift);
        return out;
    }

    template<class ChooseRoot>
    std::optional<Poly> square_root(std::size_t n,ChooseRoot choose) const {
        Poly out(n,F{0});
        if(terms_.empty() || terms_.front().first>=n) return out;
        const auto [v,c]=terms_.front();
        if(v&1) return std::nullopt;
        const auto s=choose(c);
        if(!s || !((*s)*(*s)==c)) return std::nullopt;
        auto g=shifted_power(invert(F{2}),*s,n-v);
        std::copy(g.begin(),g.end(),out.begin()+v/2);
        return out;
    }
};
}  // namespace eez::daily
