#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/CountingSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/CountingSeries.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

namespace counting_detail {
inline usize length(usize n) {
    if (n>=ntt998::max_size/2) throw std::length_error("counting series degree");
    return n+1;
}
inline Series factorial(usize n,bool inverse) {
    Series a(length(n),1);
    for (usize i=1; i<=n; ++i) a[i]=a[i-1]*i;
    if (inverse) {
        a[n]=a[n].inv();
        for (usize i=n; i; --i) a[i-1]=a[i]*i;
    }
    return a;
}
inline void check(const Series& f) {
    if (f.coeff(0)!=0) throw std::invalid_argument("expected zero constant");
}
} // namespace counting_detail

inline Series to_egf(Series f) {
    if (f.empty()) return f;
    auto a=counting_detail::factorial(f.size()-1,true);
    for (usize i=0; i<f.size(); ++i) f[i]*=a[i];
    return f;
}
inline Series from_egf(Series f) {
    mint a=1;
    for (usize i=1; i<f.size(); ++i) f[i]*=(a*=i);
    return f;
}

// Sum d*a[d] over the divisors of each index, then integrate the log derivative.
inline Series euler_transform(const Series& a) {
    if (a.empty()) return {};
    counting_detail::check(a);
    Series d(a.size()-1);
    for (usize i=1; i<a.size(); ++i) if (a[i]!=0) {
        const mint x=a[i]*i;
        for (usize j=i; j<a.size(); j+=i) d[j-1]+=x;
    }
    return d.integral().exp(a.size());
}
inline Series inverse_euler_transform(const Series& f) {
    if (f.empty()) return {};
    Series d=f.log(f.size()).diff();
    for (usize i=1; i<=d.size(); ++i)
        for (usize j=2*i; j<=d.size(); j+=i) d[j-1]-=d[i-1];
    return d.integral();
}
inline Series mset(const Series& a) { return euler_transform(a); }
inline Series pset(Series a) {
    // (1+x^i) = (1-x^(2i))/(1-x^i). Descend to read the original a[i].
    for (usize i=a.size()/2; i; --i) if (2*i<a.size()) a[2*i]-=a[i];
    return euler_transform(a);
}
inline Series seq(const Series& a) {
    counting_detail::check(a);
    return (Series{1}-a).inv(a.size());
}
inline Series labeled_set(const Series& a) { return a.exp(a.size()); }
inline Series labeled_cycle(const Series& a) {
    counting_detail::check(a);
    return -(Series{1}-a).log(a.size());
}
inline Series cycle(const Series& a) {
    // Burnside: sum phi(k)/k * log(1/(1-a(x^k))).
    auto b=labeled_cycle(a).diff();
    std::vector<usize> phi(a.size());
    for (usize i=1; i<a.size(); ++i) phi[i]=i;
    for (usize i=2; i<a.size(); ++i) if (phi[i]==i)
        for (usize j=i; j<a.size(); j+=i) phi[j]-=phi[j]/i;
    if (a.empty()) return {};
    Series d(a.size()-1);
    for (usize i=1; i<a.size(); ++i)
        for (usize j=1; i*j<a.size(); ++j) d[i*j-1]+=mint(phi[i])*b[j-1];
    return d.integral();
}

