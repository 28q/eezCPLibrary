#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/Analytic998.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/Analytic998.hpp.html
#include "fps998.hpp"
#include <cstdint>
#include <optional>
#include <utility>

namespace eez::fps998 {

inline constexpr usize analytic_max_size=ntt998::max_ntt_size;

namespace analytic_detail {
inline void check(usize n) {
    if(n>analytic_max_size) throw std::length_error("analytic FPS precision exceeds 2^23");
}
// All indices are units. One inverse, two sequential sweeps.
inline poly reciprocals(usize n) {
    poly r(n);
    if(n<2)return r;
    mint z=1;
    for(usize i=1;i<n;++i){r[i]=z;z*=mint(i);}
    z=z.inv();
    for(usize i=n-1;i>0;--i){r[i]*=z;z*=mint(i);}
    return r;
}
using terms=std::vector<std::pair<usize,mint>>;
inline constexpr usize sparse_cutoff=24;
inline std::span<const mint> trim(std::span<const mint> f) {
    while(!f.empty() && f.back()==mint{}) f=f.first(f.size()-1);
    return f;
}
inline terms support(std::span<const mint> a,usize limit) {
    terms s;
    for(usize j=1;j<a.size();++j) if(a[j]!=mint{}){
        s.emplace_back(j,a[j]); if(s.size()>limit)break;
    }
    return s;
}
inline poly sparse_exp(const terms& s,usize n,const poly& reciproc) {
    auto t=s;
    for(auto& [j,x]:t)x*=mint(j);
    poly g(n);g[0]=1;
    for(usize i=1;i<n;++i){
        mint sum{};
        for(auto [j,x]:t){if(j>i)break;sum+=x*g[i-j];}
        g[i]=sum*reciproc[i];
    }
    return g;
}
// For g=f^alpha, f Dg=alpha g Df gives at output i a term
// (((alpha+1)*j-i)*f[j]/f[0])*g[i-j]. At i=j the weight is alpha*j*f[j]/f[0];
// update it by a subtraction per row, instead of multiplying by j inside the loop.
inline poly sparse_power(const terms& terms,usize n,mint alpha,mint scale,mint inv_c,const poly& recip) {
    struct term {usize j;mint x,w;};
    std::vector<term> s;s.reserve(terms.size());
    for(auto [j,z]:terms){const auto x=z*inv_c;s.push_back({j,x,alpha*mint(j)*x});}
    poly g(n);g[0]=scale;
    for(usize i=1;i<n;++i){
        mint sum{};
        for(auto& v:s){if(v.j>i)break;sum+=v.w*g[i-v.j];v.w-=v.x;}
        g[i]=sum*recip[i];
    }
    return g;
}
inline poly small_product(std::span<const mint> a,std::span<const mint> b,usize n){
    auto r=ntt998::convolution(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));
    r.resize(n); return r;
}
inline poly exp_with(std::span<const mint> f,usize n,const poly& reciproc) {
    const auto sparse_limit=n<=64?n:sparse_cutoff;
    auto s=support(f,sparse_limit);
    if(s.size()<=sparse_limit)return sparse_exp(s,n,reciproc);
    constexpr usize start=64;
    auto g=sparse_exp(support(f.first(std::min(f.size(),start)),start),start,reciproc);
    g.reserve(n);
    // D=x d/dx. For a Newton lift only [m,m+t) of g*Df is needed:
    // Dg is zero there, and wraps in a length-2m cyclic product land below m.
    poly df(f.size());for(usize j=1;j<f.size();++j)df[j]=f[j]*mint(j);
    ntt998::frequency_buffer G,T;
    workspace iw;
    for(usize m=start;m<n;m*=2) {
        const usize t=std::min(m,n-m),z=2*m;
        poly e(t);
        if(t<=16) {
            for(usize j=0;j<t;++j) {
                const usize v=m+j,hi=std::min(v,df.size()-1);
                for(usize k=j+1;k<=hi;++k)e[j]+=df[k]*g[v-k];
            }
        } else {
            ntt998::forward_to(g,G,z);
            ntt998::forward_to(std::span(df).first(std::min(df.size(),m+t)),T,z);
            ntt998::pointwise_multiply(T,G);
            poly full(m+t);ntt998::inverse_to(T,full);
            std::copy_n(full.begin()+m,t,e.begin());
        }
        // e/g = x^{-m}D(f-log(g)); integrate, then apply the high correction.
        auto h=inv(g,t,iw);
        auto u=small_product(e,h,t);
        for(usize j=0;j<t;++j)u[j]*=reciproc[m+j];
        if(t<=m/2) {
            auto v=small_product(g,u,t);
            g.insert(g.end(),v.begin(),v.end());
        } else {
            ntt998::forward_to(u,T,z);
            ntt998::pointwise_multiply(T,G);
            g.resize(m+t);
            ntt998::inverse_to(T,std::span(g).subspan(m,t));
        }
    }
    return g;
}
inline poly log_with(std::span<const mint> f,usize n,const poly& reciproc) {
    auto s=support(f,n<=64?n:sparse_cutoff);
    if(s.size()<=(n<=64?n:sparse_cutoff)){
        // f D(log f)=Df. Keep coefficients of D(log f) until the final division.
        poly g(n);
        for(usize j=1;j<n;++j){
            mint v=j<f.size()?mint(j)*f[j]:mint{};
            for(auto [k,x]:s){if(k>=j)break;v-=x*g[j-k];}
            g[j]=v;
        }
        for(usize j=1;j<n;++j)g[j]*=reciproc[j];
        return g;
    }
    poly d(f.size()-1);
    for(usize j=0;j<d.size();++j)d[j]=mint(j+1)*f[j+1];
    auto r=small_product(d,inv(f,n-1),n-1);
    r.resize(n);
    for(usize j=n-1;j>0;--j)r[j]=r[j-1]*reciproc[j];
    r[0]=0; return r;
}
} // namespace analytic_detail

// Modulo 998244353, output exactly n coefficients (read missing coefficients as zero).
inline poly exp(std::span<const mint> f,usize n) {
    analytic_detail::check(n);if(!n)return {};
    f=f.first(std::min(n,f.size()));
    if(!f.empty() && f[0]!=mint{})throw std::invalid_argument("exp requires constant 0");
    f=analytic_detail::trim(f);
    if(f.empty()){poly r(n);r[0]=1;return r;}
    return analytic_detail::exp_with(f,n,analytic_detail::reciprocals(n));
}
inline poly log(std::span<const mint> f,usize n) {
    analytic_detail::check(n);if(!n)return {};
    f=f.first(std::min(n,f.size()));
    if(f.empty() || f[0]!=mint(1))throw std::invalid_argument("log requires constant 1");
    f=analytic_detail::trim(f);
    if(f.size()==1)return poly(n);
    return analytic_detail::log_with(f,n,analytic_detail::reciprocals(n));
}
inline poly pow(std::span<const mint> f,std::uint64_t k,usize n) {
    analytic_detail::check(n);if(!n)return {};
    if(!k){poly r(n);r[0]=1;return r;}
    f=f.first(std::min(n,f.size()));
    usize v=0;while(v<f.size() && f[v]==mint{})++v;
    if(v==f.size() || (v && k>(n-1)/v))return poly(n);
    if(k==1){poly r(f.begin(),f.end());r.resize(n);return r;}
    const usize shift=v*static_cast<usize>(k),len=n-shift;
    f=analytic_detail::trim(f.subspan(v,std::min(len,f.size()-v)));
    if(f.size()==1 || mint(k)==mint{}){poly r(n);r[shift]=f[0].pow(k);return r;}
    if(k==2){auto r=ntt998::square(f);r.resize(len);r.insert(r.begin(),shift,mint{});return r;}
    const auto alpha=mint(k),scale=f[0].pow(k),inv_c=f[0].inv();
    auto reciproc=analytic_detail::reciprocals(len);
    const auto cutoff=len<=64?len:analytic_detail::sparse_cutoff;
    auto s=analytic_detail::support(f,cutoff);
    poly g;
    if(s.size()<=cutoff) {
        g=analytic_detail::sparse_power(s,len,alpha,scale,inv_c,reciproc);
    } else {
        poly a(f.begin(),f.end());
        for(auto& x:a)x*=inv_c;
        auto l=analytic_detail::log_with(a,len,reciproc);
        for(auto& x:l)x*=alpha;
        g=analytic_detail::exp_with(l,len,reciproc);
        for(auto& x:g)x*=scale;
    }
    g.insert(g.begin(),shift,mint{});
    return g;
}
// Choose the sign of the first nonzero coefficient via a scalar root callback.
template<class Root>
inline std::optional<poly> sqrt(std::span<const mint> f,usize n,Root root) {
    analytic_detail::check(n);if(!n)return poly{};
    f=analytic_detail::trim(f.first(std::min(n,f.size())));
    usize v=0;while(v<f.size() && f[v]==mint{})++v;
    if(v==f.size())return poly(n);
    if(v%2)return std::nullopt;
    auto c=root(f[v]);
    if(!c || (*c)*(*c)!=f[v])return std::nullopt;
    const usize len=n-v;
    f=f.subspan(v);
    const mint inv2=mint::raw((mint::MOD+1)/2);
    if(f.size()==1){poly g(n);g[v/2]=*c;return g;}
    if(len>64){
        auto terms=analytic_detail::support(f,analytic_detail::sparse_cutoff);
        if(terms.size()<=analytic_detail::sparse_cutoff){
            auto g=analytic_detail::sparse_power(terms,len,inv2,*c,f[0].inv(),analytic_detail::reciprocals(len));
            g.insert(g.begin(),v/2,mint{});g.resize(n);return g;
        }
    }
    const mint inv2c=inv2*c->inv();
    const usize base=std::min<usize>(64,len);
    poly g;g.reserve(len);g.push_back(*c);
    for(usize i=1;i<base;++i) {
        mint a=i<f.size()?f[i]:mint{};
        for(usize j=1;j<i;++j)a-=g[j]*g[i-j];
        g.push_back(a*inv2c);
    }
    workspace iw;
    while(g.size()<len) {
        const usize m=g.size(),t=std::min(len-m,m);
        poly e(t);
        // Only [m,m+t) of g^2 contributes to the Newton correction.
        if(t<=16) {
            for(usize j=0;j<t;++j)
                for(usize k=j+1;k<m;++k)e[j]+=g[k]*g[m+j-k];
        } else {
            auto sq=ntt998::square(g);
            for(usize j=0;j<t && m+j<sq.size();++j)e[j]=sq[m+j];
        }
        for(usize j=0;j<t;++j)e[j]=((m+j<f.size()?f[m+j]:mint{})-e[j])*inv2;
        auto b=analytic_detail::small_product(e,inv(g,t,iw),t);
        g.insert(g.end(),b.begin(),b.end());
    }
    g.insert(g.begin(),v/2,mint{});g.resize(n);return g;
}
} // namespace eez::fps998
