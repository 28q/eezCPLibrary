#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePaperCounts.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus {
namespace coefficient_detail {
using Size = std::size_t;
using U32 = std::uint32_t;
using U64 = std::uint64_t;
using Targets = std::vector<std::array<std::int64_t,6>>;
using Counts = std::vector<std::array<U32,6>>;

template<U64 M, U64 G, class F> struct Field {
    static F add(F x, F y) {
        if constexpr (sizeof(F)==4) {
            const F s=x+y;
            return s>=M ? F(s-M) : s;
        } else {
            return x>=M-y ? F(x-(M-y)) : F(x+y);
        }
    }
    static F sub(F x, F y) { return x>=y ? F(x-y) : F(x+(M-y)); }
    static F mul(F x, F y) {
        if constexpr (sizeof(F)==4) return F(U64(x)*y%M);
        else return F(__uint128_t(x)*y%M);
    }
    static F power(F a, U64 e) {
        F z=1;
        for (;e;e>>=1,a=mul(a,a)) if(e&1) z=mul(z,a);
        return z;
    }
    static F inverse_size(Size n) { return power(F(n),M-2); }
    static F root(Size n) { return power(F(G),(M-1)/n); }
    struct Plan {
        Size n;
        F scale;
        std::vector<F> w;
        explicit Plan(Size n_) : n(n_), scale(power(F(n),M-2)), w(n) {
            if ((M-1)%n) throw std::length_error("NTT axis too long");
            for (Size h=1;h<n;h*=2) {
                const F step=root(2*h);
                w[h]=1;
                for(Size j=1;j<h;++j) w[h+j]=mul(w[h+j-1],step);
            }
        }
        // DIF/DIT share the bit-reversed spectrum. Inverse root for j>0 is -w[h+(h-j)].
        void fwd(std::vector<F>& a) const {
            for(Size h=n/2;h;h/=2) for(Size k=0;k<n;k+=2*h) {
                F x=a[k], y=a[k+h]; a[k]=add(x,y); a[k+h]=sub(x,y);
                for(Size j=1;j<h;++j) {
                    x=a[k+j]; y=a[k+h+j];
                    a[k+j]=add(x,y); a[k+h+j]=mul(sub(x,y),w[h+j]);
                }
            }
        }
        void inv(std::vector<F>& a) const {
            for(Size h=1;h<n;h*=2) for(Size k=0;k<n;k+=2*h) {
                F x=a[k], y=a[k+h]; a[k]=add(x,y); a[k+h]=sub(x,y);
                for(Size j=1;j<h;++j) {
                    x=a[k+j]; y=mul(a[k+h+j],F(M-w[2*h-j]));
                    a[k+j]=add(x,y); a[k+h+j]=sub(x,y);
                }
            }
            for(F& x:a) x=mul(x,scale);
        }
        void product(std::vector<F>& a,std::vector<F>& b) const {
            fwd(a); fwd(b);
            for(Size i=0;i<n;++i) a[i]=mul(a[i],b[i]);
            inv(a);
        }
    };
};
// 998244353 has 2^23-roots; the wider field has 2^32-roots (7 is a generator).
using F998=Field<998244353ULL,3,U32>;
using FGold=Field<0xffffffff00000001ULL,7,U64>;

inline Counts direct(const std::vector<U32>& a,const std::vector<U32>& b,const Targets& target) {
    Counts ans(target.size());
    for(Size i=0;i<a.size();++i) for(Size j=0;j<b.size();++j) {
        const U64 e=U64(a[i])+b[j];
        for(Size t=0;t<6;++t) if(target[i+j][t]>=0 && e==U64(target[i+j][t])) ++ans[i+j][t];
    }
    return ans;
}

inline Counts flat(const std::vector<U32>& a,const std::vector<U32>& b,
                   const Targets& target,Size width) {
    const Size n=std::bit_ceil(target.size()*width);
    std::vector<U32> x(n),y(n);
    for(Size i=0;i<a.size();++i) x[i*width+a[i]]=1;
    for(Size j=0;j<b.size();++j) y[j*width+b[j]]=1;
    F998::Plan plan(n); plan.product(x,y);
    Counts ans(target.size());
    for(Size k=0;k<target.size();++k) for(Size t=0;t<6;++t)
        if(target[k][t]>=0 && U64(target[k][t])<width)
            ans[k][t]=x[k*width+Size(target[k][t])];
    return ans;
}

// Interpolate only the queried coefficients in the value variable. A complete
// row of the 2-D transform never has to be saved across evaluations.
template<class K,class F>
Counts streamed(const std::vector<U32>& a,const std::vector<U32>& b,const Targets& target,
                Size width) {
    const Size n=std::bit_ceil(target.size()), d=std::bit_ceil(width), mask=d-1;
    typename K::Plan plan(n);
    std::vector<F> tw(d),x(n),y(n);
    const F root=K::root(d);
    tw[0]=1;
    for(Size j=1;j<d;++j) tw[j]=K::mul(tw[j-1],root);
    std::vector<std::array<F,6>> acc(target.size());
    for(Size t=0;t<d;++t) {
        for(Size i=0;i<a.size();++i) x[i]=tw[(U64(t)*a[i])&mask];
        for(Size j=0;j<b.size();++j) y[j]=tw[(U64(t)*b[j])&mask];
        std::fill(x.begin()+a.size(),x.end(),F(0));
        std::fill(y.begin()+b.size(),y.end(),F(0));
        plan.product(x,y);
        for(Size k=0;k<target.size();++k) for(Size s=0;s<6;++s) {
            if(target[k][s]<0 || U64(target[k][s])>=width) continue;
            const Size phase=Size((U64(0)-U64(t)*U64(target[k][s]))&mask);
            acc[k][s]=K::add(acc[k][s],K::mul(x[k],tw[phase]));
        }
    }
    const F scale_d=K::inverse_size(d);
    for(auto& row:acc) for(F& v:row) v=K::mul(v,scale_d);
    if constexpr (std::is_same_v<F,U32>) return acc;
    else {
        Counts ans(target.size());
        for(Size k=0;k<ans.size();++k) for(Size t=0;t<6;++t) ans[k][t]=U32(acc[k][t]);
        return ans;
    }
}
} // namespace coefficient_detail

// [k][t] counts i+j=k with ra[i]+rb[j]=target[k][t]. Negative targets are ignored.
// Time O~((n+m)(max(ra)+max(rb)+1)),
// workspace O(n+m+max(ra)+max(rb)); every coefficient is at most min(n,m).
inline coefficient_detail::Counts count_exact(const std::vector<std::uint32_t>& ra,
        const std::vector<std::uint32_t>& rb,const coefficient_detail::Targets& target) {
    using namespace coefficient_detail;
    if(ra.empty() || rb.empty()) {
        if(!target.empty()) throw std::invalid_argument("count_exact shape");
        return {};
    }
    constexpr Size limit=Size(std::numeric_limits<int>::max());
    if(rb.size()>limit || ra.size()>limit-rb.size()+1)
        throw std::length_error("count_exact result too large");
    const Size out=ra.size()+rb.size()-1;
    if(target.size()!=out) throw std::invalid_argument("count_exact shape");
    const U64 width=U64(*std::max_element(ra.begin(),ra.end()))+
                         *std::max_element(rb.begin(),rb.end())+1;
    const Size small=std::min(ra.size(),rb.size());
    if(small<=8 || small<=width) return direct(ra,rb,target);
    // Limited flattening: linear workspace and no fixed ceiling on the problem.
    const U64 flat_limit=std::min<U64>(U64(1)<<20,std::max<U64>(8192,U64(16)*out));
    if(width<=flat_limit/out) return flat(ra,rb,target,Size(width));
    // Here width < min(n,m), so both axes fit in the indicated field. Under
    // the 998 path, out<=2^23 also guarantees every count is strictly below 998244353.
    if(out<=(Size(1)<<23)) return streamed<F998,U32>(ra,rb,target,Size(width));
    return streamed<FGold,U64>(ra,rb,target,Size(width));
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus
