#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PrimeFieldPolynomialRoots.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PrimeFieldPolynomialRoots.hpp.html
#include "../math/ModInt.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace prime_polynomial_roots_detail {
template<std::uint32_t P>
class Arithmetic {
    using F=ModInt<P>;
    using Poly=std::vector<F>;
public:
    static void trim(Poly& a) {
        while(!a.empty()&&a.back()==F{0})a.pop_back();
    }
    static std::pair<Poly,Poly> div(Poly a,const Poly& b) {
        if(a.size()<b.size())return {{},std::move(a)};
        const F r=b.back()==F{1}?F{1}:b.back().inv();
        Poly q(a.size()-b.size()+1);
        for(std::size_t i=q.size();i-- >0;){
            const F c=a.back()*r;
            q[i]=c;
            if(c!=F{0})for(std::size_t j=0;j+1<b.size();++j)a[i+j]-=c*b[j];
            a.pop_back();
        }
        trim(a);
        return {std::move(q),std::move(a)};
    }
    static Poly gcd(Poly a,Poly b) {
        while(!b.empty()){
            auto r=div(std::move(a),b).second;
            a=std::move(b);b=std::move(r);
        }
        if(!a.empty()&&a.back()!=F{1}){
            const F r=a.back().inv();
            for(auto& c:a)c*=r;
        }
        return a;
    }
    static Poly multiply(const Poly& a,const Poly& b,const Poly& mod) {
        if(a.empty()||b.empty())return {};
        Poly c(a.size()+b.size()-1);
        if(&a==&b){
            for(std::size_t i=0;i<a.size();++i){
                c[2*i]+=a[i]*a[i];
                const F d=a[i]+a[i];
                for(std::size_t j=i+1;j<a.size();++j)c[i+j]+=d*a[j];
            }
        }else{
            for(std::size_t i=0;i<a.size();++i)
                for(std::size_t j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];
        }
        trim(c);
        return div(std::move(c),mod).second;
    }
    static Poly power(Poly a,std::uint32_t x,const Poly& mod) {
        a=div(std::move(a),mod).second;
        Poly b{1};
        while(x){
            if(x&1)b=multiply(b,a,mod);
            x>>=1;
            if(x)a=multiply(a,a,mod);
        }
        return b;
    }
};
} // namespace prime_polynomial_roots_detail

// P is a prime. Always returns exact roots; split search uses randomness.
template<std::uint32_t P,class Random>
std::vector<std::uint32_t> prime_field_polynomial_roots(std::vector<ModInt<P>> f,
                                                        Random& rng) {
    using F=ModInt<P>;
    using Arithmetic=prime_polynomial_roots_detail::Arithmetic<P>;
    using Poly=std::vector<F>;
    Arithmetic::trim(f);
    if(f.empty())throw std::invalid_argument("all residues are roots of the zero polynomial");
    std::vector<std::uint32_t> ans;
    if(f.size()==1)return ans;
    if constexpr(P<=64) {
        for(std::uint32_t a=0;a<P;++a){
            F v{0};
            for(auto i=f.size();i-- >0;)v=v*F{a}+f[i];
            if(v==F{0})ans.push_back(a);
        }
        return ans;
    }else{
        const F unit=f.back().inv();
        for(auto& c:f)c*=unit;
        auto r=Arithmetic::power(Poly{0,1},P,f);
        if(r.size()<2)r.resize(2);
        r[1]-=F{1};
        Arithmetic::trim(r);
        std::vector<Poly> stack;
        stack.push_back(Arithmetic::gcd(std::move(f),std::move(r)));
        std::uniform_int_distribution<std::uint32_t> residue(0,P-1);
        while(!stack.empty()){
            auto g=std::move(stack.back());
            stack.pop_back();
            if(g.size()<=1)continue;
            if(g.size()==2){ans.push_back((-g[0]).value());continue;}
            while(true){
                Poly a(g.size()-1);
                for(auto& v:a)v=F{residue(rng)};
                auto h=Arithmetic::power(std::move(a),(P-1)/2,g);
                if(h.empty())h.push_back(0);
                h[0]-=F{1};
                Arithmetic::trim(h);
                auto part=Arithmetic::gcd(g,std::move(h));
                if(part.size()<=1||part.size()==g.size())continue;
                auto rest=Arithmetic::div(std::move(g),part).first;
                stack.push_back(std::move(part));
                stack.push_back(std::move(rest));
                break;
            }
        }
        std::sort(ans.begin(),ans.end());
        return ans;
    }
}

} // namespace eez::daily
