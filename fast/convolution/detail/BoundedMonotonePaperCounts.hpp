#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePaperCounts.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html
#include <algorithm>
#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)
#include <immintrin.h>
#endif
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
// Fixed-root multiply: w_sh=floor(w*2^32/p).  For x<2^32,
// x*w-floor(x*w_sh/2^32)*p is the exact residue in [0,2p).
// Store one half-open set of twiddle powers for both transform signs. DIT
// with the forward roots reverses coefficient order; undo that at the end.
struct F998:Field<998244353ULL,3,U32> {
    static constexpr U32 p=998244353,two_p=2*p;
    static U32 fm(U32 x,U32 w,U32 s) {
        return x*w-U32(U64(x)*s>>32)*p;
    }
    static U32 reduce(U32 x){return std::min(x,x-two_p);}
    struct Plan{
        Size n;
        U32 scale;
        std::vector<U32> w,sh;
        explicit Plan(Size len):n(len),scale(inverse_size(len)),w(n),sh(n){
            if(!std::has_single_bit(n)||n>(Size(1)<<23))throw std::length_error("NTT axis too long");
            for(Size h=1;h<n;h*=2){
                U32 root_w=root(2*h);w[h]=1;
                for(Size j=1;j<h;++j)w[h+j]=mul(w[h+j-1],root_w);
                for(Size j=0;j<h;++j)sh[h+j]=U32((U64(w[h+j])<<32)/p);
            }
        }
#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)
        static __m256i fv(__m256i x,__m256i w,__m256i s){
            const __m256i even=_mm256_mul_epu32(x,s);
            const __m256i odd=_mm256_mul_epu32(_mm256_srli_epi64(x,32),_mm256_srli_epi64(s,32));
            const __m256i hi=_mm256_blend_epi32(_mm256_srli_epi64(even,32),odd,0xaa);
            return _mm256_sub_epi32(_mm256_mullo_epi32(x,w),_mm256_mullo_epi32(hi,_mm256_set1_epi32(p)));
        }
#endif
        template<bool Inverse> void stage(U32* a,Size h) const{
            if(h==1){
                for(Size i=0;i<n;i+=2){U32 x=a[i],y=a[i+1];a[i]=reduce(x+y);a[i+1]=reduce(x+two_p-y);}
                return;
            }
            for(Size k=0;k<n;k+=2*h){
                U32* l=a+k;U32* r=l+h;Size j=0;
#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)
                const __m256i P2=_mm256_set1_epi32(two_p);
                for(;j+8<=h;j+=8){
                    auto X=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(l+j));
                    auto Y=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(r+j));
                    auto W=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(w.data()+h+j));
                    auto S=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(sh.data()+h+j));
                    if constexpr(Inverse) Y=fv(Y,W,S);
                    auto U=_mm256_add_epi32(X,Y);
                    auto V=_mm256_sub_epi32(_mm256_add_epi32(X,P2),Y);
                    U=_mm256_min_epu32(U,_mm256_sub_epi32(U,P2));
                    if constexpr(Inverse)V=_mm256_min_epu32(V,_mm256_sub_epi32(V,P2));else V=fv(V,W,S);
                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(l+j),U);
                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(r+j),V);
                }
