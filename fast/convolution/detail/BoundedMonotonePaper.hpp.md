---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
    title: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
    title: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
    title: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_one_width.cpp
    title: benchmarks/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_paper.cpp
    title: benchmarks/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_periods.cpp
    title: benchmarks/bounded_monotone_periods.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_structures.cpp
    title: benchmarks/bounded_monotone_structures.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_value_dual.cpp
    title: benchmarks/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: fast/convolution/BoundedMonotoneMinPlus.hpp
    title: "\u6709\u754C\u5358\u8ABF min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_periods.cpp
    title: tests/bounded_monotone_affine_periods.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_pieces.cpp
    title: tests/bounded_monotone_affine_pieces.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_low_runs.cpp
    title: tests/bounded_monotone_low_runs.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_packed_search.cpp
    title: tests/bounded_monotone_packed_search.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_paper.cpp
    title: tests/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_parity.cpp
    title: tests/bounded_monotone_parity.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_value_dual.cpp
    title: tests/bounded_monotone_value_dual.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaper.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePaper.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotonePaper.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaper.hpp.html\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneModulusScore.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneModulusScore.hpp.html\n\
    #line 2 \"fast/convolution/detail/BoundedMonotonePaperCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html\n\
    #include <algorithm>\n#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n\
    #include <immintrin.h>\n#endif\n#include <array>\n#include <bit>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\
    \ {\nnamespace coefficient_detail {\nusing Size = std::size_t;\nusing U32 = std::uint32_t;\n\
    using U64 = std::uint64_t;\nusing Targets = std::vector<std::array<std::int64_t,6>>;\n\
    using Counts = std::vector<std::array<U32,6>>;\n\ntemplate<U64 M, U64 G, class\
    \ F> struct Field {\n    static F add(F x, F y) {\n        if constexpr (sizeof(F)==4)\
    \ {\n            const F s=x+y;\n            return s>=M ? F(s-M) : s;\n     \
    \   } else {\n            return x>=M-y ? F(x-(M-y)) : F(x+y);\n        }\n  \
    \  }\n    static F sub(F x, F y) { return x>=y ? F(x-y) : F(x+(M-y)); }\n    static\
    \ F mul(F x, F y) {\n        if constexpr (sizeof(F)==4) return F(U64(x)*y%M);\n\
    \        else return F(__uint128_t(x)*y%M);\n    }\n    static F power(F a, U64\
    \ e) {\n        F z=1;\n        for (;e;e>>=1,a=mul(a,a)) if(e&1) z=mul(z,a);\n\
    \        return z;\n    }\n    static F inverse_size(Size n) { return power(F(n),M-2);\
    \ }\n    static F root(Size n) { return power(F(G),(M-1)/n); }\n    struct Plan\
    \ {\n        Size n;\n        F scale;\n        std::vector<F> w;\n        explicit\
    \ Plan(Size n_) : n(n_), scale(power(F(n),M-2)), w(n) {\n            if ((M-1)%n)\
    \ throw std::length_error(\"NTT axis too long\");\n            for (Size h=1;h<n;h*=2)\
    \ {\n                const F step=root(2*h);\n                w[h]=1;\n      \
    \          for(Size j=1;j<h;++j) w[h+j]=mul(w[h+j-1],step);\n            }\n \
    \       }\n        // DIF/DIT share the bit-reversed spectrum. Inverse root for\
    \ j>0 is -w[h+(h-j)].\n        void fwd(std::vector<F>& a) const {\n         \
    \   for(Size h=n/2;h;h/=2) for(Size k=0;k<n;k+=2*h) {\n                F x=a[k],\
    \ y=a[k+h]; a[k]=add(x,y); a[k+h]=sub(x,y);\n                for(Size j=1;j<h;++j)\
    \ {\n                    x=a[k+j]; y=a[k+h+j];\n                    a[k+j]=add(x,y);\
    \ a[k+h+j]=mul(sub(x,y),w[h+j]);\n                }\n            }\n        }\n\
    \        void inv(std::vector<F>& a) const {\n            for(Size h=1;h<n;h*=2)\
    \ for(Size k=0;k<n;k+=2*h) {\n                F x=a[k], y=a[k+h]; a[k]=add(x,y);\
    \ a[k+h]=sub(x,y);\n                for(Size j=1;j<h;++j) {\n                \
    \    x=a[k+j]; y=mul(a[k+h+j],F(M-w[2*h-j]));\n                    a[k+j]=add(x,y);\
    \ a[k+h+j]=sub(x,y);\n                }\n            }\n            for(F& x:a)\
    \ x=mul(x,scale);\n        }\n        void product(std::vector<F>& a,std::vector<F>&\
    \ b) const {\n            fwd(a); fwd(b);\n            for(Size i=0;i<n;++i) a[i]=mul(a[i],b[i]);\n\
    \            inv(a);\n        }\n    };\n};\n// 998244353 has 2^23-roots; the\
    \ wider field has 2^32-roots (7 is a generator).\n// Fixed-root multiply: w_sh=floor(w*2^32/p).\
    \  For x<2^32,\n// x*w-floor(x*w_sh/2^32)*p is the exact residue in [0,2p).\n\
    // Store one half-open set of twiddle powers for both transform signs. DIT\n//\
    \ with the forward roots reverses coefficient order; undo that at the end.\nstruct\
    \ F998:Field<998244353ULL,3,U32> {\n    static constexpr U32 p=998244353,two_p=2*p;\n\
    \    static U32 fm(U32 x,U32 w,U32 s) {\n        return x*w-U32(U64(x)*s>>32)*p;\n\
    \    }\n    static U32 reduce(U32 x){return std::min(x,x-two_p);}\n    struct\
    \ Plan{\n        Size n;\n        U32 scale;\n        std::vector<U32> w,sh;\n\
    \        explicit Plan(Size len):n(len),scale(inverse_size(len)),w(n),sh(n){\n\
    \            if(!std::has_single_bit(n)||n>(Size(1)<<23))throw std::length_error(\"\
    NTT axis too long\");\n            for(Size h=1;h<n;h*=2){\n                U32\
    \ root_w=root(2*h);w[h]=1;\n                for(Size j=1;j<h;++j)w[h+j]=mul(w[h+j-1],root_w);\n\
    \                for(Size j=0;j<h;++j)sh[h+j]=U32((U64(w[h+j])<<32)/p);\n    \
    \        }\n        }\n#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n\
    \        static __m256i fv(__m256i x,__m256i w,__m256i s){\n            const\
    \ __m256i even=_mm256_mul_epu32(x,s);\n            const __m256i odd=_mm256_mul_epu32(_mm256_srli_epi64(x,32),_mm256_srli_epi64(s,32));\n\
    \            const __m256i hi=_mm256_blend_epi32(_mm256_srli_epi64(even,32),odd,0xaa);\n\
    \            return _mm256_sub_epi32(_mm256_mullo_epi32(x,w),_mm256_mullo_epi32(hi,_mm256_set1_epi32(p)));\n\
    \        }\n#endif\n        template<bool Inverse> void stage(U32* a,Size h) const{\n\
    \            if(h==1){\n                for(Size i=0;i<n;i+=2){U32 x=a[i],y=a[i+1];a[i]=reduce(x+y);a[i+1]=reduce(x+two_p-y);}\n\
    \                return;\n            }\n            for(Size k=0;k<n;k+=2*h){\n\
    \                U32* l=a+k;U32* r=l+h;Size j=0;\n#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n\
    \                const __m256i P2=_mm256_set1_epi32(two_p);\n                for(;j+8<=h;j+=8){\n\
    \                    auto X=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(l+j));\n\
    \                    auto Y=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(r+j));\n\
    \                    auto W=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(w.data()+h+j));\n\
    \                    auto S=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(sh.data()+h+j));\n\
    \                    if constexpr(Inverse) Y=fv(Y,W,S);\n                    auto\
    \ U=_mm256_add_epi32(X,Y);\n                    auto V=_mm256_sub_epi32(_mm256_add_epi32(X,P2),Y);\n\
    \                    U=_mm256_min_epu32(U,_mm256_sub_epi32(U,P2));\n         \
    \           if constexpr(Inverse)V=_mm256_min_epu32(V,_mm256_sub_epi32(V,P2));else\
    \ V=fv(V,W,S);\n                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(l+j),U);\n\
    \                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(r+j),V);\n\
    \                }\n#endif\n                for(;j<h;++j){\n                 \
    \   U32 X=l[j],Y=r[j];\n                    if constexpr(Inverse)Y=fm(Y,w[h+j],sh[h+j]);\n\
    \                    l[j]=reduce(X+Y);\n                    if constexpr(Inverse)r[j]=reduce(X+two_p-Y);\n\
    \                    else r[j]=fm(X+two_p-Y,w[h+j],sh[h+j]);\n               \
    \ }\n            }\n        }\n        void product(std::vector<U32>& a,std::vector<U32>&\
    \ b) const {\n            for(Size h=n/2;h;h/=2){stage<false>(a.data(),h);stage<false>(b.data(),h);}\n\
    \            for(Size i=0;i<n;++i)a[i]=mul(a[i],b[i]);\n            for(Size h=1;h<n;h*=2)stage<true>(a.data(),h);\n\
    \            for(auto& x:a)x=mul(x,scale);\n            std::reverse(a.begin()+1,a.end());\n\
    \        }\n    };\n};\n\nusing FGold=Field<0xffffffff00000001ULL,7,U64>;\n\n\
    inline Counts direct(const std::vector<U32>& a,const std::vector<U32>& b,const\
    \ Targets& target) {\n    Counts ans(target.size());\n    for(Size i=0;i<a.size();++i)\
    \ for(Size j=0;j<b.size();++j) {\n        const U64 e=U64(a[i])+b[j];\n      \
    \  for(Size t=0;t<6;++t) if(target[i+j][t]>=0 && e==U64(target[i+j][t])) ++ans[i+j][t];\n\
    \    }\n    return ans;\n}\n\ninline Counts flat(const std::vector<U32>& a,const\
    \ std::vector<U32>& b,\n                   const Targets& target,Size width) {\n\
    \    const Size n=std::bit_ceil(target.size()*width);\n    std::vector<U32> x(n),y(n);\n\
    \    for(Size i=0;i<a.size();++i) x[i*width+a[i]]=1;\n    for(Size j=0;j<b.size();++j)\
    \ y[j*width+b[j]]=1;\n    F998::Plan plan(n); plan.product(x,y);\n    Counts ans(target.size());\n\
    \    for(Size k=0;k<target.size();++k) for(Size t=0;t<6;++t)\n        if(target[k][t]>=0\
    \ && U64(target[k][t])<width)\n            ans[k][t]=x[k*width+Size(target[k][t])];\n\
    \    return ans;\n}\n\n// Interpolate only the queried coefficients in the value\
    \ variable. A complete\n// row of the 2-D transform never has to be saved across\
    \ evaluations.\ntemplate<class K,class F>\nCounts streamed(const std::vector<U32>&\
    \ a,const std::vector<U32>& b,const Targets& target,\n                Size width)\
    \ {\n    const Size n=std::bit_ceil(target.size()), d=std::bit_ceil(width), mask=d-1;\n\
    \    typename K::Plan plan(n);\n    std::vector<F> tw(d),x(n),y(n);\n    const\
    \ F root=K::root(d);\n    tw[0]=1;\n    for(Size j=1;j<d;++j) tw[j]=K::mul(tw[j-1],root);\n\
    \    std::vector<std::array<F,6>> acc(target.size());\n    for(Size t=0;t<d;++t)\
    \ {\n        for(Size i=0;i<a.size();++i) x[i]=tw[(U64(t)*a[i])&mask];\n     \
    \   for(Size j=0;j<b.size();++j) y[j]=tw[(U64(t)*b[j])&mask];\n        std::fill(x.begin()+a.size(),x.end(),F(0));\n\
    \        std::fill(y.begin()+b.size(),y.end(),F(0));\n        plan.product(x,y);\n\
    \        for(Size k=0;k<target.size();++k) for(Size s=0;s<6;++s) {\n         \
    \   if(target[k][s]<0 || U64(target[k][s])>=width) continue;\n            const\
    \ Size phase=Size((U64(0)-U64(t)*U64(target[k][s]))&mask);\n            acc[k][s]=K::add(acc[k][s],K::mul(x[k],tw[phase]));\n\
    \        }\n    }\n    const F scale_d=K::inverse_size(d);\n    for(auto& row:acc)\
    \ for(F& v:row) v=K::mul(v,scale_d);\n    if constexpr (std::is_same_v<F,U32>)\
    \ return acc;\n    else {\n        Counts ans(target.size());\n        for(Size\
    \ k=0;k<ans.size();++k) for(Size t=0;t<6;++t) ans[k][t]=U32(acc[k][t]);\n    \
    \    return ans;\n    }\n}\n// Refine tests only the consecutive targets 2*prev[k]\
    \ and 2*prev[k]+1\n// modulo q (the third value is automatic). Pack both counts\
    \ per diagonal.\nusing ResidueCounts=std::vector<std::array<U32,2>>;\n#if (defined(__GNUC__)\
    \ || defined(__clang__)) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n#if defined(__AVX512BW__)\
    \ && defined(__AVX512F__)\ninline constexpr Size residue_bytes=64;\n#elif defined(__AVX2__)\n\
    inline constexpr Size residue_bytes=32;\n#else\ninline constexpr Size residue_bytes=16;\n\
    #endif\ntemplate<class T> struct Lane;\n#define EEZ_MINPLUS_LANE(T) template<>\
    \ struct Lane<T> { typedef T V __attribute__((vector_size(residue_bytes))); };\n\
    EEZ_MINPLUS_LANE(std::uint8_t)\nEEZ_MINPLUS_LANE(std::uint16_t)\nEEZ_MINPLUS_LANE(U32)\n\
    #undef EEZ_MINPLUS_LANE\n#endif\n\ntemplate<class T,bool Pow2>\nResidueCounts\
    \ direct_residue2(const std::vector<U32>& a,const std::vector<U32>& b,\n     \
    \                        const std::vector<U64>& prev,U64 q) {\n    const Size\
    \ n=a.size(),m=b.size();\n    std::vector<T> x(a.begin(),a.end()), y(b.rbegin(),b.rend());\n\
    \    ResidueCounts ans(prev.size());\n    const T qm=T(q-1),qt=T(q);\n    for(Size\
    \ k=0;k<prev.size();++k) {\n        const Size lo=k>=m?k-m+1:0, hi=std::min(n,k+1),\
    \ off=m-1+lo-k;\n        const T r=T(Pow2 ? ((2*prev[k])&qm) : U64((__uint128_t(2)*prev[k])%q));\n\
    \        const T s=r==qm ? 0 : T(r+1);\n        Size i=0,len=hi-lo;\n        auto&\
    \ z=ans[k];\n#if (defined(__GNUC__) || defined(__clang__)) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n\
    \        using V=typename Lane<T>::V;\n        constexpr Size w=sizeof(V)/sizeof(T);\n\
    \        while(len-i>=w) {\n            // Never permit a lane to wrap in the\
    \ byte representation.\n            const Size blocks=std::min<Size>((len-i)/w,\
    \ 255);\n            V p{},v{};\n            for(Size h=0;h<blocks;++h,i+=w){\n\
    \                V X,Y; __builtin_memcpy(&X,x.data()+lo+i,sizeof(V)); __builtin_memcpy(&Y,y.data()+off+i,sizeof(V));\n\
    \                V sum=X+Y;\n                if constexpr(Pow2) sum &= qm;\n \
    \               else sum -= V(X>(qm-Y)) & qt; // preserve unsigned lane type on\
    \ Clang\n                p-=V(sum==r);v-=V(sum==s);\n            }\n         \
    \   for(Size h=0;h<w;++h){z[0]+=p[h];z[1]+=v[h];}\n        }\n#endif\n       \
    \ for(;i<len;++i){\n            T X=x[lo+i],Y=y[off+i];\n            T sum=T(X+Y);\n\
    \            if constexpr(Pow2) sum &= qm;\n            else if(X>qm-Y) sum=T(sum-qt);\n\
    \            z[0]+=sum==r; z[1]+=sum==s;\n        }\n    }\n    return ans;\n\
    }\n\n// Evaluate A(z,y)B(z,y) in y^q=1. Each diagonal retains *two* adjacent\n\
    // inverse-DFT coefficients. Only power-of-two q reaches this implementation.\n\
    template<class K,class F>\nResidueCounts cyclic_residue2(const std::vector<U32>&\
    \ a,const std::vector<U32>& b,\n                             const std::vector<U64>&\
    \ prev,Size q) {\n    const Size out=prev.size(),n=std::bit_ceil(out),mask=q-1;\n\
    \    typename K::Plan plan(n);\n    std::vector<F> tw(q),x(n),y(n);\n    tw[0]=1;const\
    \ F g=K::root(q);\n    for(Size i=1;i<q;++i)tw[i]=K::mul(tw[i-1],g);\n    std::vector<std::array<F,2>>\
    \ acc(out);\n    std::vector<U32> r(out);\n    for(Size k=0;k<out;++k)r[k]=U32((U64(0)-2*prev[k])&mask);\n\
    \    // y=1 gives the triangular number of index pairs, no convolution.\n    for(Size\
    \ k=0;k<out;++k) {\n        F len=F(std::min(a.size(),k+1)-(k>=b.size()?k-b.size()+1:0));\n\
    \        acc[k]={len,len};\n    }\n    for(Size h=1;h<q;++h) {\n        for(Size\
    \ i=0;i<a.size();++i)x[i]=tw[(U64(h)*a[i])&mask];\n        for(Size j=0;j<b.size();++j)y[j]=tw[(U64(h)*b[j])&mask];\n\
    \        std::fill(x.begin()+a.size(),x.end(),F(0)); std::fill(y.begin()+b.size(),y.end(),F(0));\n\
    \        plan.product(x,y);\n        const F step=tw[(-h)&mask];\n        for(Size\
    \ k=0;k<out;++k){\n            F u=K::mul(x[k],tw[(U64(h)*r[k])&mask]);acc[k][0]=K::add(acc[k][0],u);\n\
    \            acc[k][1]=K::add(acc[k][1],K::mul(u,step));\n        }\n    }\n \
    \   const F scale=K::inverse_size(q);\n    ResidueCounts ans(out);\n    for(Size\
    \ k=0;k<out;++k)ans[k]={U32(K::mul(acc[k][0],scale)),U32(K::mul(acc[k][1],scale))};\n\
    \    return ans;\n}\n} // namespace coefficient_detail\n\n// [k][t] counts i+j=k\
    \ with ra[i]+rb[j]=target[k][t]. Negative targets are ignored.\n// Time O~((n+m)(max(ra)+max(rb)+1)),\n\
    // workspace O(n+m+max(ra)+max(rb)); every coefficient is at most min(n,m).\n\
    inline coefficient_detail::Counts count_exact(const std::vector<std::uint32_t>&\
    \ ra,\n        const std::vector<std::uint32_t>& rb,const coefficient_detail::Targets&\
    \ target) {\n    using namespace coefficient_detail;\n    if(ra.empty() || rb.empty())\
    \ {\n        if(!target.empty()) throw std::invalid_argument(\"count_exact shape\"\
    );\n        return {};\n    }\n    constexpr Size limit=Size(std::numeric_limits<int>::max());\n\
    \    if(rb.size()>limit || ra.size()>limit-rb.size()+1)\n        throw std::length_error(\"\
    count_exact result too large\");\n    const Size out=ra.size()+rb.size()-1;\n\
    \    if(target.size()!=out) throw std::invalid_argument(\"count_exact shape\"\
    );\n    const U64 width=U64(*std::max_element(ra.begin(),ra.end()))+\n       \
    \                  *std::max_element(rb.begin(),rb.end())+1;\n    const Size small=std::min(ra.size(),rb.size());\n\
    \    if(small<=8 || small<=width) return direct(ra,rb,target);\n    // Limited\
    \ flattening: linear workspace and no fixed ceiling on the problem.\n    const\
    \ U64 flat_limit=std::min<U64>(U64(1)<<20,std::max<U64>(8192,U64(16)*out));\n\
    \    if(width<=flat_limit/out) return flat(ra,rb,target,Size(width));\n    //\
    \ Here width < min(n,m), so both axes fit in the indicated field. Under\n    //\
    \ the 998 path, out<=2^23 also guarantees every count is strictly below 998244353.\n\
    \    if(out<=(Size(1)<<23)) return streamed<F998,U32>(ra,rb,target,Size(width));\n\
    \    return streamed<FGold,U64>(ra,rb,target,Size(width));\n}\n// Internal refine\
    \ kernel. Inputs a,b are canonical residues in [0,q), with\n// n+m-1 <= INT_MAX.\
    \ No retained coefficient ever exceeds min(n,m).\ninline coefficient_detail::ResidueCounts\
    \ count_residue2(const std::vector<std::uint32_t>& a,\n        const std::vector<std::uint32_t>&\
    \ b,const std::vector<std::uint64_t>& prev,std::uint64_t q) {\n    using namespace\
    \ coefficient_detail;\n    if(!q || a.empty() || b.empty() || a.size()+b.size()-1!=prev.size())\n\
    \        throw std::invalid_argument(\"count_residue2 shape\");\n    if(q==1)\
    \ {\n        ResidueCounts ans(prev.size());\n        for(Size k=0;k<prev.size();++k){const\
    \ U32 len=U32(std::min(a.size(),k+1)-(k>=b.size()?k-b.size()+1:0));ans[k]={len,len};}\n\
    \        return ans;\n    }\n    const bool pow2=std::has_single_bit(q);\n   \
    \ const Size small=std::min(a.size(),b.size());\n    // Measured packed scans;\
    \ the explicit budget retains O~((n+m)*q).\n    if(__uint128_t(small)<=__uint128_t(48)*q*std::bit_width(prev.size()))\
    \ {\n        if(q<=256) return pow2?direct_residue2<std::uint8_t,true>(a,b,prev,q):direct_residue2<std::uint8_t,false>(a,b,prev,q);\n\
    \        if(q<=65536)return pow2?direct_residue2<std::uint16_t,true>(a,b,prev,q):direct_residue2<std::uint16_t,false>(a,b,prev,q);\n\
    \        if(q<=(U64(1)<<32))return pow2?direct_residue2<U32,true>(a,b,prev,q):direct_residue2<U32,false>(a,b,prev,q);\n\
    \    }\n    if(pow2 && q<small) {\n        if(prev.size()<=(Size(1)<<23))return\
    \ cyclic_residue2<F998,U32>(a,b,prev,Size(q));\n        return cyclic_residue2<FGold,U64>(a,b,prev,Size(q));\n\
    \    }\n    Targets target(prev.size());\n    for(Size k=0;k<prev.size();++k)\
    \ {\n        target[k].fill(-1);\n        for(Size t=0;t<2;++t) {\n          \
    \  U64 r=U64((__uint128_t(2)*prev[k]+t)%q);\n            constexpr U64 max_sum=2*U64(UINT32_MAX);\n\
    \            if(r<=max_sum){\n                target[k][t]=std::int64_t(r);\n\
    \                if(q<=max_sum-r)target[k][t+2]=std::int64_t(r+q);\n         \
    \   }\n        }\n    }\n    auto dense=count_exact(a,b,target);ResidueCounts\
    \ ans(prev.size());\n    for(Size k=0;k<prev.size();++k)ans[k]={dense[k][0]+dense[k][2],dense[k][1]+dense[k][3]};\n\
    \    return ans;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n\
    #line 9 \"fast/convolution/detail/BoundedMonotoneModulusScore.hpp\"\n#include\
    \ <utility>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\
    \ {\nnamespace score_detail {\nusing coefficient_detail::Size;\nusing coefficient_detail::U32;\n\
    using coefficient_detail::U64;\nusing W = __uint128_t;\n\nstruct Data {\n    U64\
    \ q,rem;\n    Size n,m,out;\n    U64 starts;\n    W base;\n    std::vector<U64>\
    \ a,b,l;\n    std::vector<char> fa,fb;\n    std::vector<Size> b_ends;\n    //\
    \ [0,q) residues: overflow-free even for q=UINT64_MAX.\n    static U64 addmod(U64\
    \ x,U64 y,U64 q) { return x>=q-y ? x-(q-y) : x+y; }\n    static U64 submod(U64\
    \ x,U64 y,U64 q) { return x>=y ? x-y : q-(y-x); }\n    Data(const std::vector<U64>&\
    \ A,const std::vector<U64>& B,const std::vector<U64>& prev,\n         U64 modulus,U64\
    \ bucket) :\n        q(modulus), rem(0), n(A.size()), m(B.size()), out(prev.size()),\
    \ starts(0),base(0),\n        a(n),b(m),l(out),fa(n),fb(m) {\n        if(!q ||\
    \ !bucket || !n || !m || n>Size(INT32_MAX) ||\n           m>Size(INT32_MAX)-n+1\
    \ || out!=n+m-1)\n            throw std::invalid_argument(\"modulus_score shape/parameters\"\
    );\n        U64 ac=0,bc=0;\n        for(Size i=0;i<n;++i){a[i]=A[i]%q;fa[i]=(i==0\
    \ || A[i]/bucket!=A[i-1]/bucket);ac+=fa[i];}\n        for(Size j=0;j<m;++j){b[j]=B[j]%q;fb[j]=(j+1==m\
    \ || B[j]/bucket!=B[j+1]/bucket);\n            bc+=fb[j]; if(fb[j])b_ends.push_back(j);}\n\
    \        starts=U64(n)*m-(U64(n)-ac)*(U64(m)-bc);\n        const W radius=W(4)*bucket,\
    \ window=2*radius+1;\n        rem=U64(window%q);\n        base=W(3)*starts*(window/q);\n\
    \        const U64 rad=U64(radius%q);\n        for(Size k=0;k<out;++k) l[k]=submod(U64((W(2)*prev[k])%q),rad,q);\n\
    \    }\n    // Each of the three targets is shifted by c. One extra count for\
    \ every\n    // residue in [L+c,L+c+rem) (circularly); whole periods are already\
    \ in base.\n    U64 direct() const {\n        U64 res=0;\n        auto add=[&](Size\
    \ i,Size j){\n            U64 x=submod(addmod(a[i],b[j],q),l[i+j],q);\n      \
    \      for(int c=0;c<3;++c){res+=x<rem; x=x ? x-1 : q-1;}\n        };\n      \
    \  for(Size i=0;i<n;++i) {\n            if(fa[i]){for(Size j=0;j<m;++j)add(i,j);}\n\
    \            else for(Size j:b_ends)add(i,j);\n        }\n        return res;\n\
    \    }\n};\n\ninline U64 flat_remainder(const Data& v) {\n    using K=coefficient_detail::F998;\n\
    \    const Size q=Size(v.q),s=2*q-1,t=std::bit_ceil(s*v.out);\n    if(!v.rem)return\
    \ 0;\n    const bool subtract=v.starts!=U64(v.n)*v.m;\n    K::Plan plan(t);\n\
    \    std::vector<U32> x(t),y(t),all;\n    for(Size i=0;i<v.n;++i)x[s*i+v.a[i]]=1;\n\
    \    for(Size j=0;j<v.m;++j)y[s*j+v.b[j]]=1;\n    plan.product(x,y);\n    all=std::move(x);\n\
    \    if(subtract) {\n        x.assign(t,0);std::fill(y.begin(),y.end(),0);\n \
    \       for(Size i=0;i<v.n;++i)if(!v.fa[i])x[s*i+v.a[i]]=1;\n        for(Size\
    \ j=0;j<v.m;++j)if(!v.fb[j])y[s*j+v.b[j]]=1;\n        plan.product(x,y);\n   \
    \ }\n    U64 ret=0;\n    std::vector<U32> pref(q+1);\n    for(Size k=0;k<v.out;++k)\
    \ {\n        const Size off=k*s;\n        for(Size e=0;e<q;++e) {\n          \
    \  U32 f=all[off+e]-(subtract?x[off+e]:0);\n            if(e+q<s)f+=all[off+e+q]-(subtract?x[off+e+q]:0);\n\
    \            pref[e+1]=pref[e]+f;\n        }\n        Size L=Size(v.l[k]);\n \
    \       for(int c=0;c<3;++c) {\n            const Size u=L+Size(v.rem);\n    \
    \        ret+=u<=q ? pref[u]-pref[L] : pref[q]-pref[L]+pref[u-q];\n          \
    \  if(++L==q)L=0;\n        }\n    }\n    return ret;\n}\n\n// At a value-axis\
    \ root y, weight[y,L] is the sum of inverse-DFT factors\n// y^(-e) over e with\
    \ e mod q in the three requested intervals starting at\n// L,L+1,L+2. This folds\
    \ the residue axis without requiring a q-th root.\ntemplate<class K,class F> U64\
    \ streamed_remainder(const Data& v) {\n    if(!v.rem)return 0;\n    const bool\
    \ subtract=v.starts!=U64(v.n)*v.m;\n    const Size q=Size(v.q), d=std::bit_ceil(2*q-1),\
    \ mask=d-1;\n    const Size z=std::bit_ceil(v.out);\n    typename K::Plan plan(z);\n\
    \    std::vector<F> tw(d),x(z),y(z),all(subtract?v.out:0),acc(v.out),pref(q+1),weights(q);\n\
    \    const F root=K::root(d);\n    tw[0]=1;\n    for(Size j=1;j<d;++j)tw[j]=K::mul(tw[j-1],root);\n\
    \    for(Size h=0;h<d;++h) {\n        for(Size i=0;i<v.n;++i)x[i]=tw[(h*v.a[i])&mask];\n\
    \        std::fill(x.begin()+v.n,x.end(),F(0));\n        for(Size j=0;j<v.m;++j)y[j]=tw[(h*v.b[j])&mask];\n\
    \        std::fill(y.begin()+v.m,y.end(),F(0));\n        plan.product(x,y);\n\
    \        if(subtract){\n            std::copy_n(x.begin(),v.out,all.begin());\n\
    \            for(Size i=0;i<v.n;++i)x[i]=v.fa[i]?F(0):tw[(h*v.a[i])&mask];\n \
    \           std::fill(x.begin()+v.n,x.end(),F(0));\n            for(Size j=0;j<v.m;++j)y[j]=v.fb[j]?F(0):tw[(h*v.b[j])&mask];\n\
    \            std::fill(y.begin()+v.m,y.end(),F(0));\n            plan.product(x,y);\n\
    \        }\n        for(Size e=0;e<q;++e){\n            F u=tw[(U64(0)-U64(h)*e)&mask];\n\
    \            if(e+q<2*q-1)u=K::add(u,tw[(U64(0)-U64(h)*(e+q))&mask]);\n      \
    \      pref[e+1]=K::add(pref[e],u);\n        }\n        auto window=[&](Size L){\n\
    \            const Size u=L+Size(v.rem);\n            return u<=q ? K::sub(pref[u],pref[L])\
    \ : K::add(K::sub(pref[q],pref[L]),pref[u-q]);\n        };\n        F p0=window(0),\
    \ p1=window(1%q);\n        for(Size L=0;L<q;++L){const F p2=window((L+2)%q);\n\
    \            weights[L]=K::add(K::add(p0,p1),p2);p0=p1;p1=p2;}\n        for(Size\
    \ k=0;k<v.out;++k)\n            acc[k]=K::add(acc[k],K::mul(subtract?K::sub(all[k],x[k]):x[k],weights[Size(v.l[k])]));\n\
    \    }\n    const F scale=K::inverse_size(d);\n    U64 answer=0;\n    for(F s:acc)answer+=U64(K::mul(s,scale));\n\
    \    return answer;\n}\n} // namespace score_detail\n\n// Sum of the congruent-start\
    \ proxy Y over c=0,1,2 at one dyadic bucket b:\n// for every maximal diagonal\
    \ run of constant (A[i]/b,B[k-i]/b) with start i,\n// count all integers r in\
    \ [-4b,4b] satisfying A[i]+B[k-i] == 2*prev[k]+c+r (mod Q).\n// O~((n+m)*Q) time;\
    \ O(n+m+Q) space. Each output's remainder count under the\n// field is at most\
    \ 3*min(n,m); complete periods and the grand total use 128 bits.\ninline __uint128_t\
    \ modulus_score(const std::vector<std::uint64_t>& A,\n        const std::vector<std::uint64_t>&\
    \ B,const std::vector<std::uint64_t>& previous,\n        std::uint64_t Q,std::uint64_t\
    \ b) {\n    using namespace score_detail;\n    const Data s(A,B,previous,Q,b);\n\
    \    if(!s.rem)return s.base;\n    if(W(s.starts)<=W(24)*s.out*Q) return s.base+s.direct();\n\
    \    // Here 24*out*Q < n*m, hence 2Q << out and the axis roots always exist.\n\
    \    const U64 flat_limit=std::min<U64>(U64(1)<<20,std::max<U64>(8192,U64(32)*s.out));\n\
    \    if(2*Q-1<=flat_limit/s.out)return s.base+flat_remainder(s);\n    if(s.out<=(Size(1)<<23))return\
    \ s.base+streamed_remainder<coefficient_detail::F998,U32>(s);\n    return s.base+streamed_remainder<coefficient_detail::FGold,U64>(s);\n\
    }\n\n// Sum modulus_score over buckets 1,2,...,d. Along a diagonal, a pair is\n\
    // a segment start at scale 2^s iff at least one adjacent floor changes:\n// exactly\
    \ s < max(bit_width(A[i]^A[i-1]), bit_width(B[j]^B[j+1])).\n// The endpoint is\
    \ always active. Tabulate the contribution for this prefix\n// of scales and the\
    \ pair's residue, then visit each active pair only once.\ninline __uint128_t modulus_score_all(const\
    \ std::vector<std::uint64_t>& A,\n        const std::vector<std::uint64_t>& B,const\
    \ std::vector<std::uint64_t>& prev,\n        std::uint64_t q,std::uint64_t d)\
    \ {\n    using namespace score_detail;\n    const Size n=A.size(),m=B.size(),out=prev.size();\n\
    \    if(!std::has_single_bit(d)||!q||!n||!m||out!=n+m-1)throw std::invalid_argument(\"\
    modulus_score_all shape\");\n    const unsigned levels=unsigned(std::bit_width(d));\n\
    \    const auto standard=[&] {\n        W x=0; for(unsigned s=0;s<levels;++s)x+=modulus_score(A,B,prev,q,U64(1)<<s);\
    \ return x;\n    };\n    // Cap exact visits by O~((n+m)*q) and table space by\
    \ O(n+m+q).\n    if(W(q)*3*(levels+1)>std::max<W>(4096,W(8)*out+q) ||\n      \
    \ W(q)*3*(levels+1)>W(1)<<22)return standard();\n    std::vector<unsigned char>\
    \ ha(n),hb(m);\n    std::array<U64,66> ca{},cb{};\n    for(Size i=0;i<n;++i){ha[i]=i?std::min<unsigned>(levels,std::bit_width(A[i]^A[i-1])):levels;++ca[ha[i]];}\n\
    \    for(Size j=0;j<m;++j){hb[j]=j+1<m?std::min<unsigned>(levels,std::bit_width(B[j]^B[j+1])):levels;++cb[hb[j]];}\n\
    \    const U64 pairs=U64(n)*m-ca[0]*cb[0];\n    if(W(pairs)>W(64)*q*out*std::bit_width(out))return\
    \ standard();\n    const Size stride=3*Size(q);\n    std::vector<U32> lut(stride*(levels+1));\n\
    \    U64 na=n-ca[0],nb=m-cb[0]; W base=0;\n    for(unsigned s=0;s<levels;++s)\
    \ {\n        const W radius=W(4)<<s,window=2*radius+1;\n        const U64 starts=U64(n)*m-(n-na)*(m-nb);\n\
    \        base+=W(3)*starts*(window/q);\n        const U64 rem=U64(window%q),rad=U64(radius%q);\n\
    \        U32* row=lut.data()+(s+1)*stride;\n        for(Size e=0;e<q;++e){\n \
    \           U64 x=(e+rad)%q;\n            unsigned h=0;\n            for(unsigned\
    \ t=0;t<3;++t){h+=x<rem;x=x?x-1:q-1;}\n            row[e]=row[e+q]=row[e+2*q]=lut[s*stride+e]+h;\n\
    \        }\n        na-=ca[s+1];nb-=cb[s+1];\n    }\n    if(q==1)return base;\n\
    \    std::vector<U32> b(m),l(out),col(m);\n    std::vector<Size> active;\n   \
    \ for(Size j=0;j<m;++j){b[j]=U32(B[j]%q);if(hb[j])active.push_back(j);}\n    for(Size\
    \ k=0;k<out;++k)l[k]=U32(q-U64((W(2)*prev[k])%q));\n    for(unsigned h=0;h<=levels;++h)if(ca[h]){\n\
    \        for(Size j=0;j<m;++j)col[j]=U32(stride*std::max<unsigned>(h,hb[j]))+b[j];\n\
    \        for(Size i=0;i<n;++i)if(ha[i]==h){\n            const U32 a=U32(A[i]%q);\
    \ const U32* t=lut.data()+a;\n            U64 sum=0;const U32* ls=l.data()+i;\n\
    \            if(h || active.size()>m/4)\n                for(Size j=0;j<m;++j)sum+=t[col[j]+ls[j]];\n\
    \            else for(Size j:active)sum+=t[col[j]+ls[j]];\n            base+=sum;\n\
    \        }\n    }\n    return base;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html\n\
    #line 10 \"fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\"\n#if !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\
    \ && (defined(__x86_64__) || defined(__i386__)) && (defined(__GNUC__) || defined(__clang__))\n\
    # include <immintrin.h>\n# define EEZ_MONOTONE_TILE_AVX2\n#endif\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\
    \ {\nusing U=std::uint64_t; using V=std::vector<U>; using I=__int128_t;\nconstexpr\
    \ int B=32, W=16;\nusing Kernel=void(*)(const int*,const int*,int*,int,int,int);\n\
    inline void portable(const int* a,const int* b,int* best,int k,int lo,int hi)\
    \ {\n    for(int i=lo;i<hi;++i) {\n        const int x=a[i];const int* row=b+(k-i);\n\
    \        for(int t=0;t<B;++t) best[t]=std::min(best[t],x+row[t]);\n    }\n}\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n__attribute__((target(\"avx2\"))) inline void avx2(const\
    \ int* a,const int* b,int* best,\n                                           \
    \     int k,int lo,int hi) {\n    __m256i c[4];\n    for(int j=0;j<4;++j)c[j]=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(best+8*j));\n    for(int i=lo;i<hi;++i) {\n        const __m256i x=_mm256_set1_epi32(a[i]);\
    \ const int* row=b+(k-i);\n        for(int j=0;j<4;++j) c[j]=_mm256_min_epi32(c[j],_mm256_add_epi32(x,\n\
    \            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(row+8*j))));\n\
    \    }\n    for(int j=0;j<4;++j)_mm256_storeu_si256(reinterpret_cast<__m256i*>(best+8*j),c[j]);\n\
    }\n#endif\ninline Kernel kernel() {\n#ifdef EEZ_MONOTONE_TILE_AVX2\n    return\
    \ __builtin_cpu_supports(\"avx2\")?avx2:portable;\n#else\n    return portable;\n\
    #endif\n}\n// Pair i+j=k. Apply the same rational affine slope to both operands\
    \ so all\n// comparisons reduce to exact int32 min/add operations. Refuse wide\
    \ instances\n// rather than narrowing them. The sentinel plus any stored residual\
    \ fits int.\ninline V run(const V& a,const V& b,const V& prev,U work,Kernel update=kernel(),U\
    \ step=2) {\n    constexpr int sentinel=(1<<30)-1; // larger than every feasible\
    \ residual sum\n    if(std::min(a.size(),b.size())<W||step<2||step>1024)return\
    \ {};\n    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());\n   \
    \ // Leave room for padded leaf addresses and block arithmetic.\n    if(n>(1<<30)||std::max({n,m,L})>std::numeric_limits<int>::max()-4*B)return\
    \ {};\n    const auto slope=[&](U scale) {\n        // Median of interior secants\
    \ ignores isolated jumps at the end(s).\n        std::array<I,32> slopes{};int\
    \ at=0;\n        for(const V* v:{&a,&b})for(int t=0;t<16;++t) {\n            const\
    \ std::size_t i=std::size_t(t)*(v->size()-1)/16;\n            const std::size_t\
    \ j=std::size_t(t+1)*(v->size()-1)/16;\n            const auto width=j-i;\n  \
    \          if(width)slopes[at++]=(I((*v)[j]-(*v)[i])*scale+width/2)/width;\n \
    \       }\n        std::sort(slopes.begin(),slopes.begin()+at);\n        return\
    \ (slopes[(at-1)/2]+slopes[at/2])/2;\n    };\n    std::vector<int> x(n),pad(std::size_t(m)+2*B,sentinel);\
    \ int* y=pad.data()+B;\n    U Q=128; I p=0,offset=0;\n    for(;;Q/=8) {\n    \
    \    if(!Q)return {};\n        p=slope(Q);\n        const auto transform=[&](const\
    \ V& v,int* output,I& translate)->I {\n            I mn=0,mx=0;\n            for(std::size_t\
    \ i=0;i<v.size();++i) {const I z=I(Q)*v[i]-p*i;\n                mn=std::min(mn,z);mx=std::max(mx,z);}\n\
    \            translate=mn;\n            if(mx-mn<=sentinel-1024)for(std::size_t\
    \ i=0;i<v.size();++i)\n                output[i]=int(I(Q)*v[i]-p*i-mn);\n    \
    \        return mx-mn;\n        };\n        I ax,by;const I wx=transform(a,x.data(),ax),wy=transform(b,y,by);\n\
    \        if(wx+wy<=sentinel-1024){offset=ax+by;break;}\n    }\n    const int na=(n+W-1)/W,nb=(m+W-1)/W,sz=int(std::bit_ceil(unsigned(na)));\n\
    \    std::vector<int> tree(2*sz,sentinel);\n    for(int i=0;i<n;++i)tree[sz+i/W]=std::min(tree[sz+i/W],x[i]);\n\
    \    for(int i=sz;i-->1;) tree[i]=std::min(tree[2*i],tree[2*i+1]);\n    std::vector<std::vector<int>>\
    \ tab(1,std::vector<int>(nb,sentinel));\n    for(int i=0;i<m;++i)tab[0][i/W]=std::min(tab[0][i/W],y[i]);\n\
    \    for(int h=1;h<=nb/2;h*=2) {\n        const auto& last=tab.back();auto next=std::vector<int>(nb-2*h+1);\n\
    \        for(int i=0;i<int(next.size());++i)next[i]=std::min(last[i],last[i+h]);\n\
    \        tab.push_back(std::move(next));\n    }\n    const auto lower_b=[&](int\
    \ l,int r) {\n        // Expanding to covering W-aligned cells only weakens the\
    \ bound.\n        l=std::max(0,l)/W;r=std::min(m-1,r)/W;\n        int s=std::bit_width(unsigned(r-l+1))-1;\n\
    \        return std::min(tab[s][l],tab[s][r-(1<<s)+1]);\n    };\n    const int\
    \ xa=int(std::min_element(x.begin(),x.end())-x.begin());\n    const int ya=int(std::min_element(y,y+m)-y);\n\
    \    V out(L);\n    for(int k=0;k<L;k+=B) {\n        const int count=std::min(B,L-k);\n\
    \        int best[B],floor[B];\n        for(int t=0;t<count;++t) {\n         \
    \   // Each operand's discarded part lies in [0,step-1].\n            // Thus\
    \ step*prev .. step*prev+2*(step-1) brackets the true\n            // optimum,\
    \ even when neither endpoint is attained.\n            const int kt=k+t;\n   \
    \         floor[t]=int(I(step*Q)*prev[kt]-p*kt-offset);\n            best[t]=floor[t]+int(2*(step-1)*Q);\n\
    \            const int l=std::max(0,kt-m+1),r=std::min(kt,n-1);\n            const\
    \ auto try_i=[&](int i){best[t]=std::min(best[t],x[i]+y[kt-i]);};\n          \
    \  try_i(l);try_i(r);try_i(std::clamp(xa,l,r));try_i(std::clamp(kt-ya,l,r));\n\
    \            if(step>2)for(int h=1;h<8;++h)try_i(l+int((std::int64_t(r-l)*h)/8));\n\
    \        }\n        for(int t=count;t<B;++t)floor[t]=best[t]=-(1<<29);\n     \
    \   const auto threshold=[&]() {\n            int z=-(1<<29);\n            for(int\
    \ t=0;t<B;++t)if(best[t]>floor[t])z=std::max(z,best[t]);\n            return z;\n\
    \        };\n        int lim=threshold();\n        const int il=std::max(0,k-m+1),ir=std::min(n,k+count);\n\
    \        const auto visit=[&](auto&& self,int node,int l,int r)->bool {\n    \
    \        if(!work)return false;\n            --work;\n            if(lim==-(1<<29)||l>=ir||r<=il)return\
    \ true;\n            const int l0=std::max(l,il),r0=std::min(r,ir);\n        \
    \    if(tree[node]+lower_b(k-(r0-1),k+count-1-l0)>=lim)return true;\n        \
    \    if(r-l==W) {\n                const U rows=U(r0-l0);if(rows>work)return false;\n\
    \                work-=rows;update(x.data(),y,best,k,l0,r0);lim=threshold();return\
    \ true;\n            }\n            const int mid=l+(r-l)/2;\n            // Smaller\
    \ first (an inexpensive witness search, never a prune).\n            if(tree[2*node]<=tree[2*node+1])\n\
    \                return self(self,2*node,l,mid)&&self(self,2*node+1,mid,r);\n\
    \            return self(self,2*node+1,mid,r)&&self(self,2*node,l,mid);\n    \
    \    };\n        if(!visit(visit,1,0,sz*W))return {};\n        for(int t=0;t<count;++t)out[k+t]=step*prev[k+t]+U(best[t]-floor[t])/Q;\n\
    \    }\n    return out;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n# undef EEZ_MONOTONE_TILE_AVX2\n#endif\n#line 9\
    \ \"fast/convolution/detail/BoundedMonotonePaper.hpp\"\n#include <span>\n#line\
    \ 14 \"fast/convolution/detail/BoundedMonotonePaper.hpp\"\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\
    \ {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing u128 = __uint128_t;\n\
    using i128 = __int128_t;\nusing IntSpan = std::span<const std::int64_t>;\nusing\
    \ Vec = std::vector<u64>;\n\ninline u64 root_scale(u64 value) {\n    return u64(1)\
    \ << ((std::bit_width(value) + 1) / 2);\n}\ninline std::vector<i128> direct_signed(IntSpan\
    \ a,IntSpan b) {\n    std::vector<i128> z(a.size()+b.size()-1,i128(1)<<100);\n\
    \    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \        z[i+j]=std::min(z[i+j],i128(a[i])+b[j]);\n    return z;\n}\ninline Vec\
    \ direct_unsigned(const Vec& a,const Vec& b) {\n    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());\n\
    \    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \        z[i+j]=std::min(z[i+j],a[i]+b[j]);\n    return z;\n}\n\nstruct Statistics\
    \ {\n    u64 run_levels=0, fixed_levels=0, selected_levels=0, direct_levels=0;\n\
    \    u64 candidates_scored=0, nodes=0, fixed_aborts=0, tile_levels=0, tile_aborts=0;\n\
    };\n\n// Internal test seam. The public functions always use adaptive, which retains\n\
    // the worst-case bound. Tests can also force the composite construction.\nenum\
    \ class Plan {adaptive, force_selected};\n\ninline Vec run_product(const Vec&\
    \ a,const Vec& b,u64 work) {\n    using Last=std::pair<std::size_t,u64>;\n   \
    \ const auto pack=[](const Vec& v) {\n        std::vector<Last> z;\n        for\
    \ (std::size_t i=0;i<v.size();++i)\n            if(i+1==v.size()||v[i+1]!=v[i])\
    \ z.emplace_back(i,v[i]);\n        return z;\n    };\n    auto x=pack(a),y=pack(b);\n\
    \    if(u128(x.size())*y.size()>work) return {};\n    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());\n\
    \    for(auto [i,u]:x) for(auto [j,v]:y) z[i+j]=std::min(z[i+j],u+v);\n    for(std::size_t\
    \ k=z.size()-1;k>0;--k) z[k-1]=std::min(z[k-1],z[k]);\n    return z;\n}\n\ninline\
    \ unsigned prime_scale(u64 v) {\n    unsigned s=2, bits=std::bit_width(v);\n \
    \   while(s*s<bits) ++s;\n    return 1U<<s;\n}\ninline std::vector<unsigned> small_primes(unsigned\
    \ r) {\n    std::vector<unsigned> result;\n    for(unsigned p=r;p<=2*r;++p) {\n\
    \        bool ok=p>=2;\n        for(unsigned d=2;d*d<=p;++d) if(p%d==0) {ok=false;break;}\n\
    \        if(ok) result.push_back(p);\n    }\n    return result;\n}\n\n// S(Q)\
    \ counts (segment start, output target, error r) for which Q divides\n// delta-r.\
    \ The unknown delta=r contributes the SAME constant at every Q.\n// Therefore\
    \ minimizing this computable score also minimizes its false part.\ninline u64\
    \ good_modulus(const Vec& a,const Vec& b,const Vec& prev,\n                  \
    \      u64 d,u64 v,Statistics& stats) {\n    const unsigned r=prime_scale(v);\n\
    \    auto primes=small_primes(r);\n    u64 q=1;\n    while(q <= d/(2*r)) {\n \
    \       u128 best=~u128(0);\n        u64 next=q;\n        for(unsigned p:primes)\
    \ {\n            const u64 mod=q*p;\n            const u128 score=modulus_score_all(a,b,prev,mod,d);\n\
    \            if(score<best) {best=score;next=mod;}\n            ++stats.candidates_scored;\n\
    \        }\n        q=next;\n    }\n    return q; // d/(2r) < q <= d (including\
    \ d < 2r).\n}\n\n// For every bit width, jump to the end of the constant dyadic\
    \ cell of\n// floor(A[i]/2^s) going right, or its start going left for B. No scanning\n\
    // through all indices in a long constant cell.\nstruct Partitions {\n    std::vector<std::vector<int>>\
    \ right,left;\n    Partitions(const Vec& a,const Vec& b,int top) : right(top+1),left(top+1)\
    \ {\n        for(int s=0;s<=top;++s) {\n            auto& x=right[s]; x.resize(a.size());\n\
    \            auto& y=left[s]; y.resize(b.size());\n            for(int i=int(a.size())-1;i>=0;--i)\n\
    \                x[i]=i+1==int(a.size())||(a[i]>>s)!=(a[i+1]>>s)?i+1:x[i+1];\n\
    \            for(int j=0;j<int(b.size());++j)\n                y[j]=j==0||(b[j]>>s)!=(b[j-1]>>s)?j:y[j-1];\n\
    \        }\n    }\n    int end(int s,int k,int i,int hi)const {\n        // Use\
    \ 64-bit for k-left+1 at the public output length limit.\n        return int(std::min<std::int64_t>(std::min(hi,right[s][i]),\n\
    \                    std::int64_t(k)-left[s][k-i]+1));\n    }\n};\n\n// q is constant\
    \ throughout a refinement: a mask or one high multiplication\n// computes each\
    \ residue exactly. floor(2^64/q) underestimates its quotient\n// by at most one\
    \ for every uint64 input.\nstruct Reducer {\n    u64 q,magic;bool power;\n   \
    \ explicit Reducer(u64 mod):q(mod),magic(mod==1?0:u64((u128(1)<<64)/mod)),\n \
    \                             power(std::has_single_bit(mod)){}\n    u64 rem(u64\
    \ x)const {\n        if(power)return x&(q-1);\n        const u64 r=x-u64((u128(x)*magic)>>64)*q;\n\
    \        return r<q?r:r-q;\n    }\n    bool near(u64 gap,u64 radius)const {\n\
    \        if(gap<q) return q-gap<=radius;\n        const u64 r=rem(gap);return\
    \ std::min(r,q-r)<=radius;\n    }\n};\n\n// For each k, the exact value is 2*prev[k],\
    \ +1 or +2. Count witnesses\n// modulo q, then remove whole constant intervals\
    \ whose sum is a false alias.\n// Traversal with a small speculative budget may\
    \ abort; no partial result is\n// returned. With the chosen composite modulus\
    \ the audited traversal finishes.\ninline Vec refine(const Vec& a,const Vec& b,const\
    \ Vec& prev,\n                  const Partitions& parts,int top,u64 q,u64 limit,Statistics&\
    \ st) {\n    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());\n \
    \   const Reducer mod(q);\n    std::vector<u32> x(n),y(m);\n    for(int i=0;i<n;++i)\
    \ x[i]=u32(mod.rem(a[i]));\n    for(int j=0;j<m;++j) y[j]=u32(mod.rem(b[j]));\n\
    \    const auto all=count_residue2(x,y,prev,q);\n    u64 seen=0;\n    Vec out(L);\n\
    \    for(int k=0;k<L;++k) {\n        const u64 base=2*prev[k];\n        std::array<u64,2>\
    \ c{all[k][0],all[k][1]};\n        const int lo=std::max(0,k-(m-1)),hi=std::min(n-1,k)+1;\n\
    \        // The endpoint is a genuine witness and supplies a free upper bound.\n\
    \        u64 upper=std::min(a[lo]+b[k-lo],a[hi-1]+b[k-hi+1]);\n        int active=0;\n\
    \        for(int t=0;t<2;++t) if(c[t]&&base+t<upper) active|=1<<t;\n        const\
    \ auto walk=[&](auto&& self,int s,int l,int h,int mask)->bool {\n            if(++seen>limit)return\
    \ false;\n            const u64 sum=a[l]+b[k-l],radius=u64(4)<<s;\n          \
    \  // This pair is real, not just a modular witness. If it\n            // reaches\
    \ the certified floor we need no further corrections.\n            upper=std::min(upper,sum);\n\
    \            if(upper==base)return true;\n            if(upper==base+1)mask&=1;\n\
    \            int next=0;\n            for(int t=0;t<2;++t) if(mask>>t&1) {\n \
    \               const u64 T=base+t;\n                const u64 gap=sum>=T?sum-T:T-sum;\n\
    \                if(!s) {\n                    if(gap&&mod.rem(gap)==0) c[t]-=u64(h-l);\n\
    \                } else if(mod.near(gap,radius)) next|=1<<t;\n            }\n\
    \            if(next) for(int i=l;i<h&&upper!=base;) {\n                const\
    \ int j=parts.end(s-1,k,i,h);\n                if(!self(self,s-1,i,j,next)) return\
    \ false;\n                i=j;\n            }\n            return true;\n    \
    \    };\n        if(active) for(int i=lo;i<hi&&upper!=base;) {\n            const\
    \ int j=parts.end(top,k,i,hi);\n            if(!walk(walk,top,i,j,active)) {st.nodes+=seen;return\
    \ {};}\n            i=j;\n        }\n        int t=0;\n        while(t<2&&base+t<upper&&!c[t])\
    \ ++t;\n        out[k]=base+t;\n    }\n    st.nodes+=seen;\n    return out;\n\
    }\n\n// Preconditions: nonempty, sorted; the public signed wrapper checks sizes,\n\
    // input monotonicity and the safe normalized range first.\ninline Vec solve_normalized(const\
    \ Vec& original_a,const Vec& original_b,\n                            Plan plan,Statistics&\
    \ st) {\n    const u64 v=std::max(original_a.back(),original_b.back());\n    const\
    \ u64 L=original_a.size()+original_b.size()-1;\n    Vec prev(L,0),a(original_a.size()),b(original_b.size());\n\
    \    const u64 pairs=u64(a.size())*b.size();\n    bool tried_full=false;\n   \
    \ for(int bit=int(std::bit_width(v))-1;bit>=0;--bit) {\n        for(std::size_t\
    \ i=0;i<a.size();++i)a[i]=original_a[i]>>bit;\n        for(std::size_t j=0;j<b.size();++j)b[j]=original_b[j]>>bit;\n\
    \        const u64 level_v=v>>bit,d=root_scale(level_v);\n        if(plan==Plan::adaptive)\
    \ {\n            // At the high bits the number of distinct levels is often tiny.\n\
    \            if(auto res=run_product(a,b,std::min(2*L*d,12*L));!res.empty()) {\n\
    \                ++st.run_levels;prev=std::move(res);continue;\n            }\n\
    \            if(!tried_full && bit>0 && bit<=9) {\n                tried_full=true;\n\
    \                if(auto res=tile_detail::run(original_a,original_b,prev,160*L,\n\
    \                                             tile_detail::kernel(),u64(2)<<bit);!res.empty())\
    \ {\n                    ++st.tile_levels;return res;\n                }\n   \
    \         }\n            if(auto res=tile_detail::run(a,b,prev,96*L);!res.empty())\
    \ {\n                ++st.tile_levels;prev=std::move(res);continue;\n        \
    \    }\n            ++st.tile_aborts;\n            if(auto res=run_product(a,b,2*L*d);!res.empty())\
    \ {\n                ++st.run_levels;prev=std::move(res);continue;\n         \
    \   }\n        }\n        const int top=std::countr_zero(d);\n        const Partitions\
    \ parts(a,b,top);\n        if(plan==Plan::adaptive) {\n            auto z=refine(a,b,prev,parts,top,d,4*L*d,st);\n\
    \            if(!z.empty()) {++st.fixed_levels;prev=std::move(z);continue;}\n\
    \            ++st.fixed_aborts;\n            // For this finite size direct computation\
    \ can beat enumerating\n            // even the small-prime candidates. The inequality\
    \ itself keeps\n            // direct work within L*sqrt(V)*V^o(1), not an unbounded\
    \ fallback.\n            if(u128(pairs)<=u128(L)*d*prime_scale(level_v)*std::bit_width(L))\
    \ {\n                ++st.direct_levels;prev=direct_unsigned(a,b);continue;\n\
    \            }\n        }\n        const u64 q=good_modulus(a,b,prev,d,level_v,st);\n\
    \        prev=refine(a,b,prev,parts,top,q,std::numeric_limits<u64>::max(),st);\n\
    \        ++st.selected_levels;\n    }\n    return prev;\n}\n\n// The endpoint\
    \ slope used by the general branch-and-bound search can be\n// misleading after\
    \ an isolated jump. A handful of cheap secants supplies\n// a candidate; accept\
    \ ONLY when both entire operands consist of <=4 narrow\n// affine strips separated\
    \ by large jumps. This is a routing hint, not proof\n// of coefficient values.\
    \ The general exact solver still certifies each one.\ninline bool prefer_tiled_strips(IntSpan\
    \ a,IntSpan b,u64 v) {\n    if(std::min(a.size(),b.size())<1024 || v>16*(a.size()+b.size()))return\
    \ false;\n    constexpr int den=16;\n    std::array<i128,16> slopes{};unsigned\
    \ pos=0;\n    for(const auto h:{a,b})for(unsigned t=0;t<8;++t) {\n        const\
    \ auto i=std::size_t(t)*(h.size()-1)/8,j=std::size_t(t+1)*(h.size()-1)/8;\n  \
    \      slopes[pos++]=((i128(h[j])-h[i])*den+(j-i)/2)/(j-i);\n    }\n    std::sort(slopes.begin(),slopes.end());const\
    \ i128 slope=(slopes[7]+slopes[8])/2;\n    const auto strips=[&](IntSpan h,bool\
    \ sample) {\n        i128 mn=0,mx=0;int count=1;\n        const auto add=[&](std::size_t\
    \ i) {\n            const i128 r=(i128(h[i])-h.front())*den-i128(i)*slope;\n \
    \           const i128 low=std::min(mn,r),high=std::max(mx,r);\n            if(high-low<=8*den){mn=low;mx=high;return\
    \ true;}\n            if(r>mn-64*den&&r<mx+64*den)return false;\n            mn=mx=r;return\
    \ ++count<=4;\n        };\n        if(sample){for(unsigned t=1;t<=32;++t)if(!add(std::size_t(t)*(h.size()-1)/32))return\
    \ 0;}\n        else for(std::size_t i=1;i<h.size();++i)if(!add(i))return 0;\n\
    \        return count;\n    };\n    const int x=strips(a,true),y=strips(b,true);\n\
    \    return x&&y&&x+y>2&&strips(a,false)&&strips(b,false);\n}\n\ninline std::vector<i128>\
    \ solve(IntSpan a,IntSpan b,Plan plan=Plan::adaptive,\n                      \
    \         Statistics* counters=nullptr) {\n    if(a.empty()||b.empty()) return\
    \ {};\n    const std::size_t cap=std::size_t(std::numeric_limits<int>::max());\n\
    \    if(a.size()>cap||b.size()>cap-a.size()+1) throw std::length_error(\"min-plus\
    \ result too long\");\n    if(!std::is_sorted(a.begin(),a.end())||!std::is_sorted(b.begin(),b.end()))\n\
    \        throw std::invalid_argument(\"min-plus operands must be nondecreasing\"\
    );\n    const u64 v=std::max(u64(a.back())-u64(a.front()),u64(b.back())-u64(b.front()));\n\
    \    // This test also bounds all normalized intermediate sums by 2^62.\n    if(std::min(a.size(),b.size())<=root_scale(v))\
    \ return direct_signed(a,b);\n    Vec x(a.size()),y(b.size());\n    for(std::size_t\
    \ i=0;i<a.size();++i)x[i]=u64(a[i])-u64(a.front());\n    for(std::size_t j=0;j<b.size();++j)y[j]=u64(b[j])-u64(b.front());\n\
    \    Statistics local;\n    const auto z=solve_normalized(x,y,plan,counters?*counters:local);\n\
    \    std::vector<i128> result(z.size());\n    const i128 offset=i128(a.front())+b.front();\n\
    \    for(std::size_t i=0;i<z.size();++i) result[i]=offset+z[i];\n    return result;\n\
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePaper.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaper.hpp.html\n\
    #include \"BoundedMonotoneModulusScore.hpp\"\n#include \"BoundedMonotoneRefineTiles.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cstdint>\n\
    #include <span>\n#include <vector>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\
    \ {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing u128 = __uint128_t;\n\
    using i128 = __int128_t;\nusing IntSpan = std::span<const std::int64_t>;\nusing\
    \ Vec = std::vector<u64>;\n\ninline u64 root_scale(u64 value) {\n    return u64(1)\
    \ << ((std::bit_width(value) + 1) / 2);\n}\ninline std::vector<i128> direct_signed(IntSpan\
    \ a,IntSpan b) {\n    std::vector<i128> z(a.size()+b.size()-1,i128(1)<<100);\n\
    \    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \        z[i+j]=std::min(z[i+j],i128(a[i])+b[j]);\n    return z;\n}\ninline Vec\
    \ direct_unsigned(const Vec& a,const Vec& b) {\n    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());\n\
    \    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \        z[i+j]=std::min(z[i+j],a[i]+b[j]);\n    return z;\n}\n\nstruct Statistics\
    \ {\n    u64 run_levels=0, fixed_levels=0, selected_levels=0, direct_levels=0;\n\
    \    u64 candidates_scored=0, nodes=0, fixed_aborts=0, tile_levels=0, tile_aborts=0;\n\
    };\n\n// Internal test seam. The public functions always use adaptive, which retains\n\
    // the worst-case bound. Tests can also force the composite construction.\nenum\
    \ class Plan {adaptive, force_selected};\n\ninline Vec run_product(const Vec&\
    \ a,const Vec& b,u64 work) {\n    using Last=std::pair<std::size_t,u64>;\n   \
    \ const auto pack=[](const Vec& v) {\n        std::vector<Last> z;\n        for\
    \ (std::size_t i=0;i<v.size();++i)\n            if(i+1==v.size()||v[i+1]!=v[i])\
    \ z.emplace_back(i,v[i]);\n        return z;\n    };\n    auto x=pack(a),y=pack(b);\n\
    \    if(u128(x.size())*y.size()>work) return {};\n    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());\n\
    \    for(auto [i,u]:x) for(auto [j,v]:y) z[i+j]=std::min(z[i+j],u+v);\n    for(std::size_t\
    \ k=z.size()-1;k>0;--k) z[k-1]=std::min(z[k-1],z[k]);\n    return z;\n}\n\ninline\
    \ unsigned prime_scale(u64 v) {\n    unsigned s=2, bits=std::bit_width(v);\n \
    \   while(s*s<bits) ++s;\n    return 1U<<s;\n}\ninline std::vector<unsigned> small_primes(unsigned\
    \ r) {\n    std::vector<unsigned> result;\n    for(unsigned p=r;p<=2*r;++p) {\n\
    \        bool ok=p>=2;\n        for(unsigned d=2;d*d<=p;++d) if(p%d==0) {ok=false;break;}\n\
    \        if(ok) result.push_back(p);\n    }\n    return result;\n}\n\n// S(Q)\
    \ counts (segment start, output target, error r) for which Q divides\n// delta-r.\
    \ The unknown delta=r contributes the SAME constant at every Q.\n// Therefore\
    \ minimizing this computable score also minimizes its false part.\ninline u64\
    \ good_modulus(const Vec& a,const Vec& b,const Vec& prev,\n                  \
    \      u64 d,u64 v,Statistics& stats) {\n    const unsigned r=prime_scale(v);\n\
    \    auto primes=small_primes(r);\n    u64 q=1;\n    while(q <= d/(2*r)) {\n \
    \       u128 best=~u128(0);\n        u64 next=q;\n        for(unsigned p:primes)\
    \ {\n            const u64 mod=q*p;\n            const u128 score=modulus_score_all(a,b,prev,mod,d);\n\
    \            if(score<best) {best=score;next=mod;}\n            ++stats.candidates_scored;\n\
    \        }\n        q=next;\n    }\n    return q; // d/(2r) < q <= d (including\
    \ d < 2r).\n}\n\n// For every bit width, jump to the end of the constant dyadic\
    \ cell of\n// floor(A[i]/2^s) going right, or its start going left for B. No scanning\n\
    // through all indices in a long constant cell.\nstruct Partitions {\n    std::vector<std::vector<int>>\
    \ right,left;\n    Partitions(const Vec& a,const Vec& b,int top) : right(top+1),left(top+1)\
    \ {\n        for(int s=0;s<=top;++s) {\n            auto& x=right[s]; x.resize(a.size());\n\
    \            auto& y=left[s]; y.resize(b.size());\n            for(int i=int(a.size())-1;i>=0;--i)\n\
    \                x[i]=i+1==int(a.size())||(a[i]>>s)!=(a[i+1]>>s)?i+1:x[i+1];\n\
    \            for(int j=0;j<int(b.size());++j)\n                y[j]=j==0||(b[j]>>s)!=(b[j-1]>>s)?j:y[j-1];\n\
    \        }\n    }\n    int end(int s,int k,int i,int hi)const {\n        // Use\
    \ 64-bit for k-left+1 at the public output length limit.\n        return int(std::min<std::int64_t>(std::min(hi,right[s][i]),\n\
    \                    std::int64_t(k)-left[s][k-i]+1));\n    }\n};\n\n// q is constant\
    \ throughout a refinement: a mask or one high multiplication\n// computes each\
    \ residue exactly. floor(2^64/q) underestimates its quotient\n// by at most one\
    \ for every uint64 input.\nstruct Reducer {\n    u64 q,magic;bool power;\n   \
    \ explicit Reducer(u64 mod):q(mod),magic(mod==1?0:u64((u128(1)<<64)/mod)),\n \
    \                             power(std::has_single_bit(mod)){}\n    u64 rem(u64\
    \ x)const {\n        if(power)return x&(q-1);\n        const u64 r=x-u64((u128(x)*magic)>>64)*q;\n\
    \        return r<q?r:r-q;\n    }\n    bool near(u64 gap,u64 radius)const {\n\
    \        if(gap<q) return q-gap<=radius;\n        const u64 r=rem(gap);return\
    \ std::min(r,q-r)<=radius;\n    }\n};\n\n// For each k, the exact value is 2*prev[k],\
    \ +1 or +2. Count witnesses\n// modulo q, then remove whole constant intervals\
    \ whose sum is a false alias.\n// Traversal with a small speculative budget may\
    \ abort; no partial result is\n// returned. With the chosen composite modulus\
    \ the audited traversal finishes.\ninline Vec refine(const Vec& a,const Vec& b,const\
    \ Vec& prev,\n                  const Partitions& parts,int top,u64 q,u64 limit,Statistics&\
    \ st) {\n    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());\n \
    \   const Reducer mod(q);\n    std::vector<u32> x(n),y(m);\n    for(int i=0;i<n;++i)\
    \ x[i]=u32(mod.rem(a[i]));\n    for(int j=0;j<m;++j) y[j]=u32(mod.rem(b[j]));\n\
    \    const auto all=count_residue2(x,y,prev,q);\n    u64 seen=0;\n    Vec out(L);\n\
    \    for(int k=0;k<L;++k) {\n        const u64 base=2*prev[k];\n        std::array<u64,2>\
    \ c{all[k][0],all[k][1]};\n        const int lo=std::max(0,k-(m-1)),hi=std::min(n-1,k)+1;\n\
    \        // The endpoint is a genuine witness and supplies a free upper bound.\n\
    \        u64 upper=std::min(a[lo]+b[k-lo],a[hi-1]+b[k-hi+1]);\n        int active=0;\n\
    \        for(int t=0;t<2;++t) if(c[t]&&base+t<upper) active|=1<<t;\n        const\
    \ auto walk=[&](auto&& self,int s,int l,int h,int mask)->bool {\n            if(++seen>limit)return\
    \ false;\n            const u64 sum=a[l]+b[k-l],radius=u64(4)<<s;\n          \
    \  // This pair is real, not just a modular witness. If it\n            // reaches\
    \ the certified floor we need no further corrections.\n            upper=std::min(upper,sum);\n\
    \            if(upper==base)return true;\n            if(upper==base+1)mask&=1;\n\
    \            int next=0;\n            for(int t=0;t<2;++t) if(mask>>t&1) {\n \
    \               const u64 T=base+t;\n                const u64 gap=sum>=T?sum-T:T-sum;\n\
    \                if(!s) {\n                    if(gap&&mod.rem(gap)==0) c[t]-=u64(h-l);\n\
    \                } else if(mod.near(gap,radius)) next|=1<<t;\n            }\n\
    \            if(next) for(int i=l;i<h&&upper!=base;) {\n                const\
    \ int j=parts.end(s-1,k,i,h);\n                if(!self(self,s-1,i,j,next)) return\
    \ false;\n                i=j;\n            }\n            return true;\n    \
    \    };\n        if(active) for(int i=lo;i<hi&&upper!=base;) {\n            const\
    \ int j=parts.end(top,k,i,hi);\n            if(!walk(walk,top,i,j,active)) {st.nodes+=seen;return\
    \ {};}\n            i=j;\n        }\n        int t=0;\n        while(t<2&&base+t<upper&&!c[t])\
    \ ++t;\n        out[k]=base+t;\n    }\n    st.nodes+=seen;\n    return out;\n\
    }\n\n// Preconditions: nonempty, sorted; the public signed wrapper checks sizes,\n\
    // input monotonicity and the safe normalized range first.\ninline Vec solve_normalized(const\
    \ Vec& original_a,const Vec& original_b,\n                            Plan plan,Statistics&\
    \ st) {\n    const u64 v=std::max(original_a.back(),original_b.back());\n    const\
    \ u64 L=original_a.size()+original_b.size()-1;\n    Vec prev(L,0),a(original_a.size()),b(original_b.size());\n\
    \    const u64 pairs=u64(a.size())*b.size();\n    bool tried_full=false;\n   \
    \ for(int bit=int(std::bit_width(v))-1;bit>=0;--bit) {\n        for(std::size_t\
    \ i=0;i<a.size();++i)a[i]=original_a[i]>>bit;\n        for(std::size_t j=0;j<b.size();++j)b[j]=original_b[j]>>bit;\n\
    \        const u64 level_v=v>>bit,d=root_scale(level_v);\n        if(plan==Plan::adaptive)\
    \ {\n            // At the high bits the number of distinct levels is often tiny.\n\
    \            if(auto res=run_product(a,b,std::min(2*L*d,12*L));!res.empty()) {\n\
    \                ++st.run_levels;prev=std::move(res);continue;\n            }\n\
    \            if(!tried_full && bit>0 && bit<=9) {\n                tried_full=true;\n\
    \                if(auto res=tile_detail::run(original_a,original_b,prev,160*L,\n\
    \                                             tile_detail::kernel(),u64(2)<<bit);!res.empty())\
    \ {\n                    ++st.tile_levels;return res;\n                }\n   \
    \         }\n            if(auto res=tile_detail::run(a,b,prev,96*L);!res.empty())\
    \ {\n                ++st.tile_levels;prev=std::move(res);continue;\n        \
    \    }\n            ++st.tile_aborts;\n            if(auto res=run_product(a,b,2*L*d);!res.empty())\
    \ {\n                ++st.run_levels;prev=std::move(res);continue;\n         \
    \   }\n        }\n        const int top=std::countr_zero(d);\n        const Partitions\
    \ parts(a,b,top);\n        if(plan==Plan::adaptive) {\n            auto z=refine(a,b,prev,parts,top,d,4*L*d,st);\n\
    \            if(!z.empty()) {++st.fixed_levels;prev=std::move(z);continue;}\n\
    \            ++st.fixed_aborts;\n            // For this finite size direct computation\
    \ can beat enumerating\n            // even the small-prime candidates. The inequality\
    \ itself keeps\n            // direct work within L*sqrt(V)*V^o(1), not an unbounded\
    \ fallback.\n            if(u128(pairs)<=u128(L)*d*prime_scale(level_v)*std::bit_width(L))\
    \ {\n                ++st.direct_levels;prev=direct_unsigned(a,b);continue;\n\
    \            }\n        }\n        const u64 q=good_modulus(a,b,prev,d,level_v,st);\n\
    \        prev=refine(a,b,prev,parts,top,q,std::numeric_limits<u64>::max(),st);\n\
    \        ++st.selected_levels;\n    }\n    return prev;\n}\n\n// The endpoint\
    \ slope used by the general branch-and-bound search can be\n// misleading after\
    \ an isolated jump. A handful of cheap secants supplies\n// a candidate; accept\
    \ ONLY when both entire operands consist of <=4 narrow\n// affine strips separated\
    \ by large jumps. This is a routing hint, not proof\n// of coefficient values.\
    \ The general exact solver still certifies each one.\ninline bool prefer_tiled_strips(IntSpan\
    \ a,IntSpan b,u64 v) {\n    if(std::min(a.size(),b.size())<1024 || v>16*(a.size()+b.size()))return\
    \ false;\n    constexpr int den=16;\n    std::array<i128,16> slopes{};unsigned\
    \ pos=0;\n    for(const auto h:{a,b})for(unsigned t=0;t<8;++t) {\n        const\
    \ auto i=std::size_t(t)*(h.size()-1)/8,j=std::size_t(t+1)*(h.size()-1)/8;\n  \
    \      slopes[pos++]=((i128(h[j])-h[i])*den+(j-i)/2)/(j-i);\n    }\n    std::sort(slopes.begin(),slopes.end());const\
    \ i128 slope=(slopes[7]+slopes[8])/2;\n    const auto strips=[&](IntSpan h,bool\
    \ sample) {\n        i128 mn=0,mx=0;int count=1;\n        const auto add=[&](std::size_t\
    \ i) {\n            const i128 r=(i128(h[i])-h.front())*den-i128(i)*slope;\n \
    \           const i128 low=std::min(mn,r),high=std::max(mx,r);\n            if(high-low<=8*den){mn=low;mx=high;return\
    \ true;}\n            if(r>mn-64*den&&r<mx+64*den)return false;\n            mn=mx=r;return\
    \ ++count<=4;\n        };\n        if(sample){for(unsigned t=1;t<=32;++t)if(!add(std::size_t(t)*(h.size()-1)/32))return\
    \ 0;}\n        else for(std::size_t i=1;i<h.size();++i)if(!add(i))return 0;\n\
    \        return count;\n    };\n    const int x=strips(a,true),y=strips(b,true);\n\
    \    return x&&y&&x+y>2&&strips(a,false)&&strips(b,false);\n}\n\ninline std::vector<i128>\
    \ solve(IntSpan a,IntSpan b,Plan plan=Plan::adaptive,\n                      \
    \         Statistics* counters=nullptr) {\n    if(a.empty()||b.empty()) return\
    \ {};\n    const std::size_t cap=std::size_t(std::numeric_limits<int>::max());\n\
    \    if(a.size()>cap||b.size()>cap-a.size()+1) throw std::length_error(\"min-plus\
    \ result too long\");\n    if(!std::is_sorted(a.begin(),a.end())||!std::is_sorted(b.begin(),b.end()))\n\
    \        throw std::invalid_argument(\"min-plus operands must be nondecreasing\"\
    );\n    const u64 v=std::max(u64(a.back())-u64(a.front()),u64(b.back())-u64(b.front()));\n\
    \    // This test also bounds all normalized intermediate sums by 2^62.\n    if(std::min(a.size(),b.size())<=root_scale(v))\
    \ return direct_signed(a,b);\n    Vec x(a.size()),y(b.size());\n    for(std::size_t\
    \ i=0;i<a.size();++i)x[i]=u64(a[i])-u64(a.front());\n    for(std::size_t j=0;j<b.size();++j)y[j]=u64(b[j])-u64(b.front());\n\
    \    Statistics local;\n    const auto z=solve_normalized(x,y,plan,counters?*counters:local);\n\
    \    std::vector<i128> result(z.size());\n    const i128 offset=i128(a.front())+b.front();\n\
    \    for(std::size_t i=0;i<z.size();++i) result[i]=offset+z[i];\n    return result;\n\
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n"
  dependsOn:
  - fast/convolution/detail/BoundedMonotoneModulusScore.hpp
  - fast/convolution/detail/BoundedMonotonePaperCounts.hpp
  - fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotonePaper.hpp
  requiredBy:
  - tests/bounded_monotone_packed_search.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_periods.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-23 22:44:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotonePaper.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotonePaper.hpp
- /library/fast/convolution/detail/BoundedMonotonePaper.hpp.html
title: fast/convolution/detail/BoundedMonotonePaper.hpp
---
