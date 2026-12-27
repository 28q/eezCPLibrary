---
data:
  _extendedDependsOn: []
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
    path: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
    title: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotonePaper.hpp
    title: fast/convolution/detail/BoundedMonotonePaper.hpp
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
    path: tests/bounded_monotone_paper_kernels.cpp
    title: tests/bounded_monotone_paper_kernels.cpp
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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePaperCounts.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotonePaperCounts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html\n\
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
    \    return ans;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePaperCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html\n\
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
    \    return ans;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
  requiredBy:
  - tests/bounded_monotone_packed_search.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_paper_kernels.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - fast/convolution/detail/BoundedMonotoneModulusScore.hpp
  - fast/convolution/detail/BoundedMonotonePaper.hpp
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
documentation_of: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotonePaperCounts.hpp
- /library/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html
title: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
---