#endif
                for(;j<h;++j){
                    U32 X=l[j],Y=r[j];
                    if constexpr(Inverse)Y=fm(Y,w[h+j],sh[h+j]);
                    l[j]=reduce(X+Y);
                    if constexpr(Inverse)r[j]=reduce(X+two_p-Y);
                    else r[j]=fm(X+two_p-Y,w[h+j],sh[h+j]);
                }
            }
        }
        void product(std::vector<U32>& a,std::vector<U32>& b) const {
            for(Size h=n/2;h;h/=2){stage<false>(a.data(),h);stage<false>(b.data(),h);}
            for(Size i=0;i<n;++i)a[i]=mul(a[i],b[i]);
            for(Size h=1;h<n;h*=2)stage<true>(a.data(),h);
            for(auto& x:a)x=mul(x,scale);
            std::reverse(a.begin()+1,a.end());
        }
    };
};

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
// Refine tests only the consecutive targets 2*prev[k] and 2*prev[k]+1
// modulo q (the third value is automatic). Pack both counts per diagonal.
using ResidueCounts=std::vector<std::array<U32,2>>;
#if (defined(__GNUC__) || defined(__clang__)) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)
#if defined(__AVX512BW__) && defined(__AVX512F__)
inline constexpr Size residue_bytes=64;
#elif defined(__AVX2__)
inline constexpr Size residue_bytes=32;
#else
inline constexpr Size residue_bytes=16;
#endif
template<class T> struct Lane;
#define EEZ_MINPLUS_LANE(T) template<> struct Lane<T> { typedef T V __attribute__((vector_size(residue_bytes))); };
EEZ_MINPLUS_LANE(std::uint8_t)
EEZ_MINPLUS_LANE(std::uint16_t)
EEZ_MINPLUS_LANE(U32)
#undef EEZ_MINPLUS_LANE
#endif

template<class T,bool Pow2>
ResidueCounts direct_residue2(const std::vector<U32>& a,const std::vector<U32>& b,
                             const std::vector<U64>& prev,U64 q) {
    const Size n=a.size(),m=b.size();
    std::vector<T> x(a.begin(),a.end()), y(b.rbegin(),b.rend());
    ResidueCounts ans(prev.size());
    const T qm=T(q-1),qt=T(q);
    for(Size k=0;k<prev.size();++k) {
        const Size lo=k>=m?k-m+1:0, hi=std::min(n,k+1), off=m-1+lo-k;
        const T r=T(Pow2 ? ((2*prev[k])&qm) : U64((__uint128_t(2)*prev[k])%q));
        const T s=r==qm ? 0 : T(r+1);
        Size i=0,len=hi-lo;
        auto& z=ans[k];
#if (defined(__GNUC__) || defined(__clang__)) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)
        using V=typename Lane<T>::V;
        constexpr Size w=sizeof(V)/sizeof(T);
        while(len-i>=w) {
            // Never permit a lane to wrap in the byte representation.
            const Size blocks=std::min<Size>((len-i)/w, 255);
            V p{},v{};
            for(Size h=0;h<blocks;++h,i+=w){
                V X,Y; __builtin_memcpy(&X,x.data()+lo+i,sizeof(V)); __builtin_memcpy(&Y,y.data()+off+i,sizeof(V));
                V sum=X+Y;
                if constexpr(Pow2) sum &= qm;
                else sum -= V(X>(qm-Y)) & qt; // preserve unsigned lane type on Clang
                p-=V(sum==r);v-=V(sum==s);
            }
            for(Size h=0;h<w;++h){z[0]+=p[h];z[1]+=v[h];}
        }
#endif
        for(;i<len;++i){
            T X=x[lo+i],Y=y[off+i];
            T sum=T(X+Y);
            if constexpr(Pow2) sum &= qm;
            else if(X>qm-Y) sum=T(sum-qt);
            z[0]+=sum==r; z[1]+=sum==s;
        }
    }
    return ans;
}