template<std::integral T>
Series unbounded_subset_sum_count(const std::vector<T>& w,usize s) {
    Series a(counting_detail::length(s));
    for (T x:w) {
        if (x<=0) throw std::invalid_argument("positive weights required");
        if (std::uint64_t(x)<=s) a[usize(x)]+=1;
    }
    return mset(a);
}
template<std::integral T>
Series subset_sum_count(const std::vector<T>& w,usize s) {
    Series a(counting_detail::length(s));
    mint scale=1;
    for (T x:w) {
        if (x<0) throw std::invalid_argument("negative weight");
        if (!x) scale*=2;
        else if (std::uint64_t(x)<=s) a[usize(x)]+=1;
    }
    return pset(std::move(a))*scale;
}
template<std::integral T,std::integral U>
Series bounded_subset_sum_count(const std::vector<T>& w,const std::vector<U>& cap,usize s) {
    if (w.size()!=cap.size()) throw std::invalid_argument("weight/cap size mismatch");
    Series a(counting_detail::length(s));
    mint scale=1;
    for (usize i=0; i<w.size(); ++i) {
        if (w[i]<0 || cap[i]<0) throw std::invalid_argument("negative weight or cap");
        if (!w[i]) { scale*=mint(cap[i])+1; continue; }
        auto x=std::uint64_t(w[i]),c=std::uint64_t(cap[i]);
        if (x>s) continue;
        a[x]+=1;
        if (c<s/x) a[x*(c+1)]-=1;
    }
    return euler_transform(a)*scale;
}
// Product of (skip + take*x^w). The same weights are applied to every choice.
template<std::integral T>
Series weighted_subset_sum_count(const std::vector<T>& w,usize s,mint take,mint skip=1) {
    Series count(counting_detail::length(s));
    usize total=0;
    for (T x:w) {
        if (x<0) throw std::invalid_argument("negative weight");
        if (std::uint64_t(x)<=s) count[usize(x)]+=1;
        if (total<=s) total=std::uint64_t(x)>s-total ? s+1 : total+usize(x);
    }
    if (skip==0) {
        Series r(s+1);
        if (total<=s) r[total]=take.pow(w.size());
        return r;
    }
    // Aggregate equal degrees in the logarithmic derivative.
    const mint z=take*skip.inv();
    mint scale=skip.pow(w.size());
    for (T x:w) if (!x) scale*=1+z;
    Series d(s);
    for (usize i=1; i<=s; ++i) if (count[i]!=0) {
        mint term=count[i]*i*z;
        for (usize j=i; j<=s; j+=i) {
            d[j-1]+=term;
            term*=-z;
        }
    }
    return d.integral().exp(s+1)*scale;
}
inline Series partition_numbers(usize n) {
    Series a(counting_detail::length(n),1);
    a[0]=0;
    return mset(a);
}
inline Series bell_numbers(usize n) {
    auto a=counting_detail::factorial(n,true);
    a[0]=0;
    return from_egf(labeled_set(a));
}

// Rising factorial R_(2m)(x) = R_m(x) R_m(x+m).
inline Series stirling_first_row(usize n,bool signed_first=false) {
    counting_detail::length(n);
    if (!n) return {1};
    const usize m=n/2;
    auto a=stirling_first_row(m);
    a*=a.shift(m);
    if (n%2) a=(a<<1)+a*mint(n-1);
    if (signed_first)
        for (usize i=0; i<=n; ++i) if ((n-i)%2) a[i]=-a[i];
    return a;
}
inline Series stirling_second_row(usize n) {
    auto a=counting_detail::factorial(n,true),b=a;
    for (usize i=0; i<=n; ++i) {
        a[i]*=mint(i).pow(n);
        if (i%2) b[i]=-b[i];
    }
    return a.mul(b,n+1);
}
inline Series stirling_first_column(usize n,usize k,bool signed_first=false) {
    const auto len=counting_detail::length(n);
    if (k>n) return Series(len);
    auto f=-Series{1,-1}.log(len);
    auto r=from_egf(f.pow(k,len)*counting_detail::factorial(k,true)[k]);
    if (signed_first)
        for (usize i=0; i<=n; ++i) if (i%2 != k%2) r[i]=-r[i];
    return r;
}
inline Series stirling_second_column(usize n,usize k) {
    const auto len=counting_detail::length(n);
    if (k>n) return Series(len);
    auto f=counting_detail::factorial(n,true);
    f[0]=0;
    return from_egf(f.pow(k,len)*counting_detail::factorial(k,true)[k]);
}
} // namespace eez::daily::fps998