// Evaluate A(z,y)B(z,y) in y^q=1. Each diagonal retains *two* adjacent
// inverse-DFT coefficients. Only power-of-two q reaches this implementation.
template<class K,class F>
ResidueCounts cyclic_residue2(const std::vector<U32>& a,const std::vector<U32>& b,
                             const std::vector<U64>& prev,Size q) {
    const Size out=prev.size(),n=std::bit_ceil(out),mask=q-1;
    typename K::Plan plan(n);
    std::vector<F> tw(q),x(n),y(n);
    tw[0]=1;const F g=K::root(q);
    for(Size i=1;i<q;++i)tw[i]=K::mul(tw[i-1],g);
    std::vector<std::array<F,2>> acc(out);
    std::vector<U32> r(out);
    for(Size k=0;k<out;++k)r[k]=U32((U64(0)-2*prev[k])&mask);
    // y=1 gives the triangular number of index pairs, no convolution.
    for(Size k=0;k<out;++k) {
        F len=F(std::min(a.size(),k+1)-(k>=b.size()?k-b.size()+1:0));
        acc[k]={len,len};
    }
    for(Size h=1;h<q;++h) {
        for(Size i=0;i<a.size();++i)x[i]=tw[(U64(h)*a[i])&mask];
        for(Size j=0;j<b.size();++j)y[j]=tw[(U64(h)*b[j])&mask];
        std::fill(x.begin()+a.size(),x.end(),F(0)); std::fill(y.begin()+b.size(),y.end(),F(0));
        plan.product(x,y);
        const F step=tw[(-h)&mask];
        for(Size k=0;k<out;++k){
            F u=K::mul(x[k],tw[(U64(h)*r[k])&mask]);acc[k][0]=K::add(acc[k][0],u);
            acc[k][1]=K::add(acc[k][1],K::mul(u,step));
        }
    }
    const F scale=K::inverse_size(q);
    ResidueCounts ans(out);
    for(Size k=0;k<out;++k)ans[k]={U32(K::mul(acc[k][0],scale)),U32(K::mul(acc[k][1],scale))};
    return ans;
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
// Internal refine kernel. Inputs a,b are canonical residues in [0,q), with
// n+m-1 <= INT_MAX. No retained coefficient ever exceeds min(n,m).
inline coefficient_detail::ResidueCounts count_residue2(const std::vector<std::uint32_t>& a,
        const std::vector<std::uint32_t>& b,const std::vector<std::uint64_t>& prev,std::uint64_t q) {
    using namespace coefficient_detail;
    if(!q || a.empty() || b.empty() || a.size()+b.size()-1!=prev.size())
        throw std::invalid_argument("count_residue2 shape");
    if(q==1) {
        ResidueCounts ans(prev.size());
        for(Size k=0;k<prev.size();++k){const U32 len=U32(std::min(a.size(),k+1)-(k>=b.size()?k-b.size()+1:0));ans[k]={len,len};}
        return ans;
    }
    const bool pow2=std::has_single_bit(q);
    const Size small=std::min(a.size(),b.size());
    // Measured packed scans; the explicit budget retains O~((n+m)*q).
    if(__uint128_t(small)<=__uint128_t(48)*q*std::bit_width(prev.size())) {
        if(q<=256) return pow2?direct_residue2<std::uint8_t,true>(a,b,prev,q):direct_residue2<std::uint8_t,false>(a,b,prev,q);
        if(q<=65536)return pow2?direct_residue2<std::uint16_t,true>(a,b,prev,q):direct_residue2<std::uint16_t,false>(a,b,prev,q);
        if(q<=(U64(1)<<32))return pow2?direct_residue2<U32,true>(a,b,prev,q):direct_residue2<U32,false>(a,b,prev,q);
    }
    if(pow2 && q<small) {
        if(prev.size()<=(Size(1)<<23))return cyclic_residue2<F998,U32>(a,b,prev,Size(q));
        return cyclic_residue2<FGold,U64>(a,b,prev,Size(q));
    }
    Targets target(prev.size());
    for(Size k=0;k<prev.size();++k) {
        target[k].fill(-1);
        for(Size t=0;t<2;++t) {
            U64 r=U64((__uint128_t(2)*prev[k]+t)%q);
            constexpr U64 max_sum=2*U64(UINT32_MAX);
            if(r<=max_sum){
                target[k][t]=std::int64_t(r);
                if(q<=max_sum-r)target[k][t+2]=std::int64_t(r+q);
            }
        }
    }
    auto dense=count_exact(a,b,target);ResidueCounts ans(prev.size());
    for(Size k=0;k<prev.size();++k)ans[k]={dense[k][0]+dense[k][2],dense[k][1]+dense[k][3]};
    return ans;
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus
