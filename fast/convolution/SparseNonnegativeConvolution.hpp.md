---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/Convolution64.hpp
    title: "\u4EFB\u610F\u306E64\u30D3\u30C3\u30C8\u6CD5\u30FBmod 2\u2076\u2074 \u306E\
      \u591A\u9805\u5F0F\u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: fast/convolution/detail/SparseProthPolynomial.hpp
    title: fast/convolution/detail/SparseProthPolynomial.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/SparseSupportLifting.hpp
    title: fast/convolution/detail/SparseSupportLifting.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_convolution.cpp
    title: benchmarks/sparse_nonnegative_convolution.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_dense_outliers.cpp
    title: benchmarks/sparse_nonnegative_dense_outliers.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_factored_origins.cpp
    title: benchmarks/sparse_nonnegative_factored_origins.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_fold_retention.cpp
    title: benchmarks/sparse_nonnegative_fold_retention.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_guaranteed.cpp
    title: benchmarks/sparse_nonnegative_guaranteed.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_local_tiles.cpp
    title: benchmarks/sparse_nonnegative_local_tiles.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_mixed_radix.cpp
    title: benchmarks/sparse_nonnegative_mixed_radix.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_oblique.cpp
    title: benchmarks/sparse_nonnegative_oblique.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_residue_ladders.cpp
    title: benchmarks/sparse_nonnegative_residue_ladders.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_tile_profiles.cpp
    title: benchmarks/sparse_nonnegative_tile_profiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_convolution.cpp
    title: tests/sparse_nonnegative_convolution.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_dense_outliers.cpp
    title: tests/sparse_nonnegative_dense_outliers.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_factored_origins.cpp
    title: tests/sparse_nonnegative_factored_origins.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_fold_kernel.cpp
    title: tests/sparse_nonnegative_fold_kernel.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_guaranteed.cpp
    title: tests/sparse_nonnegative_guaranteed.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_lift_kernels.cpp
    title: tests/sparse_nonnegative_lift_kernels.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_local_tiles.cpp
    title: tests/sparse_nonnegative_local_tiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_mixed_radix.cpp
    title: tests/sparse_nonnegative_mixed_radix.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_residue_ladders.cpp
    title: tests/sparse_nonnegative_residue_ladders.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_retained_folds.cpp
    title: tests/sparse_nonnegative_retained_folds.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_strided_tiles.cpp
    title: tests/sparse_nonnegative_strided_tiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_tile_profiles.cpp
    title: tests/sparse_nonnegative_tile_profiles.cpp
  - icon: ':warning:'
    path: tests/sparse_nonnegative_unit_pairs.cpp
    title: tests/sparse_nonnegative_unit_pairs.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/SparseNonnegativeConvolution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/SparseNonnegativeConvolution.hpp
  bundledCode: "#line 2 \"fast/convolution/SparseNonnegativeConvolution.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/SparseNonnegativeConvolution.hpp.html\n\
    #line 2 \"fast/convolution/Convolution64.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/Convolution64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::fast {\nnamespace convolution64_detail {\nusing U=std::uint64_t;\nusing\
    \ W=__uint128_t;\nusing F=std::uint32_t;\nusing S=std::size_t;\nconstexpr U p0=998244353,p1=754974721,p2=469762049,p01=p0*p1;\n\
    constexpr W product=W(p01)*p2;\nconstexpr S max_length=S(1)<<23;\nstatic_assert(W(max_length)*(W(0xffffffff)*0xffffffff)<product);\n\
    \ntemplate<U P>\nconstexpr F power(U x,U n){\n    U out=1;\n    while(n){if(n&1)out=out*x%P;x=x*x%P;n>>=1;}\n\
    \    return F(out);\n}\ntemplate<U P,U G>\nstd::vector<F> roots(S n){\n    std::vector<F>\
    \ r(n);\n    for(S k=1;k<n;k*=2){\n        const U w=power<P>(G,(P-1)/(2*k));\n\
    \        r[k]=1;\n        for(S j=1;j<k;++j)r[k+j]=F(r[k+j-1]*w%P);\n    }\n \
    \   return r;\n}\ntemplate<U P>\nvoid forward(std::vector<F>& a,const std::vector<F>&\
    \ r){\n    const S n=a.size();\n    for(S k=n/2;k;k/=2) for(S i=0;i<n;i+=2*k){\n\
    \        const F u0=a[i],v0=a[i+k];\n        const F sum0=u0+v0;\n        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;\n\
    \        for(S j=1;j<k;++j){\n            const F u=a[i+j],v=a[i+k+j],sum=u+v;\n\
    \            a[i+j]=sum>=P?sum-P:sum;\n            a[i+k+j]=F(U(u>=v?u-v:u+P-v)*r[k+j]%P);\n\
    \        }\n    }\n}\ntemplate<U P>\nvoid inverse(std::vector<F>& a,const std::vector<F>&\
    \ r){\n    const S n=a.size();\n    for(S k=1;k<n;k*=2) for(S i=0;i<n;i+=2*k){\n\
    \        const F u0=a[i],v0=a[i+k];\n        const F sum0=u0+v0;\n        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;\n\
    \        for(S j=1;j<k;++j){\n            const F u=a[i+j],v=F(U(a[i+k+j])*(P-r[2*k-j])%P),sum=u+v;\n\
    \            a[i+j]=sum>=P?sum-P:sum;\n            a[i+k+j]=u>=v?u-v:u+P-v;\n\
    \        }\n    }\n    const U inv=power<P>(n,P-2);\n    for(auto& x:a)x=F(x*inv%P);\n\
    }\ntemplate<U P,U G,class Consume>\nvoid diagonals(std::span<const U> a,std::span<const\
    \ U> b,S n,S out,U mod,\n               bool direct,int count,Consume consume){\n\
    \    const auto r=roots<P,G>(n);\n    std::array<std::vector<F>,4> data;\n   \
    \ const auto load=[&](std::span<const U> src,int lo,int hi){\n        data[lo].resize(n);\n\
    \        if(!direct)data[hi].resize(n);\n        for(S i=0;i<src.size();++i){\n\
    \            const U x=mod?src[i]%mod:src[i];\n            data[lo][i]=F((direct?x:U(F(x)))%P);\n\
    \            if(!direct)data[hi][i]=F((x>>32)%P);\n        }\n        forward<P>(data[lo],r);\n\
    \        if(!direct)forward<P>(data[hi],r);\n    };\n    load(a,0,1);load(b,2,3);\n\
    \    std::vector<F> w(n);\n    for(int d=0;d<count;++d){\n        if(d==0)for(S\
    \ i=0;i<n;++i)w[i]=F(U(data[0][i])*data[2][i]%P);\n        else if(d==1)for(S\
    \ i=0;i<n;++i)\n            w[i]=F((U(data[0][i])*data[3][i]+U(data[1][i])*data[2][i])%P);\n\
    \        else for(S i=0;i<n;++i)w[i]=F(U(data[1][i])*data[3][i]%P);\n        inverse<P>(w,r);\n\
    \        for(S i=0;i<out;++i)consume(d,i,w[i]);\n    }\n}\n\ninline std::vector<U>\
    \ run(std::span<const U> a,std::span<const U> b,U mod,S budget){\n    if(a.empty()||b.empty())return\
    \ {};\n    if(a.size()>max_length || b.size()>max_length-(a.size()-1))\n     \
    \   throw std::length_error(\"convolution64 transform length exceeded\");\n  \
    \  const S out=a.size()+b.size()-1,small=std::min(a.size(),b.size());\n    if(out>budget/sizeof(U))throw\
    \ std::length_error(\"convolution64 memory budget exceeded\");\n    if(mod==1)return\
    \ std::vector<U>(out);\n    if(small<=16){\n        std::vector<U> c(out);\n \
    \       for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j){\n            if(mod)c[i+j]=U((W(c[i+j])+W(a[i])*b[j]%mod)%mod);\n\
    \            else c[i+j]+=a[i]*b[j];\n        }\n        return c;\n    }\n\n\
    \    U ma=0,mb=0;\n    for(U x:a)ma=std::max(ma,mod?x%mod:x);\n    for(U x:b)mb=std::max(mb,mod?x%mod:x);\n\
    \    if(!ma||!mb)return std::vector<U>(out);\n    const bool direct=W(ma)*mb<=(product-1)/small;\n\
    \    const int count=direct?1:mod?3:2;\n    const S n=std::bit_ceil(out);\n  \
    \  const W memory=W(out)*(count+1)*sizeof(U)+W(n)*(direct?4:6)*sizeof(F);\n  \
    \  if(memory>budget)throw std::length_error(\"convolution64 memory budget exceeded\"\
    );\n    std::vector<U> c(out),acc(S(count)*out);\n    diagonals<p0,3>(a,b,n,out,mod,direct,count,[&](int\
    \ d,S i,F r){acc[S(d)*out+i]=r;});\n    constexpr U inv0=power<p1>(p0%p1,p1-2),inv01=power<p2>(p01%p2,p2-2);\n\
    \    diagonals<p1,11>(a,b,n,out,mod,direct,count,[&](int d,S i,F r){\n       \
    \ U& x=acc[S(d)*out+i];\n        x+=p0*((r+p1-x%p1)*inv0%p1);\n    });\n    const\
    \ U weights[]={1,mod?U((W(1)<<32)%mod):0,mod?U((W(1)<<64)%mod):0};\n    diagonals<p2,3>(a,b,n,out,mod,direct,count,[&](int\
    \ d,S i,F r){\n        const U x=acc[S(d)*out+i];\n        const W exact=x+W(p01)*((r+p2-x%p2)*inv01%p2);\n\
    \        if(mod)c[i]=U((W(c[i])+(exact%mod)*weights[d]%mod)%mod);\n        else\
    \ c[i]+=U(exact)<<(32*d);\n    });\n    return c;\n}\n} // namespace convolution64_detail\n\
    \ninline std::vector<std::uint64_t> convolution_mod_u64(\n        std::span<const\
    \ std::uint64_t> a,std::span<const std::uint64_t> b,std::uint64_t modulus,\n \
    \       std::size_t memory_budget=std::size_t(512)<<20){\n    if(!modulus)throw\
    \ std::invalid_argument(\"zero convolution64 modulus\");\n    return convolution64_detail::run(a,b,modulus,memory_budget);\n\
    }\ninline std::vector<std::uint64_t> convolution_wrap_u64(\n        std::span<const\
    \ std::uint64_t> a,std::span<const std::uint64_t> b,\n        std::size_t memory_budget=std::size_t(512)<<20){\n\
    \    return convolution64_detail::run(a,b,0,memory_budget);\n}\n} // namespace\
    \ eez::fast\n#line 2 \"fast/convolution/detail/SparseSupportLifting.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseSupportLifting.hpp.html\n\
    // Deterministic output-sensitive multiplication; BFN, SODA 2022, sections 3.1\
    \ and 3.3.\n#line 2 \"fast/convolution/detail/SparseProthPolynomial.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseProthPolynomial.hpp.html\n\
    // Internal arithmetic for deterministic interpolation on arbitrary uint64_t indices.\n\
    // Coefficients of every polynomial are stored in ascending degree.\n#line 11\
    \ \"fast/convolution/detail/SparseProthPolynomial.hpp\"\n#include <type_traits>\n\
    #if defined(__AVX2__)\n#include <immintrin.h>\n#endif\n\nnamespace eez::fast::sparse_proth_detail\
    \ {\nusing U128 = __uint128_t;\nstruct F {\n    static constexpr U128 P = (U128(25)\
    \ << 64) + 1;\n    U128 v{};\n    constexpr F(std::uint64_t x = 0) : v(x) {}\n\
    \    static constexpr F raw(U128 x) { F f; f.v = x; return f; }\n    // P = 25*2^64+1.\
    \ 3^((P-1)/2) = -1 (Proth certificate).\n    // Thus 3^25 has exact order 2^64,\
    \ including at the largest index.\n    static constexpr F root() { return F(847288609443ULL);\
    \ }\n    friend constexpr bool operator==(F, F) = default;\n    friend constexpr\
    \ F operator+(F a, F b) { U128 x=a.v+b.v; return raw(x>=P ? x-P : x); }\n    friend\
    \ constexpr F operator-(F a, F b) { return raw(a.v>=b.v ? a.v-b.v : a.v+P-b.v);\
    \ }\n    constexpr F operator-() const { return raw(v ? P-v : 0); }\n    friend\
    \ constexpr F operator*(F a, F b) {\n        using U64=std::uint64_t;\n      \
    \  const U64 al=U64(a.v), bl=U64(b.v), ah=U64(a.v>>64), bh=U64(b.v>>64);\n   \
    \     const U128 ll=U128(al)*bl;\n        // a*b = lo(ll)+2^64*h. Write h=25*q+r,\
    \ so h*2^64 = r*2^64-q mod P.\n        // h<626*2^64, q<P, and every intermediate\
    \ in this reduction fits U128.\n        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);\n\
    \        const U128 q=h/25, r=h-25*q;\n        const U128 x=(r<<64)+U64(ll)+P-q;\n\
    \        return raw(x>=P ? x-P : x);\n    }\n    // Fixed-factor representation\
    \ b'=b/25 mod P. Then 25ab' equals b*a\n    // mod P, and the divisor in the last\
    \ reduction has only a 10-bit dividend.\n    constexpr F pre() const { return\
    \ *this * raw(P-(U128(1)<<64)); }\n    static constexpr F mul_pre(F a,F bs) {\n\
    \        using U64=std::uint64_t;\n        const U64 al=U64(a.v),bl=U64(bs.v),ah=U64(a.v>>64),bh=U64(bs.v>>64);\n\
    \        const U128 ll=U128(al)*bl;\n        const U128 h=(ll>>64)+U128(ah)*bl+U128(bh)*al+(U128(ah*bh)<<64);\n\
    \        // 25*(lo + 2^64*h) = 25*lo-h mod P; 0<=h<=625*2^64.\n        const U128\
    \ x=(26*P+25*U128(U64(ll)))-h;\n        const unsigned hi=unsigned(x>>64), q=hi/25;\n\
    \        const U128 r=(U128(hi-q*25)<<64)+U64(x);\n        return raw(r>=q ? r-q\
    \ : r+P-q);\n    }\n    constexpr F& operator+=(F b) { return *this=*this+b; }\n\
    \    constexpr F& operator-=(F b) { return *this=*this-b; }\n    constexpr F&\
    \ operator*=(F b) { return *this=*this*b; }\n    constexpr F pow(U128 n) const\
    \ {\n        F x=*this, y(1);\n        while(n) { if(n & 1) y*=x; n>>=1; if(n)\
    \ x*=x; }\n        return y;\n    }\n    static constexpr F stage_root(unsigned\
    \ lg) { return root().pow(U128(1)<<(64-lg)); }\n    constexpr F inv() const {\n\
    \        if(!v) throw std::domain_error(\"zero has no inverse\");\n        return\
    \ pow(P-2);\n    }\n};\nstatic_assert(F(3).pow((F::P-1)/2) == -F(1));\nstatic_assert(F::root().pow(U128(1)<<63)\
    \ == -F(1));\n// Optional Goldilocks field for supports spanning less than its\
    \ multiplicative\n// order, with total positive mass below its characteristic.\
    \ The fixed 69-bit\n// field remains an unconditional full-uint64 fallback.\n\
    struct Word {\n    using U64=std::uint64_t;\n    static constexpr U64 eps=0xffffffffULL,\
    \ P=0xffffffff00000001ULL;\n    U64 v{};\n    constexpr Word(U64 x=0):v(x>=P?x-P:x){}\n\
    \    static constexpr Word raw(U64 x){Word a;a.v=x;return a;}\n    // 7 has order\
    \ 2^32*(3*5*17*257*65537) in this field.\n    static constexpr Word root(){return\
    \ Word(7);}\n    friend constexpr bool operator==(Word,Word)=default;\n    friend\
    \ constexpr Word operator+(Word a,Word b){\n        U64 s=a.v+b.v;\n        if(s<a.v)s+=eps;\n\
    \        return Word(s);\n    }\n    friend constexpr Word operator-(Word a,Word\
    \ b){\n        U64 s=a.v-b.v;\n        if(a.v<b.v)s-=eps;\n        return raw(s);\n\
    \    }\n    constexpr Word operator-()const{return raw(v?P-v:0);}\n    friend\
    \ constexpr Word operator*(Word a,Word b){\n        const U128 z=U128(a.v)*b.v;\n\
    \        const U64 l=U64(z), h=U64(z>>64);\n        const U64 u=h>>32, w=std::uint32_t(h)*eps;\n\
    \        // 2^64 = 2^32-1, 2^96=-1. Thus z = l-u+w (mod P).\n        U64 t=l-u;\
    \ if(l<u)t-=eps;\n        U64 r=t+w; if(r<t)r+=eps;\n        return Word(r);\n\
    \    }\n    constexpr Word& operator+=(Word b){return *this=*this+b;}\n    constexpr\
    \ Word& operator-=(Word b){return *this=*this-b;}\n    constexpr Word& operator*=(Word\
    \ b){return *this=*this*b;}\n    constexpr Word pre()const{return *this;}\n  \
    \  static constexpr Word mul_pre(Word a,Word b){return a*b;}\n    constexpr Word\
    \ pow(U64 k)const {\n        Word x=*this,y(1);\n        while(k){if(k&1)y*=x;k>>=1;if(k)x*=x;}\n\
    \        return y;\n    }\n    constexpr Word inv()const {\n        if(!v)throw\
    \ std::domain_error(\"zero has no inverse\");\n        return pow(P-2);\n    }\n\
    \    static constexpr Word stage_root(unsigned lg){\n        if(lg>32)throw std::length_error(\"\
    Goldilocks transform length\");\n        return root().pow((P-1)>>lg);\n    }\n\
    };\nstatic_assert(Word(7).pow(Word::P-1)==Word(1));\nstatic_assert([]{\n    for(std::uint64_t\
    \ q:{2u,3u,5u,17u,257u,65537u})\n        if(Word(7).pow((Word::P-1)/q)==Word(1))return\
    \ false;\n    return true;\n}());\n#if defined(__AVX2__)\nnamespace word_simd\
    \ {\n#if defined(__AVX512F__) && defined(__AVX512DQ__)\nusing V=__m512i; using\
    \ Mask=__mmask8;\ninline constexpr std::size_t lanes=8;\ninline V load(const Word*\
    \ p){return _mm512_loadu_si512(p);}\ninline void put(Word* p,V x){_mm512_storeu_si512(p,x);}\n\
    inline V fill(std::uint64_t x){return _mm512_set1_epi64(std::bit_cast<std::int64_t>(x));}\n\
    inline V plus(V x,V y){return _mm512_add_epi64(x,y);}\ninline V minus(V x,V y){return\
    \ _mm512_sub_epi64(x,y);}\ninline V both(V x,V y){return _mm512_and_si512(x,y);}\n\
    inline V either(V x,V y){return _mm512_or_si512(x,y);}\ninline V shl32(V x){return\
    \ _mm512_maskz_slli_epi64(0xff,x,32);}\ninline V shr32(V x){return _mm512_maskz_srli_epi64(0xff,x,32);}\n\
    inline V prod32(V x,V y){return _mm512_maskz_mul_epu32(0xff,x,y);}\ninline Mask\
    \ less(V x,V y){return _mm512_cmplt_epu64_mask(x,y);}\ninline V incr(V x,Mask\
    \ m){return _mm512_mask_add_epi64(x,m,x,fill(Word::eps));}\ninline V decr(V x,Mask\
    \ m){return _mm512_mask_sub_epi64(x,m,x,fill(Word::eps));}\ninline Mask mor(Mask\
    \ x,Mask y){return Mask(x|y);}\n#else\nusing V=__m256i;using Mask=__m256i;\ninline\
    \ constexpr std::size_t lanes=4;\ninline V load(const Word* p){return _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i_u*>(p));}\ninline void put(Word* p,V x){_mm256_storeu_si256(reinterpret_cast<__m256i_u*>(p),x);}\n\
    inline V fill(std::uint64_t x){return _mm256_set1_epi64x(std::bit_cast<std::int64_t>(x));}\n\
    inline V plus(V x,V y){return _mm256_add_epi64(x,y);}\ninline V minus(V x,V y){return\
    \ _mm256_sub_epi64(x,y);}\ninline V both(V x,V y){return _mm256_and_si256(x,y);}\n\
    inline V either(V x,V y){return _mm256_or_si256(x,y);}\ninline V shl32(V x){return\
    \ _mm256_slli_epi64(x,32);}\ninline V shr32(V x){return _mm256_srli_epi64(x,32);}\n\
    inline V prod32(V x,V y){return _mm256_mul_epu32(x,y);}\ninline Mask less(V x,V\
    \ y){const auto sign=fill(std::uint64_t(1)<<63);return _mm256_cmpgt_epi64(_mm256_xor_si256(y,sign),_mm256_xor_si256(x,sign));}\n\
    inline V incr(V x,Mask m){return plus(x,both(m,fill(Word::eps)));}\ninline V decr(V\
    \ x,Mask m){return minus(x,both(m,fill(Word::eps)));}\ninline Mask mor(Mask x,Mask\
    \ y){return either(x,y);}\n#endif\nstatic_assert(sizeof(Word)==sizeof(std::uint64_t));\n\
    inline V add(V x,V y) {\n    const V z=plus(x,y);\n    return incr(z,mor(less(z,x),less(fill(Word::P-1),z)));\n\
    }\ninline V sub(V x,V y) {return decr(minus(x,y),less(x,y));}\ninline V mul(V\
    \ a,V b) {\n    const V M=fill(Word::eps),a1=shr32(a),b1=shr32(b);\n    const\
    \ V ll=prod32(a,b),lh=prod32(a,b1),hl=prod32(a1,b),hh=prod32(a1,b1);\n    const\
    \ V mid=plus(shr32(ll),plus(both(lh,M),both(hl,M)));\n    const V lo=either(both(ll,M),shl32(mid));\n\
    \    const V hi=plus(plus(hh,shr32(mid)),plus(shr32(lh),shr32(hl)));\n    const\
    \ V u=shr32(hi),v=both(hi,M);\n    // Identical Goldilocks reduction to the scalar\
    \ operator*. After the\n    // borrow adjustment t<=2^64-1; (2^32-1)^2+t<2p, so\
    \ one carry-adjust suffices.\n    const V t=decr(minus(lo,u),less(lo,u));\n  \
    \  return add(t,minus(shl32(v),v));\n}\ninline const std::vector<Word>& inverse_roots(const\
    \ std::vector<Word>& r,std::size_t n){\n    static thread_local std::vector<Word>\
    \ back{Word(0),Word(1)};\n    if(back.size()<n){\n        const auto old=back.size();back.resize(n);\n\
    \        for(std::size_t m=old/2;m<n;m*=2){\n            back[m]=Word(1);\n  \
    \          for(std::size_t i=1;i<m;++i)back[m+i]=-r[2*m-i];\n        }\n    }\n\
    \    return back;\n}\ninline void long_stage(std::vector<Word>& a,const std::vector<Word>&\
    \ root,\n                       std::size_t m,bool inverse){\n    for(std::size_t\
    \ i=0;i<a.size();i+=2*m)for(std::size_t j=0;j<m;j+=lanes){\n        const V x=load(a.data()+i+j),y=load(a.data()+i+j+m),r=load(root.data()+m+j);\n\
    \        if(!inverse){\n            put(a.data()+i+j,add(x,y));put(a.data()+i+j+m,mul(sub(x,y),r));\n\
    \        }else{\n            const auto z=mul(y,r);put(a.data()+i+j,add(x,z));put(a.data()+i+j+m,sub(x,z));\n\
    \        }\n    }\n}\n} // namespace word_simd\n#endif\n\nusing Poly=std::vector<F>;\n\
    \n// Twiddles in the preconditioned representation. Forward DIF and inverse DIT\n\
    // share bit-reversed frequency ordering, so convolution needs no permutation.\n\
    template<class K>\ninline const std::vector<K>& ntt_roots(std::size_t n) {\n \
    \   using Poly=std::vector<K>;\n    static thread_local Poly roots{K(0),K(1).pre()};\n\
    \    if(roots.size()<n) {\n        const std::size_t old=roots.size(); roots.resize(n);\n\
    \        for(std::size_t m=old;m<n;m*=2) {\n            const unsigned lg=unsigned(std::bit_width(m));\n\
    \            const K w=K::stage_root(lg).pre();\n            for(std::size_t j=m/2;j<m;++j)\
    \ {\n                roots[2*j]=roots[j]; roots[2*j+1]=K::mul_pre(roots[j],w);\n\
    \            }\n        }\n    }\n    return roots;\n}\ntemplate<class K>\ninline\
    \ void ntt_unordered(std::vector<K>& a, bool inverse) {\n    const std::size_t\
    \ n=a.size();\n    if(!std::has_single_bit(n)) throw std::invalid_argument(\"\
    expected a power of two\");\n    if(n==1) return;\n    const auto& r=ntt_roots<K>(n);\n\
    \    if(!inverse) {\n        for(std::size_t m=n/2;m;m/=2) {\n#if defined(__AVX2__)\n\
    \            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){\n \
    \               word_simd::long_stage(a,r,m,false); continue;\n            }\n\
    #endif\n            for(std::size_t i=0;i<n;i+=2*m) {\n                const K\
    \ x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;\n                for(std::size_t\
    \ j=1;j<m;++j) {\n                    K x=a[i+j],y=a[i+j+m];a[i+j]=x+y;\n    \
    \                a[i+j+m]=K::mul_pre(x-y,r[m+j]);\n                }\n       \
    \     }\n        }\n    } else {\n        for(std::size_t m=1;m<n;m*=2) {\n#if\
    \ defined(__AVX2__)\n            if constexpr(std::is_same_v<K,Word>) if(m>=word_simd::lanes){\n\
    \                word_simd::long_stage(a,word_simd::inverse_roots(r,n),m,true);\
    \ continue;\n            }\n#endif\n            for(std::size_t i=0;i<n;i+=2*m)\
    \ {\n                const K x0=a[i],y0=a[i+m];a[i]=x0+y0;a[i+m]=x0-y0;\n    \
    \            for(std::size_t j=1;j<m;++j) {\n                    // w^(-j) = -w^(m-j);\
    \ swap signs in butterflies instead.\n                    K x=a[i+j],y=K::mul_pre(a[i+j+m],r[2*m-j]);\n\
    \                    a[i+j]=x-y; a[i+j+m]=x+y;\n                }\n          \
    \  }\n        }\n        const K inv_n=K::raw(K::P-(K::P-1)/n).pre();\n      \
    \  for(K& x:a) x=K::mul_pre(x,inv_n);\n    }\n}\ntemplate<class K>\ninline void\
    \ ntt(std::vector<K>& a, bool inverse) {\n    const std::size_t n=a.size();\n\
    \    if(!std::has_single_bit(n)) throw std::invalid_argument(\"expected a power\
    \ of two\");\n    const auto bitrev=[&] {\n        for(std::size_t i=1,j=0;i<n;++i)\
    \ {\n            std::size_t k=n/2; for(;j&k;k/=2)j^=k; j^=k;\n            if(i<j)std::swap(a[i],a[j]);\n\
    \        }\n    };\n    if(inverse) bitrev();\n    ntt_unordered(a,inverse);\n\
    \    if(!inverse) bitrev();\n}\ntemplate<class K>\ninline std::vector<K> mul(const\
    \ std::vector<K>& a, const std::vector<K>& b) {\n    using Poly=std::vector<K>;\n\
    \    if(a.empty() || b.empty()) return {};\n    const std::size_t mx=a.max_size();\n\
    \    if(a.size()>mx-(b.size()-1)) throw std::length_error(\"polynomial too long\"\
    );\n    const std::size_t k=a.size()+b.size()-1;\n    if(std::min(a.size(),b.size())<=20)\
    \ {\n        Poly c(k);\n        for(std::size_t i=0;i<a.size();++i)\n       \
    \     for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n\
    \    }\n    // vector<F>::max_size is well below the highest representable bit.\n\
    \    const std::size_t n=std::bit_ceil(k);\n    if(n>mx) throw std::length_error(\"\
    transform too long\");\n    Poly x=a,y=b; x.resize(n); y.resize(n);\n    ntt_unordered(x,false);\
    \ ntt_unordered(y,false);\n    for(std::size_t i=0;i<n;++i) x[i]*=y[i];\n    ntt_unordered(x,true);\
    \ x.resize(k); return x;\n}\n\n// Return the first n coefficients of 1/f. n=0\
    \ is allowed.\ntemplate<class K>\ninline std::vector<K> inv_series(const std::vector<K>&\
    \ f, std::size_t n) {\n    using Poly=std::vector<K>;\n    if(!n) return {};\n\
    \    if(f.empty() || !f[0].v) throw std::domain_error(\"series inverse needs an\
    \ invertible constant\");\n    Poly g{f[0]==K(1)?K(1):f[0].inv()};\n    while(g.size()<n)\
    \ {\n        const auto m=std::min(n,2*g.size());\n        Poly prefix(f.begin(),f.begin()+std::min(f.size(),m));\n\
    \        Poly err=mul(prefix,g); err.resize(m);\n        // Only the high half\
    \ of 2-f*g is needed; the low half is exactly 1.\n        Poly e(err.begin()+g.size(),err.end());\n\
    \        Poly high=mul(g,e);\n        const auto old=g.size(); g.resize(m);\n\
    \        for(std::size_t i=old;i<m;++i) g[i]=-high[i-old];\n    }\n    return\
    \ g;\n}\n\n// a modulo a monic b; the returned vector has degree < deg(b) (not\
    \ trimmed).\ntemplate<class K>\ninline std::vector<K> rem(const std::vector<K>&\
    \ a, const std::vector<K>& b) {\n    using Poly=std::vector<K>;\n    if(b.empty()\
    \ || b.back()!=K(1)) throw std::invalid_argument(\"expected a monic divisor\"\
    );\n    if(a.size()<b.size()) return a;\n    const std::size_t d=b.size()-1;\n\
    \    if(!d) return {};\n    const auto qn=a.size()-d;\n    if(d<=20 || qn<=20)\
    \ {\n        Poly r=a;\n        for(std::size_t i=r.size();i-- > d;) {\n     \
    \       const K q=r[i];\n            for(std::size_t j=0;j<d;++j) r[i-d+j]-=q*b[j];\n\
    \        }\n        r.resize(d); return r;\n    }\n    Poly ar(a.rbegin(),a.rbegin()+qn);\n\
    \    Poly br(b.rbegin(),b.rbegin()+std::min(qn,b.size()));\n    Poly q=mul(ar,inv_series(br,qn));\n\
    \    q.resize(qn); std::reverse(q.begin(),q.end());\n    Poly r=mul(q,b); r.resize(d);\n\
    \    for(std::size_t i=0;i<d;++i) r[i]=a[i]-r[i];\n    return r;\n}\n} // namespace\
    \ eez::fast::sparse_proth_detail\n#line 10 \"fast/convolution/detail/SparseSupportLifting.hpp\"\
    \n#include <limits>\n#include <queue>\n#include <utility>\n#line 14 \"fast/convolution/detail/SparseSupportLifting.hpp\"\
    \n\nnamespace eez::fast::sparse_lift_detail {\nusing sparse_proth_detail::F;\n\
    using sparse_proth_detail::Poly;\nusing sparse_proth_detail::mul;\nusing sparse_proth_detail::rem;\n\
    using sparse_proth_detail::inv_series;\nusing S = std::size_t;\nusing U = std::uint64_t;\n\
    using W = __uint128_t;\ninline S dense_max_size(){const Poly empty; return empty.max_size();}\n\
    \ntemplate<class E> inline E node(U e) {\n    static const auto powers=[] {\n\
    \        std::array<E,64> v{}; v[0]=E::root();\n        for(S i=1;i<v.size();++i)\
    \ v[i]=v[i-1]*v[i-1];\n        return v;\n    }();\n    E r(1);\n    while(e)\
    \ { r*=powers[std::countr_zero(e)]; e&=e-1; }\n    return r;\n}\n\ntemplate<class\
    \ E,class Term>\nstd::pair<std::vector<E>,std::vector<E>> generating(const std::vector<Term>&\
    \ xs,S l,S r) {\n    using Poly=std::vector<E>;\n    // numerator / denominator\
    \ = sum c_i / (1 - root^i X).\n    if(r-l==1) return {{E(xs[l].coefficient)},\
    \ {E(1),-node<E>(xs[l].exponent)}};\n    const S m=l+(r-l)/2;\n    auto [al,bl]=generating<E>(xs,l,m);\n\
    \    auto [ar,br]=generating<E>(xs,m,r);\n    Poly a=mul(al,br),b=mul(ar,bl);\n\
    \    for(S i=0;i<a.size();++i) a[i]+=b[i]; // both lengths are r-l\n    return\
    \ {std::move(a),mul(bl,br)};\n}\n\ntemplate<class E,class Term>\nstd::vector<E>\
    \ moments(const std::vector<Term>& xs,S n) {\n    using Poly=std::vector<E>;\n\
    \    auto [a,b]=generating<E>(xs,0,xs.size());\n    Poly f=mul(a,inv_series(b,n));\
    \ f.resize(n);\n    return f;\n}\n\n// Monic product tree for P=prod(X-r_i), shared\
    \ by numerator and P' evaluation.\ntemplate<class E> struct BasicTree {\n    using\
    \ Poly=std::vector<E>;\n    static constexpr S leaf=16;\n    struct Block { S\
    \ l,r,left=0,right=0; Poly p; };\n    const Poly& roots;\n    std::vector<Block>\
    \ blocks;\n    explicit BasicTree(const Poly& rs) : roots(rs) { build(0,rs.size());\
    \ }\n    S build(S l,S r) {\n        const S at=blocks.size();\n        blocks.push_back({l,r,0,0,{}});\n\
    \        if(r-l<=leaf) {\n            Poly p{E(1)};\n            for(S i=l;i<r;++i)\
    \ p=mul(p,Poly{-roots[i],E(1)});\n            blocks[at].p=std::move(p);\n   \
    \     } else {\n            const S m=l+(r-l)/2;\n            const S a=build(l,m),\
    \ b=build(m,r);\n            blocks[at].left=a; blocks[at].right=b;\n        \
    \    blocks[at].p=mul(blocks[a].p,blocks[b].p);\n        }\n        return at;\n\
    \    }\n    // h are the first d Laurent coefficients of a proper fraction with\n\
    \    // denominator the node polynomial P: f/P = x^-1 sum h[j] x^-j.\n    // For\
    \ a child with complement B, discard the polynomial part of\n    // (f/P)*B. Its\
    \ first d-deg(B) negative coefficients are exactly the\n    // middle product\
    \ (h * reverse(B))[deg(B)..d). This lets both children\n    // share the two forward\
    \ transforms; only one reciprocal per tree is needed.\n    void moments_down(S\
    \ at,const Poly& h,const Poly& k,Poly& vals,Poly& deriv) const {\n        const\
    \ auto& a=blocks[at];\n        const S n=a.r-a.l;\n        if(n<=leaf) {\n   \
    \         for(S i=a.l;i<a.r;++i) {\n                // P/(x-r_i), in descending\
    \ coefficient order (synthetic division).\n                E z(1),v=h[n-1],w=k[n-1];\n\
    \                for(S j=n-1;j>0;--j) {\n                    z=a.p[j]+roots[i]*z;\
    \ v+=h[j-1]*z; w+=k[j-1]*z;\n                }\n                vals[i]=v; deriv[i]=w;\n\
    \            }\n            return;\n        }\n        const S kids[2]={a.left,a.right};\n\
    \        if(n<=96) {\n            for(unsigned side=0;side<2;++side) {\n     \
    \           const auto& b=blocks[kids[side^1]].p; const S bd=b.size()-1,d=n-bd;\n\
    \                Poly v(d),w(d);\n                for(S j=0;j<d;++j) for(S i=0;i<b.size();++i)\
    \ {\n                    v[j]+=h[j+i]*b[i]; w[j]+=k[j+i]*b[i];\n             \
    \   }\n                moments_down(kids[side],v,w,vals,deriv);\n            }\n\
    \            return;\n        }\n        const S N=std::bit_ceil(n);\n       \
    \ Poly H=h,K=k; H.resize(N); K.resize(N);\n        using sparse_proth_detail::ntt_unordered;\n\
    \        ntt_unordered(H,false); ntt_unordered(K,false);\n        for(unsigned\
    \ side=0;side<2;++side) {\n            const auto& b=blocks[kids[side^1]].p; const\
    \ S bd=b.size()-1;\n            Poly v(b.rbegin(),b.rend()); v.resize(N); ntt_unordered(v,false);\n\
    \            Poly w(N);\n            for(S i=0;i<N;++i) {w[i]=v[i]*K[i];v[i]*=H[i];}\n\
    \            ntt_unordered(v,true); ntt_unordered(w,true);\n            // Since\
    \ N>=n, wraparound from the ordinary product can only\n            // affect indices\
    \ below bd; the middle interval is unchanged.\n            Poly vh(v.begin()+bd,v.begin()+n),\
    \ wh(w.begin()+bd,w.begin()+n);\n            moments_down(kids[side],vh,wh,vals,deriv);\n\
    \        }\n    }\n    // h is already the moment vector of the requested coefficients.\n\
    \    void from_moments(const Poly& h,Poly& vals,Poly& deriv) const {\n       \
    \ const auto& p=blocks.front().p; const S n=p.size()-1;\n        Poly reversed(p.rbegin(),p.rend()),\
    \ rd(n);\n        for(S j=0;j<n;++j) rd[j]=E(U(n-j))*reversed[j];\n        Poly\
    \ k=mul(rd,inv_series(reversed,n)); k.resize(n);\n        moments_down(0,h,k,vals,deriv);\n\
    \    }\n\n};\n\ntemplate<class E,class Term>\nstd::vector<Term> interpolate_over(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,\n                         \
    \     const std::vector<U>& support) {\n    using Poly=std::vector<E>;\n    const\
    \ S n=support.size();\n    Poly c=moments<E>(a,n), v=moments<E>(b,n);\n    for(S\
    \ i=0;i<n;++i) c[i]*=v[i]; // (A*B)(g^i)\n    for(S i=0;i<n;++i) v[i]=node<E>(support[i]);\n\
    \    BasicTree<E> tree(v);\n    Poly den(n);\n    // The numerator's Laurent moments\
    \ are c itself, so it needn't be formed.\n    Poly out_vals(n); tree.from_moments(c,out_vals,den);\
    \ c.swap(out_vals);\n    // Each desired coefficient is q(r_i) / P'(r_i); use\
    \ one field inverse.\n    Poly prefix(n);\n    E product(1);\n    for(S i=0;i<n;++i)\
    \ { prefix[i]=product; product*=den[i]; }\n    E inv=product.inv();\n    for(S\
    \ i=n;i-->0;) {\n        c[i]*=inv*prefix[i]; inv*=den[i];\n    }\n    std::vector<Term>\
    \ out;\n    for(S i=0;i<n;++i) if(c[i].v) {\n        // Nonnegative coefficients\
    \ sum to at most UINT64_MAX < P.\n        if(c[i].v>std::numeric_limits<U>::max())\
    \ throw std::logic_error(\"sparse support lift coefficient\");\n        out.push_back({support[i],U(c[i].v)});\n\
    \    }\n    return out;\n}\n\n// Select the smaller exact field only when all\
    \ candidate nodes remain\n// distinct and the output coefficients cannot vanish\
    \ or wrap in it.\ntemplate<class Term>\nstd::vector<Term> interpolate(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                              const std::vector<U>&\
    \ support) {\n    using Word=sparse_proth_detail::Word;\n    if (!support.empty()\
    \ && support.back()-support.front()<Word::P-1 &&\n        std::max({support.size(),a.size(),b.size()})<(W(1)<<30))\
    \ {\n        W sa=0,sb=0;\n        for(const auto& t:a)sa+=t.coefficient;\n  \
    \      for(const auto& t:b)sb+=t.coefficient;\n        if(sa*sb<Word::P) return\
    \ interpolate_over<Word>(a,b,support);\n    }\n    return interpolate_over<F>(a,b,support);\n\
    }\n\ntemplate<class Term>\nstd::vector<Term> shifted(const std::vector<Term>&\
    \ a,unsigned h) {\n    std::vector<Term> v; v.reserve(a.size());\n    for(auto\
    \ x:a) {\n        x.exponent>>=h;\n        if(!v.empty() && v.back().exponent==x.exponent)\
    \ v.back().coefficient+=x.coefficient;\n        else v.push_back(x);\n    }\n\
    \    return v;\n}\n\ntemplate<class Term,class Convolve>\nstd::vector<Term> dense(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,Convolve& convolve) {\n    if(W(a.back().exponent)+b.back().exponent+1<=(S(1)<<23)){\n\
    \        std::vector<U> x(S(a.back().exponent)+1), y(S(b.back().exponent)+1);\n\
    \        for(auto t:a)x[S(t.exponent)]=t.coefficient;\n        for(auto t:b)y[S(t.exponent)]=t.coefficient;\n\
    \        const auto p=convolve(x,y);std::vector<Term> z;\n        for(S i=0;i<p.size();++i)if(p[i])z.push_back({U(i),p[i]});\n\
    \        return z;\n    }\n\n    Poly x(S(a.back().exponent)+1),y(S(b.back().exponent)+1);\n\
    \    for(auto t:a) x[S(t.exponent)]=F(t.coefficient);\n    for(auto t:b) y[S(t.exponent)]=F(t.coefficient);\n\
    \    auto p=mul(x,y);\n    std::vector<Term> z;\n    for(S i=0;i<p.size();++i)\
    \ if(p[i].v) z.push_back({U(i),U(p[i].v)});\n    return z;\n}\n\n// Stream sorted\
    \ pair sums, taking O(rows + output size) rather than O(pairs) space.\ntemplate<class\
    \ Term>\nbool enumerate(const std::vector<Term>& a,const std::vector<Term>& b,S\
    \ cap,std::vector<Term>& z) {\n    if(a.size()>b.size()) return enumerate(b,a,cap,z);\n\
    \    struct Pair { U key; S i,j; bool operator<(const Pair& o)const {return key>o.key;}\
    \ };\n    std::priority_queue<Pair> heap;\n    for(S i=0;i<a.size();++i) heap.push({a[i].exponent+b[0].exponent,i,0});\n\
    \    z.clear();\n    while(!heap.empty()) {\n        auto [key,i,j]=heap.top();\
    \ heap.pop();\n        const U c=a[i].coefficient*b[j].coefficient;\n        if(!z.empty()\
    \ && key==z.back().exponent) z.back().coefficient+=c;\n        else {\n      \
    \      if(z.size()==cap) { z.clear(); return false; }\n            z.push_back({key,c});\n\
    \        }\n        if(++j<b.size()) heap.push({a[i].exponent+b[j].exponent,i,j});\n\
    \    }\n    return true;\n}\n\n// A known candidate set permits exact, deterministic\
    \ isolation. Before doing\n// any transforms, assign every candidate to a bucket\
    \ in which it is the only\n// still unknown exponent. If the fixed set of widths\
    \ cannot certify complete\n// recovery, abandon the plan and use Vandermonde interpolation.\
    \ No random hash\n// assumptions, fingerprint acceptance, or unbounded retry.\n\
    template<class Term,class Convolve>\nbool bucket_level(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                  const std::vector<U>& support,Convolve&&\
    \ convolve,std::vector<Term>& z) {\n    const S k=support.size();\n    if(k<512\
    \ || k>(S(1)<<20)) return false;\n    std::vector<unsigned char> phase(k,0);\n\
    \    S missing=k;\n    std::vector<S> widths;\n    // A few unresolved exponents\
    \ do not require a full product tree. For\n    // a *known* output index e a single\
    \ two-pointer intersection computes\n    // sum_i A[i] B[e-i] exactly; budget\
    \ the combined scans by O(T).\n    const auto cheap_tail=[&] {\n        return\
    \ k>=1024 && (missing<=16 || W(missing)*(a.size()+W(b.size()))<=12*W(k));\n  \
    \  };\n    // A cyclic power-of-two transform needs no zero padding or division.\n\
    \    // Admit it only when its singleton coverage pays for the extra sketch;\n\
    \    // never replace the six original certification attempts with a weaker one.\n\
    \    if constexpr(requires{convolve.cyclic(std::declval<const std::vector<U>&>(),std::declval<const\
    \ std::vector<U>&>());}){\n        if(k>=2048){\n            const S m=std::bit_ceil(2*k);\n\
    \            std::vector<unsigned char> count(m,0);\n            for(U e:support){auto&\
    \ c=count[e&(m-1)];if(c<2)++c;}\n            S solved=0;\n            for(U e:support)solved+=count[e&(m-1)]==1;\n\
    \            if(8*solved>=7*k){\n                for(S i=0;i<k;++i)if(count[support[i]&(m-1)]==1)phase[i]=1;\n\
    \                widths.push_back(m);missing-=solved;\n            }\n       \
    \ }\n    }\n    for(S scale:{S(1),S(5),S(9),S(3),S(13),S(7)}) {\n        if(!missing\
    \ || cheap_tail())break;\n        const S m=(k+k*scale/8+11*scale)|S(1);\n   \
    \     if(2*m-1>(S(1)<<23)) continue;\n        const U reciprocal=U(((W(1)<<64)+m-1)/m);\n\
    \        const auto bucket=[&](U e){const U r=e-U(W(e)*reciprocal>>64)*m;return\
    \ r<m?r:r+m;};\n        std::vector<unsigned char> count(m,0);\n        for(S\
    \ i=0;i<k;++i) if(!phase[i]) {\n            auto& x=count[bucket(support[i])];\
    \ if(x<2) ++x;\n        }\n        const S before=missing;\n        for(S i=0;i<k;++i)\
    \ if(!phase[i] && count[bucket(support[i])]==1) {\n            phase[i]=static_cast<unsigned\
    \ char>(widths.size()+1); --missing;\n        }\n        if(before!=missing) widths.push_back(m);\n\
    \    }\n    if(missing && !cheap_tail()) return false;\n    std::vector<U> values(k);\n\
    \    for(S j=0;j<widths.size();++j) {\n        const S m=widths[j];\n        const\
    \ bool power=std::has_single_bit(m);\n        const U reciprocal=power?0:U(((W(1)<<64)+m-1)/m);\n\
    \        const auto bucket=[&](U e){if(power)return e&(m-1);const U r=e-U(W(e)*reciprocal>>64)*m;return\
    \ r<m?r:r+m;};\n        std::vector<U> x(m),y(m);\n        for(const auto t:a)\
    \ x[bucket(t.exponent)]+=t.coefficient;\n        for(const auto t:b) y[bucket(t.exponent)]+=t.coefficient;\n\
    \        std::vector<U> v;\n        if constexpr(requires{convolve.cyclic(x,y);}){\n\
    \            if(power)v=convolve.cyclic(x,y);else v=convolve(x,y);\n        }else\
    \ v=convolve(x,y);\n        for(S i=m;i<v.size();++i) v[i-m]+=v[i];\n        for(S\
    \ i=0;i<k;++i) if(phase[i]<j+1) v[bucket(support[i])]-=values[i];\n        for(S\
    \ i=0;i<k;++i) if(phase[i]==j+1) values[i]=v[bucket(support[i])];\n    }\n   \
    \ if(missing) for(S id=0;id<k;++id)if(!phase[id]){\n        const U e=support[id];\n\
    \        S i=0,j=b.size();\n        while(i<a.size()&&j){\n            const U\
    \ t=a[i].exponent+b[j-1].exponent;\n            if(t<e)++i;\n            else\
    \ if(t>e)--j;\n            else { values[id]+=a[i].coefficient*b[j-1].coefficient;\
    \ ++i;--j; }\n        }\n    }\n    z.clear();\n    for(S i=0;i<k;++i) if(values[i])\
    \ z.push_back({support[i],values[i]});\n    return true;\n}\n\n// Preconditions:\
    \ sorted positive inputs, no duplicates, exponent sum and total mass fit U.\n\
    // Intermediate cardinality may exceed the actual output by up to a factor of\
    \ two.\ntemplate<class Term,class Convolve>\nbool solve(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,S cap,\n           std::vector<Term>& z,unsigned&\
    \ interpolations,unsigned& buckets,Convolve&& convolve) {\n    const U high=a.back().exponent+b.back().exponent;\n\
    \    const W pairs=W(a.size())*b.size();\n    const W initial=W(a.size())+b.size()-1;\n\
    \    // Each positive level sum s is floor(e/2^h) or floor(e/2^h)-1\n    // for\
    \ some true output exponent e, hence at most 2T, NOT necessarily T.\n    std::vector<Term>\
    \ prev{{0,1}};\n    for(unsigned remaining=std::max(1u,unsigned(std::bit_width(high)));remaining;--remaining)\
    \ {\n        const unsigned h=remaining-1;\n        const W bound=std::max(initial,W(prev.size()));\n\
    \        if(pairs<=8*bound) return enumerate(a,b,cap,z);\n        if(W(high)+1<=4*bound\
    \ && W(high)+1<=dense_max_size()) {\n            z=dense(a,b,convolve); if(z.size()<=cap)\
    \ return true; z.clear(); return false;\n        }\n        const auto x=shifted(a,h),\
    \ y=shifted(b,h);\n        const U mx=x.back().exponent+y.back().exponent;\n \
    \       const W k=std::max(W(x.size())+y.size()-1,W(prev.size()));\n        if(W(mx)+1<=4*k\
    \ && W(mx)+1<=dense_max_size()) prev=dense(x,y,convolve);\n        else if(W(x.size())*y.size()<=8*k)\
    \ {\n            enumerate(x,y,std::numeric_limits<S>::max(),prev);\n        }\
    \ else {\n            std::vector<U> candidates;\n            for(const auto t:prev)\
    \ {\n                // The last candidate of a parent can also be the first of\
    \ the next.\n                for(unsigned j=0;j<3;++j) {\n                   \
    \ const W e=2*W(t.exponent)+j;\n                    if(e<=mx && (candidates.empty()\
    \ || candidates.back()!=U(e))) candidates.push_back(U(e));\n                }\n\
    \            }\n            if(bucket_level(x,y,candidates,convolve,prev)) ++buckets;\n\
    \            else { prev=interpolate(x,y,candidates); ++interpolations; }\n  \
    \      }\n        if(W(prev.size())>2*W(cap)) { z.clear(); return false; }\n \
    \   }\n    if(prev.size()>cap) { z.clear(); return false; }\n    z=std::move(prev);\
    \ return true;\n}\n} // namespace eez::fast::sparse_lift_detail\n#line 10 \"fast/convolution/SparseNonnegativeConvolution.hpp\"\
    \n#include <deque>\n#line 12 \"fast/convolution/SparseNonnegativeConvolution.hpp\"\
    \n#include <numeric>\n#line 17 \"fast/convolution/SparseNonnegativeConvolution.hpp\"\
    \n#if defined(__AVX2__)\n#include <immintrin.h>\n#endif\n\nnamespace eez::fast\
    \ {\n\nstruct SparseNonnegativeTerm {\n    std::uint64_t exponent, coefficient;\n\
    \    bool operator==(const SparseNonnegativeTerm&) const = default;\n};\n\nenum\
    \ class SparseNonnegativeMethod { automatic, direct, dense, folded, deterministic\
    \ };\nenum class SparseNonnegativeStatus { exact, output_limit, work_limit };\n\
    \nstruct SparseNonnegativeOptions {\n    std::size_t max_output = 1'000'000;\n\
    \    std::size_t max_pair_products = 1'000'000;\n    std::size_t max_dense_span\
    \ = std::size_t(1) << 21;\n    std::size_t max_transform = std::size_t(1) << 21;\n\
    \    unsigned max_folds = 16;\n    std::uint64_t seed = 0xe7a12d6b9514f983ULL;\n\
    \    SparseNonnegativeMethod method = SparseNonnegativeMethod::automatic;\n};\n\
    \nstruct SparseNonnegativeResult {\n    SparseNonnegativeStatus status = SparseNonnegativeStatus::exact;\n\
    \    SparseNonnegativeMethod method = SparseNonnegativeMethod::automatic;\n  \
    \  std::vector<SparseNonnegativeTerm> terms;\n    unsigned folds = 0;\n    std::size_t\
    \ largest_transform = 0;\n    unsigned support_interpolations = 0, support_bucket_levels\
    \ = 0, support_moment_sketches = 0;\n};\n\nnamespace sparse_nonnegative_detail\
    \ {\nusing U = std::uint64_t;\nusing W = __uint128_t;\nusing F = std::uint32_t;\n\
    using S = std::size_t;\nusing Term = SparseNonnegativeTerm;\nusing Method = SparseNonnegativeMethod;\n\
    using Status = SparseNonnegativeStatus;\nusing Options = SparseNonnegativeOptions;\n\
    using Result = SparseNonnegativeResult;\nconstexpr U umax = std::numeric_limits<U>::max();\n\
    constexpr W wmax = W(-1);\n\ninline bool by_exponent(const Term& a, const Term&\
    \ b) {\n    return a.exponent < b.exponent;\n}\n\ninline std::vector<Term> normalized(std::span<const\
    \ Term> xs, U& sum, U& peak) {\n    std::vector<Term> a;\n    a.reserve(xs.size());\n\
    \    sum = peak = 0;\n    for (const auto x : xs) if (x.coefficient) {\n     \
    \   if (x.coefficient > umax - sum) throw std::overflow_error(\"sparse convolution\
    \ input mass\");\n        sum += x.coefficient;\n        a.push_back(x);\n   \
    \ }\n    if (!std::is_sorted(a.begin(), a.end(), by_exponent))\n        std::sort(a.begin(),\
    \ a.end(), by_exponent);\n    S n = 0;\n    for (const auto x : a) {\n       \
    \ if (n && a[n - 1].exponent == x.exponent) a[n - 1].coefficient += x.coefficient;\n\
    \        else a[n++] = x;\n    }\n    a.resize(n);\n    for (const auto x : a)\
    \ peak = std::max(peak, x.coefficient);\n    return a;\n}\n\ninline Status direct(const\
    \ std::vector<Term>& a, const std::vector<Term>& b,\n                     const\
    \ Options& cfg, std::vector<Term>& ans) {\n    const W work = W(a.size()) * b.size();\n\
    \    if (work > cfg.max_pair_products) return Status::work_limit;\n    ans.reserve(static_cast<S>(work));\n\
    \    for (const auto x : a) for (const auto y : b)\n        ans.push_back({x.exponent\
    \ + y.exponent, x.coefficient * y.coefficient});\n    if (std::min(a.size(), b.size())\
    \ == 1) return Status::exact;\n    if (!std::is_sorted(ans.begin(), ans.end(),\
    \ by_exponent))\n        std::sort(ans.begin(), ans.end(), by_exponent);\n   \
    \ S n = 0;\n    for (const auto x : ans) {\n        if (n && ans[n - 1].exponent\
    \ == x.exponent) ans[n - 1].coefficient += x.coefficient;\n        else ans[n++]\
    \ = x;\n    }\n    ans.resize(n);\n    return n <= cfg.max_output ? Status::exact\
    \ : Status::output_limit;\n}\n\n// Intervals row_i + [min(col),max(col)] are disjoint\
    \ iff every adjacent\n// row gap exceeds the full column span. In that case all\
    \ |A|*|B| terms\n// are distinct and can be emitted in order without a sort or\
    \ heap.\ninline bool separated_rows(const std::vector<Term>& rows,const std::vector<Term>&\
    \ cols){\n    const U span=cols.back().exponent-cols.front().exponent;\n    for(S\
    \ i=1;i<rows.size();++i)\n        if(rows[i].exponent-rows[i-1].exponent<=span)return\
    \ false;\n    return true;\n}\n\nenum class DirectShape { ordered, square, shared_support\
    \ };\n\ninline W triangular_work(S n) { return W(n)*(W(n)+1)/2; }\n\ninline DirectShape\
    \ direct_shape(const std::vector<Term>& a,const std::vector<Term>& b) {\n    if(a.size()!=b.size())return\
    \ DirectShape::ordered;\n    auto shape=DirectShape::square;\n    for(S i=0;i<a.size();++i){\n\
    \        if(a[i].exponent!=b[i].exponent)return DirectShape::ordered;\n      \
    \  if(a[i].coefficient!=b[i].coefficient)shape=DirectShape::shared_support;\n\
    \    }\n    return shape;\n}\n\ninline Status direct_triangle(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                              const Options&\
    \ cfg,std::vector<Term>& ans,DirectShape shape) {\n    ans.reserve(static_cast<S>(triangular_work(a.size())));\n\
    \    if(shape==DirectShape::square){\n        // Both oriented off-diagonal products\
    \ coincide. Their combined\n        // coefficient is bounded by the already checked\
    \ total product mass.\n        for(S i=0;i<a.size();++i){\n            const auto\
    \ x=a[i];\n            ans.push_back({x.exponent+x.exponent,x.coefficient*x.coefficient});\n\
    \            for(S j=i+1;j<a.size();++j){\n                const auto y=a[j];\n\
    \                const U c=x.coefficient*y.coefficient;\n                ans.push_back({x.exponent+y.exponent,c+c});\n\
    \            }\n        }\n    }else if(shape==DirectShape::shared_support){\n\
    \        // a_i b_j + a_j b_i uses one multiplication after diagonals.\n     \
    \   // The intermediate product is at most (sum a)(sum b), and it\n        //\
    \ is at least diag[i]+diag[j] because all weights are positive.\n        std::vector<U>\
    \ diag(a.size());\n        for(S i=0;i<a.size();++i)diag[i]=a[i].coefficient*b[i].coefficient;\n\
    \        for(S i=0;i<a.size();++i){\n            const auto x=a[i];\n        \
    \    const U bi=b[i].coefficient;\n            ans.push_back({x.exponent+x.exponent,diag[i]});\n\
    \            for(S j=i+1;j<a.size();++j){\n                const auto y=a[j];\n\
    \                const U c=(x.coefficient+y.coefficient)*(bi+b[j].coefficient)-diag[i]-diag[j];\n\
    \                ans.push_back({x.exponent+y.exponent,c});\n            }\n  \
    \      }\n    }\n    if (!std::is_sorted(ans.begin(), ans.end(), by_exponent))\n\
    \        std::sort(ans.begin(), ans.end(), by_exponent);\n    S n = 0;\n    for\
    \ (const auto x : ans) {\n        if (n && ans[n - 1].exponent == x.exponent)\
    \ ans[n - 1].coefficient += x.coefficient;\n        else ans[n++] = x;\n    }\n\
    \    ans.resize(n);\n    return n <= cfg.max_output ? Status::exact : Status::output_limit;\n\
    }\n\ninline bool try_direct_triangle(const std::vector<Term>& a,const std::vector<Term>&\
    \ b,\n                                const Options& cfg,Result& result) {\n \
    \   if(a.size()!=b.size()||a.size()<2||triangular_work(a.size())>cfg.max_pair_products)return\
    \ false;\n    const auto shape=direct_shape(a,b);\n    if(shape==DirectShape::ordered)return\
    \ false;\n    result.method=Method::direct;\n    result.status=direct_triangle(a,b,cfg,result.terms,shape);\n\
    \    return true;\n}\n\nstruct Plan {\n    U radix = 0;\n    U packed_stride =\
    \ 1, low_step = 1;\n    S a = 0, b = 0;\n    [[nodiscard]] S size() const { return\
    \ a ? a + b - 1 : 0; }\n    [[nodiscard]] S pack(U x) const {\n        return\
    \ radix ? static_cast<S>((x / radix) * packed_stride + (x % radix) / low_step)\n\
    \                     : static_cast<S>(x);\n    }\n    [[nodiscard]] U unpack(S\
    \ x) const {\n        return radix ? static_cast<U>(x / packed_stride) * radix\
    \ + (x % packed_stride) * low_step\n                     : static_cast<U>(x);\n\
    \    }\n};\n\ninline Plan dense_plan(const std::vector<Term>& a, const std::vector<Term>&\
    \ b, S limit) {\n    Plan best;\n    const U ar = a.back().exponent, br = b.back().exponent;\n\
    \    if (W(ar) + br + 1 <= limit)\n        return {0, 1, 1, static_cast<S>(ar\
    \ + 1), static_cast<S>(br + 1)};\n    // A few long-gap distances/suffix starts\
    \ as candidate radices. Decoding\n    // is injective only when the combined low\
    \ digit stays below the radix.\n    if (!limit) return best;\n    std::array<U,16>\
    \ candidates{};\n    S count = 0;\n    for (const auto* xs : {&a, &b}) {\n   \
    \     std::array<std::pair<U,U>,4> gaps{};\n        for (S i = 1; i < xs->size();\
    \ ++i) {\n            const U x = (*xs)[i].exponent, gap = x - (*xs)[i - 1].exponent;\n\
    \            if (gap <= gaps.back().first) continue;\n            gaps.back()\
    \ = {gap, x};\n            for (S j = gaps.size() - 1; j && gaps[j] > gaps[j -\
    \ 1]; --j)\n                std::swap(gaps[j], gaps[j - 1]);\n        }\n    \
    \    for (const auto& [gap,x] : gaps) {\n            candidates[count++] = gap;\n\
    \            candidates[count++] = x;\n        }\n    }\n    std::sort(candidates.begin(),\
    \ candidates.end());\n    for (S c = 0; c < candidates.size(); ++c) {\n      \
    \  const U radix = candidates[c];\n        if (radix < 2 || (c && radix == candidates[c\
    \ - 1])) continue;\n        const W rows = W(ar / radix) + br / radix + 1;\n \
    \       if (rows > limit) continue;\n        U lo_a = 0, lo_b = 0, low_step =\
    \ 0;\n        const auto inspect = [&](const std::vector<Term>& xs, U& hi) {\n\
    \            for (const auto x : xs) {\n                const U lo = x.exponent\
    \ % radix;\n                hi = std::max(hi,lo);\n                if (low_step\
    \ != 1) low_step = std::gcd(low_step,lo);\n            }\n        };\n       \
    \ inspect(a,lo_a); inspect(b,lo_b);\n        if (!low_step) low_step=1;\n    \
    \    const W lo_sum = W(lo_a) + lo_b;\n        if (lo_sum >= radix) continue;\n\
    \        const W stride = lo_sum/low_step+1;\n        if (stride > limit / rows)\
    \ continue;\n        Plan p{radix, static_cast<U>(stride), low_step, 0, 0};\n\
    \        for (const auto x : a) p.a = std::max(p.a, p.pack(x.exponent) + 1);\n\
    \        for (const auto x : b) p.b = std::max(p.b, p.pack(x.exponent) + 1);\n\
    \        if (!best.a || p.size() < best.size()) best = p;\n    }\n    return best;\n\
    }\n\n\n// Every digit is validated on both input supports. The high digit is\n\
    // multiplied by the entire packed *output* span of the remaining digits.\n//\
    \ This preserves integer sums exactly, not just residues of these sums.\nstruct\
    \ MixedPlan {\n    struct Digit { U radix=0; S stride=0; };\n    static constexpr\
    \ unsigned max_splits=3;\n    std::array<Digit,max_splits> digits{};\n    unsigned\
    \ depth=0;\n    U low_step=1;\n    S a=0,b=0;\n    [[nodiscard]] S size()const{return\
    \ a?a+b-1:0;}\n    [[nodiscard]] S pack(U x)const{\n        S packed=0;\n    \
    \    for(unsigned i=0;i<depth;++i){\n            const auto [radix,stride]=digits[i];\n\
    \            packed+=static_cast<S>(x/radix)*stride;\n            x%=radix;\n\
    \        }\n        return packed+static_cast<S>(x/low_step);\n    }\n    [[nodiscard]]\
    \ U unpack(S x)const{\n        std::array<S,max_splits> quotient{};\n        for(unsigned\
    \ i=0;i<depth;++i){\n            quotient[i]=x/digits[i].stride;\n           \
    \ x%=digits[i].stride;\n        }\n        U exponent=static_cast<U>(x)*low_step;\n\
    \        for(unsigned i=depth;i-->0;)exponent+=static_cast<U>(quotient[i])*digits[i].radix;\n\
    \        // Only nonzero packed output indices are decoded; each is a sum\n  \
    \      // of two input exponents, whose maximum was checked on entry.\n      \
    \  return exponent;\n    }\n};\n\nstruct GapPattern {\n    U gap=0,first=0,last=0,positions=0,period=0;\n\
    };\n\ninline void mixed_gap_patterns(std::span<const U> x,std::span<GapPattern,4>\
    \ rows){\n    for(S i=1;i<x.size();++i){\n        const U y=x[i],d=y-x[i-1];\n\
    \        auto it=rows.begin();\n        while(it!=rows.end()&&it->gap>d)++it;\n\
    \        if(it==rows.end())continue;\n        if(it->gap==d){\n            if(it->period!=1)it->period=std::gcd(it->period,y-it->last);\n\
    \            if(it->positions!=1)it->positions=std::gcd(it->positions,y);\n  \
    \          it->last=y;\n        }else{\n            for(auto j=rows.end()-1;j!=it;--j)*j=*(j-1);\n\
    \            *it={d,y,y,y,0};\n        }\n    }\n}\n\ninline MixedPlan mixed_plan_search(std::span<const\
    \ U> a,std::span<const U> b,S limit,\n                                   unsigned\
    \ splits,S& budget){\n    const W units=W(a.size())+b.size();\n    if(units-1>limit||units>budget)return\
    \ {};\n    budget-=static_cast<S>(units);\n    const U ar=a.back(),br=b.back();\n\
    \    U step=0;\n    for(U x:a){step=std::gcd(step,x);if(step==1)break;}\n    if(step!=1)for(U\
    \ x:b){step=std::gcd(step,x);if(step==1)break;}\n    if(!step)step=1;\n    if(W(ar/step)+br/step+1<=limit){\n\
    \        MixedPlan p;\n        p.low_step=step;p.a=static_cast<S>(ar/step+1);p.b=static_cast<S>(br/step+1);\n\
    \        return p;\n    }\n    if(!splits)return {};\n\n    std::array<GapPattern,8>\
    \ patterns{};\n    mixed_gap_patterns(a,std::span<GapPattern,4>(patterns.data(),4));\n\
    \    mixed_gap_patterns(b,std::span<GapPattern,4>(patterns.data()+4,4));\n   \
    \ std::sort(patterns.begin(),patterns.end(),[](const auto& x,const auto& y){return\
    \ x.gap>y.gap;});\n    std::array<U,32> tries{};\n    S count=0;\n    for(const\
    \ auto& p:patterns) for(U q:{p.period,p.first,p.positions,p.gap}){\n        if(q<2||q>std::max(ar,br))continue;\n\
    \        if(std::find(tries.begin(),tries.begin()+static_cast<std::ptrdiff_t>(count),q)\n\
    \           ==tries.begin()+static_cast<std::ptrdiff_t>(count))tries[count++]=q;\n\
    \    }\n    std::vector<U> lo_a,lo_b;\n    for(S at=0;at<count;++at){\n      \
    \  const U radix=tries[at],ah=ar/radix,bh=br/radix;\n        const W rows=W(ah)+bh+1;\n\
    \        if(rows>limit||units>budget)continue;\n        budget-=static_cast<S>(units);\n\
    \        const S lowlimit=limit/static_cast<S>(rows);\n        if(lo_a.capacity()<a.size())lo_a.reserve(a.size());\n\
    \        if(lo_b.capacity()<b.size())lo_b.reserve(b.size());\n        lo_a.clear();lo_b.clear();\n\
    \        U max_a=0,max_b=0;\n        bool carry=false;\n        for(S i=0;i<a.size()||i<b.size();++i){\n\
    \            if(i<a.size()){\n                const U q=a[i]%radix;\n        \
    \        lo_a.push_back(q);max_a=std::max(max_a,q);\n            }\n         \
    \   if(i<b.size()){\n                const U q=b[i]%radix;\n                lo_b.push_back(q);max_b=std::max(max_b,q);\n\
    \            }\n            if(max_a>=radix-max_b){carry=true;break;}\n      \
    \  }\n        if(carry)continue;\n        const auto unique=[](std::vector<U>&\
    \ x){\n            std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        };\n        unique(lo_a);unique(lo_b);\n        auto p=mixed_plan_search(lo_a,lo_b,lowlimit,splits-1,budget);\n\
    \        if(!p.a)continue;\n        const S stride=p.size();\n        for(unsigned\
    \ i=p.depth;i>0;--i)p.digits[i]=p.digits[i-1];\n        p.digits[0]={radix,stride};++p.depth;\n\
    \        p.a+=static_cast<S>(ah)*stride;p.b+=static_cast<S>(bh)*stride;\n    \
    \    return p;\n    }\n    return {};\n}\n\ninline MixedPlan mixed_dense_plan(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,S limit){\n    if(W(a.size())+b.size()-1>limit)return\
    \ {};\n    const W units=W(a.size())+b.size();\n    S budget=static_cast<S>(std::min<W>(std::numeric_limits<S>::max(),32*units));\n\
    \    std::vector<U> x,y;\n    x.reserve(a.size());y.reserve(b.size());\n    for(const\
    \ auto t:a)x.push_back(t.exponent);\n    for(const auto t:b)y.push_back(t.exponent);\n\
    \    return mixed_plan_search(x,y,limit,MixedPlan::max_splits,budget);\n}\n\n\
    template<U P, U G>\nstd::vector<U> dense_one(std::span<const U> a, std::span<const\
    \ U> b) {\n    const S out = a.size() + b.size() - 1, n = std::bit_ceil(out);\n\
    \    const auto r = convolution64_detail::roots<P,G>(n);\n    std::vector<F> x(n),\
    \ y(n);\n    for (S i = 0; i < a.size(); ++i) x[i] = static_cast<F>(a[i]);\n \
    \   for (S i = 0; i < b.size(); ++i) y[i] = static_cast<F>(b[i]);\n    convolution64_detail::forward<P>(x,r);\n\
    \    convolution64_detail::forward<P>(y,r);\n    for (S i = 0; i < n; ++i) x[i]\
    \ = static_cast<F>(U(x[i]) * y[i] % P);\n    convolution64_detail::inverse<P>(x,r);\n\
    \    return std::vector<U>(x.begin(), x.begin() + static_cast<std::ptrdiff_t>(out));\n\
    }\n\n// Defined with the vector kernels below; reuse the same checked CRT for\
    \ a\n// single verified packed product requested by the ordinary dispatcher.\n\
    inline std::vector<U> lift_dense_numbers(const std::vector<U>&, const std::vector<U>&,W);\n\
    \ntemplate<class Packing>\ninline Status dense(const std::vector<Term>& a, const\
    \ std::vector<Term>& b,\n                    const Packing& p, W coefficient_bound,\
    \ S limit, std::vector<Term>& ans) {\n    std::vector<U> x(p.a), y(p.b);\n   \
    \ for (const auto u : a) x[p.pack(u.exponent)] = u.coefficient;\n    for (const\
    \ auto u : b) y[p.pack(u.exponent)] = u.coefficient;\n    constexpr U mod = 998244353;\n\
    \    // Bound on each coefficient, not on the total mass.\n    const auto conv\
    \ = x.size()+y.size()>=2048 ? lift_dense_numbers(x,y,coefficient_bound)\n    \
    \                : coefficient_bound < mod ? dense_one<mod,3>(x,y) : convolution_wrap_u64(x,y);\n\
    \    for (S i = 0; i < conv.size(); ++i) if (conv[i]) {\n        if (ans.size()\
    \ == limit) return Status::output_limit;\n        ans.push_back({p.unpack(i),\
    \ conv[i]});\n    }\n    return Status::exact;\n}\n\n// A dense local span does\
    \ not require the offsets of different clusters to\n// share any radix or cadence.\
    \ Translate, multiply, and merge each tile pair.\nstruct Tile {\n    S first,last,span;\n\
    \    U origin,mass,peak,factor;\n};\nstruct TiledPlan {\n    std::vector<Tile>\
    \ a,b;\n    S n=0,slots=0;\n    unsigned moduli=0;\n    U step=1;\n};\n\ninline\
    \ std::vector<Tile> make_tiles(const std::vector<Term>& a,S width,U step) {\n\
    \    std::vector<Tile> out;\n    for(S i=0;i<a.size();) {\n        const U origin=a[i].exponent;\n\
    \        S j=i+1;\n        U mass=a[i].coefficient,peak=mass,factor=mass;\n  \
    \      S span=1;\n        while(j<a.size()) {\n            const U delta=a[j].exponent-origin;\n\
    \            const U k=step==1 ? delta : delta/step;\n            if(k>=width\
    \ || (step!=1 && k*step!=delta))break;\n            span=static_cast<S>(k+1);\n\
    \            mass+=a[j].coefficient;\n            if(factor!=1)factor=std::gcd(factor,a[j].coefficient);\n\
    \            peak=std::max(peak,a[j++].coefficient);\n        }\n        out.push_back({i,j,span,origin,mass/factor,peak/factor,factor});\n\
    \        i=j;\n    }\n    return out;\n}\n\ninline TiledPlan tiled_plan_with_step(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,\n                         \
    \             const Options& opts,S dense_limit,U step) {\n    constexpr U p0=convolution64_detail::p0,p1=convolution64_detail::p1;\n\
    \    const W pairs=W(a.size())*b.size();\n    const S cap=std::min({S(2048),dense_limit,opts.max_transform});\n\
    \    const S slots_cap=static_cast<S>(std::min(W(1'250'000),W(opts.max_output)*3));\n\
    \    TiledPlan best;\n    const W lower=W(a.size())+b.size()-1;\n    if(cap<32\
    \ || pairs<=opts.max_pair_products || slots_cap<64 || lower>slots_cap) return\
    \ best;\n    // The maximal width minimizes the number of tiles (greedy interval\n\
    \    // coverage). Reject uniformly sparse data without building trial vectors.\n\
    \    const auto fewest=[&](const std::vector<Term>& x) {\n        S count=0;\n\
    \        for(S i=0;i<x.size();) {\n            ++count;\n            const U origin=x[i++].exponent;\n\
    \            while(i<x.size()) {\n                const U delta=x[i].exponent-origin;\n\
    \                const U k=step==1 ? delta : delta/step;\n                if(k>=cap\
    \ || (step!=1 && k*step!=delta))break;\n                ++i;\n            }\n\
    \        }\n        return count;\n    };\n    const W least_pairs=W(fewest(a))*fewest(b);\n\
    \    if(least_pairs>slots_cap || pairs/least_pairs<32) return best;\n    const\
    \ S nl=static_cast<S>(lower);\n    W best_cost=std::min(W(25'000'000),W(128)*nl*std::bit_width(nl))+1;\n\
    \    const auto stats=[](const std::vector<Tile>& ts) {\n        std::array<U,3>\
    \ r{};\n        for(const auto& t:ts) {\n            r[0]=std::max(r[0],U(t.span));r[1]=std::max(r[1],t.mass);r[2]=std::max(r[2],t.peak);\n\
    \        }\n        return r;\n    };\n    for(S width=16;width<=cap;width*=2)\
    \ {\n        auto x=make_tiles(a,width,step), y=make_tiles(b,width,step);\n  \
    \      const W m=W(x.size())*y.size();\n        if(m>slots_cap || pairs/m<32)\
    \ continue;\n        const auto t=stats(x),u=stats(y);\n        const S span=static_cast<S>(t[0]+u[0]-1),n=std::bit_ceil(span);\n\
    \        if(n<8 || n>cap || m>slots_cap/span) continue;\n        const W bound=std::min(W(t[1])*u[2],W(t[2])*u[1]);\n\
    \        const unsigned fields=bound<p0 ? 1 : bound<W(p0)*p1 ? 2 : 3;\n      \
    \  const W cost=(m+W(x.size())+y.size())*n*(std::bit_width(n)-1)*fields;\n   \
    \     if(cost>=best_cost) continue;\n        best_cost=cost; best={std::move(x),std::move(y),n,static_cast<S>(m*span),fields,step};\n\
    \    }\n    return best;\n}\n\ninline std::array<U,4> common_local_gaps(const\
    \ std::vector<Term>& x) {\n    struct Item { U gap=0; S votes=0; };\n    std::array<Item,4>\
    \ cand{};\n    for(S i=1;i<x.size();++i) {\n        const U d=x[i].exponent-x[i-1].exponent;\n\
    \        if(d<=1)continue;\n        auto j=std::find_if(cand.begin(),cand.end(),[&](Item\
    \ t){return t.votes&&t.gap==d;});\n        if(j!=cand.end()){++j->votes;continue;}\n\
    \        j=std::find_if(cand.begin(),cand.end(),[](Item t){return !t.votes;});\n\
    \        if(j!=cand.end())*j={d,1};\n        else for(auto& t:cand)--t.votes;\n\
    \    }\n    for(auto& t:cand) if(!t.votes)t.gap=0;\n    for(auto& t:cand)t.votes=0;\n\
    \    for(S i=1;i<x.size();++i){\n        const U d=x[i].exponent-x[i-1].exponent;\n\
    \        for(auto& t:cand)if(t.gap==d)++t.votes;\n    }\n    std::sort(cand.begin(),cand.end(),[](Item\
    \ x,Item y){return x.votes>y.votes;});\n    std::array<U,4> ans{};\n    for(S\
    \ i=0;i<cand.size();++i)if(cand[i].votes>=std::max(S(4),x.size()/16))ans[i]=cand[i].gap;\n\
    \    return ans;\n}\ninline TiledPlan tiled_plan(const std::vector<Term>& a,const\
    \ std::vector<Term>& b,\n                            const Options& opts,S dense_limit)\
    \ {\n    if(auto p=tiled_plan_with_step(a,b,opts,dense_limit,1);p.n)return p;\n\
    \    if(std::min(a.size(),b.size())<32 || std::min(dense_limit,opts.max_transform)<32\n\
    \       || W(a.size())+b.size()-1>W(opts.max_output)*3)return {};\n    const auto\
    \ xa=common_local_gaps(a),xb=common_local_gaps(b);\n    std::array<U,24> ds{};\n\
    \    S cnt=0;\n    const auto take=[&](U d){\n        if(d>1&&std::find(ds.begin(),ds.begin()+static_cast<std::ptrdiff_t>(cnt),d)\n\
    \           ==ds.begin()+static_cast<std::ptrdiff_t>(cnt))ds[cnt++]=d;\n    };\n\
    \    for(U u:xa)take(u);\n    for(U v:xb)take(v);\n    for(U u:xa)if(u)for(U v:xb)if(v)take(std::gcd(u,v));\n\
    \    const auto fits=[](const std::vector<Term>& x,U d) {\n        S count=0;\n\
    \        for(S i=1;i<x.size();++i)count+=(x[i].exponent-x[i-1].exponent)%d==0;\n\
    \        return count>=x.size()/2;\n    };\n    unsigned tried=0;\n    for(S i=0;i<cnt&&tried<4;++i)\
    \ {\n        const U d=ds[i];\n        if(!fits(a,d)||!fits(b,d))continue;\n \
    \       ++tried;\n        if(auto p=tiled_plan_with_step(a,b,opts,dense_limit,d);p.n)return\
    \ p;\n    }\n    return {};\n}\n\ntemplate<U P,U G> struct TileField {\n    std::vector<F>\
    \ roots;\n    std::vector<std::vector<F>> sa,sb;\n    void build(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,const TiledPlan& p) {\n        roots=convolution64_detail::roots<P,G>(p.n);\n\
    \        const auto take=[&](const std::vector<Term>& x,const std::vector<Tile>&\
    \ ts) {\n            std::vector<std::vector<F>> out;\n            out.reserve(ts.size());\n\
    \            for(const auto& t:ts) {\n                auto& v=out.emplace_back(p.n);\n\
    \                for(S i=t.first;i<t.last;++i) {\n                    const U\
    \ delta=x[i].exponent-t.origin;\n                    const U c=t.factor==1 ? x[i].coefficient\
    \ : x[i].coefficient/t.factor;\n                    v[p.step==1 ? delta : delta/p.step]=static_cast<F>(c%P);\n\
    \                }\n                convolution64_detail::forward<P>(v,roots);\n\
    \            }\n            return out;\n        };\n        sa=take(a,p.a);\n\
    \        sb=take(b,p.b);\n    }\n    void product(S i,S j,std::vector<F>& out)const\
    \ {\n        const auto& x=sa[i];const auto& y=sb[j];\n        for(S k=0;k<out.size();++k)out[k]=static_cast<F>(U(x[k])*y[k]%P);\n\
    \        convolution64_detail::inverse<P>(out,roots);\n    }\n};\n\nstruct TileProfiles\
    \ {\n    std::vector<Tile> reps;\n    std::vector<S> id;\n};\ninline TileProfiles\
    \ tile_profiles(const std::vector<Term>& a,const std::vector<Tile>& ts) {\n  \
    \  TileProfiles r;\n    r.id.resize(ts.size());\n    std::iota(r.id.begin(),r.id.end(),S(0));\n\
    \    const auto cmp=[&](const Tile& x,const Tile& y){\n        if(x.last-x.first!=y.last-y.first)return\
    \ x.last-x.first<y.last-y.first?-1:1;\n        if(x.span!=y.span)return x.span<y.span?-1:1;\n\
    \        for(S i=0;i<x.last-x.first;++i){\n            const U u=a[x.first+i].exponent-x.origin,v=a[y.first+i].exponent-y.origin;\n\
    \            if(u!=v)return u<v?-1:1;\n            const U c=x.factor==1?a[x.first+i].coefficient:a[x.first+i].coefficient/x.factor;\n\
    \            const U d=y.factor==1?a[y.first+i].coefficient:a[y.first+i].coefficient/y.factor;\n\
    \            if(c!=d)return c<d?-1:1;\n        }\n        return 0;\n    };\n\
    \    // Look for repetitions before doing any complete lexicographic sort.\n \
    \   bool promising=false;\n    if(ts.size()>=4&&ts.size()<=4096){\n        const\
    \ S step=std::max(S(1),ts.size()/16);\n        for(S i=0;i<ts.size()&&!promising;i+=step)\n\
    \            for(S j=0;j<i;j+=step)if(cmp(ts[i],ts[j])==0){promising=true;break;}\n\
    \    }\n    if(!promising){r.reps=ts;return r;}\n    std::vector<S> order=r.id;\n\
    \    std::sort(order.begin(),order.end(),[&](S x,S y){return cmp(ts[x],ts[y])<0;});\n\
    \    for(S i:order){\n        if(r.reps.empty()||cmp(r.reps.back(),ts[i]))r.reps.push_back(ts[i]);\n\
    \        r.id[i]=r.reps.size()-1;\n    }\n    return r;\n}\n\ninline Status tiled(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,\n                    const\
    \ TiledPlan& p,S limit,std::vector<Term>& ans) {\n    using namespace convolution64_detail;\n\
    \    constexpr U inv0=power<p1>(p0,p1-2),inv01=power<p2>(p01%p2,p2-2);\n    auto\
    \ pa=tile_profiles(a,p.a),pb=tile_profiles(b,p.b);\n    TiledPlan spectral{std::move(pa.reps),std::move(pb.reps),p.n,0,p.moduli,p.step};\n\
    \    TileField<p0,3> a0;TileField<p1,11> a1;TileField<p2,3> a2;\n    a0.build(a,b,spectral);\n\
    \    if(p.moduli>=2)a1.build(a,b,spectral);\n    if(p.moduli>=3)a2.build(a,b,spectral);\n\
    \    std::vector<F> r0(p.n),r1(p.n),r2(p.n);\n    const S signatures=spectral.a.size()*spectral.b.size();\n\
    \    const bool cache=signatures<=p.a.size()*p.b.size()/4 && signatures<=(S(1)<<18)/p.n;\n\
    \    std::vector<std::vector<U>> products(cache?signatures:0);\n    std::vector<U>\
    \ scratch(p.n);\n    struct Pair {U origin; S i,j;};\n    std::vector<Pair> ps;\n\
    \    ps.reserve(p.a.size()*p.b.size());\n    for(S i=0;i<p.a.size();++i)for(S\
    \ j=0;j<p.b.size();++j)\n        ps.push_back({p.a[i].origin+p.b[j].origin,i,j});\n\
    \    std::sort(ps.begin(),ps.end(),[](const Pair& x,const Pair& y){return x.origin<y.origin;});\n\
    \    const auto span=[&](const Pair& x){return p.a[x.i].span+p.b[x.j].span-1;};\n\
    \    bool disjoint=true;\n    for(S i=1;i<ps.size();++i)\n        if(W(ps[i].origin-ps[i-1].origin)<=W(span(ps[i-1])-1)*p.step){disjoint=false;break;}\n\
    \    ans.reserve(disjoint ? std::min(p.slots,limit) : p.slots);\n    for(const\
    \ auto [origin,i,j]:ps) {\n        const S ai=pa.id[i],bj=pb.id[j],key=ai*spectral.b.size()+bj;\n\
    \        const S end=p.a[i].span+p.b[j].span-1;\n        const auto eval=[&](std::vector<U>&\
    \ out){\n            a0.product(ai,bj,r0);\n            if(p.moduli>=2)a1.product(ai,bj,r1);\n\
    \            if(p.moduli>=3)a2.product(ai,bj,r2);\n            for(S k=0;k<end;++k){\n\
    \                U val=r0[k];\n                if(p.moduli>=2)val+=p0*((r1[k]+p1-val%p1)*inv0%p1);\n\
    \                if(p.moduli>=3){\n                    const U d=(r2[k]+p2-val%p2)*inv01%p2;\n\
    \                    val=static_cast<U>(W(val)+W(p01)*d);\n                }\n\
    \                out[k]=val;\n            }\n        };\n        const U* out=nullptr;\n\
    \        if(cache){\n            auto& entry=products[key];\n            if(entry.empty()){entry.resize(end);eval(entry);}\n\
    \            out=entry.data();\n        }else{eval(scratch);out=scratch.data();}\n\
    \        const U scale=p.a[i].factor*p.b[j].factor;\n        for(S k=0;k<end;++k)\
    \ if(const U val=out[k]) {\n            if(disjoint && ans.size()==limit)return\
    \ Status::output_limit;\n            ans.push_back({origin+U(k)*p.step,val*scale});\n\
    \        }\n    }\n    if(disjoint)return Status::exact;\n    std::sort(ans.begin(),ans.end(),by_exponent);\n\
    \    S n=0;\n    for(const auto t:ans) {\n        if(n && ans[n-1].exponent==t.exponent)ans[n-1].coefficient+=t.coefficient;\n\
    \        else ans[n++]=t;\n    }\n    ans.resize(n);\n    return n<=limit ? Status::exact\
    \ : Status::output_limit;\n}\n\n// Interleaved arithmetic ladders can have different\
    \ residues and create\n// carries. Split by verified residues, not by adjacent\
    \ runs; each pair\n// is still a linear convolution translated by its original\
    \ two origins.\nstruct LadderPlan {\n    std::vector<Term> a,b;\n    TiledPlan\
    \ tiles;\n};\ninline std::array<U,7> ladder_periods(const std::vector<Term>& x)\
    \ {\n    std::array<U,7> out{};\n    if(x.size()<128)return out;\n    for(S lag=2;lag<=8;++lag){\n\
    \        const S stride=(x.size()-lag)/64;\n        U candidate=0;unsigned votes=0,same=0;\n\
    \        for(S i=0;i<64;++i){\n            const S j=i*stride;\n            const\
    \ U d=x[j+lag].exponent-x[j].exponent;\n            if(!votes){candidate=d;votes=1;}\n\
    \            else if(d==candidate)++votes;\n            else --votes;\n      \
    \  }\n        for(S i=0;i<64;++i){\n            const S j=i*stride;\n        \
    \    same+=x[j+lag].exponent-x[j].exponent==candidate;\n        }\n        if(same>32&&candidate>1)out[lag-2]=candidate;\n\
    \    }\n    return out;\n}\ninline LadderPlan ladder_plan(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,const Options& opts,S limit) {\n    constexpr S\
    \ groups_cap=8;\n    if(std::min(a.size(),b.size())<2048)return {};\n    const\
    \ S slots_cap=static_cast<S>(std::min(W(1'250'000),W(opts.max_output)*3));\n \
    \   const S length_cap=std::min(limit,opts.max_transform);\n    if(W(a.size())+b.size()-1>slots_cap\
    \ || length_cap<std::min(a.size(),b.size())/groups_cap)return {};\n    const auto\
    \ pa=ladder_periods(a),pb=ladder_periods(b);\n    std::array<U,14> steps{};\n\
    \    S nsteps=0;\n    const auto add=[&](U d){\n        if(!d)return;\n      \
    \  for(S i=0;i<nsteps;++i)if(steps[i]==d)return;\n        if(nsteps==steps.size())return;\n\
    \        S j=nsteps++;\n        while(j&&steps[j-1]>d){steps[j]=steps[j-1];--j;}\n\
    \        steps[j]=d;\n    };\n    for(U d:pa)add(d);\n    for(U d:pb)add(d);\n\
    \    // Prefer smaller verified periods: larger multiples need more groups.\n\
    \    for(S i=0;i<std::min(S(4),nsteps);++i){\n        const U d=steps[i];\n  \
    \      struct Lane {\n            U residue=0, origin=0, high=0, mass=0, peak=0,\
    \ factor=0;\n            S size=0;\n        };\n        struct Side { std::array<Lane,groups_cap>\
    \ lanes{}; S count=0,span=0; U mass=0,peak=0; };\n        const auto inspect=[&](const\
    \ std::vector<Term>& xs){\n            Side z;\n            for(auto t:xs){\n\
    \                const U r=t.exponent%d;\n                S j=0;while(j<z.count&&z.lanes[j].residue!=r)++j;\n\
    \                if(j==z.count){\n                    if(j==z.lanes.size())return\
    \ Side{};\n                    ++z.count;z.lanes[j].residue=r;z.lanes[j].origin=t.exponent;\n\
    \                }\n                auto& lane=z.lanes[j];\n                ++lane.size;\n\
    \                lane.high=t.exponent;\n                lane.mass+=t.coefficient;lane.peak=std::max(lane.peak,t.coefficient);\n\
    \                if(lane.factor!=1)lane.factor=std::gcd(lane.factor,t.coefficient);\n\
    \            }\n            for(S j=0;j<z.count;++j){\n                const auto&\
    \ lane=z.lanes[j];\n                const U width=(lane.high-lane.origin)/d;\n\
    \                if(width>=length_cap)return Side{};\n                z.span=std::max(z.span,static_cast<S>(width+1));\n\
    \                z.mass=std::max(z.mass,lane.mass/lane.factor);\n            \
    \    z.peak=std::max(z.peak,lane.peak/lane.factor);\n            }\n         \
    \   return z;\n        };\n        const auto x=inspect(a),y=inspect(b);\n   \
    \     const S ca=x.count,cb=y.count;\n        if(!ca||!cb||(ca==1&&cb==1))continue;\n\
    \        const S span=x.span+y.span-1,n=std::bit_ceil(span);\n        if(n>length_cap||ca*cb>slots_cap/span)continue;\n\
    \        const W input=W(a.size())+b.size();\n        const W bound=std::min(W(x.mass)*y.peak,W(y.mass)*x.peak);\n\
    \        using namespace convolution64_detail;\n        const unsigned fields=bound<p0?1:bound<W(p0)*p1?2:3;\n\
    \        const W work=(ca+cb+ca*cb)*W(n)*std::bit_width(n)*fields;\n        if(work>std::min(W(36'000'000),128*input*std::bit_width(static_cast<S>(input))))continue;\n\
    \        LadderPlan p;p.tiles.step=d;\n        const auto build=[&](const std::vector<Term>&\
    \ xs,const Side& z,\n                             std::vector<Term>& packed,std::vector<Tile>&\
    \ tiles){\n            std::array<S,groups_cap> position{};\n            packed.resize(xs.size());\n\
    \            S start=0;\n            for(S j=0;j<z.count;++j){\n             \
    \   const auto& u=z.lanes[j];\n                const auto width=static_cast<S>((u.high-u.origin)/d+1);\n\
    \                position[j]=start;\n                tiles.push_back({start,start+u.size,width,u.origin,u.mass/u.factor,u.peak/u.factor,u.factor});\n\
    \                start+=u.size;\n            }\n            for(auto t:xs){\n\
    \                const U r=t.exponent%d;\n                S j=0;while(z.lanes[j].residue!=r)++j;\n\
    \                packed[position[j]++]=t;\n            }\n        };\n       \
    \ build(a,x,p.a,p.tiles.a);build(b,y,p.b,p.tiles.b);\n        p.tiles.n=n;p.tiles.slots=ca*cb*span;p.tiles.moduli=fields;\n\
    \        return p;\n    }\n    return {};\n}\n\n// A bounded number of wide outliers\
    \ can spoil every whole-input packing.\n// Find one dense progression on each\
    \ side, then handle their complement by\n// positive direct products. A failed\
    \ probe does not change the fold schedule.\nconstexpr S core_outliers=8;\nstruct\
    \ CoreWindow { U lo=0, hi=0; S kept=0; };\nusing CoreWindows=std::array<CoreWindow,core_outliers+1>;\n\
    inline CoreWindows core_windows(const std::vector<Term>& a,U step) {\n    CoreWindows\
    \ result{};\n    U residue=0;\n    const auto mod=[step](U e){return step==1?0:e%step;};\n\
    \    if(step!=1){\n        S votes=0;\n        for(auto t:a){\n            const\
    \ U r=mod(t.exponent);\n            if(!votes){residue=r;votes=1;}\n         \
    \   else if(r==residue)++votes;\n            else --votes;\n        }\n    }\n\
    \    std::array<U,core_outliers+1> first{},last{};\n    S matching=0;\n    for(auto\
    \ t:a) if(mod(t.exponent)==residue){\n        if(matching<first.size())first[matching]=t.exponent;\n\
    \        ++matching;\n    }\n    const S missed=a.size()-matching;\n    if(missed>core_outliers\
    \ || matching<=core_outliers) return result;\n    S count=0;\n    for(auto it=a.rbegin();it!=a.rend()&&count<last.size();++it)\n\
    \        if(mod(it->exponent)==residue)last[count++]=it->exponent;\n    for(S\
    \ k=0;k<=core_outliers-missed;++k){\n        for(S l=0;l<=k;++l){\n          \
    \  auto& z=result[missed+k];\n            const U lo=first[l],hi=last[k-l];\n\
    \            if(!z.kept || hi-lo<z.hi-z.lo) z={lo,hi,matching-k};\n        }\n\
    \    }\n    return result;\n}\nstruct CorePlan { CoreWindow a,b; U step=1; S cross=0;\
    \ W cost=0; };\ninline CorePlan outlier_plan(const std::vector<Term>& a,const\
    \ std::vector<Term>& b,const Options& opts,S span_limit) {\n    if(std::min(a.size(),b.size())<2048||opts.max_pair_products<std::min(a.size(),b.size()))return\
    \ {};\n    const W input=W(a.size())+b.size(),pairs=W(a.size())*b.size();\n  \
    \  const W budget=std::min(W(opts.max_pair_products),input*4);\n    const S width_cap=std::min(span_limit,opts.max_transform);\n\
    \    // A core always contains at least this many distinct quotient positions.\n\
    \    if(!width_cap || W(a.size()-core_outliers)+b.size()-core_outliers-1>width_cap)return\
    \ {};\n    CorePlan best;\n    const auto probe=[&](U step){\n        const auto\
    \ x=core_windows(a,step),y=core_windows(b,step);\n        for(const auto u:x)if(u.kept)for(const\
    \ auto v:y)if(v.kept){\n            const W cross=pairs-W(u.kept)*v.kept;\n  \
    \          const W width=W((u.hi-u.lo)/step)+(v.hi-v.lo)/step+1;\n           \
    \ if(!cross || cross>budget || width>width_cap || width>input*8)continue;\n  \
    \          const S n=std::bit_ceil(static_cast<S>(width));\n            if(n>opts.max_transform)continue;\n\
    \            const W score=W(n)*std::bit_width(n)+cross*std::bit_width(static_cast<S>(cross));\n\
    \            if(!best.a.kept||score<best.cost)best={u,v,step,static_cast<S>(cross),score};\n\
    \        }\n    };\n    probe(1);\n    if(best.a.kept)return best;\n    const\
    \ auto x=common_local_gaps(a),y=common_local_gaps(b);\n    std::array<U,24> candidates{};\n\
    \    S count=0;\n    const auto take=[&](U d){\n        if(d<=1)return;\n    \
    \    for(S i=0;i<count;++i)if(candidates[i]==d)return;\n        candidates[count++]=d;\n\
    \    };\n    for(U d:x)take(d);\n    for(U d:y)take(d);\n    for(U d:x)if(d)for(U\
    \ e:y)if(e)take(std::gcd(d,e));\n    for(S i=0;i<count && i<4;++i)probe(candidates[i]);\n\
    \    return best;\n}\ninline Status outlier_dense(const std::vector<Term>& a,const\
    \ std::vector<Term>& b,\n                            const CorePlan& p,S limit,std::vector<Term>&\
    \ out) {\n    std::vector<Term> x,y,a_out,b_out;\n    x.reserve(p.a.kept);y.reserve(p.b.kept);\n\
    \    U sx=0,sy=0,mx=0,my=0,gx=0,gy=0;\n    const auto split=[&](const std::vector<Term>&\
    \ src,CoreWindow w,std::vector<Term>& in,\n                         std::vector<Term>&\
    \ rest,U& sum,U& peak,U& factor){\n        for(auto t:src){\n            if(t.exponent>=w.lo&&t.exponent<=w.hi&&(t.exponent-w.lo)%p.step==0){\n\
    \                in.push_back({(t.exponent-w.lo)/p.step,t.coefficient});\n   \
    \             sum+=t.coefficient;peak=std::max(peak,t.coefficient);\n        \
    \        if(factor!=1)factor=std::gcd(factor,t.coefficient);\n            }else\
    \ rest.push_back(t);\n        }\n        if(factor!=1){\n            for(auto&\
    \ t:in)t.coefficient/=factor;\n            sum/=factor;peak/=factor;\n       \
    \ }\n    };\n    split(a,p.a,x,a_out,sx,mx,gx);split(b,p.b,y,b_out,sy,my,gy);\n\
    \    const Plan dense_p{0,1,1,static_cast<S>(x.back().exponent+1),static_cast<S>(y.back().exponent+1)};\n\
    \    std::vector<Term> main;\n    if(dense(x,y,dense_p,std::min(W(mx)*sy,W(my)*sx),limit,main)==Status::output_limit)\n\
    \        return Status::output_limit;\n    const U ab=p.a.lo+p.b.lo;\n    for(auto&\
    \ t:main){t.exponent=ab+t.exponent*p.step;t.coefficient*=gx*gy;}\n    std::vector<Term>\
    \ extra;\n    extra.reserve(p.cross);\n    for(auto t:a_out)for(auto u:b)extra.push_back({t.exponent+u.exponent,t.coefficient*u.coefficient});\n\
    \    for(auto t:b_out)for(auto u:x)\n        extra.push_back({t.exponent+p.a.lo+u.exponent*p.step,t.coefficient*(u.coefficient*gx)});\n\
    \    std::sort(extra.begin(),extra.end(),by_exponent);\n    out.reserve(main.size()+std::min(extra.size(),limit-main.size()));\n\
    \    S j=0,k=0;\n    const auto emit=[&](Term t){\n        if(!out.empty()&&out.back().exponent==t.exponent){out.back().coefficient+=t.coefficient;return\
    \ true;}\n        if(out.size()==limit)return false;\n        out.push_back(t);\n\
    \        return true;\n    };\n    while(j<main.size()||k<extra.size()){\n   \
    \     const Term t=k==extra.size()||(j<main.size()&&main[j].exponent<extra[k].exponent)\n\
    \           ? main[j++] : extra[k++];\n        if(!emit(t))return Status::output_limit;\n\
    \    }\n    return Status::exact;\n}\n\n// Identical weighted short blocks can\
    \ be factored into a shared local\n// polynomial and a polynomial of their origins.\
    \ Combine repeated sums of\n// origins before expanding the shared local product.\n\
    struct FactoredTiles {\n    std::vector<Term> origins, shape;\n    U mass=0,peak=0;\n\
    };\ninline FactoredTiles factor_tiles(const std::vector<Term>& xs,S width) {\n\
    \    const auto tiles=make_tiles(xs,width,1);\n    if(tiles.size()<4 || tiles.size()>4096)return\
    \ {};\n    const auto& first=tiles.front();\n    if(first.last-first.first<8)return\
    \ {};\n    FactoredTiles result;\n    result.shape.reserve(first.last-first.first);\n\
    \    result.origins.reserve(tiles.size());\n    result.mass=first.mass;result.peak=first.peak;\n\
    \    for(S i=first.first;i<first.last;++i)\n        result.shape.push_back({xs[i].exponent-first.origin,xs[i].coefficient/first.factor});\n\
    \    for(const auto& t:tiles) {\n        if(t.last-t.first!=result.shape.size()||t.span!=first.span)return\
    \ {};\n        for(S i=0;i<result.shape.size();++i) {\n            const auto\
    \ x=xs[t.first+i];\n            if(x.exponent-t.origin!=result.shape[i].exponent\
    \ ||\n               x.coefficient/t.factor!=result.shape[i].coefficient)return\
    \ {};\n        }\n        result.origins.push_back({t.origin,t.factor});\n   \
    \ }\n    return result;\n}\ninline bool factored_origin_product(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                                    const Options&\
    \ opts,S dense_limit,Result& result) {\n    const S cap=std::min(dense_limit,opts.max_transform);\n\
    \    if(std::min(a.size(),b.size())<2048 || cap<64 || !opts.max_pair_products)return\
    \ false;\n    const S width=std::min(S(1024),std::bit_floor(cap)/2);\n    const\
    \ auto x=factor_tiles(a,width);\n    if(x.origins.empty())return false;\n    const\
    \ auto y=factor_tiles(b,width);\n    if(y.origins.empty())return false;\n    const\
    \ W origin_pairs=W(x.origins.size())*y.origins.size();\n    if(origin_pairs>std::min(opts.max_pair_products,S(500'000)))return\
    \ false;\n    if(origin_pairs>16384) {\n        const auto xp=ladder_periods(x.origins),yp=ladder_periods(y.origins);\n\
    \        bool repeat=false;\n        for(U d:xp)if(d&&std::find(yp.begin(),yp.end(),d)!=yp.end())repeat=true;\n\
    \        if(!repeat)return false;\n    }\n    std::vector<Term> high,low;\n  \
    \  const auto commit=[&](Status status) {\n        result.method=Method::dense;\n\
    \        result.status=status;\n        return true;\n    };\n    const auto hs=direct(x.origins,y.origins,opts,high);\n\
    \    if(hs==Status::output_limit)return commit(hs);\n    if(hs!=Status::exact)return\
    \ false;\n    const Plan p{0,1,1,static_cast<S>(x.shape.back().exponent+1),static_cast<S>(y.shape.back().exponent+1)};\n\
    \    if(dense(x.shape,y.shape,p,std::min(W(x.mass)*y.peak,W(y.mass)*x.peak),opts.max_output,low)==Status::output_limit)\n\
    \        return commit(Status::output_limit);\n    const W raw=W(high.size())*low.size();\n\
    \    const U wide=low.back().exponent;\n    bool separated=true;\n    for(S i=1;i<high.size();++i)\n\
    \        if(high[i].exponent-high[i-1].exponent<=wide){separated=false;break;}\n\
    \    if(separated&&raw>opts.max_output)return commit(Status::output_limit);\n\
    \    if(raw>std::min(W(1'250'000),W(opts.max_output)*3))return false;\n    std::vector<Term>\
    \ out;\n    out.reserve(static_cast<S>(raw));\n    for(auto h:high)for(auto l:low)out.push_back({h.exponent+l.exponent,h.coefficient*l.coefficient});\n\
    \    if(!separated){\n        std::sort(out.begin(),out.end(),by_exponent);\n\
    \        S k=0;\n        for(auto t:out) {\n            if(k&&out[k-1].exponent==t.exponent)out[k-1].coefficient+=t.coefficient;\n\
    \            else out[k++]=t;\n        }\n        out.resize(k);\n        if(k>opts.max_output)return\
    \ commit(Status::output_limit);\n    }\n    result.terms=std::move(out);\n   \
    \ return commit(Status::exact);\n}\n\ninline U next_seed(U& state) {\n    U x\
    \ = (state += 0x9e3779b97f4a7c15ULL);\n    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;\n    return x ^ (x >> 31);\n\
    }\n\ninline bool small_prime(S x) {\n    if (x < 2 || !(x & 1)) return x == 2;\n\
    \    for (S p = 3; p*p <= x; p += 2) if (x % p == 0) return false;\n    return\
    \ true;\n}\ninline S prime_bucket(S len, U& seed) {\n    const S lower = len /\
    \ 3, upper = len / 2;\n    for (int i = 0; i < 64; ++i) {\n        const S m =\
    \ (lower + next_seed(seed) % (upper - lower)) | 1;\n        if (m <= upper &&\
    \ small_prime(m)) return m;\n    }\n    for (S m = upper; m > lower; --m) if (small_prime(m))\
    \ return m;\n    return 0;\n}\n\n\n#if defined(__AVX2__)\n// Twiddles use Shoup's\
    \ fixed-multiplier reduction with ordinary residues.\n// Only the arbitrary spectral\
    \ products use Montgomery multiplication. Inverse\n// scaling multiplies by R/n\
    \ once, compensating their R^-1.\ntemplate<U P> struct FoldAvx2 {\n    static_assert(P\
    \ < (U(1)<<31));\n    static constexpr U rmod = (U(1)<<32)%P;\n    static constexpr\
    \ F inv = [] {\n        F x=1;\n        for(int i=0;i<5;++i) x*=F(2)-F(P)*x;\n\
    \        return F(0)-x;\n    }();\n    using V=__m256i;\n    static V pvec() {\
    \ return _mm256_set1_epi32(static_cast<int>(P)); }\n    static V load(const F*\
    \ p) { return _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(p)); }\n \
    \   static void put(F* p,V a) { _mm256_storeu_si256(reinterpret_cast<__m256i_u*>(p),a);\
    \ }\n    static V red(V a) { return _mm256_min_epu32(a,_mm256_sub_epi32(a,pvec()));\
    \ }\n    static V add(V a,V b) { return red(_mm256_add_epi32(a,b)); }\n    static\
    \ V sub(V a,V b) {\n        const V d=_mm256_sub_epi32(a,b);\n        return _mm256_min_epu32(d,_mm256_add_epi32(d,pvec()));\n\
    \    }\n    static V low_reduce(V z) {\n        const V mu=_mm256_set1_epi32(std::bit_cast<std::int32_t>(inv));\n\
    \        const V n=_mm256_mullo_epi32(z,mu);\n        return _mm256_srli_epi64(_mm256_add_epi64(z,_mm256_mul_epu32(n,pvec())),32);\n\
    \    }\n    static V mul(V a,V b) {\n        const V x=low_reduce(_mm256_mul_epu32(a,b));\n\
    \        const V y=low_reduce(_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32)));\n\
    \        return red(_mm256_or_si256(x,_mm256_slli_epi64(y,32)));\n    }\n    static\
    \ constexpr F quote(F w) { return static_cast<F>((U(w)<<32)/P); }\n    static\
    \ V mul_const(V a,V w,V ws) {\n        const V xe=_mm256_srli_epi64(_mm256_mul_epu32(a,ws),32);\n\
    \        const V xo=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(ws,32));\n\
    \        const V q=_mm256_blend_epi32(xe,xo,0xaa);\n        return red(_mm256_sub_epi32(_mm256_mullo_epi32(a,w),_mm256_mullo_epi32(q,pvec())));\n\
    \    }\n    static int si(F a) { return std::bit_cast<std::int32_t>(a); }\n  \
    \  static V tiny_roots2(const std::vector<F>& tw,F one) {\n        const int k=si(one),\
    \ w=si(tw[3]);\n        return _mm256_setr_epi32(k,k,k,w,k,k,k,w);\n    }\n  \
    \  static V tiny_roots4(const std::vector<F>& tw,F one) {\n        const int k=si(one);\n\
    \        return _mm256_setr_epi32(k,k,k,k,k,si(tw[5]),si(tw[6]),si(tw[7]));\n\
    \    }\n    static V stage1(V v) {\n        const V w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(2,3,0,1));\n\
    \        return _mm256_blend_epi32(add(v,w),sub(w,v),0xaa);\n    }\n    static\
    \ void forward(std::vector<F>& a,const std::vector<F>& tw,const std::vector<F>&\
    \ tq) {\n        const S n=a.size();\n        for(S k=n/2;k>=8;k/=2) for(S i=0;i<n;i+=2*k)\
    \ for(S j=0;j<k;j+=8) {\n            const V u=load(a.data()+i+j),v=load(a.data()+i+j+k);\n\
    \            put(a.data()+i+j,add(u,v));\n            put(a.data()+i+j+k,mul_const(sub(u,v),load(tw.data()+k+j),load(tq.data()+k+j)));\n\
    \        }\n        const V w4=tiny_roots4(tw,1),q4=tiny_roots4(tq,quote(1));\n\
    \        const V w2=tiny_roots2(tw,1),q2=tiny_roots2(tq,quote(1));\n        for(S\
    \ i=0;i<n;i+=8) {\n            V v=load(a.data()+i),w=_mm256_permute2x128_si256(v,v,1);\n\
    \            v=_mm256_blend_epi32(add(v,w),mul_const(sub(w,v),w4,q4),0xf0);\n\
    \            w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(1,0,3,2));\n            v=_mm256_blend_epi32(add(v,w),mul_const(sub(w,v),w2,q2),0xcc);\n\
    \            put(a.data()+i,stage1(v));\n        }\n    }\n    static void inverse_scaled(std::vector<F>&\
    \ a,const std::vector<F>& tw,const std::vector<F>& tq) {\n        const S n=a.size();\n\
    \        const V w4=tiny_roots4(tw,1),q4=tiny_roots4(tq,quote(1));\n        const\
    \ V w2=tiny_roots2(tw,1),q2=tiny_roots2(tq,quote(1));\n        for(S i=0;i<n;i+=8)\
    \ {\n            V v=mul_const(stage1(load(a.data()+i)),w2,q2);\n            V\
    \ w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(1,0,3,2));\n            v=mul_const(_mm256_blend_epi32(add(v,w),sub(w,v),0xcc),w4,q4);\n\
    \            w=_mm256_permute2x128_si256(v,v,1);\n            put(a.data()+i,_mm256_blend_epi32(add(v,w),sub(w,v),0xf0));\n\
    \        }\n        for(S k=8;k<n/2;k*=2) for(S i=0;i<n;i+=2*k) for(S j=0;j<k;j+=8)\
    \ {\n            const V u=load(a.data()+i+j),v=mul_const(load(a.data()+i+j+k),load(tw.data()+k+j),load(tq.data()+k+j));\n\
    \            put(a.data()+i+j,add(u,v));\n            put(a.data()+i+j+k,sub(u,v));\n\
    \        }\n        const F k=static_cast<F>(U(convolution64_detail::power<P>(n,P-2))*rmod%P);\n\
    \        const V scale=_mm256_set1_epi32(si(k)), scaling_q=_mm256_set1_epi32(si(quote(k)));\n\
    \        for(S j=0;j<n/2;j+=8) {\n            const V u=load(a.data()+j),v=mul_const(load(a.data()+j+n/2),load(tw.data()+n/2+j),load(tq.data()+n/2+j));\n\
    \            put(a.data()+j,mul_const(add(u,v),scale,scaling_q));\n          \
    \  put(a.data()+j+n/2,mul_const(sub(u,v),scale,scaling_q));\n        }\n    }\n\
    };\n#endif\n\n// Numeric product for certified support lifting. Each bin is a\
    \ sum of\n// nonnegative weights, hence its coefficient is bounded by both peak(A)*sum(B)\n\
    // and peak(B)*sum(A), also for cyclic convolution. Select the *least* number\n\
    // of primes whose product strictly exceeds that bound. This is exact CRT, not\n\
    // a probabilistic equality check. All arrays below are local to one solve.\n\
    template<U P,U G> struct LiftField {\n    std::vector<F> roots{0,1};\n#if defined(__AVX2__)\n\
    \    std::vector<F> inverse{0,1},quot{0,FoldAvx2<P>::quote(1)},iquot=quot;\n#endif\n\
    \    void ensure(S n) {\n        if(n<=roots.size())return;\n        const S old=roots.size();\n\
    \        roots.resize(n);\n#if defined(__AVX2__)\n        inverse.resize(n);quot.resize(n);iquot.resize(n);\n\
    #endif\n        for(S k=old;k<n;k*=2){\n            const U w=convolution64_detail::power<P>(G,(P-1)/(2*k));\n\
    \            roots[k]=1;\n            for(S j=1;j<k;++j) roots[k+j]=F(U(roots[k+j-1])*w%P);\n\
    #if defined(__AVX2__)\n            inverse[k]=1;\n            for(S j=1;j<k;++j)\
    \ inverse[k+j]=F(P-roots[2*k-j]);\n            for(S j=k;j<2*k;++j){\n       \
    \         quot[j]=FoldAvx2<P>::quote(roots[j]);\n                iquot[j]=FoldAvx2<P>::quote(inverse[j]);\n\
    \            }\n#endif\n        }\n    }\n    std::vector<F> product(std::span<const\
    \ U> a,std::span<const U> b,S n,S out) {\n        ensure(n);\n        std::vector<F>\
    \ x(n),y(n);\n        for(S i=0;i<a.size();++i)x[i]=F(a[i]%P);\n        for(S\
    \ i=0;i<b.size();++i)y[i]=F(b[i]%P);\n#if defined(__AVX2__)\n        if(n>=16){\n\
    \            using V=FoldAvx2<P>;\n            V::forward(x,roots,quot); V::forward(y,roots,quot);\n\
    \            for(S j=0;j<n;j+=8)V::put(x.data()+j,V::mul(V::load(x.data()+j),V::load(y.data()+j)));\n\
    \            V::inverse_scaled(x,inverse,iquot);\n        }else\n#endif\n    \
    \    {\n            convolution64_detail::forward<P>(x,roots);convolution64_detail::forward<P>(y,roots);\n\
    \            for(S i=0;i<n;++i)x[i]=F(U(x[i])*y[i]%P);\n            convolution64_detail::inverse<P>(x,roots);\n\
    \        }\n        x.resize(out);return x;\n    }\n};\nstruct LiftConvolve {\n\
    \    using C=std::vector<U>;\n    LiftField<convolution64_detail::p0,3> f0;\n\
    \    LiftField<convolution64_detail::p1,11> f1;\n    LiftField<convolution64_detail::p2,3>\
    \ f2;\n    C run(const C& a,const C& b,S n,S out){\n        const auto bounds=[](const\
    \ C& v){\n            U mass=0,peak=0;for(U x:v){mass+=x;peak=std::max(peak,x);}\n\
    \            return std::pair{mass,peak};\n        };\n        const auto [sa,ma]=bounds(a);const\
    \ auto [sb,mb]=bounds(b);\n        return known(a,b,n,out,std::min(W(sa)*mb,W(sb)*ma));\n\
    \    }\n    C known(const C& a,const C& b,S n,S out,W bound){\n        using namespace\
    \ convolution64_detail;\n        C res;\n        {\n            const auto u=f0.product(a,b,n,out);\n\
    \            res.assign(u.begin(),u.end());\n        }\n        if(bound<p0)return\
    \ res;\n        // Keep repeated small plans, not three sets of large twiddle\
    \ tables.\n        if(n>(S(1)<<19))f0={};\n        constexpr U inv0=power<p1>(p0,p1-2),inv01=power<p2>(p01%p2,p2-2);\n\
    \        {\n            const auto v=f1.product(a,b,n,out);\n            for(S\
    \ i=0;i<out;++i)res[i]+=p0*((v[i]+p1-res[i]%p1)*inv0%p1);\n        }\n       \
    \ if(bound<p01)return res;\n        if(n>(S(1)<<19))f1={};\n        const auto\
    \ w=f2.product(a,b,n,out);\n        for(S i=0;i<out;++i)res[i]+=p01*((w[i]+p2-res[i]%p2)*inv01%p2);\n\
    \        return res;\n    }\n    C operator()(const C& a,const C& b){\n      \
    \  const S out=a.size()+b.size()-1;\n        return run(a,b,std::bit_ceil(out),out);\n\
    \    }\n    C cyclic(const C& a,const C& b){return run(a,b,a.size(),a.size());}\n\
    };\n\ninline std::vector<U> lift_dense_numbers(const std::vector<U>& a,const std::vector<U>&\
    \ b,W bound){\n    LiftConvolve conv;\n    const S out=a.size()+b.size()-1;\n\
    \    return conv.known(a,b,std::bit_ceil(out),out,bound);\n}\n\nstruct FoldBuckets\
    \ {\n    // For nonpowers of two, ceil(2^64/m) gives the true quotient or\n  \
    \  // one too large. An unsigned underflow exposes the second case.\n    S m;\n\
    \    U multiplier;\n    explicit FoldBuckets(S m_) : m(m_), multiplier(std::has_single_bit(m)\
    \ ? 0 :\n        static_cast<U>(((W(1)<<64)+m-1)/m)) {}\n    [[nodiscard]] F operator()(U\
    \ x) const {\n        if (!multiplier) return static_cast<F>(x&(m-1));\n     \
    \   const U q=static_cast<U>(W(x)*multiplier>>64);\n        const U r=x-q*m;\n\
    \        return static_cast<F>(r<m ? r : r+m);\n    }\n};\nstruct FoldLayout {\n\
    \    std::vector<F> a,b,old;\n    S m,n;\n};\ninline std::vector<F> bucket_ids(const\
    \ std::vector<Term>& a,const FoldBuckets& h) {\n    std::vector<F> r;\n    r.reserve(a.size());\n\
    \    for (const auto t:a) r.push_back(h(t.exponent));\n    return r;\n}\n\nusing\
    \ Moments = std::array<std::vector<F>,3>;\ntemplate<U P,U G>\nMoments fold_field(const\
    \ std::vector<Term>& a, const std::vector<Term>& b,\n                   const\
    \ std::vector<Term>& recovered, const FoldLayout& layout, bool square, bool second_only)\
    \ {\n    const S m=layout.m,n=layout.n;\n    auto r = convolution64_detail::roots<P,G>(n);\n\
    #if defined(__AVX2__)\n    using Vec=FoldAvx2<P>;\n    std::vector<F> rq(n);\n\
    \    for(S i=0;i<n;++i) rq[i]=Vec::quote(r[i]);\n#endif\n    Moments out;\n  \
    \  std::array<std::vector<F>,6> w;\n    const auto plus = [](F& x,U y) { const\
    \ U z = x + y; x = static_cast<F>(z >= P ? z - P : z); };\n    const auto minus\
    \ = [](F& x,U y) { x = static_cast<F>(x >= y ? x-y : x + P-y); };\n    const auto\
    \ load = [&](const std::vector<Term>& xs,const std::vector<F>& ids,S i) {\n  \
    \      for (S d = 0; d < 3; ++d) w[i+d].resize(n);\n        for (S k=0;k<xs.size();++k)\
    \ {\n            const auto x=xs[k];\n            const S h=ids[k];\n        \
    \    const U z = x.exponent % P, c = x.coefficient % P, q = c*z % P;\n       \
    \     plus(w[i][h],c); plus(w[i+1][h],q); plus(w[i+2][h],q*z % P);\n        }\n\
    \        for (S d = 0; d < 3; ++d) {\n#if defined(__AVX2__)\n            Vec::forward(w[i+d],r,rq);\n\
    #else\n            convolution64_detail::forward<P>(w[i+d],r);\n#endif\n     \
    \   }\n    };\n    load(a,layout.a,0);\n    if (!square) load(b,layout.b,3);\n\
    #if defined(__AVX2__)\n    // All forward transforms are now complete. At each\
    \ stage the inverse\n    // twiddle at j>0 is -root[k-j]; complement the swapped\
    \ pair in place.\n    for(S k=2;k<n;k*=2) {\n        for(S j=1;j<k/2;++j) {\n\
    \            const F x=r[k+j],y=r[2*k-j];\n            r[k+j]=static_cast<F>(P-y);\n\
    \            r[2*k-j]=static_cast<F>(P-x);\n        }\n        r[k+k/2]=static_cast<F>(P-r[k+k/2]);\n\
    \    }\n    for(S i=0;i<n;++i) rq[i]=Vec::quote(r[i]);\n#endif\n    const S j=square\
    \ ? 0 : 3;\n    std::vector<F> v(n);\n    for (int d = second_only ? 2 : 0; d\
    \ < 3; ++d) {\n#if defined(__AVX2__)\n        for(S i=0;i<n;i+=8) {\n        \
    \    const auto x0=Vec::load(w[0].data()+i),y0=Vec::load(w[j].data()+i);\n   \
    \         if(d==0) Vec::put(v.data()+i,Vec::mul(x0,y0));\n            if(d==1)\
    \ {\n                const auto x1=Vec::load(w[1].data()+i),y1=Vec::load(w[j+1].data()+i);\n\
    \                Vec::put(v.data()+i,Vec::add(Vec::mul(x0,y1),Vec::mul(x1,y0)));\n\
    \            }\n            if(d==2) {\n                const auto x1=Vec::load(w[1].data()+i),y1=Vec::load(w[j+1].data()+i);\n\
    \                const auto x2=Vec::load(w[2].data()+i),y2=Vec::load(w[j+2].data()+i);\n\
    \                const auto t=Vec::mul(x1,y1);\n                Vec::put(v.data()+i,Vec::add(Vec::add(t,t),Vec::add(Vec::mul(x0,y2),Vec::mul(x2,y0))));\n\
    \            }\n        }\n        Vec::inverse_scaled(v,r,rq);\n#else\n     \
    \   if (d == 0) for (S i = 0; i < n; ++i) v[i] = static_cast<F>(U(w[0][i])*w[j][i]\
    \ % P);\n        if (d == 1) for (S i = 0; i < n; ++i) v[i] = static_cast<F>((U(w[0][i])*w[j+1][i]\
    \ + U(w[1][i])*w[j][i]) % P);\n        if (d == 2) for (S i = 0; i < n; ++i)\n\
    \            v[i] = static_cast<F>((U(w[0][i])*w[j+2][i] + 2*U(w[1][i])*w[j+1][i]\
    \ + U(w[2][i])*w[j][i]) % P);\n        convolution64_detail::inverse<P>(v,r);\n\
    #endif\n        auto& res = out[d];\n        res.resize(m);\n        for (S k\
    \ = 0; k < m; ++k) {\n            res[k] = v[k];\n            if (m<n && k+1<m)\
    \ plus(res[k],v[m+k]);\n        }\n    }\n    for (S k=0;k<recovered.size();++k)\
    \ {\n        const auto x=recovered[k];\n        const S h=layout.old[k];\n  \
    \      const U z = x.exponent % P, c = x.coefficient % P, q = c*z % P;\n     \
    \   if (!second_only) { minus(out[0][h],c); minus(out[1][h],q); }\n        minus(out[2][h],q*z\
    \ % P);\n    }\n    return out;\n}\n\nusing FoldRun = Moments(*)(const std::vector<Term>&,\
    \ const std::vector<Term>&,\n                            const std::vector<Term>&,\
    \ const FoldLayout&, bool, bool);\nstruct Field {\n    U p;\n    FoldRun run;\n\
    \    U reciprocal=static_cast<U>(((W(1)<<64)+p-1)/p);\n    U r64=static_cast<U>((W(1)<<64)%p);\n\
    \    [[nodiscard]] U reduce(U x)const{\n        const U q=static_cast<U>(W(x)*reciprocal>>64);\n\
    \        const U r=x-q*p;\n        return r<p?r:r+p;\n    }\n    [[nodiscard]]\
    \ U reduce_w(W x)const{\n        const U low=reduce(static_cast<U>(x)),high=static_cast<U>(x>>64);\n\
    \        return high ? reduce(reduce(high)*r64+low) : low;\n    }\n};\nconstexpr\
    \ std::array<Field,9> fields{{\n    {998244353, fold_field<998244353,3>}, {2013265921,\
    \ fold_field<2013265921,31>},\n    {2113929217, fold_field<2113929217,5>}, {1811939329,\
    \ fold_field<1811939329,13>},\n    {1711276033, fold_field<1711276033,29>}, {1224736769,\
    \ fold_field<1224736769,3>},\n    {754974721, fold_field<754974721,11>}, {469762049,\
    \ fold_field<469762049,3>},\n    {167772161, fold_field<167772161,3>}\n}};\n\n\
    inline U modpow(U x,U e,U p) {\n    U r = 1;\n    for (;e;e >>= 1) { if(e&1) r\
    \ = r*x%p; x=x*x%p; }\n    return r;\n}\ninline void lift_crt(W& x,W range,U residue,const\
    \ Field& f,U inv,bool saturated) {\n    const U old=f.reduce_w(x);\n    const\
    \ U digit=f.reduce((residue+f.p-old)*inv);\n    // x<range and digit<p, so only\
    \ the last, saturating field needs\n    // the wide overflow division.\n    if(saturated\
    \ && W(digit)>(wmax-x)/range)\n        throw std::logic_error(\"sparse convolution\
    \ moment overflow\");\n    x+=range*digit;\n}\n\ninline U maximum_folded(const\
    \ std::vector<Term>& a,const std::vector<F>& h,S m) {\n    std::vector<U> v(m);\n\
    \    U out = 0;\n    for (S k=0;k<a.size();++k) {\n        U& y=v[h[k]];\n   \
    \     y+=a[k].coefficient; out=std::max(out,y);\n    }\n    return out;\n}\nstruct\
    \ Round { S occupied=0, added=0; bool limit=false; };\ninline Round fold_round(const\
    \ std::vector<Term>& a, const std::vector<Term>& b, U sa,U sb,\n             \
    \           S m,S n,U high,U& rem,S limit,std::vector<Term>& xs,bool square) {\n\
    \    const U qmax=high/m;\n    const FoldBuckets bucket(m);\n    const FoldLayout\
    \ layout{bucket_ids(a,bucket),square?std::vector<F>{}:bucket_ids(b,bucket),\n\
    \                            bucket_ids(xs,bucket),m,n};\n    const U am=maximum_folded(a,layout.a,m),\
    \ bm=square ? am : maximum_folded(b,layout.b,m);\n    const U cap = static_cast<U>(std::min({W(rem),\
    \ W(am)*sb, W(bm)*sa}));\n    W qcap = W(cap)*qmax;\n    std::vector<W> mass(m),\
    \ qu(m);\n    std::vector<U> mean(m);\n    std::vector<unsigned char> possible(m,1);\n\
    \    std::vector<unsigned short> verified(m), needed(m);\n    W range = 1;\n \
    \   bool have_mass = cap == 0, have_qu = qcap == 0, centered=false;\n    for (S\
    \ fi=0; fi<fields.size(); ++fi) {\n        const auto f=fields[fi];\n        const\
    \ auto v=f.run(a,b,xs,layout,square,centered);\n        const U p=f.p;\n     \
    \   const auto bits=static_cast<unsigned short>(std::bit_width(p)-1);\n      \
    \  if (centered) {\n            for (S i=0;i<m;++i) if (possible[i] && mass[i]\
    \ && verified[i]<needed[i]) {\n                const U z=f.reduce(i+f.reduce(f.reduce(mean[i])*m)),c=f.reduce(static_cast<U>(mass[i]));\n\
    \                // Exact first moment is W*z. The centered second moment is\n\
    \                // M2-W*z^2, whether or not W is invertible in this field.\n\
    \                if(v[2][i]!=f.reduce(f.reduce(c*z)*z)) possible[i]=0;\n     \
    \           else verified[i]+=bits;\n            }\n        } else {\n       \
    \     const U im=modpow(m,p-2,p);\n            const U ir=have_mass && have_qu\
    \ ? 0 : modpow(f.reduce_w(range),p-2,p);\n            const bool saturated=range>wmax/p;\n\
    \            for (S i=0;i<m;++i) {\n                if (!have_mass) lift_crt(mass[i],range,v[0][i],f,ir,saturated);\n\
    \                if (!possible[i] || (have_mass && !mass[i])) continue;\n    \
    \            const U c=v[0][i], s=v[1][i], z=v[2][i];\n                if(f.reduce(c*z)!=f.reduce(s*s))\
    \ { possible[i]=0; continue; }\n                if (!have_qu) {\n            \
    \        const U q=f.reduce((s+p-f.reduce(c*i))*im);\n                    lift_crt(qu[i],range,q,f,ir,saturated);\n\
    \                }\n            }\n            if(saturated) have_mass=have_qu=true;\n\
    \            else {\n                range*=p;\n                if (range>cap)\
    \ have_mass=true;\n                if (have_mass && !have_qu) {\n            \
    \        qcap=0;\n                    for (S i=0;i<m;++i) if (possible[i]) qcap=std::max(qcap,mass[i]*qmax);\n\
    \                }\n                if (range>qcap) have_qu=true;\n          \
    \  }\n            if (have_mass && have_qu) {\n                centered=true;\n\
    \                for (S i=0;i<m;++i) if (mass[i] && possible[i]) {\n         \
    \           const W q=qu[i]/mass[i];\n                    if (qu[i]%mass[i] ||\
    \ q>qmax) { possible[i]=0; continue; }\n                    mean[i]=static_cast<U>(q);\n\
    \                    const U radius=std::max(mean[i],qmax-mean[i]);\n        \
    \            // Sum of weighted squared deviations in quotient indices\n     \
    \               // is strictly below 2^needed (and zero if the radius is 0).\n\
    \                    needed[i]=radius ? static_cast<unsigned short>(\n       \
    \                 std::bit_width(static_cast<U>(mass[i]))+2*std::bit_width(radius))\
    \ : 0;\n                    // Earlier variance test equals W times the centered\
    \ test\n                    // after dividing out m^2, so it suffices if W is\
    \ a unit.\n                    for (S k=0;k<=fi;++k) if (mass[i]%fields[k].p)\n\
    \                        verified[i]+=static_cast<unsigned short>(std::bit_width(fields[k].p)-1);\n\
    \                }\n            }\n        }\n        if (centered) {\n      \
    \      bool more=false;\n            for (S i=0;i<m&&!more;++i) if (possible[i]\
    \ && mass[i] && verified[i]<needed[i]) more=true;\n            if (!more) break;\n\
    \        }\n    }\n    if (!have_mass) throw std::logic_error(\"sparse convolution\
    \ mass recovery\");\n    Round result;\n    for (S i=0;i<m;++i) if (mass[i]) {\n\
    \        ++result.occupied;\n        if (!centered || !possible[i] || verified[i]<needed[i])\
    \ continue;\n        const W e=W(mean[i])*m+i;\n        if (e>high || mass[i]>rem)\
    \ throw std::logic_error(\"sparse convolution invalid exact bucket\");\n     \
    \   if (xs.size()==limit) { result.limit=true; return result; }\n        const\
    \ U c=static_cast<U>(mass[i]);\n        xs.push_back({static_cast<U>(e),c});\n\
    \        rem-=c; ++result.added;\n    }\n    return result;\n}\n\n// Reuse two\
    \ earlier bucketings. Every live record is an exact residual\n// zeroth/first\
    \ moment and a collection of modular second moments; removing\n// a proved term\
    \ is exact in every table, even after the original fold.\nstruct RetainedFold\
    \ {\n    struct Guess{Term term{};bool incomplete=false;};\n    struct PairGuess{Term\
    \ term{};bool incomplete=false;Term other{};};\n    S m=0,occupied=0,field_count=0,pair_fields=0;\n\
    \    U upper=0,tail=0;\n    unsigned verified_bits=0;\n    bool unit=false;\n\
    \    std::vector<U> diagonal;\n    std::array<U,fields.size()> im2{},pair_inverse{};\n\
    \    W pair_range=1;\n    static constexpr F absent=std::numeric_limits<F>::max();\n\
    \    std::vector<F> row_ids; // allocated only for sparse retained tables\n  \
    \  std::vector<U> mass, first64;\n    std::vector<W> first128;\n    std::array<std::vector<F>,fields.size()>\
    \ second;\n    std::vector<unsigned char> queued;\n\n    [[nodiscard]] S row(S\
    \ h)const{return row_ids.empty()?h:row_ids[h];}\n    [[nodiscard]] W first(S i)const{return\
    \ first128.empty()?W(first64[i]):first128[i];}\n\n    // Off-diagonal contributions\
    \ of a square come in equal pairs.\n    // Outside a residue containing a diagonal\
    \ exponent, all coefficients\n    // are therefore even, also after subtracting\
    \ whole recovered terms.\n    [[nodiscard]] U atom_step(S h)const{\n        return\
    \ 1+(!diagonal.empty()&&!(diagonal[h>>6]>>(h&63)&1));\n    }\n\n    // All live\
    \ flags are clear at the end of a completed pass. Never\n    // compact a table\
    \ while propagation is in progress.\n    void compact(){\n        if(occupied*2>=mass.size())return;\n\
    \        if(row_ids.empty()){\n            row_ids.resize(m);\n            for(S\
    \ i=0;i<m;++i)row_ids[i]=static_cast<F>(i);\n        }\n        std::vector<U>\
    \ next_mass;next_mass.reserve(occupied);\n        std::vector<U> next_first64;\n\
    \        std::vector<W> next_first128;\n        const bool narrow=first128.empty();\n\
    \        if(narrow)next_first64.reserve(occupied);\n        else next_first128.reserve(occupied);\n\
    \        std::array<std::vector<F>,fields.size()> next_second;\n        for(S\
    \ j=0;j<field_count;++j)next_second[j].reserve(occupied);\n        for(F& id:row_ids){\n\
    \            if(id==absent)continue;\n            const S i=id;\n            if(!mass[i]){id=absent;continue;}\n\
    \            id=static_cast<F>(next_mass.size());\n            next_mass.push_back(mass[i]);\n\
    \            if(narrow)next_first64.push_back(first64[i]);\n            else next_first128.push_back(first128[i]);\n\
    \            for(S j=0;j<field_count;++j)next_second[j].push_back(second[j][i]);\n\
    \        }\n        mass.swap(next_mass);first64.swap(next_first64);first128.swap(next_first128);\n\
    \        second.swap(next_second);\n        std::vector<unsigned char>(occupied).swap(queued);\n\
    \    }\n\n    // For unit inputs, a mass-two row is either one coefficient two\n\
    \    // or two coefficients one. Write S=q1+q2, q0=floor(S/2), r=S%2.\n    //\
    \ The centered sum D=(q1-q0)^2+(q2-q0)^2 determines the two\n    // quotients\
    \ by (q1-q2)^2=2D-r^2. Since each q lies in [0,hi],\n    // |q1-q2| <= min(S,2hi-S),\
    \ giving an exact CRT upper bound.\n    [[nodiscard]] static W unit_pair_bound(U\
    \ sum,U hi){\n        const U gap=std::min(sum,2*hi-sum);\n        return (W(gap)*gap+(sum&1))/2;\n\
    \    }\n\n    template<bool Even> [[nodiscard]] PairGuess unit_pair(S i,S h,U\
    \ sum,U hi,U atom)const{\n        atom=Even?atom:1;\n        const U gap=std::min(sum,2*hi-sum),r=sum&1;\n\
    \        const W bound=unit_pair_bound(sum,hi);\n        if(pair_range<=bound)return\
    \ {{},true};\n        const U mean=sum/2,e=mean*static_cast<U>(m)+h;\n       \
    \ if(!bound && !r)return {{e,2*atom},false};\n        W d=0,range=1;\n       \
    \ for(S j=0;j<pair_fields&&range<=bound;++j){\n            const auto& f=fields[j];\n\
    \            const U z=f.reduce(e),base=f.reduce(z*f.reduce(2*z+2*m*r));\n   \
    \         const U second_j=Even&&atom==2?f.reduce(U(second[j][i])*((f.p+1)/2)):second[j][i];\n\
    \            const U residue=f.reduce(f.reduce(second_j+f.p-base)*im2[j]);\n \
    \           lift_crt(d,range,residue,f,pair_inverse[j],false);range*=f.p;\n  \
    \      }\n        if(d>bound||2*d<r)throw std::logic_error(\"invalid sparse convolution\
    \ pair moment\");\n        const W delta=2*d-r;\n        U diff=0;\n        if(delta){\n\
    \            const U high=static_cast<U>(delta>>64);\n            const unsigned\
    \ bits=high?64+std::bit_width(high):std::bit_width(static_cast<U>(delta));\n \
    \           diff=U(1)<<((bits+1)/2);\n            for(;;){\n                const\
    \ U next=(diff+static_cast<U>(delta/diff))/2;\n                if(next>=diff)break;\n\
    \                diff=next;\n            }\n        }\n        if(W(diff)*diff!=delta||diff>gap||((sum-diff)&1))\n\
    \            throw std::logic_error(\"invalid sparse convolution unit pair\");\n\
    \        if(!diff)return {{e,2*atom},false};\n        const U q0=(sum-diff)/2,q1=(sum+diff)/2;\n\
    \        return {{q0*static_cast<U>(m)+h,atom},false,{q1*static_cast<U>(m)+h,atom}};\n\
    \    }\n\n    template<bool Even=false> [[nodiscard]] Guess guess(S h)const{\n\
    \        const S i=row(h);\n        if(i==absent)return {};\n        const U c=mass[i];\n\
    \        if(!c)return {};\n        const W moment=first(i);\n        const U hi=upper-(h>tail);\n\
    \        if constexpr(Even){\n            if(c<=2){\n                const U atom=atom_step(h);\n\
    \                if(c==atom){\n                    if(moment>W(atom)*hi||(atom==2&&(moment&1)))\n\
    \                        throw std::logic_error(\"invalid sparse convolution unit\
    \ first moment\");\n                    const U q=static_cast<U>(moment)>>(atom==2);\n\
    \                    return {{q*static_cast<U>(m)+h,atom},false};\n          \
    \      }\n            }\n        }else if(unit&&c==1){\n            if(moment>hi)throw\
    \ std::logic_error(\"invalid sparse convolution unit first moment\");\n      \
    \      return {{static_cast<U>(moment)*static_cast<U>(m)+h,1},false};\n      \
    \  }\n        const W mean=moment<=std::numeric_limits<U>::max()?W(static_cast<U>(moment)/c):moment/c;\n\
    \        if(mean>hi||mean*c!=moment)return {};\n        const U q=static_cast<U>(mean),e=q*static_cast<U>(m)+h;\n\
    \        if(!q||q==hi)return {{e,c},false};\n        // q_j^2 <= hi*q_j and sum\
    \ c_j*q_j == c*q give\n        // sum c_j*(q_j-q)^2 <= c*q*(hi-q), in quotient\
    \ units.\n        const unsigned needed=std::bit_width(c)+std::bit_width(q)+std::bit_width(hi-q);\n\
    \        for(S j=0;j<field_count;++j){\n            const auto& f=fields[j];\n\
    \            const U z=f.reduce(e);\n            if(second[j][i]!=f.reduce(f.reduce(f.reduce(c)*z)*z))return\
    \ {};\n        }\n        if(verified_bits<needed)return {{},true};\n        return\
    \ {{e,c},false};\n    }\n\n    template<bool Even=false> [[nodiscard]] PairGuess\
    \ guess_unit(S h,S i)const{\n        const U atom=Even?atom_step(h):1;\n     \
    \   if(mass[i]!=2*atom){\n            const auto g=guess<Even>(h);\n         \
    \   return {g.term,g.incomplete};\n        }\n        const U hi=upper-(h>tail);\n\
    \        const W moment=first(i);\n        if(moment>W(2*atom)*hi||(Even&&atom==2&&(moment&1)))\n\
    \            throw std::logic_error(\"invalid sparse convolution unit pair first\
    \ moment\");\n        return unit_pair<Even>(i,h,static_cast<U>(moment)>>(Even&&atom==2),hi,atom);\n\
    \    }\n\n    [[nodiscard]] S remove(Term t){\n        const U q=t.exponent/m;\n\
    \        const S h=t.exponent%m,i=row(h);\n        const W value=W(t.coefficient)*q;\n\
    \        if(i==absent||t.coefficient>mass[i]||value>first(i))\n            throw\
    \ std::logic_error(\"sparse convolution retained subtraction\");\n        if(first128.empty())first64[i]-=static_cast<U>(value);\n\
    \        else first128[i]-=value;\n        if(!(mass[i]-=t.coefficient)){\n  \
    \          if(first(i))throw std::logic_error(\"sparse convolution retained first\
    \ moment\");\n            --occupied;return m;\n        }\n        for(S j=0;j<field_count;++j){\n\
    \            const auto& f=fields[j];\n            const U z=f.reduce(t.exponent),x=f.reduce(f.reduce(f.reduce(t.coefficient)*z)*z),y=second[j][i];\n\
    \            second[j][i]=static_cast<F>(y>=x?y-x:y+f.p-x);\n        }\n     \
    \   return h;\n    }\n};\n\n// Each partial CRT representative is at most the\
    \ actual moment. With a\n// uint64 bound, the preceding CRT range fits until this\
    \ row is recovered.\ninline void lift_crt64(U& x,U range,U residue,const Field&\
    \ f,U inv){\n    const U old=f.reduce(x);\n    x+=range*f.reduce((residue+f.p-old)*inv);\n\
    }\n\ntemplate<bool Even=false> inline RetainedFold build_retained_fold(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                                        U sa,U\
    \ sb,S m,S n,U high,U rem,\n                                        const std::vector<Term>&\
    \ xs,bool square,\n                                        std::vector<Term>*\
    \ direct=nullptr,bool unit=false,bool complete=false){\n    RetainedFold out;\n\
    \    out.m=m;out.upper=high/m;out.tail=high%m;out.unit=unit;\n    out.mass.resize(m);out.queued.resize(m);\n\
    \    const FoldBuckets bucket(m);\n    if constexpr(Even){\n        out.diagonal.resize((m+63)/64);\n\
    \        for(const auto t:a)if(t.coefficient&1){\n            const S h=bucket(t.exponent*2);\n\
    \            out.diagonal[h>>6]|=U(1)<<(h&63);\n        }\n    }\n    const FoldLayout\
    \ layout{bucket_ids(a,bucket),square?std::vector<F>{}:bucket_ids(b,bucket),\n\
    \                            bucket_ids(xs,bucket),m,n};\n    const U am=maximum_folded(a,layout.a,m),bm=square?am:maximum_folded(b,layout.b,m);\n\
    \    const U cap=static_cast<U>(std::min({W(rem),W(am)*sb,W(bm)*sa}));\n    W\
    \ range=1,qcap=W(cap)*out.upper;\n    unsigned completion_bits=0;\n    const bool\
    \ narrow=qcap<=std::numeric_limits<U>::max();\n    if(narrow)out.first64.resize(m);\n\
    \    else out.first128.resize(m);\n    bool have_mass=cap==0,have_qu=qcap==0;\n\
    \    for(S fi=0;fi<fields.size();++fi){\n        const auto f=fields[fi];\n  \
    \      const U p=f.p;\n        auto v=f.run(a,b,xs,layout,square,have_mass&&have_qu);\n\
    \        out.second[fi]=std::move(v[2]);out.field_count=fi+1;\n        out.verified_bits+=static_cast<unsigned>(std::bit_width(p)-1);\n\
    \        if(unit&&out.pair_range<=wmax/p){\n            const U im=modpow(m,p-2,p);\n\
    \            out.im2[fi]=f.reduce(im*im);\n            out.pair_inverse[fi]=modpow(f.reduce_w(out.pair_range),p-2,p);\n\
    \            out.pair_range*=p;++out.pair_fields;\n        }\n        if(!have_mass||!have_qu){\n\
    \            const U inv=modpow(f.reduce_w(range),p-2,p);\n            const bool\
    \ saturated=range>wmax/p;\n            if(!have_mass)for(S i=0;i<m;++i)lift_crt64(out.mass[i],static_cast<U>(range),v[0][i],f,inv);\n\
    \            if(!have_qu){\n                const U im=modpow(m,p-2,p);\n    \
    \            const auto quotient=[&](S i){return f.reduce((v[1][i]+p-f.reduce(U(v[0][i])*i))*im);};\n\
    \                if(narrow)for(S i=0;i<m;++i)lift_crt64(out.first64[i],static_cast<U>(range),quotient(i),f,inv);\n\
    \                else for(S i=0;i<m;++i)lift_crt(out.first128[i],range,quotient(i),f,inv,saturated);\n\
    \            }\n            if(!saturated)range*=p;\n            if(!have_mass&&(saturated||range>cap)){\n\
    \                U largest=0;\n                for(const U c:out.mass)if(c){\n\
    \                    if(c>cap)throw std::logic_error(\"sparse convolution retained\
    \ mass\");\n                    ++out.occupied;largest=std::max(largest,c);\n\
    \                }\n                qcap=W(largest)*out.upper;\n             \
    \   if(complete)completion_bits=std::bit_width(largest)+2*std::bit_width(out.upper);\n\
    \                have_mass=true;\n            }\n            if(saturated||range>qcap)have_qu=true;\n\
    \        }\n        if(have_mass&&have_qu){\n            // The unit-support replacement\
    \ must dominate every singleton\n            // peel of the original weighted\
    \ sketch, not merely decisions at\n            // build time. Residual bucket\
    \ mass can only decrease.\n            if(out.verified_bits<completion_bits)continue;\n\
    \            bool more=false;\n            if(direct)direct->clear();\n      \
    \      for(S i=0;i<m&&!more;++i)if(out.mass[i]){\n                // Only singletons\
    \ count for the virtual legacy schedule.\n                const auto g=out.guess<Even>(i);\n\
    \                more=g.incomplete;\n                if(direct&&g.term.coefficient)direct->push_back(g.term);\n\
    \                if constexpr(Even){\n                    if(out.mass[i]<=4&&!g.term.coefficient){\n\
    \                        const U atom=out.atom_step(i);\n                    \
    \    if(out.mass[i]==2*atom){\n                            const U sum=static_cast<U>(out.first(i))>>(atom==2);\n\
    \                            more|=out.pair_range<=RetainedFold::unit_pair_bound(sum,out.upper-(i>out.tail));\n\
    \                        }\n                    }\n                }else if(unit&&out.mass[i]==2&&!g.term.coefficient){\n\
    \                    more|=out.pair_range<=RetainedFold::unit_pair_bound(static_cast<U>(out.first(i)),\n\
    \                                                                      out.upper-(i>out.tail));\n\
    \                }\n            }\n            if(!more)break;\n            if(direct&&fi+1==fields.size())\n\
    \                throw std::logic_error(\"sparse convolution shadow certificate\
    \ exhausted\");\n        }\n    }\n    if(!have_mass||!have_qu)throw std::logic_error(\"\
    sparse convolution retained CRT exhausted\");\n    return out;\n}\n\nusing PeelQueue=std::vector<std::pair<unsigned,F>>;\n\
    \ninline void enqueue_residual(RetainedFold& f,unsigned slot,S h,PeelQueue& queue){\n\
    \    if(h==f.m)return;\n    auto& flag=f.queued[f.row(h)];\n    if(!flag){flag=1;queue.emplace_back(slot,static_cast<F>(h));}\n\
    }\n\ntemplate<bool Even=false> inline bool peel_retained(std::deque<RetainedFold>&\
    \ tables,U& rem,S limit,std::vector<Term>& out,\n                          const\
    \ std::vector<Term>* initial=nullptr,PeelQueue queue={}){\n    const auto accept=[&](Term\
    \ t){\n        if(out.size()==limit)return true;\n        if(t.coefficient>rem)throw\
    \ std::logic_error(\"sparse convolution retained total\");\n        rem-=t.coefficient;\n\
    \        out.push_back(t);\n        for(unsigned j=0;j<tables.size();++j){\n \
    \           auto& f=tables[j];\n            enqueue_residual(f,j,f.remove(t),queue);\n\
    \        }\n        return false;\n    };\n    const auto recover=[&](unsigned\
    \ slot,S h){\n        const auto& f=tables[slot];\n        if(f.unit){\n     \
    \       const S i=f.row(h);\n            if(i!=RetainedFold::absent&&f.mass[i]==2*(Even?f.atom_step(h):1)){\n\
    \                const auto g=f.guess_unit<Even>(h,i);\n                if(!g.term.coefficient)return\
    \ false;\n                if(limit-out.size()<S(1)+(g.other.coefficient!=0))return\
    \ true;\n                return accept(g.term)||(g.other.coefficient&&accept(g.other));\n\
    \            }\n        }\n        const auto t=f.guess<Even>(h).term;\n     \
    \   return t.coefficient&&accept(t);\n    };\n    const auto slot=static_cast<unsigned>(tables.size()-1);\n\
    \    if(initial){\n        const auto& f=tables.back();\n        for(const auto\
    \ t:*initial){\n            // This row was a singleton before subtracting the\
    \ additional\n            // known terms. Its only term is either unchanged or\
    \ now absent.\n            if(f.mass[f.row(t.exponent%f.m)]&&accept(t))return\
    \ true;\n        }\n    }else{\n        for(S i=0;i<tables.back().m&&rem;++i)if(recover(slot,i))return\
    \ true;\n    }\n    while(!queue.empty()&&rem){\n        const auto [j,h]=queue.back();queue.pop_back();\n\
    \        auto& f=tables[j];\n        f.queued[f.row(h)]=0;\n        if(recover(j,h))return\
    \ true;\n    }\n    return false;\n}\n\n// Try to recover the final exponents\
    \ directly, not one binary digit at a time.\n// A row is emitted only after the\
    \ existing exact first/second-moment test;\n// subtracting a recovered positive\
    \ term is valid in every retained table.\n// Accept only zero residual mass. Widths\
    \ are fixed, pairwise coprime and O(T)\n// by |A|+|B|-1 <= T. An adversary can\
    \ defeat all three, so discard partial\n// answers and retain the full proved\
    \ support-lifting algorithm.\ninline Status lift_moment_probe(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                                U sa,U sb,S limit,Result&\
    \ result){\n    const W lower=W(a.size())+b.size()-1;\n    if(lower<4096 || lower>(1u<<17)\
    \ || W(a.size())*b.size()<=16*lower)\n        return Status::work_limit;\n   \
    \ const S n=std::bit_ceil(8*static_cast<S>(lower));\n    const U high=a.back().exponent+b.back().exponent;\n\
    \    if(high<n)return Status::work_limit;\n    const bool square=a==b;\n    std::deque<RetainedFold>\
    \ tables;\n    std::vector<Term> found;\n    U rem=sa*sb;\n    for(S m:{n/2-1,3*(n/8)-1,7*(n/16)-1}){\n\
    \        ++result.support_moment_sketches;\n        tables.push_back(build_retained_fold(a,b,sa,sb,m,n,high,rem,found,square,nullptr,false,true));\n\
    \        if(tables.back().occupied>limit-found.size() || peel_retained(tables,rem,limit,found))\n\
    \            return Status::output_limit;\n        if(!rem){\n            std::sort(found.begin(),found.end(),by_exponent);\n\
    \            result.terms=std::move(found);return Status::exact;\n        }\n\
    \        // A completely packed first table with almost no decoded mass is\n \
    \       // poor evidence for spending on two more fixed widths.\n        if(tables.size()==1\
    \ && 100*tables.front().occupied>99*m && found.size()<m/32)break;\n        tables.back().compact();\n\
    \    }\n    return Status::work_limit;\n}\n\ninline void sort_fold_tail(std::vector<Term>&\
    \ xs,S before){\n    if(xs.size()==before)return;\n    const auto it=xs.begin()+static_cast<std::ptrdiff_t>(before);\n\
    \    std::sort(it,xs.end(),by_exponent);\n    if(before)std::inplace_merge(xs.begin(),it,xs.end(),by_exponent);\n\
    }\n\ninline bool use_unit_pair_recovery(S na,S nb,U sa,U sb,S output_limit,bool\
    \ square=false) {\n    // A very redundant raw product rarely offers useful two-atom\
    \ bins.\n    // In a square, almost all distinct off-diagonal output weights start\n\
    \    // at two, rather than one. This is just a route selection heuristic.\n \
    \   return !square&&sa==na&&sb==nb&&W(na)*nb<=W(4)*output_limit;\n}\n\ninline\
    \ Status folded(const std::vector<Term>& a,const std::vector<Term>& b,U sa,U sb,\n\
    \                     const Options& cfg,Result& result,bool complete=false) {\n\
    \    const S cap=std::bit_floor(std::min(cfg.max_transform,convolution64_detail::max_length));\n\
    \    if (cap < 64) return Status::work_limit;\n    const S lower=a.size()+b.size()-1;\n\
    \    S len=std::max(S(64),std::bit_ceil(std::min(lower,cap/4)*4));\n    U seed=cfg.seed,\
    \ rem=sa*sb, shadow_rem=0;\n    const U high=a.back().exponent+b.back().exponent;\n\
    \    auto& xs=result.terms;\n    xs.reserve(std::min(cfg.max_output,lower));\n\
    \    const bool square=a==b;\n    const bool eligible=use_unit_pair_recovery(a.size(),b.size(),sa,sb,cfg.max_output);\n\
    \    const bool even_square=square&&eligible;\n    unsigned stalled=0;\n    std::deque<RetainedFold>\
    \ tables;\n    std::vector<Term> shadow, direct;\n    bool have_shadow=false;\n\
    \    S cells=0;\n    for (unsigned r = 0; r < cfg.max_folds; ++r) {\n        const\
    \ S m=prime_bucket(len,seed);\n        if (!m) break;\n        ++result.folds;\n\
    \        result.largest_transform=std::max(result.largest_transform,len);\n  \
    \      S legacy_added,legacy_buckets;\n        if(m>=128&&m<=(S(1)<<18)&&cfg.max_folds>1){\n\
    \            if(!have_shadow){\n                std::sort(xs.begin(),xs.end(),by_exponent);\n\
    \                shadow=xs;shadow_rem=rem;have_shadow=true;\n            }\n \
    \           constexpr S cell_limit=640*1024;\n            while(!tables.empty()&&(tables.size()>=3||cells+m>cell_limit)){\n\
    \                cells-=tables.front().m;tables.pop_front();\n            }\n\
    \            // Keep width and RNG progress identical to the original\n      \
    \      // fresh-isolation algorithm, including tight work budgets.\n         \
    \   // One transform sketch first classifies its virtual residual,\n         \
    \   // then becomes our true residual by subtracting extra terms.\n          \
    \  if(even_square)\n                tables.push_back(build_retained_fold<true>(a,b,sa,sb,m,len,high,shadow_rem,shadow,\n\
    \                                                           square,&direct,true,complete));\n\
    \            else\n                tables.push_back(build_retained_fold(a,b,sa,sb,m,len,high,shadow_rem,shadow,\n\
    \                                                     square,&direct,eligible,complete));\n\
    \            cells+=m;\n            auto& f=tables.back();\n            if(f.occupied>cfg.max_output-shadow.size())return\
    \ Status::output_limit;\n            legacy_added=direct.size();legacy_buckets=f.occupied-legacy_added;\n\
    \            PeelQueue todo;\n            const auto slot=static_cast<unsigned>(tables.size()-1);\n\
    \            S j=0;\n            for(const auto t:xs){\n                if(j<shadow.size()&&shadow[j].exponent==t.exponent){\n\
    \                    if(shadow[j].coefficient!=t.coefficient)\n              \
    \          throw std::logic_error(\"sparse convolution shadow mass mismatch\"\
    );\n                    ++j;\n                }else enqueue_residual(f,slot,f.remove(t),todo);\n\
    \            }\n            if(j!=shadow.size())throw std::logic_error(\"sparse\
    \ convolution shadow membership\");\n            if(even_square){\n          \
    \      for(S h=0;h<m;++h)if(f.mass[h]==2*f.atom_step(h))enqueue_residual(f,slot,h,todo);\n\
    \            }else if(eligible){\n                for(S h=0;h<m;++h)if(f.mass[h]==2)enqueue_residual(f,slot,h,todo);\n\
    \            }\n            const S before=xs.size();\n            if(f.occupied>cfg.max_output-before)return\
    \ Status::output_limit;\n            const bool exceeded=even_square?peel_retained<true>(tables,rem,cfg.max_output,xs,&direct,std::move(todo))\n\
    \                                           :peel_retained(tables,rem,cfg.max_output,xs,&direct,std::move(todo));\n\
    \            if(exceeded)return Status::output_limit;\n            sort_fold_tail(xs,before);\n\
    \            if(!rem)return Status::exact;\n            for(auto& t:tables){\n\
    \                if(t.occupied>cfg.max_output-xs.size())return Status::output_limit;\n\
    \                t.compact();\n            }\n            const S shadow_before=shadow.size();\n\
    \            for(const auto t:direct)shadow_rem-=t.coefficient;\n            shadow.insert(shadow.end(),direct.begin(),direct.end());\n\
    \            sort_fold_tail(shadow,shadow_before);\n            if(!shadow_rem)throw\
    \ std::logic_error(\"sparse convolution shadow incomplete\");\n        }else{\n\
    \            tables.clear();cells=0;\n            if(have_shadow){\n         \
    \       // Wide rounds use the original lower-memory workspace. Do\n         \
    \       // not advance their schedule using a different residual.\n          \
    \      xs.swap(shadow);std::vector<Term>().swap(shadow);\n                std::vector<Term>().swap(direct);\n\
    \                rem=shadow_rem;have_shadow=false;\n            }\n          \
    \  const auto x=fold_round(a,b,sa,sb,m,len,high,rem,cfg.max_output,xs,square);\n\
    \            if(x.limit||x.occupied-x.added>cfg.max_output-xs.size())return Status::output_limit;\n\
    \            if(!rem){std::sort(xs.begin(),xs.end(),by_exponent);return Status::exact;}\n\
    \            legacy_added=x.added;legacy_buckets=x.occupied-x.added;\n       \
    \ }\n        stalled=legacy_added?0:stalled+1;\n        if((legacy_buckets>m/2||stalled>=3)&&len<cap){\n\
    \            len*=2;stalled=0;\n        }else if(legacy_added>=legacy_buckets&&legacy_buckets<m/8&&len>64)len/=2;\n\
    \    }\n    return Status::work_limit;\n}\n\nstruct WeightExceptions {\n    U\
    \ minimum=1;\n    S count=0;\n};\n\ninline WeightExceptions weight_exceptions(const\
    \ std::vector<Term>& x,U mass) {\n    if(mass==x.size())return {};\n    U minimum=x.front().coefficient;\n\
    \    for(const auto t:x){\n        minimum=std::min(minimum,t.coefficient);\n\
    \        if(minimum==1)break;\n    }\n    return {minimum,static_cast<S>(std::count_if(x.begin(),x.end(),[&](Term\
    \ t){\n        return t.coefficient>minimum;\n    }))};\n}\n\ninline bool folded_weight_exceptions(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,\n                         \
    \            U sa,U sb,const Options& cfg,Result& result) {\n    if(cfg.method!=Method::automatic||cfg.max_folds<=1||!cfg.max_pair_products||\n\
    \       (sa==a.size()&&sb==b.size()))return false;\n    const W pairs=W(a.size())*b.size();\n\
    \    if(pairs>4*W(cfg.max_output))return false;\n    const auto x=weight_exceptions(a,sa),y=weight_exceptions(b,sb);\n\
    \    const W work=W(x.count)*b.size()+W(y.count)*a.size();\n    if(!work||work>std::min({W(cfg.max_pair_products),W(65536),8*(W(a.size())+b.size()),pairs/32}))\n\
    \        return false;\n    const auto make_unit=[](const std::vector<Term>& v){\n\
    \        std::vector<Term> u;\n        u.reserve(v.size());\n        for(const\
    \ Term t:v)u.push_back({t.exponent,1});\n        return u;\n    };\n    {\n  \
    \      const auto u=make_unit(a),v=make_unit(b);\n        result.status=folded(u,v,static_cast<U>(u.size()),static_cast<U>(v.size()),cfg,result,true);\n\
    \    }\n    if(result.status!=Status::exact)return true;\n\n    // All weights\
    \ are positive: the unit product and the original have the\n    // exact same\
    \ support. Add nonnegative disjoint algebraic corrections.\n    // Each addition\
    \ is bounded by the caller-validated total output mass.\n    for(auto& t:result.terms)t.coefficient*=x.minimum*y.minimum;\n\
    \    const auto add=[&](U e,U c){\n        const auto it=std::lower_bound(result.terms.begin(),result.terms.end(),Term{e,0},by_exponent);\n\
    \        if(it==result.terms.end()||it->exponent!=e)\n            throw std::logic_error(\"\
    sparse convolution weighted exception absent\");\n        it->coefficient+=c;\n\
    \    };\n    for(const Term t:a)if(t.coefficient>x.minimum)\n        for(const\
    \ Term q:b)add(t.exponent+q.exponent,(t.coefficient-x.minimum)*q.coefficient);\n\
    \    for(const Term t:b)if(t.coefficient>y.minimum){\n        const U surplus=(t.coefficient-y.minimum)*x.minimum;\n\
    \        for(const Term q:a)add(t.exponent+q.exponent,surplus);\n    }\n    return\
    \ true;\n}\n\n} // namespace sparse_nonnegative_detail\n\n// The sum of all products\
    \ of positive coefficients, and the largest possible\n// exponent, must each fit\
    \ in uint64_t. Errors carry no partial answer.\ninline SparseNonnegativeResult\
    \ sparse_nonnegative_convolution(\n        std::span<const SparseNonnegativeTerm>\
    \ a,std::span<const SparseNonnegativeTerm> b,\n        SparseNonnegativeOptions\
    \ cfg) {\n    using namespace sparse_nonnegative_detail;\n    const auto zero=[](Term\
    \ x){return x.coefficient==0;};\n    if (std::all_of(a.begin(),a.end(),zero) ||\
    \ std::all_of(b.begin(),b.end(),zero)) return {};\n    U sa=0,sb=0,ma=0,mb=0;\n\
    \    auto x=normalized(a,sa,ma), y=normalized(b,sb,mb);\n    if(W(sa)*sb>umax)\
    \ throw std::overflow_error(\"sparse convolution total output mass\");\n    if(W(x.back().exponent)+y.back().exponent>umax)\
    \ throw std::overflow_error(\"sparse convolution exponent\");\n    Result res;\n\
    \    if(W(x.size())+y.size()-1>cfg.max_output) { res.status=Status::output_limit;\
    \ return res; }\n    const U s0=x.front().exponent,s1=y.front().exponent;\n  \
    \  U stride=0;\n    for(auto& t:x){t.exponent-=s0;stride=std::gcd(stride,t.exponent);}\n\
    \    for(auto& t:y){t.exponent-=s1;stride=std::gcd(stride,t.exponent);}\n    if(!stride)\
    \ stride=1;\n    if(stride>1) {\n        for(auto& t:x)t.exponent/=stride;\n \
    \       for(auto& t:y)t.exponent/=stride;\n    }\n    const auto factor=[](std::vector<Term>&\
    \ xs,U& sum,U& peak) {\n        U h=0;\n        for (const auto t:xs) { h=std::gcd(h,t.coefficient);\
    \ if(h==1) break; }\n        if(h>1) {\n            for(auto& t:xs) t.coefficient/=h;\n\
    \            sum/=h; peak/=h;\n        }\n        return h;\n    };\n    const\
    \ U coefficient_step=factor(x,sa,ma)*factor(y,sb,mb);\n    const W pairs=W(x.size())*y.size();\n\
    \    if(std::min(x.size(),y.size())>1 && pairs>65536 &&\n       (cfg.method==Method::deterministic\
    \ || (cfg.method==Method::automatic && pairs>cfg.max_output))){\n        const\
    \ bool xy=separated_rows(x,y);\n        if(xy || separated_rows(y,x)){\n     \
    \       res.method=cfg.method==Method::deterministic?Method::deterministic:Method::direct;\n\
    \            if(pairs>cfg.max_output){res.status=Status::output_limit;return res;}\n\
    \            const auto& rows=xy?x:y;const auto& cols=xy?y:x;\n            res.terms.reserve(static_cast<S>(pairs));\n\
    \            for(auto u:rows)for(auto v:cols)\n                res.terms.push_back({(u.exponent+v.exponent)*stride+s0+s1,\n\
    \                                     u.coefficient*v.coefficient*coefficient_step});\n\
    \            return res;\n        }\n    }\n    Plan p;MixedPlan mixed;TiledPlan\
    \ tiles;LadderPlan ladder;CorePlan core;\n    const S dense_limit=std::min(cfg.max_dense_span,convolution64_detail::max_length);\n\
    \    if (cfg.method==Method::dense || (cfg.method==Method::automatic && (pairs>4096\
    \ || pairs>cfg.max_pair_products)))\n        p=dense_plan(x,y,dense_limit);\n\
    \    // Don't tax the established direct and one-/two-digit routes.\n    if (!p.a\
    \ && (cfg.method==Method::dense || (cfg.method==Method::automatic\n          \
    \                                    && pairs>cfg.max_pair_products && std::min(x.size(),y.size())>1)))\n\
    \        mixed=mixed_dense_plan(x,y,dense_limit);\n    if(!p.a && !mixed.a &&\
    \ cfg.method==Method::automatic && pairs>cfg.max_pair_products\n       && std::min(x.size(),y.size())>1)\n\
    \        tiles=tiled_plan(x,y,cfg,dense_limit);\n    if(!p.a&&!mixed.a&&!tiles.n&&cfg.method==Method::automatic&&pairs>cfg.max_pair_products)\
    \ {\n        ladder=ladder_plan(x,y,cfg,dense_limit);\n        if(!ladder.tiles.n)core=outlier_plan(x,y,cfg,dense_limit);\n\
    \    }\n    auto method=cfg.method;\n    if(method==Method::automatic) {\n   \
    \     if(std::min(x.size(),y.size())==1 || (pairs<=cfg.max_pair_products && (pairs<=4096\
    \ || !p.a || pairs<=2*W(p.size()))))\n            method=Method::direct;\n   \
    \     else if(p.a||mixed.a||tiles.n||ladder.tiles.n||core.a.kept) method=Method::dense;\n\
    \        else method=Method::folded;\n    }\n    res.method=method;\n    if(method==Method::deterministic)\
    \ {\n        // A representation is accepted only after *all* input coordinates\n\
    \        // pass the no-carry checks. Limit packed span to O(|A|+|B|) <= O(T);\n\
    \        // a fixed number of radix proposals, even if all are rejected.\n   \
    \     const W lower=W(x.size())+y.size()-1;\n        const S limit=static_cast<S>(std::min<W>(8*lower,convolution64_detail::max_length));\n\
    \        if(lower>=4096 && pairs>8*lower){\n            p=dense_plan(x,y,limit);\n\
    \            if(!p.a)mixed=mixed_dense_plan(x,y,limit);\n        }\n        const\
    \ W bound=std::min(W(sa)*mb,W(sb)*ma);\n        if(p.a)res.status=dense(x,y,p,bound,cfg.max_output,res.terms);\n\
    \        else if(mixed.a)res.status=dense(x,y,mixed,bound,cfg.max_output,res.terms);\n\
    \        else if((res.status=lift_moment_probe(x,y,sa,sb,cfg.max_output,res))==Status::work_limit)\
    \ {\n            LiftConvolve conv;\n            res.status=sparse_lift_detail::solve(x,y,cfg.max_output,res.terms,res.support_interpolations,\n\
    \                                                res.support_bucket_levels,conv)\n\
    \                       ? Status::exact : Status::output_limit;\n        }\n \
    \   } else if(method==Method::direct) {\n        // A single shift/scale always\
    \ takes linear time, no pair-work throttle.\n        if(std::min(x.size(),y.size())==1)\n\
    \            cfg.max_pair_products=std::max(cfg.max_pair_products,std::max(x.size(),y.size()));\n\
    \        if(!try_direct_triangle(x,y,cfg,res))\n            res.status=direct(x,y,cfg,res.terms);\n\
    \    } else if(method==Method::dense){\n        const W bound=std::min(W(ma)*sb,W(mb)*sa);\n\
    \        if(p.a)res.status=dense(x,y,p,bound,cfg.max_output,res.terms);\n    \
    \    else if(mixed.a)res.status=dense(x,y,mixed,bound,cfg.max_output,res.terms);\n\
    \        else if(tiles.n)res.status=tiled(x,y,tiles,cfg.max_output,res.terms);\n\
    \        else if(ladder.tiles.n)res.status=tiled(ladder.a,ladder.b,ladder.tiles,cfg.max_output,res.terms);\n\
    \        else if(core.a.kept)res.status=outlier_dense(x,y,core,cfg.max_output,res.terms);\n\
    \        else res.status=Status::work_limit;\n    } else if (cfg.method!=Method::automatic\
    \ ||\n               (!factored_origin_product(x,y,cfg,dense_limit,res)&&!try_direct_triangle(x,y,cfg,res)&&\n\
    \                !folded_weight_exceptions(x,y,sa,sb,cfg,res)))\n        res.status=folded(x,y,sa,sb,cfg,res);\n\
    \    if(res.status!=Status::exact) std::vector<Term>().swap(res.terms);\n    else\
    \ for(auto& t:res.terms) {\n        t.exponent=t.exponent*stride+s0+s1;\n    \
    \    t.coefficient*=coefficient_step;\n    }\n    return res;\n}\n// Two arguments\
    \ request the full product. Keep the original finite-budget\n// dispatcher as\
    \ a bounded probe (including its fast paths); if it cannot\n// finish, compute\
    \ the result with a deterministic output-sensitive bound.\n// Passing an explicit\
    \ Options object retains all legacy resource-limit semantics.\ninline SparseNonnegativeResult\
    \ sparse_nonnegative_convolution(\n        std::span<const SparseNonnegativeTerm>\
    \ a,std::span<const SparseNonnegativeTerm> b) {\n    auto quick=sparse_nonnegative_convolution(a,b,SparseNonnegativeOptions{});\n\
    \    if(quick.status==SparseNonnegativeStatus::exact) return quick;\n    SparseNonnegativeOptions\
    \ cfg;\n    cfg.method=SparseNonnegativeMethod::deterministic;\n    cfg.max_output=std::numeric_limits<std::size_t>::max();\n\
    \    return sparse_nonnegative_convolution(a,b,cfg);\n}\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/SparseNonnegativeConvolution.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/SparseNonnegativeConvolution.hpp.html\n\
    #include \"Convolution64.hpp\"\n#include \"detail/SparseSupportLifting.hpp\"\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <deque>\n#include <limits>\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n#if defined(__AVX2__)\n\
    #include <immintrin.h>\n#endif\n\nnamespace eez::fast {\n\nstruct SparseNonnegativeTerm\
    \ {\n    std::uint64_t exponent, coefficient;\n    bool operator==(const SparseNonnegativeTerm&)\
    \ const = default;\n};\n\nenum class SparseNonnegativeMethod { automatic, direct,\
    \ dense, folded, deterministic };\nenum class SparseNonnegativeStatus { exact,\
    \ output_limit, work_limit };\n\nstruct SparseNonnegativeOptions {\n    std::size_t\
    \ max_output = 1'000'000;\n    std::size_t max_pair_products = 1'000'000;\n  \
    \  std::size_t max_dense_span = std::size_t(1) << 21;\n    std::size_t max_transform\
    \ = std::size_t(1) << 21;\n    unsigned max_folds = 16;\n    std::uint64_t seed\
    \ = 0xe7a12d6b9514f983ULL;\n    SparseNonnegativeMethod method = SparseNonnegativeMethod::automatic;\n\
    };\n\nstruct SparseNonnegativeResult {\n    SparseNonnegativeStatus status = SparseNonnegativeStatus::exact;\n\
    \    SparseNonnegativeMethod method = SparseNonnegativeMethod::automatic;\n  \
    \  std::vector<SparseNonnegativeTerm> terms;\n    unsigned folds = 0;\n    std::size_t\
    \ largest_transform = 0;\n    unsigned support_interpolations = 0, support_bucket_levels\
    \ = 0, support_moment_sketches = 0;\n};\n\nnamespace sparse_nonnegative_detail\
    \ {\nusing U = std::uint64_t;\nusing W = __uint128_t;\nusing F = std::uint32_t;\n\
    using S = std::size_t;\nusing Term = SparseNonnegativeTerm;\nusing Method = SparseNonnegativeMethod;\n\
    using Status = SparseNonnegativeStatus;\nusing Options = SparseNonnegativeOptions;\n\
    using Result = SparseNonnegativeResult;\nconstexpr U umax = std::numeric_limits<U>::max();\n\
    constexpr W wmax = W(-1);\n\ninline bool by_exponent(const Term& a, const Term&\
    \ b) {\n    return a.exponent < b.exponent;\n}\n\ninline std::vector<Term> normalized(std::span<const\
    \ Term> xs, U& sum, U& peak) {\n    std::vector<Term> a;\n    a.reserve(xs.size());\n\
    \    sum = peak = 0;\n    for (const auto x : xs) if (x.coefficient) {\n     \
    \   if (x.coefficient > umax - sum) throw std::overflow_error(\"sparse convolution\
    \ input mass\");\n        sum += x.coefficient;\n        a.push_back(x);\n   \
    \ }\n    if (!std::is_sorted(a.begin(), a.end(), by_exponent))\n        std::sort(a.begin(),\
    \ a.end(), by_exponent);\n    S n = 0;\n    for (const auto x : a) {\n       \
    \ if (n && a[n - 1].exponent == x.exponent) a[n - 1].coefficient += x.coefficient;\n\
    \        else a[n++] = x;\n    }\n    a.resize(n);\n    for (const auto x : a)\
    \ peak = std::max(peak, x.coefficient);\n    return a;\n}\n\ninline Status direct(const\
    \ std::vector<Term>& a, const std::vector<Term>& b,\n                     const\
    \ Options& cfg, std::vector<Term>& ans) {\n    const W work = W(a.size()) * b.size();\n\
    \    if (work > cfg.max_pair_products) return Status::work_limit;\n    ans.reserve(static_cast<S>(work));\n\
    \    for (const auto x : a) for (const auto y : b)\n        ans.push_back({x.exponent\
    \ + y.exponent, x.coefficient * y.coefficient});\n    if (std::min(a.size(), b.size())\
    \ == 1) return Status::exact;\n    if (!std::is_sorted(ans.begin(), ans.end(),\
    \ by_exponent))\n        std::sort(ans.begin(), ans.end(), by_exponent);\n   \
    \ S n = 0;\n    for (const auto x : ans) {\n        if (n && ans[n - 1].exponent\
    \ == x.exponent) ans[n - 1].coefficient += x.coefficient;\n        else ans[n++]\
    \ = x;\n    }\n    ans.resize(n);\n    return n <= cfg.max_output ? Status::exact\
    \ : Status::output_limit;\n}\n\n// Intervals row_i + [min(col),max(col)] are disjoint\
    \ iff every adjacent\n// row gap exceeds the full column span. In that case all\
    \ |A|*|B| terms\n// are distinct and can be emitted in order without a sort or\
    \ heap.\ninline bool separated_rows(const std::vector<Term>& rows,const std::vector<Term>&\
    \ cols){\n    const U span=cols.back().exponent-cols.front().exponent;\n    for(S\
    \ i=1;i<rows.size();++i)\n        if(rows[i].exponent-rows[i-1].exponent<=span)return\
    \ false;\n    return true;\n}\n\nenum class DirectShape { ordered, square, shared_support\
    \ };\n\ninline W triangular_work(S n) { return W(n)*(W(n)+1)/2; }\n\ninline DirectShape\
    \ direct_shape(const std::vector<Term>& a,const std::vector<Term>& b) {\n    if(a.size()!=b.size())return\
    \ DirectShape::ordered;\n    auto shape=DirectShape::square;\n    for(S i=0;i<a.size();++i){\n\
    \        if(a[i].exponent!=b[i].exponent)return DirectShape::ordered;\n      \
    \  if(a[i].coefficient!=b[i].coefficient)shape=DirectShape::shared_support;\n\
    \    }\n    return shape;\n}\n\ninline Status direct_triangle(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                              const Options&\
    \ cfg,std::vector<Term>& ans,DirectShape shape) {\n    ans.reserve(static_cast<S>(triangular_work(a.size())));\n\
    \    if(shape==DirectShape::square){\n        // Both oriented off-diagonal products\
    \ coincide. Their combined\n        // coefficient is bounded by the already checked\
    \ total product mass.\n        for(S i=0;i<a.size();++i){\n            const auto\
    \ x=a[i];\n            ans.push_back({x.exponent+x.exponent,x.coefficient*x.coefficient});\n\
    \            for(S j=i+1;j<a.size();++j){\n                const auto y=a[j];\n\
    \                const U c=x.coefficient*y.coefficient;\n                ans.push_back({x.exponent+y.exponent,c+c});\n\
    \            }\n        }\n    }else if(shape==DirectShape::shared_support){\n\
    \        // a_i b_j + a_j b_i uses one multiplication after diagonals.\n     \
    \   // The intermediate product is at most (sum a)(sum b), and it\n        //\
    \ is at least diag[i]+diag[j] because all weights are positive.\n        std::vector<U>\
    \ diag(a.size());\n        for(S i=0;i<a.size();++i)diag[i]=a[i].coefficient*b[i].coefficient;\n\
    \        for(S i=0;i<a.size();++i){\n            const auto x=a[i];\n        \
    \    const U bi=b[i].coefficient;\n            ans.push_back({x.exponent+x.exponent,diag[i]});\n\
    \            for(S j=i+1;j<a.size();++j){\n                const auto y=a[j];\n\
    \                const U c=(x.coefficient+y.coefficient)*(bi+b[j].coefficient)-diag[i]-diag[j];\n\
    \                ans.push_back({x.exponent+y.exponent,c});\n            }\n  \
    \      }\n    }\n    if (!std::is_sorted(ans.begin(), ans.end(), by_exponent))\n\
    \        std::sort(ans.begin(), ans.end(), by_exponent);\n    S n = 0;\n    for\
    \ (const auto x : ans) {\n        if (n && ans[n - 1].exponent == x.exponent)\
    \ ans[n - 1].coefficient += x.coefficient;\n        else ans[n++] = x;\n    }\n\
    \    ans.resize(n);\n    return n <= cfg.max_output ? Status::exact : Status::output_limit;\n\
    }\n\ninline bool try_direct_triangle(const std::vector<Term>& a,const std::vector<Term>&\
    \ b,\n                                const Options& cfg,Result& result) {\n \
    \   if(a.size()!=b.size()||a.size()<2||triangular_work(a.size())>cfg.max_pair_products)return\
    \ false;\n    const auto shape=direct_shape(a,b);\n    if(shape==DirectShape::ordered)return\
    \ false;\n    result.method=Method::direct;\n    result.status=direct_triangle(a,b,cfg,result.terms,shape);\n\
    \    return true;\n}\n\nstruct Plan {\n    U radix = 0;\n    U packed_stride =\
    \ 1, low_step = 1;\n    S a = 0, b = 0;\n    [[nodiscard]] S size() const { return\
    \ a ? a + b - 1 : 0; }\n    [[nodiscard]] S pack(U x) const {\n        return\
    \ radix ? static_cast<S>((x / radix) * packed_stride + (x % radix) / low_step)\n\
    \                     : static_cast<S>(x);\n    }\n    [[nodiscard]] U unpack(S\
    \ x) const {\n        return radix ? static_cast<U>(x / packed_stride) * radix\
    \ + (x % packed_stride) * low_step\n                     : static_cast<U>(x);\n\
    \    }\n};\n\ninline Plan dense_plan(const std::vector<Term>& a, const std::vector<Term>&\
    \ b, S limit) {\n    Plan best;\n    const U ar = a.back().exponent, br = b.back().exponent;\n\
    \    if (W(ar) + br + 1 <= limit)\n        return {0, 1, 1, static_cast<S>(ar\
    \ + 1), static_cast<S>(br + 1)};\n    // A few long-gap distances/suffix starts\
    \ as candidate radices. Decoding\n    // is injective only when the combined low\
    \ digit stays below the radix.\n    if (!limit) return best;\n    std::array<U,16>\
    \ candidates{};\n    S count = 0;\n    for (const auto* xs : {&a, &b}) {\n   \
    \     std::array<std::pair<U,U>,4> gaps{};\n        for (S i = 1; i < xs->size();\
    \ ++i) {\n            const U x = (*xs)[i].exponent, gap = x - (*xs)[i - 1].exponent;\n\
    \            if (gap <= gaps.back().first) continue;\n            gaps.back()\
    \ = {gap, x};\n            for (S j = gaps.size() - 1; j && gaps[j] > gaps[j -\
    \ 1]; --j)\n                std::swap(gaps[j], gaps[j - 1]);\n        }\n    \
    \    for (const auto& [gap,x] : gaps) {\n            candidates[count++] = gap;\n\
    \            candidates[count++] = x;\n        }\n    }\n    std::sort(candidates.begin(),\
    \ candidates.end());\n    for (S c = 0; c < candidates.size(); ++c) {\n      \
    \  const U radix = candidates[c];\n        if (radix < 2 || (c && radix == candidates[c\
    \ - 1])) continue;\n        const W rows = W(ar / radix) + br / radix + 1;\n \
    \       if (rows > limit) continue;\n        U lo_a = 0, lo_b = 0, low_step =\
    \ 0;\n        const auto inspect = [&](const std::vector<Term>& xs, U& hi) {\n\
    \            for (const auto x : xs) {\n                const U lo = x.exponent\
    \ % radix;\n                hi = std::max(hi,lo);\n                if (low_step\
    \ != 1) low_step = std::gcd(low_step,lo);\n            }\n        };\n       \
    \ inspect(a,lo_a); inspect(b,lo_b);\n        if (!low_step) low_step=1;\n    \
    \    const W lo_sum = W(lo_a) + lo_b;\n        if (lo_sum >= radix) continue;\n\
    \        const W stride = lo_sum/low_step+1;\n        if (stride > limit / rows)\
    \ continue;\n        Plan p{radix, static_cast<U>(stride), low_step, 0, 0};\n\
    \        for (const auto x : a) p.a = std::max(p.a, p.pack(x.exponent) + 1);\n\
    \        for (const auto x : b) p.b = std::max(p.b, p.pack(x.exponent) + 1);\n\
    \        if (!best.a || p.size() < best.size()) best = p;\n    }\n    return best;\n\
    }\n\n\n// Every digit is validated on both input supports. The high digit is\n\
    // multiplied by the entire packed *output* span of the remaining digits.\n//\
    \ This preserves integer sums exactly, not just residues of these sums.\nstruct\
    \ MixedPlan {\n    struct Digit { U radix=0; S stride=0; };\n    static constexpr\
    \ unsigned max_splits=3;\n    std::array<Digit,max_splits> digits{};\n    unsigned\
    \ depth=0;\n    U low_step=1;\n    S a=0,b=0;\n    [[nodiscard]] S size()const{return\
    \ a?a+b-1:0;}\n    [[nodiscard]] S pack(U x)const{\n        S packed=0;\n    \
    \    for(unsigned i=0;i<depth;++i){\n            const auto [radix,stride]=digits[i];\n\
    \            packed+=static_cast<S>(x/radix)*stride;\n            x%=radix;\n\
    \        }\n        return packed+static_cast<S>(x/low_step);\n    }\n    [[nodiscard]]\
    \ U unpack(S x)const{\n        std::array<S,max_splits> quotient{};\n        for(unsigned\
    \ i=0;i<depth;++i){\n            quotient[i]=x/digits[i].stride;\n           \
    \ x%=digits[i].stride;\n        }\n        U exponent=static_cast<U>(x)*low_step;\n\
    \        for(unsigned i=depth;i-->0;)exponent+=static_cast<U>(quotient[i])*digits[i].radix;\n\
    \        // Only nonzero packed output indices are decoded; each is a sum\n  \
    \      // of two input exponents, whose maximum was checked on entry.\n      \
    \  return exponent;\n    }\n};\n\nstruct GapPattern {\n    U gap=0,first=0,last=0,positions=0,period=0;\n\
    };\n\ninline void mixed_gap_patterns(std::span<const U> x,std::span<GapPattern,4>\
    \ rows){\n    for(S i=1;i<x.size();++i){\n        const U y=x[i],d=y-x[i-1];\n\
    \        auto it=rows.begin();\n        while(it!=rows.end()&&it->gap>d)++it;\n\
    \        if(it==rows.end())continue;\n        if(it->gap==d){\n            if(it->period!=1)it->period=std::gcd(it->period,y-it->last);\n\
    \            if(it->positions!=1)it->positions=std::gcd(it->positions,y);\n  \
    \          it->last=y;\n        }else{\n            for(auto j=rows.end()-1;j!=it;--j)*j=*(j-1);\n\
    \            *it={d,y,y,y,0};\n        }\n    }\n}\n\ninline MixedPlan mixed_plan_search(std::span<const\
    \ U> a,std::span<const U> b,S limit,\n                                   unsigned\
    \ splits,S& budget){\n    const W units=W(a.size())+b.size();\n    if(units-1>limit||units>budget)return\
    \ {};\n    budget-=static_cast<S>(units);\n    const U ar=a.back(),br=b.back();\n\
    \    U step=0;\n    for(U x:a){step=std::gcd(step,x);if(step==1)break;}\n    if(step!=1)for(U\
    \ x:b){step=std::gcd(step,x);if(step==1)break;}\n    if(!step)step=1;\n    if(W(ar/step)+br/step+1<=limit){\n\
    \        MixedPlan p;\n        p.low_step=step;p.a=static_cast<S>(ar/step+1);p.b=static_cast<S>(br/step+1);\n\
    \        return p;\n    }\n    if(!splits)return {};\n\n    std::array<GapPattern,8>\
    \ patterns{};\n    mixed_gap_patterns(a,std::span<GapPattern,4>(patterns.data(),4));\n\
    \    mixed_gap_patterns(b,std::span<GapPattern,4>(patterns.data()+4,4));\n   \
    \ std::sort(patterns.begin(),patterns.end(),[](const auto& x,const auto& y){return\
    \ x.gap>y.gap;});\n    std::array<U,32> tries{};\n    S count=0;\n    for(const\
    \ auto& p:patterns) for(U q:{p.period,p.first,p.positions,p.gap}){\n        if(q<2||q>std::max(ar,br))continue;\n\
    \        if(std::find(tries.begin(),tries.begin()+static_cast<std::ptrdiff_t>(count),q)\n\
    \           ==tries.begin()+static_cast<std::ptrdiff_t>(count))tries[count++]=q;\n\
    \    }\n    std::vector<U> lo_a,lo_b;\n    for(S at=0;at<count;++at){\n      \
    \  const U radix=tries[at],ah=ar/radix,bh=br/radix;\n        const W rows=W(ah)+bh+1;\n\
    \        if(rows>limit||units>budget)continue;\n        budget-=static_cast<S>(units);\n\
    \        const S lowlimit=limit/static_cast<S>(rows);\n        if(lo_a.capacity()<a.size())lo_a.reserve(a.size());\n\
    \        if(lo_b.capacity()<b.size())lo_b.reserve(b.size());\n        lo_a.clear();lo_b.clear();\n\
    \        U max_a=0,max_b=0;\n        bool carry=false;\n        for(S i=0;i<a.size()||i<b.size();++i){\n\
    \            if(i<a.size()){\n                const U q=a[i]%radix;\n        \
    \        lo_a.push_back(q);max_a=std::max(max_a,q);\n            }\n         \
    \   if(i<b.size()){\n                const U q=b[i]%radix;\n                lo_b.push_back(q);max_b=std::max(max_b,q);\n\
    \            }\n            if(max_a>=radix-max_b){carry=true;break;}\n      \
    \  }\n        if(carry)continue;\n        const auto unique=[](std::vector<U>&\
    \ x){\n            std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        };\n        unique(lo_a);unique(lo_b);\n        auto p=mixed_plan_search(lo_a,lo_b,lowlimit,splits-1,budget);\n\
    \        if(!p.a)continue;\n        const S stride=p.size();\n        for(unsigned\
    \ i=p.depth;i>0;--i)p.digits[i]=p.digits[i-1];\n        p.digits[0]={radix,stride};++p.depth;\n\
    \        p.a+=static_cast<S>(ah)*stride;p.b+=static_cast<S>(bh)*stride;\n    \
    \    return p;\n    }\n    return {};\n}\n\ninline MixedPlan mixed_dense_plan(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,S limit){\n    if(W(a.size())+b.size()-1>limit)return\
    \ {};\n    const W units=W(a.size())+b.size();\n    S budget=static_cast<S>(std::min<W>(std::numeric_limits<S>::max(),32*units));\n\
    \    std::vector<U> x,y;\n    x.reserve(a.size());y.reserve(b.size());\n    for(const\
    \ auto t:a)x.push_back(t.exponent);\n    for(const auto t:b)y.push_back(t.exponent);\n\
    \    return mixed_plan_search(x,y,limit,MixedPlan::max_splits,budget);\n}\n\n\
    template<U P, U G>\nstd::vector<U> dense_one(std::span<const U> a, std::span<const\
    \ U> b) {\n    const S out = a.size() + b.size() - 1, n = std::bit_ceil(out);\n\
    \    const auto r = convolution64_detail::roots<P,G>(n);\n    std::vector<F> x(n),\
    \ y(n);\n    for (S i = 0; i < a.size(); ++i) x[i] = static_cast<F>(a[i]);\n \
    \   for (S i = 0; i < b.size(); ++i) y[i] = static_cast<F>(b[i]);\n    convolution64_detail::forward<P>(x,r);\n\
    \    convolution64_detail::forward<P>(y,r);\n    for (S i = 0; i < n; ++i) x[i]\
    \ = static_cast<F>(U(x[i]) * y[i] % P);\n    convolution64_detail::inverse<P>(x,r);\n\
    \    return std::vector<U>(x.begin(), x.begin() + static_cast<std::ptrdiff_t>(out));\n\
    }\n\n// Defined with the vector kernels below; reuse the same checked CRT for\
    \ a\n// single verified packed product requested by the ordinary dispatcher.\n\
    inline std::vector<U> lift_dense_numbers(const std::vector<U>&, const std::vector<U>&,W);\n\
    \ntemplate<class Packing>\ninline Status dense(const std::vector<Term>& a, const\
    \ std::vector<Term>& b,\n                    const Packing& p, W coefficient_bound,\
    \ S limit, std::vector<Term>& ans) {\n    std::vector<U> x(p.a), y(p.b);\n   \
    \ for (const auto u : a) x[p.pack(u.exponent)] = u.coefficient;\n    for (const\
    \ auto u : b) y[p.pack(u.exponent)] = u.coefficient;\n    constexpr U mod = 998244353;\n\
    \    // Bound on each coefficient, not on the total mass.\n    const auto conv\
    \ = x.size()+y.size()>=2048 ? lift_dense_numbers(x,y,coefficient_bound)\n    \
    \                : coefficient_bound < mod ? dense_one<mod,3>(x,y) : convolution_wrap_u64(x,y);\n\
    \    for (S i = 0; i < conv.size(); ++i) if (conv[i]) {\n        if (ans.size()\
    \ == limit) return Status::output_limit;\n        ans.push_back({p.unpack(i),\
    \ conv[i]});\n    }\n    return Status::exact;\n}\n\n// A dense local span does\
    \ not require the offsets of different clusters to\n// share any radix or cadence.\
    \ Translate, multiply, and merge each tile pair.\nstruct Tile {\n    S first,last,span;\n\
    \    U origin,mass,peak,factor;\n};\nstruct TiledPlan {\n    std::vector<Tile>\
    \ a,b;\n    S n=0,slots=0;\n    unsigned moduli=0;\n    U step=1;\n};\n\ninline\
    \ std::vector<Tile> make_tiles(const std::vector<Term>& a,S width,U step) {\n\
    \    std::vector<Tile> out;\n    for(S i=0;i<a.size();) {\n        const U origin=a[i].exponent;\n\
    \        S j=i+1;\n        U mass=a[i].coefficient,peak=mass,factor=mass;\n  \
    \      S span=1;\n        while(j<a.size()) {\n            const U delta=a[j].exponent-origin;\n\
    \            const U k=step==1 ? delta : delta/step;\n            if(k>=width\
    \ || (step!=1 && k*step!=delta))break;\n            span=static_cast<S>(k+1);\n\
    \            mass+=a[j].coefficient;\n            if(factor!=1)factor=std::gcd(factor,a[j].coefficient);\n\
    \            peak=std::max(peak,a[j++].coefficient);\n        }\n        out.push_back({i,j,span,origin,mass/factor,peak/factor,factor});\n\
    \        i=j;\n    }\n    return out;\n}\n\ninline TiledPlan tiled_plan_with_step(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,\n                         \
    \             const Options& opts,S dense_limit,U step) {\n    constexpr U p0=convolution64_detail::p0,p1=convolution64_detail::p1;\n\
    \    const W pairs=W(a.size())*b.size();\n    const S cap=std::min({S(2048),dense_limit,opts.max_transform});\n\
    \    const S slots_cap=static_cast<S>(std::min(W(1'250'000),W(opts.max_output)*3));\n\
    \    TiledPlan best;\n    const W lower=W(a.size())+b.size()-1;\n    if(cap<32\
    \ || pairs<=opts.max_pair_products || slots_cap<64 || lower>slots_cap) return\
    \ best;\n    // The maximal width minimizes the number of tiles (greedy interval\n\
    \    // coverage). Reject uniformly sparse data without building trial vectors.\n\
    \    const auto fewest=[&](const std::vector<Term>& x) {\n        S count=0;\n\
    \        for(S i=0;i<x.size();) {\n            ++count;\n            const U origin=x[i++].exponent;\n\
    \            while(i<x.size()) {\n                const U delta=x[i].exponent-origin;\n\
    \                const U k=step==1 ? delta : delta/step;\n                if(k>=cap\
    \ || (step!=1 && k*step!=delta))break;\n                ++i;\n            }\n\
    \        }\n        return count;\n    };\n    const W least_pairs=W(fewest(a))*fewest(b);\n\
    \    if(least_pairs>slots_cap || pairs/least_pairs<32) return best;\n    const\
    \ S nl=static_cast<S>(lower);\n    W best_cost=std::min(W(25'000'000),W(128)*nl*std::bit_width(nl))+1;\n\
    \    const auto stats=[](const std::vector<Tile>& ts) {\n        std::array<U,3>\
    \ r{};\n        for(const auto& t:ts) {\n            r[0]=std::max(r[0],U(t.span));r[1]=std::max(r[1],t.mass);r[2]=std::max(r[2],t.peak);\n\
    \        }\n        return r;\n    };\n    for(S width=16;width<=cap;width*=2)\
    \ {\n        auto x=make_tiles(a,width,step), y=make_tiles(b,width,step);\n  \
    \      const W m=W(x.size())*y.size();\n        if(m>slots_cap || pairs/m<32)\
    \ continue;\n        const auto t=stats(x),u=stats(y);\n        const S span=static_cast<S>(t[0]+u[0]-1),n=std::bit_ceil(span);\n\
    \        if(n<8 || n>cap || m>slots_cap/span) continue;\n        const W bound=std::min(W(t[1])*u[2],W(t[2])*u[1]);\n\
    \        const unsigned fields=bound<p0 ? 1 : bound<W(p0)*p1 ? 2 : 3;\n      \
    \  const W cost=(m+W(x.size())+y.size())*n*(std::bit_width(n)-1)*fields;\n   \
    \     if(cost>=best_cost) continue;\n        best_cost=cost; best={std::move(x),std::move(y),n,static_cast<S>(m*span),fields,step};\n\
    \    }\n    return best;\n}\n\ninline std::array<U,4> common_local_gaps(const\
    \ std::vector<Term>& x) {\n    struct Item { U gap=0; S votes=0; };\n    std::array<Item,4>\
    \ cand{};\n    for(S i=1;i<x.size();++i) {\n        const U d=x[i].exponent-x[i-1].exponent;\n\
    \        if(d<=1)continue;\n        auto j=std::find_if(cand.begin(),cand.end(),[&](Item\
    \ t){return t.votes&&t.gap==d;});\n        if(j!=cand.end()){++j->votes;continue;}\n\
    \        j=std::find_if(cand.begin(),cand.end(),[](Item t){return !t.votes;});\n\
    \        if(j!=cand.end())*j={d,1};\n        else for(auto& t:cand)--t.votes;\n\
    \    }\n    for(auto& t:cand) if(!t.votes)t.gap=0;\n    for(auto& t:cand)t.votes=0;\n\
    \    for(S i=1;i<x.size();++i){\n        const U d=x[i].exponent-x[i-1].exponent;\n\
    \        for(auto& t:cand)if(t.gap==d)++t.votes;\n    }\n    std::sort(cand.begin(),cand.end(),[](Item\
    \ x,Item y){return x.votes>y.votes;});\n    std::array<U,4> ans{};\n    for(S\
    \ i=0;i<cand.size();++i)if(cand[i].votes>=std::max(S(4),x.size()/16))ans[i]=cand[i].gap;\n\
    \    return ans;\n}\ninline TiledPlan tiled_plan(const std::vector<Term>& a,const\
    \ std::vector<Term>& b,\n                            const Options& opts,S dense_limit)\
    \ {\n    if(auto p=tiled_plan_with_step(a,b,opts,dense_limit,1);p.n)return p;\n\
    \    if(std::min(a.size(),b.size())<32 || std::min(dense_limit,opts.max_transform)<32\n\
    \       || W(a.size())+b.size()-1>W(opts.max_output)*3)return {};\n    const auto\
    \ xa=common_local_gaps(a),xb=common_local_gaps(b);\n    std::array<U,24> ds{};\n\
    \    S cnt=0;\n    const auto take=[&](U d){\n        if(d>1&&std::find(ds.begin(),ds.begin()+static_cast<std::ptrdiff_t>(cnt),d)\n\
    \           ==ds.begin()+static_cast<std::ptrdiff_t>(cnt))ds[cnt++]=d;\n    };\n\
    \    for(U u:xa)take(u);\n    for(U v:xb)take(v);\n    for(U u:xa)if(u)for(U v:xb)if(v)take(std::gcd(u,v));\n\
    \    const auto fits=[](const std::vector<Term>& x,U d) {\n        S count=0;\n\
    \        for(S i=1;i<x.size();++i)count+=(x[i].exponent-x[i-1].exponent)%d==0;\n\
    \        return count>=x.size()/2;\n    };\n    unsigned tried=0;\n    for(S i=0;i<cnt&&tried<4;++i)\
    \ {\n        const U d=ds[i];\n        if(!fits(a,d)||!fits(b,d))continue;\n \
    \       ++tried;\n        if(auto p=tiled_plan_with_step(a,b,opts,dense_limit,d);p.n)return\
    \ p;\n    }\n    return {};\n}\n\ntemplate<U P,U G> struct TileField {\n    std::vector<F>\
    \ roots;\n    std::vector<std::vector<F>> sa,sb;\n    void build(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,const TiledPlan& p) {\n        roots=convolution64_detail::roots<P,G>(p.n);\n\
    \        const auto take=[&](const std::vector<Term>& x,const std::vector<Tile>&\
    \ ts) {\n            std::vector<std::vector<F>> out;\n            out.reserve(ts.size());\n\
    \            for(const auto& t:ts) {\n                auto& v=out.emplace_back(p.n);\n\
    \                for(S i=t.first;i<t.last;++i) {\n                    const U\
    \ delta=x[i].exponent-t.origin;\n                    const U c=t.factor==1 ? x[i].coefficient\
    \ : x[i].coefficient/t.factor;\n                    v[p.step==1 ? delta : delta/p.step]=static_cast<F>(c%P);\n\
    \                }\n                convolution64_detail::forward<P>(v,roots);\n\
    \            }\n            return out;\n        };\n        sa=take(a,p.a);\n\
    \        sb=take(b,p.b);\n    }\n    void product(S i,S j,std::vector<F>& out)const\
    \ {\n        const auto& x=sa[i];const auto& y=sb[j];\n        for(S k=0;k<out.size();++k)out[k]=static_cast<F>(U(x[k])*y[k]%P);\n\
    \        convolution64_detail::inverse<P>(out,roots);\n    }\n};\n\nstruct TileProfiles\
    \ {\n    std::vector<Tile> reps;\n    std::vector<S> id;\n};\ninline TileProfiles\
    \ tile_profiles(const std::vector<Term>& a,const std::vector<Tile>& ts) {\n  \
    \  TileProfiles r;\n    r.id.resize(ts.size());\n    std::iota(r.id.begin(),r.id.end(),S(0));\n\
    \    const auto cmp=[&](const Tile& x,const Tile& y){\n        if(x.last-x.first!=y.last-y.first)return\
    \ x.last-x.first<y.last-y.first?-1:1;\n        if(x.span!=y.span)return x.span<y.span?-1:1;\n\
    \        for(S i=0;i<x.last-x.first;++i){\n            const U u=a[x.first+i].exponent-x.origin,v=a[y.first+i].exponent-y.origin;\n\
    \            if(u!=v)return u<v?-1:1;\n            const U c=x.factor==1?a[x.first+i].coefficient:a[x.first+i].coefficient/x.factor;\n\
    \            const U d=y.factor==1?a[y.first+i].coefficient:a[y.first+i].coefficient/y.factor;\n\
    \            if(c!=d)return c<d?-1:1;\n        }\n        return 0;\n    };\n\
    \    // Look for repetitions before doing any complete lexicographic sort.\n \
    \   bool promising=false;\n    if(ts.size()>=4&&ts.size()<=4096){\n        const\
    \ S step=std::max(S(1),ts.size()/16);\n        for(S i=0;i<ts.size()&&!promising;i+=step)\n\
    \            for(S j=0;j<i;j+=step)if(cmp(ts[i],ts[j])==0){promising=true;break;}\n\
    \    }\n    if(!promising){r.reps=ts;return r;}\n    std::vector<S> order=r.id;\n\
    \    std::sort(order.begin(),order.end(),[&](S x,S y){return cmp(ts[x],ts[y])<0;});\n\
    \    for(S i:order){\n        if(r.reps.empty()||cmp(r.reps.back(),ts[i]))r.reps.push_back(ts[i]);\n\
    \        r.id[i]=r.reps.size()-1;\n    }\n    return r;\n}\n\ninline Status tiled(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,\n                    const\
    \ TiledPlan& p,S limit,std::vector<Term>& ans) {\n    using namespace convolution64_detail;\n\
    \    constexpr U inv0=power<p1>(p0,p1-2),inv01=power<p2>(p01%p2,p2-2);\n    auto\
    \ pa=tile_profiles(a,p.a),pb=tile_profiles(b,p.b);\n    TiledPlan spectral{std::move(pa.reps),std::move(pb.reps),p.n,0,p.moduli,p.step};\n\
    \    TileField<p0,3> a0;TileField<p1,11> a1;TileField<p2,3> a2;\n    a0.build(a,b,spectral);\n\
    \    if(p.moduli>=2)a1.build(a,b,spectral);\n    if(p.moduli>=3)a2.build(a,b,spectral);\n\
    \    std::vector<F> r0(p.n),r1(p.n),r2(p.n);\n    const S signatures=spectral.a.size()*spectral.b.size();\n\
    \    const bool cache=signatures<=p.a.size()*p.b.size()/4 && signatures<=(S(1)<<18)/p.n;\n\
    \    std::vector<std::vector<U>> products(cache?signatures:0);\n    std::vector<U>\
    \ scratch(p.n);\n    struct Pair {U origin; S i,j;};\n    std::vector<Pair> ps;\n\
    \    ps.reserve(p.a.size()*p.b.size());\n    for(S i=0;i<p.a.size();++i)for(S\
    \ j=0;j<p.b.size();++j)\n        ps.push_back({p.a[i].origin+p.b[j].origin,i,j});\n\
    \    std::sort(ps.begin(),ps.end(),[](const Pair& x,const Pair& y){return x.origin<y.origin;});\n\
    \    const auto span=[&](const Pair& x){return p.a[x.i].span+p.b[x.j].span-1;};\n\
    \    bool disjoint=true;\n    for(S i=1;i<ps.size();++i)\n        if(W(ps[i].origin-ps[i-1].origin)<=W(span(ps[i-1])-1)*p.step){disjoint=false;break;}\n\
    \    ans.reserve(disjoint ? std::min(p.slots,limit) : p.slots);\n    for(const\
    \ auto [origin,i,j]:ps) {\n        const S ai=pa.id[i],bj=pb.id[j],key=ai*spectral.b.size()+bj;\n\
    \        const S end=p.a[i].span+p.b[j].span-1;\n        const auto eval=[&](std::vector<U>&\
    \ out){\n            a0.product(ai,bj,r0);\n            if(p.moduli>=2)a1.product(ai,bj,r1);\n\
    \            if(p.moduli>=3)a2.product(ai,bj,r2);\n            for(S k=0;k<end;++k){\n\
    \                U val=r0[k];\n                if(p.moduli>=2)val+=p0*((r1[k]+p1-val%p1)*inv0%p1);\n\
    \                if(p.moduli>=3){\n                    const U d=(r2[k]+p2-val%p2)*inv01%p2;\n\
    \                    val=static_cast<U>(W(val)+W(p01)*d);\n                }\n\
    \                out[k]=val;\n            }\n        };\n        const U* out=nullptr;\n\
    \        if(cache){\n            auto& entry=products[key];\n            if(entry.empty()){entry.resize(end);eval(entry);}\n\
    \            out=entry.data();\n        }else{eval(scratch);out=scratch.data();}\n\
    \        const U scale=p.a[i].factor*p.b[j].factor;\n        for(S k=0;k<end;++k)\
    \ if(const U val=out[k]) {\n            if(disjoint && ans.size()==limit)return\
    \ Status::output_limit;\n            ans.push_back({origin+U(k)*p.step,val*scale});\n\
    \        }\n    }\n    if(disjoint)return Status::exact;\n    std::sort(ans.begin(),ans.end(),by_exponent);\n\
    \    S n=0;\n    for(const auto t:ans) {\n        if(n && ans[n-1].exponent==t.exponent)ans[n-1].coefficient+=t.coefficient;\n\
    \        else ans[n++]=t;\n    }\n    ans.resize(n);\n    return n<=limit ? Status::exact\
    \ : Status::output_limit;\n}\n\n// Interleaved arithmetic ladders can have different\
    \ residues and create\n// carries. Split by verified residues, not by adjacent\
    \ runs; each pair\n// is still a linear convolution translated by its original\
    \ two origins.\nstruct LadderPlan {\n    std::vector<Term> a,b;\n    TiledPlan\
    \ tiles;\n};\ninline std::array<U,7> ladder_periods(const std::vector<Term>& x)\
    \ {\n    std::array<U,7> out{};\n    if(x.size()<128)return out;\n    for(S lag=2;lag<=8;++lag){\n\
    \        const S stride=(x.size()-lag)/64;\n        U candidate=0;unsigned votes=0,same=0;\n\
    \        for(S i=0;i<64;++i){\n            const S j=i*stride;\n            const\
    \ U d=x[j+lag].exponent-x[j].exponent;\n            if(!votes){candidate=d;votes=1;}\n\
    \            else if(d==candidate)++votes;\n            else --votes;\n      \
    \  }\n        for(S i=0;i<64;++i){\n            const S j=i*stride;\n        \
    \    same+=x[j+lag].exponent-x[j].exponent==candidate;\n        }\n        if(same>32&&candidate>1)out[lag-2]=candidate;\n\
    \    }\n    return out;\n}\ninline LadderPlan ladder_plan(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,const Options& opts,S limit) {\n    constexpr S\
    \ groups_cap=8;\n    if(std::min(a.size(),b.size())<2048)return {};\n    const\
    \ S slots_cap=static_cast<S>(std::min(W(1'250'000),W(opts.max_output)*3));\n \
    \   const S length_cap=std::min(limit,opts.max_transform);\n    if(W(a.size())+b.size()-1>slots_cap\
    \ || length_cap<std::min(a.size(),b.size())/groups_cap)return {};\n    const auto\
    \ pa=ladder_periods(a),pb=ladder_periods(b);\n    std::array<U,14> steps{};\n\
    \    S nsteps=0;\n    const auto add=[&](U d){\n        if(!d)return;\n      \
    \  for(S i=0;i<nsteps;++i)if(steps[i]==d)return;\n        if(nsteps==steps.size())return;\n\
    \        S j=nsteps++;\n        while(j&&steps[j-1]>d){steps[j]=steps[j-1];--j;}\n\
    \        steps[j]=d;\n    };\n    for(U d:pa)add(d);\n    for(U d:pb)add(d);\n\
    \    // Prefer smaller verified periods: larger multiples need more groups.\n\
    \    for(S i=0;i<std::min(S(4),nsteps);++i){\n        const U d=steps[i];\n  \
    \      struct Lane {\n            U residue=0, origin=0, high=0, mass=0, peak=0,\
    \ factor=0;\n            S size=0;\n        };\n        struct Side { std::array<Lane,groups_cap>\
    \ lanes{}; S count=0,span=0; U mass=0,peak=0; };\n        const auto inspect=[&](const\
    \ std::vector<Term>& xs){\n            Side z;\n            for(auto t:xs){\n\
    \                const U r=t.exponent%d;\n                S j=0;while(j<z.count&&z.lanes[j].residue!=r)++j;\n\
    \                if(j==z.count){\n                    if(j==z.lanes.size())return\
    \ Side{};\n                    ++z.count;z.lanes[j].residue=r;z.lanes[j].origin=t.exponent;\n\
    \                }\n                auto& lane=z.lanes[j];\n                ++lane.size;\n\
    \                lane.high=t.exponent;\n                lane.mass+=t.coefficient;lane.peak=std::max(lane.peak,t.coefficient);\n\
    \                if(lane.factor!=1)lane.factor=std::gcd(lane.factor,t.coefficient);\n\
    \            }\n            for(S j=0;j<z.count;++j){\n                const auto&\
    \ lane=z.lanes[j];\n                const U width=(lane.high-lane.origin)/d;\n\
    \                if(width>=length_cap)return Side{};\n                z.span=std::max(z.span,static_cast<S>(width+1));\n\
    \                z.mass=std::max(z.mass,lane.mass/lane.factor);\n            \
    \    z.peak=std::max(z.peak,lane.peak/lane.factor);\n            }\n         \
    \   return z;\n        };\n        const auto x=inspect(a),y=inspect(b);\n   \
    \     const S ca=x.count,cb=y.count;\n        if(!ca||!cb||(ca==1&&cb==1))continue;\n\
    \        const S span=x.span+y.span-1,n=std::bit_ceil(span);\n        if(n>length_cap||ca*cb>slots_cap/span)continue;\n\
    \        const W input=W(a.size())+b.size();\n        const W bound=std::min(W(x.mass)*y.peak,W(y.mass)*x.peak);\n\
    \        using namespace convolution64_detail;\n        const unsigned fields=bound<p0?1:bound<W(p0)*p1?2:3;\n\
    \        const W work=(ca+cb+ca*cb)*W(n)*std::bit_width(n)*fields;\n        if(work>std::min(W(36'000'000),128*input*std::bit_width(static_cast<S>(input))))continue;\n\
    \        LadderPlan p;p.tiles.step=d;\n        const auto build=[&](const std::vector<Term>&\
    \ xs,const Side& z,\n                             std::vector<Term>& packed,std::vector<Tile>&\
    \ tiles){\n            std::array<S,groups_cap> position{};\n            packed.resize(xs.size());\n\
    \            S start=0;\n            for(S j=0;j<z.count;++j){\n             \
    \   const auto& u=z.lanes[j];\n                const auto width=static_cast<S>((u.high-u.origin)/d+1);\n\
    \                position[j]=start;\n                tiles.push_back({start,start+u.size,width,u.origin,u.mass/u.factor,u.peak/u.factor,u.factor});\n\
    \                start+=u.size;\n            }\n            for(auto t:xs){\n\
    \                const U r=t.exponent%d;\n                S j=0;while(z.lanes[j].residue!=r)++j;\n\
    \                packed[position[j]++]=t;\n            }\n        };\n       \
    \ build(a,x,p.a,p.tiles.a);build(b,y,p.b,p.tiles.b);\n        p.tiles.n=n;p.tiles.slots=ca*cb*span;p.tiles.moduli=fields;\n\
    \        return p;\n    }\n    return {};\n}\n\n// A bounded number of wide outliers\
    \ can spoil every whole-input packing.\n// Find one dense progression on each\
    \ side, then handle their complement by\n// positive direct products. A failed\
    \ probe does not change the fold schedule.\nconstexpr S core_outliers=8;\nstruct\
    \ CoreWindow { U lo=0, hi=0; S kept=0; };\nusing CoreWindows=std::array<CoreWindow,core_outliers+1>;\n\
    inline CoreWindows core_windows(const std::vector<Term>& a,U step) {\n    CoreWindows\
    \ result{};\n    U residue=0;\n    const auto mod=[step](U e){return step==1?0:e%step;};\n\
    \    if(step!=1){\n        S votes=0;\n        for(auto t:a){\n            const\
    \ U r=mod(t.exponent);\n            if(!votes){residue=r;votes=1;}\n         \
    \   else if(r==residue)++votes;\n            else --votes;\n        }\n    }\n\
    \    std::array<U,core_outliers+1> first{},last{};\n    S matching=0;\n    for(auto\
    \ t:a) if(mod(t.exponent)==residue){\n        if(matching<first.size())first[matching]=t.exponent;\n\
    \        ++matching;\n    }\n    const S missed=a.size()-matching;\n    if(missed>core_outliers\
    \ || matching<=core_outliers) return result;\n    S count=0;\n    for(auto it=a.rbegin();it!=a.rend()&&count<last.size();++it)\n\
    \        if(mod(it->exponent)==residue)last[count++]=it->exponent;\n    for(S\
    \ k=0;k<=core_outliers-missed;++k){\n        for(S l=0;l<=k;++l){\n          \
    \  auto& z=result[missed+k];\n            const U lo=first[l],hi=last[k-l];\n\
    \            if(!z.kept || hi-lo<z.hi-z.lo) z={lo,hi,matching-k};\n        }\n\
    \    }\n    return result;\n}\nstruct CorePlan { CoreWindow a,b; U step=1; S cross=0;\
    \ W cost=0; };\ninline CorePlan outlier_plan(const std::vector<Term>& a,const\
    \ std::vector<Term>& b,const Options& opts,S span_limit) {\n    if(std::min(a.size(),b.size())<2048||opts.max_pair_products<std::min(a.size(),b.size()))return\
    \ {};\n    const W input=W(a.size())+b.size(),pairs=W(a.size())*b.size();\n  \
    \  const W budget=std::min(W(opts.max_pair_products),input*4);\n    const S width_cap=std::min(span_limit,opts.max_transform);\n\
    \    // A core always contains at least this many distinct quotient positions.\n\
    \    if(!width_cap || W(a.size()-core_outliers)+b.size()-core_outliers-1>width_cap)return\
    \ {};\n    CorePlan best;\n    const auto probe=[&](U step){\n        const auto\
    \ x=core_windows(a,step),y=core_windows(b,step);\n        for(const auto u:x)if(u.kept)for(const\
    \ auto v:y)if(v.kept){\n            const W cross=pairs-W(u.kept)*v.kept;\n  \
    \          const W width=W((u.hi-u.lo)/step)+(v.hi-v.lo)/step+1;\n           \
    \ if(!cross || cross>budget || width>width_cap || width>input*8)continue;\n  \
    \          const S n=std::bit_ceil(static_cast<S>(width));\n            if(n>opts.max_transform)continue;\n\
    \            const W score=W(n)*std::bit_width(n)+cross*std::bit_width(static_cast<S>(cross));\n\
    \            if(!best.a.kept||score<best.cost)best={u,v,step,static_cast<S>(cross),score};\n\
    \        }\n    };\n    probe(1);\n    if(best.a.kept)return best;\n    const\
    \ auto x=common_local_gaps(a),y=common_local_gaps(b);\n    std::array<U,24> candidates{};\n\
    \    S count=0;\n    const auto take=[&](U d){\n        if(d<=1)return;\n    \
    \    for(S i=0;i<count;++i)if(candidates[i]==d)return;\n        candidates[count++]=d;\n\
    \    };\n    for(U d:x)take(d);\n    for(U d:y)take(d);\n    for(U d:x)if(d)for(U\
    \ e:y)if(e)take(std::gcd(d,e));\n    for(S i=0;i<count && i<4;++i)probe(candidates[i]);\n\
    \    return best;\n}\ninline Status outlier_dense(const std::vector<Term>& a,const\
    \ std::vector<Term>& b,\n                            const CorePlan& p,S limit,std::vector<Term>&\
    \ out) {\n    std::vector<Term> x,y,a_out,b_out;\n    x.reserve(p.a.kept);y.reserve(p.b.kept);\n\
    \    U sx=0,sy=0,mx=0,my=0,gx=0,gy=0;\n    const auto split=[&](const std::vector<Term>&\
    \ src,CoreWindow w,std::vector<Term>& in,\n                         std::vector<Term>&\
    \ rest,U& sum,U& peak,U& factor){\n        for(auto t:src){\n            if(t.exponent>=w.lo&&t.exponent<=w.hi&&(t.exponent-w.lo)%p.step==0){\n\
    \                in.push_back({(t.exponent-w.lo)/p.step,t.coefficient});\n   \
    \             sum+=t.coefficient;peak=std::max(peak,t.coefficient);\n        \
    \        if(factor!=1)factor=std::gcd(factor,t.coefficient);\n            }else\
    \ rest.push_back(t);\n        }\n        if(factor!=1){\n            for(auto&\
    \ t:in)t.coefficient/=factor;\n            sum/=factor;peak/=factor;\n       \
    \ }\n    };\n    split(a,p.a,x,a_out,sx,mx,gx);split(b,p.b,y,b_out,sy,my,gy);\n\
    \    const Plan dense_p{0,1,1,static_cast<S>(x.back().exponent+1),static_cast<S>(y.back().exponent+1)};\n\
    \    std::vector<Term> main;\n    if(dense(x,y,dense_p,std::min(W(mx)*sy,W(my)*sx),limit,main)==Status::output_limit)\n\
    \        return Status::output_limit;\n    const U ab=p.a.lo+p.b.lo;\n    for(auto&\
    \ t:main){t.exponent=ab+t.exponent*p.step;t.coefficient*=gx*gy;}\n    std::vector<Term>\
    \ extra;\n    extra.reserve(p.cross);\n    for(auto t:a_out)for(auto u:b)extra.push_back({t.exponent+u.exponent,t.coefficient*u.coefficient});\n\
    \    for(auto t:b_out)for(auto u:x)\n        extra.push_back({t.exponent+p.a.lo+u.exponent*p.step,t.coefficient*(u.coefficient*gx)});\n\
    \    std::sort(extra.begin(),extra.end(),by_exponent);\n    out.reserve(main.size()+std::min(extra.size(),limit-main.size()));\n\
    \    S j=0,k=0;\n    const auto emit=[&](Term t){\n        if(!out.empty()&&out.back().exponent==t.exponent){out.back().coefficient+=t.coefficient;return\
    \ true;}\n        if(out.size()==limit)return false;\n        out.push_back(t);\n\
    \        return true;\n    };\n    while(j<main.size()||k<extra.size()){\n   \
    \     const Term t=k==extra.size()||(j<main.size()&&main[j].exponent<extra[k].exponent)\n\
    \           ? main[j++] : extra[k++];\n        if(!emit(t))return Status::output_limit;\n\
    \    }\n    return Status::exact;\n}\n\n// Identical weighted short blocks can\
    \ be factored into a shared local\n// polynomial and a polynomial of their origins.\
    \ Combine repeated sums of\n// origins before expanding the shared local product.\n\
    struct FactoredTiles {\n    std::vector<Term> origins, shape;\n    U mass=0,peak=0;\n\
    };\ninline FactoredTiles factor_tiles(const std::vector<Term>& xs,S width) {\n\
    \    const auto tiles=make_tiles(xs,width,1);\n    if(tiles.size()<4 || tiles.size()>4096)return\
    \ {};\n    const auto& first=tiles.front();\n    if(first.last-first.first<8)return\
    \ {};\n    FactoredTiles result;\n    result.shape.reserve(first.last-first.first);\n\
    \    result.origins.reserve(tiles.size());\n    result.mass=first.mass;result.peak=first.peak;\n\
    \    for(S i=first.first;i<first.last;++i)\n        result.shape.push_back({xs[i].exponent-first.origin,xs[i].coefficient/first.factor});\n\
    \    for(const auto& t:tiles) {\n        if(t.last-t.first!=result.shape.size()||t.span!=first.span)return\
    \ {};\n        for(S i=0;i<result.shape.size();++i) {\n            const auto\
    \ x=xs[t.first+i];\n            if(x.exponent-t.origin!=result.shape[i].exponent\
    \ ||\n               x.coefficient/t.factor!=result.shape[i].coefficient)return\
    \ {};\n        }\n        result.origins.push_back({t.origin,t.factor});\n   \
    \ }\n    return result;\n}\ninline bool factored_origin_product(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                                    const Options&\
    \ opts,S dense_limit,Result& result) {\n    const S cap=std::min(dense_limit,opts.max_transform);\n\
    \    if(std::min(a.size(),b.size())<2048 || cap<64 || !opts.max_pair_products)return\
    \ false;\n    const S width=std::min(S(1024),std::bit_floor(cap)/2);\n    const\
    \ auto x=factor_tiles(a,width);\n    if(x.origins.empty())return false;\n    const\
    \ auto y=factor_tiles(b,width);\n    if(y.origins.empty())return false;\n    const\
    \ W origin_pairs=W(x.origins.size())*y.origins.size();\n    if(origin_pairs>std::min(opts.max_pair_products,S(500'000)))return\
    \ false;\n    if(origin_pairs>16384) {\n        const auto xp=ladder_periods(x.origins),yp=ladder_periods(y.origins);\n\
    \        bool repeat=false;\n        for(U d:xp)if(d&&std::find(yp.begin(),yp.end(),d)!=yp.end())repeat=true;\n\
    \        if(!repeat)return false;\n    }\n    std::vector<Term> high,low;\n  \
    \  const auto commit=[&](Status status) {\n        result.method=Method::dense;\n\
    \        result.status=status;\n        return true;\n    };\n    const auto hs=direct(x.origins,y.origins,opts,high);\n\
    \    if(hs==Status::output_limit)return commit(hs);\n    if(hs!=Status::exact)return\
    \ false;\n    const Plan p{0,1,1,static_cast<S>(x.shape.back().exponent+1),static_cast<S>(y.shape.back().exponent+1)};\n\
    \    if(dense(x.shape,y.shape,p,std::min(W(x.mass)*y.peak,W(y.mass)*x.peak),opts.max_output,low)==Status::output_limit)\n\
    \        return commit(Status::output_limit);\n    const W raw=W(high.size())*low.size();\n\
    \    const U wide=low.back().exponent;\n    bool separated=true;\n    for(S i=1;i<high.size();++i)\n\
    \        if(high[i].exponent-high[i-1].exponent<=wide){separated=false;break;}\n\
    \    if(separated&&raw>opts.max_output)return commit(Status::output_limit);\n\
    \    if(raw>std::min(W(1'250'000),W(opts.max_output)*3))return false;\n    std::vector<Term>\
    \ out;\n    out.reserve(static_cast<S>(raw));\n    for(auto h:high)for(auto l:low)out.push_back({h.exponent+l.exponent,h.coefficient*l.coefficient});\n\
    \    if(!separated){\n        std::sort(out.begin(),out.end(),by_exponent);\n\
    \        S k=0;\n        for(auto t:out) {\n            if(k&&out[k-1].exponent==t.exponent)out[k-1].coefficient+=t.coefficient;\n\
    \            else out[k++]=t;\n        }\n        out.resize(k);\n        if(k>opts.max_output)return\
    \ commit(Status::output_limit);\n    }\n    result.terms=std::move(out);\n   \
    \ return commit(Status::exact);\n}\n\ninline U next_seed(U& state) {\n    U x\
    \ = (state += 0x9e3779b97f4a7c15ULL);\n    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;\n    return x ^ (x >> 31);\n\
    }\n\ninline bool small_prime(S x) {\n    if (x < 2 || !(x & 1)) return x == 2;\n\
    \    for (S p = 3; p*p <= x; p += 2) if (x % p == 0) return false;\n    return\
    \ true;\n}\ninline S prime_bucket(S len, U& seed) {\n    const S lower = len /\
    \ 3, upper = len / 2;\n    for (int i = 0; i < 64; ++i) {\n        const S m =\
    \ (lower + next_seed(seed) % (upper - lower)) | 1;\n        if (m <= upper &&\
    \ small_prime(m)) return m;\n    }\n    for (S m = upper; m > lower; --m) if (small_prime(m))\
    \ return m;\n    return 0;\n}\n\n\n#if defined(__AVX2__)\n// Twiddles use Shoup's\
    \ fixed-multiplier reduction with ordinary residues.\n// Only the arbitrary spectral\
    \ products use Montgomery multiplication. Inverse\n// scaling multiplies by R/n\
    \ once, compensating their R^-1.\ntemplate<U P> struct FoldAvx2 {\n    static_assert(P\
    \ < (U(1)<<31));\n    static constexpr U rmod = (U(1)<<32)%P;\n    static constexpr\
    \ F inv = [] {\n        F x=1;\n        for(int i=0;i<5;++i) x*=F(2)-F(P)*x;\n\
    \        return F(0)-x;\n    }();\n    using V=__m256i;\n    static V pvec() {\
    \ return _mm256_set1_epi32(static_cast<int>(P)); }\n    static V load(const F*\
    \ p) { return _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(p)); }\n \
    \   static void put(F* p,V a) { _mm256_storeu_si256(reinterpret_cast<__m256i_u*>(p),a);\
    \ }\n    static V red(V a) { return _mm256_min_epu32(a,_mm256_sub_epi32(a,pvec()));\
    \ }\n    static V add(V a,V b) { return red(_mm256_add_epi32(a,b)); }\n    static\
    \ V sub(V a,V b) {\n        const V d=_mm256_sub_epi32(a,b);\n        return _mm256_min_epu32(d,_mm256_add_epi32(d,pvec()));\n\
    \    }\n    static V low_reduce(V z) {\n        const V mu=_mm256_set1_epi32(std::bit_cast<std::int32_t>(inv));\n\
    \        const V n=_mm256_mullo_epi32(z,mu);\n        return _mm256_srli_epi64(_mm256_add_epi64(z,_mm256_mul_epu32(n,pvec())),32);\n\
    \    }\n    static V mul(V a,V b) {\n        const V x=low_reduce(_mm256_mul_epu32(a,b));\n\
    \        const V y=low_reduce(_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32)));\n\
    \        return red(_mm256_or_si256(x,_mm256_slli_epi64(y,32)));\n    }\n    static\
    \ constexpr F quote(F w) { return static_cast<F>((U(w)<<32)/P); }\n    static\
    \ V mul_const(V a,V w,V ws) {\n        const V xe=_mm256_srli_epi64(_mm256_mul_epu32(a,ws),32);\n\
    \        const V xo=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(ws,32));\n\
    \        const V q=_mm256_blend_epi32(xe,xo,0xaa);\n        return red(_mm256_sub_epi32(_mm256_mullo_epi32(a,w),_mm256_mullo_epi32(q,pvec())));\n\
    \    }\n    static int si(F a) { return std::bit_cast<std::int32_t>(a); }\n  \
    \  static V tiny_roots2(const std::vector<F>& tw,F one) {\n        const int k=si(one),\
    \ w=si(tw[3]);\n        return _mm256_setr_epi32(k,k,k,w,k,k,k,w);\n    }\n  \
    \  static V tiny_roots4(const std::vector<F>& tw,F one) {\n        const int k=si(one);\n\
    \        return _mm256_setr_epi32(k,k,k,k,k,si(tw[5]),si(tw[6]),si(tw[7]));\n\
    \    }\n    static V stage1(V v) {\n        const V w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(2,3,0,1));\n\
    \        return _mm256_blend_epi32(add(v,w),sub(w,v),0xaa);\n    }\n    static\
    \ void forward(std::vector<F>& a,const std::vector<F>& tw,const std::vector<F>&\
    \ tq) {\n        const S n=a.size();\n        for(S k=n/2;k>=8;k/=2) for(S i=0;i<n;i+=2*k)\
    \ for(S j=0;j<k;j+=8) {\n            const V u=load(a.data()+i+j),v=load(a.data()+i+j+k);\n\
    \            put(a.data()+i+j,add(u,v));\n            put(a.data()+i+j+k,mul_const(sub(u,v),load(tw.data()+k+j),load(tq.data()+k+j)));\n\
    \        }\n        const V w4=tiny_roots4(tw,1),q4=tiny_roots4(tq,quote(1));\n\
    \        const V w2=tiny_roots2(tw,1),q2=tiny_roots2(tq,quote(1));\n        for(S\
    \ i=0;i<n;i+=8) {\n            V v=load(a.data()+i),w=_mm256_permute2x128_si256(v,v,1);\n\
    \            v=_mm256_blend_epi32(add(v,w),mul_const(sub(w,v),w4,q4),0xf0);\n\
    \            w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(1,0,3,2));\n            v=_mm256_blend_epi32(add(v,w),mul_const(sub(w,v),w2,q2),0xcc);\n\
    \            put(a.data()+i,stage1(v));\n        }\n    }\n    static void inverse_scaled(std::vector<F>&\
    \ a,const std::vector<F>& tw,const std::vector<F>& tq) {\n        const S n=a.size();\n\
    \        const V w4=tiny_roots4(tw,1),q4=tiny_roots4(tq,quote(1));\n        const\
    \ V w2=tiny_roots2(tw,1),q2=tiny_roots2(tq,quote(1));\n        for(S i=0;i<n;i+=8)\
    \ {\n            V v=mul_const(stage1(load(a.data()+i)),w2,q2);\n            V\
    \ w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(1,0,3,2));\n            v=mul_const(_mm256_blend_epi32(add(v,w),sub(w,v),0xcc),w4,q4);\n\
    \            w=_mm256_permute2x128_si256(v,v,1);\n            put(a.data()+i,_mm256_blend_epi32(add(v,w),sub(w,v),0xf0));\n\
    \        }\n        for(S k=8;k<n/2;k*=2) for(S i=0;i<n;i+=2*k) for(S j=0;j<k;j+=8)\
    \ {\n            const V u=load(a.data()+i+j),v=mul_const(load(a.data()+i+j+k),load(tw.data()+k+j),load(tq.data()+k+j));\n\
    \            put(a.data()+i+j,add(u,v));\n            put(a.data()+i+j+k,sub(u,v));\n\
    \        }\n        const F k=static_cast<F>(U(convolution64_detail::power<P>(n,P-2))*rmod%P);\n\
    \        const V scale=_mm256_set1_epi32(si(k)), scaling_q=_mm256_set1_epi32(si(quote(k)));\n\
    \        for(S j=0;j<n/2;j+=8) {\n            const V u=load(a.data()+j),v=mul_const(load(a.data()+j+n/2),load(tw.data()+n/2+j),load(tq.data()+n/2+j));\n\
    \            put(a.data()+j,mul_const(add(u,v),scale,scaling_q));\n          \
    \  put(a.data()+j+n/2,mul_const(sub(u,v),scale,scaling_q));\n        }\n    }\n\
    };\n#endif\n\n// Numeric product for certified support lifting. Each bin is a\
    \ sum of\n// nonnegative weights, hence its coefficient is bounded by both peak(A)*sum(B)\n\
    // and peak(B)*sum(A), also for cyclic convolution. Select the *least* number\n\
    // of primes whose product strictly exceeds that bound. This is exact CRT, not\n\
    // a probabilistic equality check. All arrays below are local to one solve.\n\
    template<U P,U G> struct LiftField {\n    std::vector<F> roots{0,1};\n#if defined(__AVX2__)\n\
    \    std::vector<F> inverse{0,1},quot{0,FoldAvx2<P>::quote(1)},iquot=quot;\n#endif\n\
    \    void ensure(S n) {\n        if(n<=roots.size())return;\n        const S old=roots.size();\n\
    \        roots.resize(n);\n#if defined(__AVX2__)\n        inverse.resize(n);quot.resize(n);iquot.resize(n);\n\
    #endif\n        for(S k=old;k<n;k*=2){\n            const U w=convolution64_detail::power<P>(G,(P-1)/(2*k));\n\
    \            roots[k]=1;\n            for(S j=1;j<k;++j) roots[k+j]=F(U(roots[k+j-1])*w%P);\n\
    #if defined(__AVX2__)\n            inverse[k]=1;\n            for(S j=1;j<k;++j)\
    \ inverse[k+j]=F(P-roots[2*k-j]);\n            for(S j=k;j<2*k;++j){\n       \
    \         quot[j]=FoldAvx2<P>::quote(roots[j]);\n                iquot[j]=FoldAvx2<P>::quote(inverse[j]);\n\
    \            }\n#endif\n        }\n    }\n    std::vector<F> product(std::span<const\
    \ U> a,std::span<const U> b,S n,S out) {\n        ensure(n);\n        std::vector<F>\
    \ x(n),y(n);\n        for(S i=0;i<a.size();++i)x[i]=F(a[i]%P);\n        for(S\
    \ i=0;i<b.size();++i)y[i]=F(b[i]%P);\n#if defined(__AVX2__)\n        if(n>=16){\n\
    \            using V=FoldAvx2<P>;\n            V::forward(x,roots,quot); V::forward(y,roots,quot);\n\
    \            for(S j=0;j<n;j+=8)V::put(x.data()+j,V::mul(V::load(x.data()+j),V::load(y.data()+j)));\n\
    \            V::inverse_scaled(x,inverse,iquot);\n        }else\n#endif\n    \
    \    {\n            convolution64_detail::forward<P>(x,roots);convolution64_detail::forward<P>(y,roots);\n\
    \            for(S i=0;i<n;++i)x[i]=F(U(x[i])*y[i]%P);\n            convolution64_detail::inverse<P>(x,roots);\n\
    \        }\n        x.resize(out);return x;\n    }\n};\nstruct LiftConvolve {\n\
    \    using C=std::vector<U>;\n    LiftField<convolution64_detail::p0,3> f0;\n\
    \    LiftField<convolution64_detail::p1,11> f1;\n    LiftField<convolution64_detail::p2,3>\
    \ f2;\n    C run(const C& a,const C& b,S n,S out){\n        const auto bounds=[](const\
    \ C& v){\n            U mass=0,peak=0;for(U x:v){mass+=x;peak=std::max(peak,x);}\n\
    \            return std::pair{mass,peak};\n        };\n        const auto [sa,ma]=bounds(a);const\
    \ auto [sb,mb]=bounds(b);\n        return known(a,b,n,out,std::min(W(sa)*mb,W(sb)*ma));\n\
    \    }\n    C known(const C& a,const C& b,S n,S out,W bound){\n        using namespace\
    \ convolution64_detail;\n        C res;\n        {\n            const auto u=f0.product(a,b,n,out);\n\
    \            res.assign(u.begin(),u.end());\n        }\n        if(bound<p0)return\
    \ res;\n        // Keep repeated small plans, not three sets of large twiddle\
    \ tables.\n        if(n>(S(1)<<19))f0={};\n        constexpr U inv0=power<p1>(p0,p1-2),inv01=power<p2>(p01%p2,p2-2);\n\
    \        {\n            const auto v=f1.product(a,b,n,out);\n            for(S\
    \ i=0;i<out;++i)res[i]+=p0*((v[i]+p1-res[i]%p1)*inv0%p1);\n        }\n       \
    \ if(bound<p01)return res;\n        if(n>(S(1)<<19))f1={};\n        const auto\
    \ w=f2.product(a,b,n,out);\n        for(S i=0;i<out;++i)res[i]+=p01*((w[i]+p2-res[i]%p2)*inv01%p2);\n\
    \        return res;\n    }\n    C operator()(const C& a,const C& b){\n      \
    \  const S out=a.size()+b.size()-1;\n        return run(a,b,std::bit_ceil(out),out);\n\
    \    }\n    C cyclic(const C& a,const C& b){return run(a,b,a.size(),a.size());}\n\
    };\n\ninline std::vector<U> lift_dense_numbers(const std::vector<U>& a,const std::vector<U>&\
    \ b,W bound){\n    LiftConvolve conv;\n    const S out=a.size()+b.size()-1;\n\
    \    return conv.known(a,b,std::bit_ceil(out),out,bound);\n}\n\nstruct FoldBuckets\
    \ {\n    // For nonpowers of two, ceil(2^64/m) gives the true quotient or\n  \
    \  // one too large. An unsigned underflow exposes the second case.\n    S m;\n\
    \    U multiplier;\n    explicit FoldBuckets(S m_) : m(m_), multiplier(std::has_single_bit(m)\
    \ ? 0 :\n        static_cast<U>(((W(1)<<64)+m-1)/m)) {}\n    [[nodiscard]] F operator()(U\
    \ x) const {\n        if (!multiplier) return static_cast<F>(x&(m-1));\n     \
    \   const U q=static_cast<U>(W(x)*multiplier>>64);\n        const U r=x-q*m;\n\
    \        return static_cast<F>(r<m ? r : r+m);\n    }\n};\nstruct FoldLayout {\n\
    \    std::vector<F> a,b,old;\n    S m,n;\n};\ninline std::vector<F> bucket_ids(const\
    \ std::vector<Term>& a,const FoldBuckets& h) {\n    std::vector<F> r;\n    r.reserve(a.size());\n\
    \    for (const auto t:a) r.push_back(h(t.exponent));\n    return r;\n}\n\nusing\
    \ Moments = std::array<std::vector<F>,3>;\ntemplate<U P,U G>\nMoments fold_field(const\
    \ std::vector<Term>& a, const std::vector<Term>& b,\n                   const\
    \ std::vector<Term>& recovered, const FoldLayout& layout, bool square, bool second_only)\
    \ {\n    const S m=layout.m,n=layout.n;\n    auto r = convolution64_detail::roots<P,G>(n);\n\
    #if defined(__AVX2__)\n    using Vec=FoldAvx2<P>;\n    std::vector<F> rq(n);\n\
    \    for(S i=0;i<n;++i) rq[i]=Vec::quote(r[i]);\n#endif\n    Moments out;\n  \
    \  std::array<std::vector<F>,6> w;\n    const auto plus = [](F& x,U y) { const\
    \ U z = x + y; x = static_cast<F>(z >= P ? z - P : z); };\n    const auto minus\
    \ = [](F& x,U y) { x = static_cast<F>(x >= y ? x-y : x + P-y); };\n    const auto\
    \ load = [&](const std::vector<Term>& xs,const std::vector<F>& ids,S i) {\n  \
    \      for (S d = 0; d < 3; ++d) w[i+d].resize(n);\n        for (S k=0;k<xs.size();++k)\
    \ {\n            const auto x=xs[k];\n            const S h=ids[k];\n        \
    \    const U z = x.exponent % P, c = x.coefficient % P, q = c*z % P;\n       \
    \     plus(w[i][h],c); plus(w[i+1][h],q); plus(w[i+2][h],q*z % P);\n        }\n\
    \        for (S d = 0; d < 3; ++d) {\n#if defined(__AVX2__)\n            Vec::forward(w[i+d],r,rq);\n\
    #else\n            convolution64_detail::forward<P>(w[i+d],r);\n#endif\n     \
    \   }\n    };\n    load(a,layout.a,0);\n    if (!square) load(b,layout.b,3);\n\
    #if defined(__AVX2__)\n    // All forward transforms are now complete. At each\
    \ stage the inverse\n    // twiddle at j>0 is -root[k-j]; complement the swapped\
    \ pair in place.\n    for(S k=2;k<n;k*=2) {\n        for(S j=1;j<k/2;++j) {\n\
    \            const F x=r[k+j],y=r[2*k-j];\n            r[k+j]=static_cast<F>(P-y);\n\
    \            r[2*k-j]=static_cast<F>(P-x);\n        }\n        r[k+k/2]=static_cast<F>(P-r[k+k/2]);\n\
    \    }\n    for(S i=0;i<n;++i) rq[i]=Vec::quote(r[i]);\n#endif\n    const S j=square\
    \ ? 0 : 3;\n    std::vector<F> v(n);\n    for (int d = second_only ? 2 : 0; d\
    \ < 3; ++d) {\n#if defined(__AVX2__)\n        for(S i=0;i<n;i+=8) {\n        \
    \    const auto x0=Vec::load(w[0].data()+i),y0=Vec::load(w[j].data()+i);\n   \
    \         if(d==0) Vec::put(v.data()+i,Vec::mul(x0,y0));\n            if(d==1)\
    \ {\n                const auto x1=Vec::load(w[1].data()+i),y1=Vec::load(w[j+1].data()+i);\n\
    \                Vec::put(v.data()+i,Vec::add(Vec::mul(x0,y1),Vec::mul(x1,y0)));\n\
    \            }\n            if(d==2) {\n                const auto x1=Vec::load(w[1].data()+i),y1=Vec::load(w[j+1].data()+i);\n\
    \                const auto x2=Vec::load(w[2].data()+i),y2=Vec::load(w[j+2].data()+i);\n\
    \                const auto t=Vec::mul(x1,y1);\n                Vec::put(v.data()+i,Vec::add(Vec::add(t,t),Vec::add(Vec::mul(x0,y2),Vec::mul(x2,y0))));\n\
    \            }\n        }\n        Vec::inverse_scaled(v,r,rq);\n#else\n     \
    \   if (d == 0) for (S i = 0; i < n; ++i) v[i] = static_cast<F>(U(w[0][i])*w[j][i]\
    \ % P);\n        if (d == 1) for (S i = 0; i < n; ++i) v[i] = static_cast<F>((U(w[0][i])*w[j+1][i]\
    \ + U(w[1][i])*w[j][i]) % P);\n        if (d == 2) for (S i = 0; i < n; ++i)\n\
    \            v[i] = static_cast<F>((U(w[0][i])*w[j+2][i] + 2*U(w[1][i])*w[j+1][i]\
    \ + U(w[2][i])*w[j][i]) % P);\n        convolution64_detail::inverse<P>(v,r);\n\
    #endif\n        auto& res = out[d];\n        res.resize(m);\n        for (S k\
    \ = 0; k < m; ++k) {\n            res[k] = v[k];\n            if (m<n && k+1<m)\
    \ plus(res[k],v[m+k]);\n        }\n    }\n    for (S k=0;k<recovered.size();++k)\
    \ {\n        const auto x=recovered[k];\n        const S h=layout.old[k];\n  \
    \      const U z = x.exponent % P, c = x.coefficient % P, q = c*z % P;\n     \
    \   if (!second_only) { minus(out[0][h],c); minus(out[1][h],q); }\n        minus(out[2][h],q*z\
    \ % P);\n    }\n    return out;\n}\n\nusing FoldRun = Moments(*)(const std::vector<Term>&,\
    \ const std::vector<Term>&,\n                            const std::vector<Term>&,\
    \ const FoldLayout&, bool, bool);\nstruct Field {\n    U p;\n    FoldRun run;\n\
    \    U reciprocal=static_cast<U>(((W(1)<<64)+p-1)/p);\n    U r64=static_cast<U>((W(1)<<64)%p);\n\
    \    [[nodiscard]] U reduce(U x)const{\n        const U q=static_cast<U>(W(x)*reciprocal>>64);\n\
    \        const U r=x-q*p;\n        return r<p?r:r+p;\n    }\n    [[nodiscard]]\
    \ U reduce_w(W x)const{\n        const U low=reduce(static_cast<U>(x)),high=static_cast<U>(x>>64);\n\
    \        return high ? reduce(reduce(high)*r64+low) : low;\n    }\n};\nconstexpr\
    \ std::array<Field,9> fields{{\n    {998244353, fold_field<998244353,3>}, {2013265921,\
    \ fold_field<2013265921,31>},\n    {2113929217, fold_field<2113929217,5>}, {1811939329,\
    \ fold_field<1811939329,13>},\n    {1711276033, fold_field<1711276033,29>}, {1224736769,\
    \ fold_field<1224736769,3>},\n    {754974721, fold_field<754974721,11>}, {469762049,\
    \ fold_field<469762049,3>},\n    {167772161, fold_field<167772161,3>}\n}};\n\n\
    inline U modpow(U x,U e,U p) {\n    U r = 1;\n    for (;e;e >>= 1) { if(e&1) r\
    \ = r*x%p; x=x*x%p; }\n    return r;\n}\ninline void lift_crt(W& x,W range,U residue,const\
    \ Field& f,U inv,bool saturated) {\n    const U old=f.reduce_w(x);\n    const\
    \ U digit=f.reduce((residue+f.p-old)*inv);\n    // x<range and digit<p, so only\
    \ the last, saturating field needs\n    // the wide overflow division.\n    if(saturated\
    \ && W(digit)>(wmax-x)/range)\n        throw std::logic_error(\"sparse convolution\
    \ moment overflow\");\n    x+=range*digit;\n}\n\ninline U maximum_folded(const\
    \ std::vector<Term>& a,const std::vector<F>& h,S m) {\n    std::vector<U> v(m);\n\
    \    U out = 0;\n    for (S k=0;k<a.size();++k) {\n        U& y=v[h[k]];\n   \
    \     y+=a[k].coefficient; out=std::max(out,y);\n    }\n    return out;\n}\nstruct\
    \ Round { S occupied=0, added=0; bool limit=false; };\ninline Round fold_round(const\
    \ std::vector<Term>& a, const std::vector<Term>& b, U sa,U sb,\n             \
    \           S m,S n,U high,U& rem,S limit,std::vector<Term>& xs,bool square) {\n\
    \    const U qmax=high/m;\n    const FoldBuckets bucket(m);\n    const FoldLayout\
    \ layout{bucket_ids(a,bucket),square?std::vector<F>{}:bucket_ids(b,bucket),\n\
    \                            bucket_ids(xs,bucket),m,n};\n    const U am=maximum_folded(a,layout.a,m),\
    \ bm=square ? am : maximum_folded(b,layout.b,m);\n    const U cap = static_cast<U>(std::min({W(rem),\
    \ W(am)*sb, W(bm)*sa}));\n    W qcap = W(cap)*qmax;\n    std::vector<W> mass(m),\
    \ qu(m);\n    std::vector<U> mean(m);\n    std::vector<unsigned char> possible(m,1);\n\
    \    std::vector<unsigned short> verified(m), needed(m);\n    W range = 1;\n \
    \   bool have_mass = cap == 0, have_qu = qcap == 0, centered=false;\n    for (S\
    \ fi=0; fi<fields.size(); ++fi) {\n        const auto f=fields[fi];\n        const\
    \ auto v=f.run(a,b,xs,layout,square,centered);\n        const U p=f.p;\n     \
    \   const auto bits=static_cast<unsigned short>(std::bit_width(p)-1);\n      \
    \  if (centered) {\n            for (S i=0;i<m;++i) if (possible[i] && mass[i]\
    \ && verified[i]<needed[i]) {\n                const U z=f.reduce(i+f.reduce(f.reduce(mean[i])*m)),c=f.reduce(static_cast<U>(mass[i]));\n\
    \                // Exact first moment is W*z. The centered second moment is\n\
    \                // M2-W*z^2, whether or not W is invertible in this field.\n\
    \                if(v[2][i]!=f.reduce(f.reduce(c*z)*z)) possible[i]=0;\n     \
    \           else verified[i]+=bits;\n            }\n        } else {\n       \
    \     const U im=modpow(m,p-2,p);\n            const U ir=have_mass && have_qu\
    \ ? 0 : modpow(f.reduce_w(range),p-2,p);\n            const bool saturated=range>wmax/p;\n\
    \            for (S i=0;i<m;++i) {\n                if (!have_mass) lift_crt(mass[i],range,v[0][i],f,ir,saturated);\n\
    \                if (!possible[i] || (have_mass && !mass[i])) continue;\n    \
    \            const U c=v[0][i], s=v[1][i], z=v[2][i];\n                if(f.reduce(c*z)!=f.reduce(s*s))\
    \ { possible[i]=0; continue; }\n                if (!have_qu) {\n            \
    \        const U q=f.reduce((s+p-f.reduce(c*i))*im);\n                    lift_crt(qu[i],range,q,f,ir,saturated);\n\
    \                }\n            }\n            if(saturated) have_mass=have_qu=true;\n\
    \            else {\n                range*=p;\n                if (range>cap)\
    \ have_mass=true;\n                if (have_mass && !have_qu) {\n            \
    \        qcap=0;\n                    for (S i=0;i<m;++i) if (possible[i]) qcap=std::max(qcap,mass[i]*qmax);\n\
    \                }\n                if (range>qcap) have_qu=true;\n          \
    \  }\n            if (have_mass && have_qu) {\n                centered=true;\n\
    \                for (S i=0;i<m;++i) if (mass[i] && possible[i]) {\n         \
    \           const W q=qu[i]/mass[i];\n                    if (qu[i]%mass[i] ||\
    \ q>qmax) { possible[i]=0; continue; }\n                    mean[i]=static_cast<U>(q);\n\
    \                    const U radius=std::max(mean[i],qmax-mean[i]);\n        \
    \            // Sum of weighted squared deviations in quotient indices\n     \
    \               // is strictly below 2^needed (and zero if the radius is 0).\n\
    \                    needed[i]=radius ? static_cast<unsigned short>(\n       \
    \                 std::bit_width(static_cast<U>(mass[i]))+2*std::bit_width(radius))\
    \ : 0;\n                    // Earlier variance test equals W times the centered\
    \ test\n                    // after dividing out m^2, so it suffices if W is\
    \ a unit.\n                    for (S k=0;k<=fi;++k) if (mass[i]%fields[k].p)\n\
    \                        verified[i]+=static_cast<unsigned short>(std::bit_width(fields[k].p)-1);\n\
    \                }\n            }\n        }\n        if (centered) {\n      \
    \      bool more=false;\n            for (S i=0;i<m&&!more;++i) if (possible[i]\
    \ && mass[i] && verified[i]<needed[i]) more=true;\n            if (!more) break;\n\
    \        }\n    }\n    if (!have_mass) throw std::logic_error(\"sparse convolution\
    \ mass recovery\");\n    Round result;\n    for (S i=0;i<m;++i) if (mass[i]) {\n\
    \        ++result.occupied;\n        if (!centered || !possible[i] || verified[i]<needed[i])\
    \ continue;\n        const W e=W(mean[i])*m+i;\n        if (e>high || mass[i]>rem)\
    \ throw std::logic_error(\"sparse convolution invalid exact bucket\");\n     \
    \   if (xs.size()==limit) { result.limit=true; return result; }\n        const\
    \ U c=static_cast<U>(mass[i]);\n        xs.push_back({static_cast<U>(e),c});\n\
    \        rem-=c; ++result.added;\n    }\n    return result;\n}\n\n// Reuse two\
    \ earlier bucketings. Every live record is an exact residual\n// zeroth/first\
    \ moment and a collection of modular second moments; removing\n// a proved term\
    \ is exact in every table, even after the original fold.\nstruct RetainedFold\
    \ {\n    struct Guess{Term term{};bool incomplete=false;};\n    struct PairGuess{Term\
    \ term{};bool incomplete=false;Term other{};};\n    S m=0,occupied=0,field_count=0,pair_fields=0;\n\
    \    U upper=0,tail=0;\n    unsigned verified_bits=0;\n    bool unit=false;\n\
    \    std::vector<U> diagonal;\n    std::array<U,fields.size()> im2{},pair_inverse{};\n\
    \    W pair_range=1;\n    static constexpr F absent=std::numeric_limits<F>::max();\n\
    \    std::vector<F> row_ids; // allocated only for sparse retained tables\n  \
    \  std::vector<U> mass, first64;\n    std::vector<W> first128;\n    std::array<std::vector<F>,fields.size()>\
    \ second;\n    std::vector<unsigned char> queued;\n\n    [[nodiscard]] S row(S\
    \ h)const{return row_ids.empty()?h:row_ids[h];}\n    [[nodiscard]] W first(S i)const{return\
    \ first128.empty()?W(first64[i]):first128[i];}\n\n    // Off-diagonal contributions\
    \ of a square come in equal pairs.\n    // Outside a residue containing a diagonal\
    \ exponent, all coefficients\n    // are therefore even, also after subtracting\
    \ whole recovered terms.\n    [[nodiscard]] U atom_step(S h)const{\n        return\
    \ 1+(!diagonal.empty()&&!(diagonal[h>>6]>>(h&63)&1));\n    }\n\n    // All live\
    \ flags are clear at the end of a completed pass. Never\n    // compact a table\
    \ while propagation is in progress.\n    void compact(){\n        if(occupied*2>=mass.size())return;\n\
    \        if(row_ids.empty()){\n            row_ids.resize(m);\n            for(S\
    \ i=0;i<m;++i)row_ids[i]=static_cast<F>(i);\n        }\n        std::vector<U>\
    \ next_mass;next_mass.reserve(occupied);\n        std::vector<U> next_first64;\n\
    \        std::vector<W> next_first128;\n        const bool narrow=first128.empty();\n\
    \        if(narrow)next_first64.reserve(occupied);\n        else next_first128.reserve(occupied);\n\
    \        std::array<std::vector<F>,fields.size()> next_second;\n        for(S\
    \ j=0;j<field_count;++j)next_second[j].reserve(occupied);\n        for(F& id:row_ids){\n\
    \            if(id==absent)continue;\n            const S i=id;\n            if(!mass[i]){id=absent;continue;}\n\
    \            id=static_cast<F>(next_mass.size());\n            next_mass.push_back(mass[i]);\n\
    \            if(narrow)next_first64.push_back(first64[i]);\n            else next_first128.push_back(first128[i]);\n\
    \            for(S j=0;j<field_count;++j)next_second[j].push_back(second[j][i]);\n\
    \        }\n        mass.swap(next_mass);first64.swap(next_first64);first128.swap(next_first128);\n\
    \        second.swap(next_second);\n        std::vector<unsigned char>(occupied).swap(queued);\n\
    \    }\n\n    // For unit inputs, a mass-two row is either one coefficient two\n\
    \    // or two coefficients one. Write S=q1+q2, q0=floor(S/2), r=S%2.\n    //\
    \ The centered sum D=(q1-q0)^2+(q2-q0)^2 determines the two\n    // quotients\
    \ by (q1-q2)^2=2D-r^2. Since each q lies in [0,hi],\n    // |q1-q2| <= min(S,2hi-S),\
    \ giving an exact CRT upper bound.\n    [[nodiscard]] static W unit_pair_bound(U\
    \ sum,U hi){\n        const U gap=std::min(sum,2*hi-sum);\n        return (W(gap)*gap+(sum&1))/2;\n\
    \    }\n\n    template<bool Even> [[nodiscard]] PairGuess unit_pair(S i,S h,U\
    \ sum,U hi,U atom)const{\n        atom=Even?atom:1;\n        const U gap=std::min(sum,2*hi-sum),r=sum&1;\n\
    \        const W bound=unit_pair_bound(sum,hi);\n        if(pair_range<=bound)return\
    \ {{},true};\n        const U mean=sum/2,e=mean*static_cast<U>(m)+h;\n       \
    \ if(!bound && !r)return {{e,2*atom},false};\n        W d=0,range=1;\n       \
    \ for(S j=0;j<pair_fields&&range<=bound;++j){\n            const auto& f=fields[j];\n\
    \            const U z=f.reduce(e),base=f.reduce(z*f.reduce(2*z+2*m*r));\n   \
    \         const U second_j=Even&&atom==2?f.reduce(U(second[j][i])*((f.p+1)/2)):second[j][i];\n\
    \            const U residue=f.reduce(f.reduce(second_j+f.p-base)*im2[j]);\n \
    \           lift_crt(d,range,residue,f,pair_inverse[j],false);range*=f.p;\n  \
    \      }\n        if(d>bound||2*d<r)throw std::logic_error(\"invalid sparse convolution\
    \ pair moment\");\n        const W delta=2*d-r;\n        U diff=0;\n        if(delta){\n\
    \            const U high=static_cast<U>(delta>>64);\n            const unsigned\
    \ bits=high?64+std::bit_width(high):std::bit_width(static_cast<U>(delta));\n \
    \           diff=U(1)<<((bits+1)/2);\n            for(;;){\n                const\
    \ U next=(diff+static_cast<U>(delta/diff))/2;\n                if(next>=diff)break;\n\
    \                diff=next;\n            }\n        }\n        if(W(diff)*diff!=delta||diff>gap||((sum-diff)&1))\n\
    \            throw std::logic_error(\"invalid sparse convolution unit pair\");\n\
    \        if(!diff)return {{e,2*atom},false};\n        const U q0=(sum-diff)/2,q1=(sum+diff)/2;\n\
    \        return {{q0*static_cast<U>(m)+h,atom},false,{q1*static_cast<U>(m)+h,atom}};\n\
    \    }\n\n    template<bool Even=false> [[nodiscard]] Guess guess(S h)const{\n\
    \        const S i=row(h);\n        if(i==absent)return {};\n        const U c=mass[i];\n\
    \        if(!c)return {};\n        const W moment=first(i);\n        const U hi=upper-(h>tail);\n\
    \        if constexpr(Even){\n            if(c<=2){\n                const U atom=atom_step(h);\n\
    \                if(c==atom){\n                    if(moment>W(atom)*hi||(atom==2&&(moment&1)))\n\
    \                        throw std::logic_error(\"invalid sparse convolution unit\
    \ first moment\");\n                    const U q=static_cast<U>(moment)>>(atom==2);\n\
    \                    return {{q*static_cast<U>(m)+h,atom},false};\n          \
    \      }\n            }\n        }else if(unit&&c==1){\n            if(moment>hi)throw\
    \ std::logic_error(\"invalid sparse convolution unit first moment\");\n      \
    \      return {{static_cast<U>(moment)*static_cast<U>(m)+h,1},false};\n      \
    \  }\n        const W mean=moment<=std::numeric_limits<U>::max()?W(static_cast<U>(moment)/c):moment/c;\n\
    \        if(mean>hi||mean*c!=moment)return {};\n        const U q=static_cast<U>(mean),e=q*static_cast<U>(m)+h;\n\
    \        if(!q||q==hi)return {{e,c},false};\n        // q_j^2 <= hi*q_j and sum\
    \ c_j*q_j == c*q give\n        // sum c_j*(q_j-q)^2 <= c*q*(hi-q), in quotient\
    \ units.\n        const unsigned needed=std::bit_width(c)+std::bit_width(q)+std::bit_width(hi-q);\n\
    \        for(S j=0;j<field_count;++j){\n            const auto& f=fields[j];\n\
    \            const U z=f.reduce(e);\n            if(second[j][i]!=f.reduce(f.reduce(f.reduce(c)*z)*z))return\
    \ {};\n        }\n        if(verified_bits<needed)return {{},true};\n        return\
    \ {{e,c},false};\n    }\n\n    template<bool Even=false> [[nodiscard]] PairGuess\
    \ guess_unit(S h,S i)const{\n        const U atom=Even?atom_step(h):1;\n     \
    \   if(mass[i]!=2*atom){\n            const auto g=guess<Even>(h);\n         \
    \   return {g.term,g.incomplete};\n        }\n        const U hi=upper-(h>tail);\n\
    \        const W moment=first(i);\n        if(moment>W(2*atom)*hi||(Even&&atom==2&&(moment&1)))\n\
    \            throw std::logic_error(\"invalid sparse convolution unit pair first\
    \ moment\");\n        return unit_pair<Even>(i,h,static_cast<U>(moment)>>(Even&&atom==2),hi,atom);\n\
    \    }\n\n    [[nodiscard]] S remove(Term t){\n        const U q=t.exponent/m;\n\
    \        const S h=t.exponent%m,i=row(h);\n        const W value=W(t.coefficient)*q;\n\
    \        if(i==absent||t.coefficient>mass[i]||value>first(i))\n            throw\
    \ std::logic_error(\"sparse convolution retained subtraction\");\n        if(first128.empty())first64[i]-=static_cast<U>(value);\n\
    \        else first128[i]-=value;\n        if(!(mass[i]-=t.coefficient)){\n  \
    \          if(first(i))throw std::logic_error(\"sparse convolution retained first\
    \ moment\");\n            --occupied;return m;\n        }\n        for(S j=0;j<field_count;++j){\n\
    \            const auto& f=fields[j];\n            const U z=f.reduce(t.exponent),x=f.reduce(f.reduce(f.reduce(t.coefficient)*z)*z),y=second[j][i];\n\
    \            second[j][i]=static_cast<F>(y>=x?y-x:y+f.p-x);\n        }\n     \
    \   return h;\n    }\n};\n\n// Each partial CRT representative is at most the\
    \ actual moment. With a\n// uint64 bound, the preceding CRT range fits until this\
    \ row is recovered.\ninline void lift_crt64(U& x,U range,U residue,const Field&\
    \ f,U inv){\n    const U old=f.reduce(x);\n    x+=range*f.reduce((residue+f.p-old)*inv);\n\
    }\n\ntemplate<bool Even=false> inline RetainedFold build_retained_fold(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                                        U sa,U\
    \ sb,S m,S n,U high,U rem,\n                                        const std::vector<Term>&\
    \ xs,bool square,\n                                        std::vector<Term>*\
    \ direct=nullptr,bool unit=false,bool complete=false){\n    RetainedFold out;\n\
    \    out.m=m;out.upper=high/m;out.tail=high%m;out.unit=unit;\n    out.mass.resize(m);out.queued.resize(m);\n\
    \    const FoldBuckets bucket(m);\n    if constexpr(Even){\n        out.diagonal.resize((m+63)/64);\n\
    \        for(const auto t:a)if(t.coefficient&1){\n            const S h=bucket(t.exponent*2);\n\
    \            out.diagonal[h>>6]|=U(1)<<(h&63);\n        }\n    }\n    const FoldLayout\
    \ layout{bucket_ids(a,bucket),square?std::vector<F>{}:bucket_ids(b,bucket),\n\
    \                            bucket_ids(xs,bucket),m,n};\n    const U am=maximum_folded(a,layout.a,m),bm=square?am:maximum_folded(b,layout.b,m);\n\
    \    const U cap=static_cast<U>(std::min({W(rem),W(am)*sb,W(bm)*sa}));\n    W\
    \ range=1,qcap=W(cap)*out.upper;\n    unsigned completion_bits=0;\n    const bool\
    \ narrow=qcap<=std::numeric_limits<U>::max();\n    if(narrow)out.first64.resize(m);\n\
    \    else out.first128.resize(m);\n    bool have_mass=cap==0,have_qu=qcap==0;\n\
    \    for(S fi=0;fi<fields.size();++fi){\n        const auto f=fields[fi];\n  \
    \      const U p=f.p;\n        auto v=f.run(a,b,xs,layout,square,have_mass&&have_qu);\n\
    \        out.second[fi]=std::move(v[2]);out.field_count=fi+1;\n        out.verified_bits+=static_cast<unsigned>(std::bit_width(p)-1);\n\
    \        if(unit&&out.pair_range<=wmax/p){\n            const U im=modpow(m,p-2,p);\n\
    \            out.im2[fi]=f.reduce(im*im);\n            out.pair_inverse[fi]=modpow(f.reduce_w(out.pair_range),p-2,p);\n\
    \            out.pair_range*=p;++out.pair_fields;\n        }\n        if(!have_mass||!have_qu){\n\
    \            const U inv=modpow(f.reduce_w(range),p-2,p);\n            const bool\
    \ saturated=range>wmax/p;\n            if(!have_mass)for(S i=0;i<m;++i)lift_crt64(out.mass[i],static_cast<U>(range),v[0][i],f,inv);\n\
    \            if(!have_qu){\n                const U im=modpow(m,p-2,p);\n    \
    \            const auto quotient=[&](S i){return f.reduce((v[1][i]+p-f.reduce(U(v[0][i])*i))*im);};\n\
    \                if(narrow)for(S i=0;i<m;++i)lift_crt64(out.first64[i],static_cast<U>(range),quotient(i),f,inv);\n\
    \                else for(S i=0;i<m;++i)lift_crt(out.first128[i],range,quotient(i),f,inv,saturated);\n\
    \            }\n            if(!saturated)range*=p;\n            if(!have_mass&&(saturated||range>cap)){\n\
    \                U largest=0;\n                for(const U c:out.mass)if(c){\n\
    \                    if(c>cap)throw std::logic_error(\"sparse convolution retained\
    \ mass\");\n                    ++out.occupied;largest=std::max(largest,c);\n\
    \                }\n                qcap=W(largest)*out.upper;\n             \
    \   if(complete)completion_bits=std::bit_width(largest)+2*std::bit_width(out.upper);\n\
    \                have_mass=true;\n            }\n            if(saturated||range>qcap)have_qu=true;\n\
    \        }\n        if(have_mass&&have_qu){\n            // The unit-support replacement\
    \ must dominate every singleton\n            // peel of the original weighted\
    \ sketch, not merely decisions at\n            // build time. Residual bucket\
    \ mass can only decrease.\n            if(out.verified_bits<completion_bits)continue;\n\
    \            bool more=false;\n            if(direct)direct->clear();\n      \
    \      for(S i=0;i<m&&!more;++i)if(out.mass[i]){\n                // Only singletons\
    \ count for the virtual legacy schedule.\n                const auto g=out.guess<Even>(i);\n\
    \                more=g.incomplete;\n                if(direct&&g.term.coefficient)direct->push_back(g.term);\n\
    \                if constexpr(Even){\n                    if(out.mass[i]<=4&&!g.term.coefficient){\n\
    \                        const U atom=out.atom_step(i);\n                    \
    \    if(out.mass[i]==2*atom){\n                            const U sum=static_cast<U>(out.first(i))>>(atom==2);\n\
    \                            more|=out.pair_range<=RetainedFold::unit_pair_bound(sum,out.upper-(i>out.tail));\n\
    \                        }\n                    }\n                }else if(unit&&out.mass[i]==2&&!g.term.coefficient){\n\
    \                    more|=out.pair_range<=RetainedFold::unit_pair_bound(static_cast<U>(out.first(i)),\n\
    \                                                                      out.upper-(i>out.tail));\n\
    \                }\n            }\n            if(!more)break;\n            if(direct&&fi+1==fields.size())\n\
    \                throw std::logic_error(\"sparse convolution shadow certificate\
    \ exhausted\");\n        }\n    }\n    if(!have_mass||!have_qu)throw std::logic_error(\"\
    sparse convolution retained CRT exhausted\");\n    return out;\n}\n\nusing PeelQueue=std::vector<std::pair<unsigned,F>>;\n\
    \ninline void enqueue_residual(RetainedFold& f,unsigned slot,S h,PeelQueue& queue){\n\
    \    if(h==f.m)return;\n    auto& flag=f.queued[f.row(h)];\n    if(!flag){flag=1;queue.emplace_back(slot,static_cast<F>(h));}\n\
    }\n\ntemplate<bool Even=false> inline bool peel_retained(std::deque<RetainedFold>&\
    \ tables,U& rem,S limit,std::vector<Term>& out,\n                          const\
    \ std::vector<Term>* initial=nullptr,PeelQueue queue={}){\n    const auto accept=[&](Term\
    \ t){\n        if(out.size()==limit)return true;\n        if(t.coefficient>rem)throw\
    \ std::logic_error(\"sparse convolution retained total\");\n        rem-=t.coefficient;\n\
    \        out.push_back(t);\n        for(unsigned j=0;j<tables.size();++j){\n \
    \           auto& f=tables[j];\n            enqueue_residual(f,j,f.remove(t),queue);\n\
    \        }\n        return false;\n    };\n    const auto recover=[&](unsigned\
    \ slot,S h){\n        const auto& f=tables[slot];\n        if(f.unit){\n     \
    \       const S i=f.row(h);\n            if(i!=RetainedFold::absent&&f.mass[i]==2*(Even?f.atom_step(h):1)){\n\
    \                const auto g=f.guess_unit<Even>(h,i);\n                if(!g.term.coefficient)return\
    \ false;\n                if(limit-out.size()<S(1)+(g.other.coefficient!=0))return\
    \ true;\n                return accept(g.term)||(g.other.coefficient&&accept(g.other));\n\
    \            }\n        }\n        const auto t=f.guess<Even>(h).term;\n     \
    \   return t.coefficient&&accept(t);\n    };\n    const auto slot=static_cast<unsigned>(tables.size()-1);\n\
    \    if(initial){\n        const auto& f=tables.back();\n        for(const auto\
    \ t:*initial){\n            // This row was a singleton before subtracting the\
    \ additional\n            // known terms. Its only term is either unchanged or\
    \ now absent.\n            if(f.mass[f.row(t.exponent%f.m)]&&accept(t))return\
    \ true;\n        }\n    }else{\n        for(S i=0;i<tables.back().m&&rem;++i)if(recover(slot,i))return\
    \ true;\n    }\n    while(!queue.empty()&&rem){\n        const auto [j,h]=queue.back();queue.pop_back();\n\
    \        auto& f=tables[j];\n        f.queued[f.row(h)]=0;\n        if(recover(j,h))return\
    \ true;\n    }\n    return false;\n}\n\n// Try to recover the final exponents\
    \ directly, not one binary digit at a time.\n// A row is emitted only after the\
    \ existing exact first/second-moment test;\n// subtracting a recovered positive\
    \ term is valid in every retained table.\n// Accept only zero residual mass. Widths\
    \ are fixed, pairwise coprime and O(T)\n// by |A|+|B|-1 <= T. An adversary can\
    \ defeat all three, so discard partial\n// answers and retain the full proved\
    \ support-lifting algorithm.\ninline Status lift_moment_probe(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                                U sa,U sb,S limit,Result&\
    \ result){\n    const W lower=W(a.size())+b.size()-1;\n    if(lower<4096 || lower>(1u<<17)\
    \ || W(a.size())*b.size()<=16*lower)\n        return Status::work_limit;\n   \
    \ const S n=std::bit_ceil(8*static_cast<S>(lower));\n    const U high=a.back().exponent+b.back().exponent;\n\
    \    if(high<n)return Status::work_limit;\n    const bool square=a==b;\n    std::deque<RetainedFold>\
    \ tables;\n    std::vector<Term> found;\n    U rem=sa*sb;\n    for(S m:{n/2-1,3*(n/8)-1,7*(n/16)-1}){\n\
    \        ++result.support_moment_sketches;\n        tables.push_back(build_retained_fold(a,b,sa,sb,m,n,high,rem,found,square,nullptr,false,true));\n\
    \        if(tables.back().occupied>limit-found.size() || peel_retained(tables,rem,limit,found))\n\
    \            return Status::output_limit;\n        if(!rem){\n            std::sort(found.begin(),found.end(),by_exponent);\n\
    \            result.terms=std::move(found);return Status::exact;\n        }\n\
    \        // A completely packed first table with almost no decoded mass is\n \
    \       // poor evidence for spending on two more fixed widths.\n        if(tables.size()==1\
    \ && 100*tables.front().occupied>99*m && found.size()<m/32)break;\n        tables.back().compact();\n\
    \    }\n    return Status::work_limit;\n}\n\ninline void sort_fold_tail(std::vector<Term>&\
    \ xs,S before){\n    if(xs.size()==before)return;\n    const auto it=xs.begin()+static_cast<std::ptrdiff_t>(before);\n\
    \    std::sort(it,xs.end(),by_exponent);\n    if(before)std::inplace_merge(xs.begin(),it,xs.end(),by_exponent);\n\
    }\n\ninline bool use_unit_pair_recovery(S na,S nb,U sa,U sb,S output_limit,bool\
    \ square=false) {\n    // A very redundant raw product rarely offers useful two-atom\
    \ bins.\n    // In a square, almost all distinct off-diagonal output weights start\n\
    \    // at two, rather than one. This is just a route selection heuristic.\n \
    \   return !square&&sa==na&&sb==nb&&W(na)*nb<=W(4)*output_limit;\n}\n\ninline\
    \ Status folded(const std::vector<Term>& a,const std::vector<Term>& b,U sa,U sb,\n\
    \                     const Options& cfg,Result& result,bool complete=false) {\n\
    \    const S cap=std::bit_floor(std::min(cfg.max_transform,convolution64_detail::max_length));\n\
    \    if (cap < 64) return Status::work_limit;\n    const S lower=a.size()+b.size()-1;\n\
    \    S len=std::max(S(64),std::bit_ceil(std::min(lower,cap/4)*4));\n    U seed=cfg.seed,\
    \ rem=sa*sb, shadow_rem=0;\n    const U high=a.back().exponent+b.back().exponent;\n\
    \    auto& xs=result.terms;\n    xs.reserve(std::min(cfg.max_output,lower));\n\
    \    const bool square=a==b;\n    const bool eligible=use_unit_pair_recovery(a.size(),b.size(),sa,sb,cfg.max_output);\n\
    \    const bool even_square=square&&eligible;\n    unsigned stalled=0;\n    std::deque<RetainedFold>\
    \ tables;\n    std::vector<Term> shadow, direct;\n    bool have_shadow=false;\n\
    \    S cells=0;\n    for (unsigned r = 0; r < cfg.max_folds; ++r) {\n        const\
    \ S m=prime_bucket(len,seed);\n        if (!m) break;\n        ++result.folds;\n\
    \        result.largest_transform=std::max(result.largest_transform,len);\n  \
    \      S legacy_added,legacy_buckets;\n        if(m>=128&&m<=(S(1)<<18)&&cfg.max_folds>1){\n\
    \            if(!have_shadow){\n                std::sort(xs.begin(),xs.end(),by_exponent);\n\
    \                shadow=xs;shadow_rem=rem;have_shadow=true;\n            }\n \
    \           constexpr S cell_limit=640*1024;\n            while(!tables.empty()&&(tables.size()>=3||cells+m>cell_limit)){\n\
    \                cells-=tables.front().m;tables.pop_front();\n            }\n\
    \            // Keep width and RNG progress identical to the original\n      \
    \      // fresh-isolation algorithm, including tight work budgets.\n         \
    \   // One transform sketch first classifies its virtual residual,\n         \
    \   // then becomes our true residual by subtracting extra terms.\n          \
    \  if(even_square)\n                tables.push_back(build_retained_fold<true>(a,b,sa,sb,m,len,high,shadow_rem,shadow,\n\
    \                                                           square,&direct,true,complete));\n\
    \            else\n                tables.push_back(build_retained_fold(a,b,sa,sb,m,len,high,shadow_rem,shadow,\n\
    \                                                     square,&direct,eligible,complete));\n\
    \            cells+=m;\n            auto& f=tables.back();\n            if(f.occupied>cfg.max_output-shadow.size())return\
    \ Status::output_limit;\n            legacy_added=direct.size();legacy_buckets=f.occupied-legacy_added;\n\
    \            PeelQueue todo;\n            const auto slot=static_cast<unsigned>(tables.size()-1);\n\
    \            S j=0;\n            for(const auto t:xs){\n                if(j<shadow.size()&&shadow[j].exponent==t.exponent){\n\
    \                    if(shadow[j].coefficient!=t.coefficient)\n              \
    \          throw std::logic_error(\"sparse convolution shadow mass mismatch\"\
    );\n                    ++j;\n                }else enqueue_residual(f,slot,f.remove(t),todo);\n\
    \            }\n            if(j!=shadow.size())throw std::logic_error(\"sparse\
    \ convolution shadow membership\");\n            if(even_square){\n          \
    \      for(S h=0;h<m;++h)if(f.mass[h]==2*f.atom_step(h))enqueue_residual(f,slot,h,todo);\n\
    \            }else if(eligible){\n                for(S h=0;h<m;++h)if(f.mass[h]==2)enqueue_residual(f,slot,h,todo);\n\
    \            }\n            const S before=xs.size();\n            if(f.occupied>cfg.max_output-before)return\
    \ Status::output_limit;\n            const bool exceeded=even_square?peel_retained<true>(tables,rem,cfg.max_output,xs,&direct,std::move(todo))\n\
    \                                           :peel_retained(tables,rem,cfg.max_output,xs,&direct,std::move(todo));\n\
    \            if(exceeded)return Status::output_limit;\n            sort_fold_tail(xs,before);\n\
    \            if(!rem)return Status::exact;\n            for(auto& t:tables){\n\
    \                if(t.occupied>cfg.max_output-xs.size())return Status::output_limit;\n\
    \                t.compact();\n            }\n            const S shadow_before=shadow.size();\n\
    \            for(const auto t:direct)shadow_rem-=t.coefficient;\n            shadow.insert(shadow.end(),direct.begin(),direct.end());\n\
    \            sort_fold_tail(shadow,shadow_before);\n            if(!shadow_rem)throw\
    \ std::logic_error(\"sparse convolution shadow incomplete\");\n        }else{\n\
    \            tables.clear();cells=0;\n            if(have_shadow){\n         \
    \       // Wide rounds use the original lower-memory workspace. Do\n         \
    \       // not advance their schedule using a different residual.\n          \
    \      xs.swap(shadow);std::vector<Term>().swap(shadow);\n                std::vector<Term>().swap(direct);\n\
    \                rem=shadow_rem;have_shadow=false;\n            }\n          \
    \  const auto x=fold_round(a,b,sa,sb,m,len,high,rem,cfg.max_output,xs,square);\n\
    \            if(x.limit||x.occupied-x.added>cfg.max_output-xs.size())return Status::output_limit;\n\
    \            if(!rem){std::sort(xs.begin(),xs.end(),by_exponent);return Status::exact;}\n\
    \            legacy_added=x.added;legacy_buckets=x.occupied-x.added;\n       \
    \ }\n        stalled=legacy_added?0:stalled+1;\n        if((legacy_buckets>m/2||stalled>=3)&&len<cap){\n\
    \            len*=2;stalled=0;\n        }else if(legacy_added>=legacy_buckets&&legacy_buckets<m/8&&len>64)len/=2;\n\
    \    }\n    return Status::work_limit;\n}\n\nstruct WeightExceptions {\n    U\
    \ minimum=1;\n    S count=0;\n};\n\ninline WeightExceptions weight_exceptions(const\
    \ std::vector<Term>& x,U mass) {\n    if(mass==x.size())return {};\n    U minimum=x.front().coefficient;\n\
    \    for(const auto t:x){\n        minimum=std::min(minimum,t.coefficient);\n\
    \        if(minimum==1)break;\n    }\n    return {minimum,static_cast<S>(std::count_if(x.begin(),x.end(),[&](Term\
    \ t){\n        return t.coefficient>minimum;\n    }))};\n}\n\ninline bool folded_weight_exceptions(const\
    \ std::vector<Term>& a,const std::vector<Term>& b,\n                         \
    \            U sa,U sb,const Options& cfg,Result& result) {\n    if(cfg.method!=Method::automatic||cfg.max_folds<=1||!cfg.max_pair_products||\n\
    \       (sa==a.size()&&sb==b.size()))return false;\n    const W pairs=W(a.size())*b.size();\n\
    \    if(pairs>4*W(cfg.max_output))return false;\n    const auto x=weight_exceptions(a,sa),y=weight_exceptions(b,sb);\n\
    \    const W work=W(x.count)*b.size()+W(y.count)*a.size();\n    if(!work||work>std::min({W(cfg.max_pair_products),W(65536),8*(W(a.size())+b.size()),pairs/32}))\n\
    \        return false;\n    const auto make_unit=[](const std::vector<Term>& v){\n\
    \        std::vector<Term> u;\n        u.reserve(v.size());\n        for(const\
    \ Term t:v)u.push_back({t.exponent,1});\n        return u;\n    };\n    {\n  \
    \      const auto u=make_unit(a),v=make_unit(b);\n        result.status=folded(u,v,static_cast<U>(u.size()),static_cast<U>(v.size()),cfg,result,true);\n\
    \    }\n    if(result.status!=Status::exact)return true;\n\n    // All weights\
    \ are positive: the unit product and the original have the\n    // exact same\
    \ support. Add nonnegative disjoint algebraic corrections.\n    // Each addition\
    \ is bounded by the caller-validated total output mass.\n    for(auto& t:result.terms)t.coefficient*=x.minimum*y.minimum;\n\
    \    const auto add=[&](U e,U c){\n        const auto it=std::lower_bound(result.terms.begin(),result.terms.end(),Term{e,0},by_exponent);\n\
    \        if(it==result.terms.end()||it->exponent!=e)\n            throw std::logic_error(\"\
    sparse convolution weighted exception absent\");\n        it->coefficient+=c;\n\
    \    };\n    for(const Term t:a)if(t.coefficient>x.minimum)\n        for(const\
    \ Term q:b)add(t.exponent+q.exponent,(t.coefficient-x.minimum)*q.coefficient);\n\
    \    for(const Term t:b)if(t.coefficient>y.minimum){\n        const U surplus=(t.coefficient-y.minimum)*x.minimum;\n\
    \        for(const Term q:a)add(t.exponent+q.exponent,surplus);\n    }\n    return\
    \ true;\n}\n\n} // namespace sparse_nonnegative_detail\n\n// The sum of all products\
    \ of positive coefficients, and the largest possible\n// exponent, must each fit\
    \ in uint64_t. Errors carry no partial answer.\ninline SparseNonnegativeResult\
    \ sparse_nonnegative_convolution(\n        std::span<const SparseNonnegativeTerm>\
    \ a,std::span<const SparseNonnegativeTerm> b,\n        SparseNonnegativeOptions\
    \ cfg) {\n    using namespace sparse_nonnegative_detail;\n    const auto zero=[](Term\
    \ x){return x.coefficient==0;};\n    if (std::all_of(a.begin(),a.end(),zero) ||\
    \ std::all_of(b.begin(),b.end(),zero)) return {};\n    U sa=0,sb=0,ma=0,mb=0;\n\
    \    auto x=normalized(a,sa,ma), y=normalized(b,sb,mb);\n    if(W(sa)*sb>umax)\
    \ throw std::overflow_error(\"sparse convolution total output mass\");\n    if(W(x.back().exponent)+y.back().exponent>umax)\
    \ throw std::overflow_error(\"sparse convolution exponent\");\n    Result res;\n\
    \    if(W(x.size())+y.size()-1>cfg.max_output) { res.status=Status::output_limit;\
    \ return res; }\n    const U s0=x.front().exponent,s1=y.front().exponent;\n  \
    \  U stride=0;\n    for(auto& t:x){t.exponent-=s0;stride=std::gcd(stride,t.exponent);}\n\
    \    for(auto& t:y){t.exponent-=s1;stride=std::gcd(stride,t.exponent);}\n    if(!stride)\
    \ stride=1;\n    if(stride>1) {\n        for(auto& t:x)t.exponent/=stride;\n \
    \       for(auto& t:y)t.exponent/=stride;\n    }\n    const auto factor=[](std::vector<Term>&\
    \ xs,U& sum,U& peak) {\n        U h=0;\n        for (const auto t:xs) { h=std::gcd(h,t.coefficient);\
    \ if(h==1) break; }\n        if(h>1) {\n            for(auto& t:xs) t.coefficient/=h;\n\
    \            sum/=h; peak/=h;\n        }\n        return h;\n    };\n    const\
    \ U coefficient_step=factor(x,sa,ma)*factor(y,sb,mb);\n    const W pairs=W(x.size())*y.size();\n\
    \    if(std::min(x.size(),y.size())>1 && pairs>65536 &&\n       (cfg.method==Method::deterministic\
    \ || (cfg.method==Method::automatic && pairs>cfg.max_output))){\n        const\
    \ bool xy=separated_rows(x,y);\n        if(xy || separated_rows(y,x)){\n     \
    \       res.method=cfg.method==Method::deterministic?Method::deterministic:Method::direct;\n\
    \            if(pairs>cfg.max_output){res.status=Status::output_limit;return res;}\n\
    \            const auto& rows=xy?x:y;const auto& cols=xy?y:x;\n            res.terms.reserve(static_cast<S>(pairs));\n\
    \            for(auto u:rows)for(auto v:cols)\n                res.terms.push_back({(u.exponent+v.exponent)*stride+s0+s1,\n\
    \                                     u.coefficient*v.coefficient*coefficient_step});\n\
    \            return res;\n        }\n    }\n    Plan p;MixedPlan mixed;TiledPlan\
    \ tiles;LadderPlan ladder;CorePlan core;\n    const S dense_limit=std::min(cfg.max_dense_span,convolution64_detail::max_length);\n\
    \    if (cfg.method==Method::dense || (cfg.method==Method::automatic && (pairs>4096\
    \ || pairs>cfg.max_pair_products)))\n        p=dense_plan(x,y,dense_limit);\n\
    \    // Don't tax the established direct and one-/two-digit routes.\n    if (!p.a\
    \ && (cfg.method==Method::dense || (cfg.method==Method::automatic\n          \
    \                                    && pairs>cfg.max_pair_products && std::min(x.size(),y.size())>1)))\n\
    \        mixed=mixed_dense_plan(x,y,dense_limit);\n    if(!p.a && !mixed.a &&\
    \ cfg.method==Method::automatic && pairs>cfg.max_pair_products\n       && std::min(x.size(),y.size())>1)\n\
    \        tiles=tiled_plan(x,y,cfg,dense_limit);\n    if(!p.a&&!mixed.a&&!tiles.n&&cfg.method==Method::automatic&&pairs>cfg.max_pair_products)\
    \ {\n        ladder=ladder_plan(x,y,cfg,dense_limit);\n        if(!ladder.tiles.n)core=outlier_plan(x,y,cfg,dense_limit);\n\
    \    }\n    auto method=cfg.method;\n    if(method==Method::automatic) {\n   \
    \     if(std::min(x.size(),y.size())==1 || (pairs<=cfg.max_pair_products && (pairs<=4096\
    \ || !p.a || pairs<=2*W(p.size()))))\n            method=Method::direct;\n   \
    \     else if(p.a||mixed.a||tiles.n||ladder.tiles.n||core.a.kept) method=Method::dense;\n\
    \        else method=Method::folded;\n    }\n    res.method=method;\n    if(method==Method::deterministic)\
    \ {\n        // A representation is accepted only after *all* input coordinates\n\
    \        // pass the no-carry checks. Limit packed span to O(|A|+|B|) <= O(T);\n\
    \        // a fixed number of radix proposals, even if all are rejected.\n   \
    \     const W lower=W(x.size())+y.size()-1;\n        const S limit=static_cast<S>(std::min<W>(8*lower,convolution64_detail::max_length));\n\
    \        if(lower>=4096 && pairs>8*lower){\n            p=dense_plan(x,y,limit);\n\
    \            if(!p.a)mixed=mixed_dense_plan(x,y,limit);\n        }\n        const\
    \ W bound=std::min(W(sa)*mb,W(sb)*ma);\n        if(p.a)res.status=dense(x,y,p,bound,cfg.max_output,res.terms);\n\
    \        else if(mixed.a)res.status=dense(x,y,mixed,bound,cfg.max_output,res.terms);\n\
    \        else if((res.status=lift_moment_probe(x,y,sa,sb,cfg.max_output,res))==Status::work_limit)\
    \ {\n            LiftConvolve conv;\n            res.status=sparse_lift_detail::solve(x,y,cfg.max_output,res.terms,res.support_interpolations,\n\
    \                                                res.support_bucket_levels,conv)\n\
    \                       ? Status::exact : Status::output_limit;\n        }\n \
    \   } else if(method==Method::direct) {\n        // A single shift/scale always\
    \ takes linear time, no pair-work throttle.\n        if(std::min(x.size(),y.size())==1)\n\
    \            cfg.max_pair_products=std::max(cfg.max_pair_products,std::max(x.size(),y.size()));\n\
    \        if(!try_direct_triangle(x,y,cfg,res))\n            res.status=direct(x,y,cfg,res.terms);\n\
    \    } else if(method==Method::dense){\n        const W bound=std::min(W(ma)*sb,W(mb)*sa);\n\
    \        if(p.a)res.status=dense(x,y,p,bound,cfg.max_output,res.terms);\n    \
    \    else if(mixed.a)res.status=dense(x,y,mixed,bound,cfg.max_output,res.terms);\n\
    \        else if(tiles.n)res.status=tiled(x,y,tiles,cfg.max_output,res.terms);\n\
    \        else if(ladder.tiles.n)res.status=tiled(ladder.a,ladder.b,ladder.tiles,cfg.max_output,res.terms);\n\
    \        else if(core.a.kept)res.status=outlier_dense(x,y,core,cfg.max_output,res.terms);\n\
    \        else res.status=Status::work_limit;\n    } else if (cfg.method!=Method::automatic\
    \ ||\n               (!factored_origin_product(x,y,cfg,dense_limit,res)&&!try_direct_triangle(x,y,cfg,res)&&\n\
    \                !folded_weight_exceptions(x,y,sa,sb,cfg,res)))\n        res.status=folded(x,y,sa,sb,cfg,res);\n\
    \    if(res.status!=Status::exact) std::vector<Term>().swap(res.terms);\n    else\
    \ for(auto& t:res.terms) {\n        t.exponent=t.exponent*stride+s0+s1;\n    \
    \    t.coefficient*=coefficient_step;\n    }\n    return res;\n}\n// Two arguments\
    \ request the full product. Keep the original finite-budget\n// dispatcher as\
    \ a bounded probe (including its fast paths); if it cannot\n// finish, compute\
    \ the result with a deterministic output-sensitive bound.\n// Passing an explicit\
    \ Options object retains all legacy resource-limit semantics.\ninline SparseNonnegativeResult\
    \ sparse_nonnegative_convolution(\n        std::span<const SparseNonnegativeTerm>\
    \ a,std::span<const SparseNonnegativeTerm> b) {\n    auto quick=sparse_nonnegative_convolution(a,b,SparseNonnegativeOptions{});\n\
    \    if(quick.status==SparseNonnegativeStatus::exact) return quick;\n    SparseNonnegativeOptions\
    \ cfg;\n    cfg.method=SparseNonnegativeMethod::deterministic;\n    cfg.max_output=std::numeric_limits<std::size_t>::max();\n\
    \    return sparse_nonnegative_convolution(a,b,cfg);\n}\n} // namespace eez::fast\n"
  dependsOn:
  - fast/convolution/Convolution64.hpp
  - fast/convolution/detail/SparseSupportLifting.hpp
  - fast/convolution/detail/SparseProthPolynomial.hpp
  isVerificationFile: false
  path: fast/convolution/SparseNonnegativeConvolution.hpp
  requiredBy:
  - tests/sparse_nonnegative_guaranteed.cpp
  - tests/sparse_nonnegative_convolution.cpp
  - tests/sparse_nonnegative_mixed_radix.cpp
  - tests/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_local_tiles.cpp
  - tests/sparse_nonnegative_strided_tiles.cpp
  - tests/sparse_nonnegative_unit_pairs.cpp
  - tests/sparse_nonnegative_factored_origins.cpp
  - tests/sparse_nonnegative_tile_profiles.cpp
  - tests/sparse_nonnegative_retained_folds.cpp
  - tests/sparse_nonnegative_lift_kernels.cpp
  - tests/sparse_nonnegative_fold_kernel.cpp
  - tests/sparse_nonnegative_residue_ladders.cpp
  - benchmarks/sparse_nonnegative_guaranteed.cpp
  - benchmarks/sparse_nonnegative_oblique.cpp
  - benchmarks/sparse_nonnegative_fold_retention.cpp
  - benchmarks/sparse_nonnegative_convolution.cpp
  - benchmarks/sparse_nonnegative_mixed_radix.cpp
  - benchmarks/sparse_nonnegative_dense_outliers.cpp
  - benchmarks/sparse_nonnegative_local_tiles.cpp
  - benchmarks/sparse_nonnegative_factored_origins.cpp
  - benchmarks/sparse_nonnegative_tile_profiles.cpp
  - benchmarks/sparse_nonnegative_residue_ladders.cpp
  timestamp: '2026-12-23 22:34:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/SparseNonnegativeConvolution.hpp
layout: document
title: "\u975E\u8CA0\u6574\u6570\u4FC2\u6570\u306E\u758E\u306A\u7573\u307F\u8FBC\u307F"
---

<!-- eez:problem-statement -->
## 問題

非負整数係数の多項式 $$A(x),B(x)$$ が、零でない項の「指数・係数」の組として与えられる。積 $$A(x)B(x)$$ の零でない項を、指数の昇順で求める。

2 引数版では、入力の形にかかわらず出力項数に対して準線形の決定的経路がある。共通の刻みや局所的な塊があれば、先に専用の高速経路を使う。たとえば度数を係数にすると、二つの多重集合から一つずつ選んだときの和ごとの組数を得られる。

## 制約（適用条件）

- 指数・係数は非負の `uint64_t`。同じ指数は合算し、係数 0 は無視する。入力は未整列でもよい。
- 非空な二入力について、最大指数の和と全出力係数の総和 $$\left(\sum_i A_i\right)\left(\sum_j B_j\right)$$ はそれぞれ `UINT64_MAX` 以下。制約を満たさないと `std::overflow_error`。各係数が収まっていても総和が超える入力は対象外。
- 剰余を返す演算ではない。負の係数や任意の法での畳み込みには使わない。

## API

`eez::fast::sparse_nonnegative_convolution(a,b)` に `SparseNonnegativeTerm{exponent,coefficient}` の列を渡す。C++20、GCC または Clang の 128 ビット整数を使う。AVX2 を有効にしてコンパイルできる場合は、折り畳みの NTT に SIMD 経路を使う。無効でも同じ正確な結果を返す。

- **全積が必要:** `sparse_nonnegative_convolution(a,b)`。既存の有限予算の高速経路で解けなければ、決定的な台の復元に切り替える。暗黙の出力項数上限はない。出力が巨大な場合はその分の時間・メモリが必要で、標準の確保時の例外は捕捉しない（各 20 万項の入力なら最大 400 億項）。
- **打ち切りが必要:** 3 引数版 `sparse_nonnegative_convolution(a,b,options)`。明示的な `Options{}`（型名 `SparseNonnegativeOptions`）は従来どおり 100 万項などの上限を使う。2 引数版とは打ち切りの契約が異なる。
- **決定的経路を指定:** `options.method=SparseNonnegativeMethod::deterministic`。出力上限だけを適用し、対の積・密幅・折り畳み用の予算は参照しない。`support_interpolations` は代数的補間の段数、`support_bucket_levels` は剰余分離や少数候補の直接計算で補間を省けた段数、`support_moment_sketches` は最終指数の直接復元で試した表の個数（0〜3）。

| 結果 | 意味 |
|---|---|
| `status == exact` | `terms` は全項の正確な昇順列。空入力の積は空列 |
| `status == output_limit` | 出力の非零項数が `max_output` を超えると確認できた |
| `status == work_limit` | 指定された計算上限内では完了しなかった。出力が大きいとは限らない |

どちらの上限エラーも部分結果を返さない。実際に選んだ `method` と、折り畳み使用時の `folds`・`largest_transform` を診断に使える。

- `method` は既定で `automatic`。比較・検証用に `direct`、`dense`、`folded` を指定できる。
- `max_output`・`max_pair_products` はそれぞれ既定 100 万。片側 1 項の単純な平行移動は直接法の積演算上限を適用しない。正規化後の指数集合が一致する場合、直接法で数える積の個数は $$n(n+1)/2$$。
- `max_dense_span`・`max_transform` は既定 $$2^{21}$$、実装上限は $$2^{23}$$。`max_folds` の既定は 16。折り畳みは `seed` で再現できる。seed は成功までの時間・試行数に影響し、成功した結果の正しさには影響しない。

~~~cpp
#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::fast;
    const std::vector<SparseNonnegativeTerm> a{ {0,2},{10,1},{10,3} };
    const std::vector<SparseNonnegativeTerm> b{ {5,3},{7,4} };
    const auto r=sparse_nonnegative_convolution(a,b);
    assert(r.status==SparseNonnegativeStatus::exact);
    assert((r.terms==std::vector<SparseNonnegativeTerm>{ {5,6},{7,8},{15,12},{17,16} }));
}
~~~

## 計算量

統合後の入力項数を $$n_a,n_b$$、出力項数を $$T$$ とする。入力が未整列なら整列費用を加える。

| 経路 | 時間・追加領域 |
|---|---|
| 決定的な台の復元 | $$O(TH(L^2+H))$$ 時間・$$O(TL)$$ 作業領域。$$L=\max(1,\lceil\log_2 T\rceil)$$、$$H$$ は正規化後の最大出力指数のビット長（最小 1、最大 64） |
| 片側 1 項 | $$O(n_a+n_b)$$ |
| 直接 | 積の個数を $$P$$ とすると $$O(P\log P)$$ 時間・$$O(P)$$ 領域。通常は $$P=n_a n_b$$、同じ指数集合なら $$P=n(n+1)/2$$ |
| 密 | 圧縮後の指数幅 $$D$$ で $$O(D\log D)$$ 時間・$$O(D)$$ 領域 |
| 局所的に密 | 下記の短区間ごとの畳み込みと併合 |
| 折り畳み | 各回の変換長 $$L$$ につき $$O(L\log L+n_a+n_b+T)$$ 時間・$$O(L+n_a+n_b+T)$$ 領域。NTT の法の個数は定数。復元済みの項の整列に合計 $$O(T\log T)$$ 時間を加える |

係数に共通因子があれば先に除き、最後に戻す。密経路は、二入力に共通な指数の刻みを取り除く。さらに、共通の大きな桁で区切れ、下位桁の和が桁上がりしない場合は、下位桁の共通の刻みも取り除いて詰める。詰めた配列を掛ける際は、係数の上界に応じて NTT の法を 1〜3 個選ぶ。短い配列では単一 NTT または [Convolution64](https://28q.github.io/eezCPLibrary/fast/convolution/Convolution64.hpp.html) のラップ演算を使う。どちらの経路でも総係数の制約により整数として正確。

### 決定的な復元が必要なとき

非空の積の台（非零係数の指数集合）の大きさを $T$ とする。時間は固定幅のワード演算数で数える。未整列・重複を含む入力が合計 $R$ 行なら、正規化に別途 $O(R\log R)$ 時間・$O(R)$ 領域が要る。2 引数版の最初の試行は**固定予算**であり、この最悪時計算量の保証を失わない。任意に大きい予算を指定する 3 引数版の `automatic` に同じ上界を主張するものではない。

1. 指数の下位 $h$ ビットを捨て、同じ指数に集まった係数を足す。粗い段で積の指数が $s$ なら、次の段の候補は $2s,2s+1,2s+2$。入力の各対について両側から復活するビットの和が $0,1,2$ のため、取りこぼしはない。
2. 元の和 $e=i+j$ に対して粗い段の和は $\lfloor e/2^h\rfloor$ かその 1 つ前。従って**各段の台は最大 $2T$**、次段の候補は最大 $6T$。途中の台が $T$ を超える例もあるため、途中の項数をそのまま最終出力上限と比較しない。
3. 候補の指数を $s_1,\dots,s_k$ とする。素数 $p=25\cdot 2^{64}+1$ 上の位数 $2^{64}$ の元 $g=3^{25}$ を使うと、$r_j=g^{s_j}$ は全て異なる。$A(g^i)B(g^i)$（$0\le i<k$）は積の係数のモーメント。母関数 $\sum_j c_j/(1-r_jx)$ と積木（product tree）・多点評価を用い、**全候補の係数**を復元する。総係数が $2^{64}-1<p$ なので剰余 0 と本当の係数 0 は一致する。
   - 実装では分子を作って各節点で割り直す代わりに、逆順の係数と積木の兄弟側の多項式を掛け、子に必要な中央の係数だけを渡す。同じ結果を得つつ、逆数計算と NTT の並べ替えを減らせる。
   - 候補指数の幅が $p_0-1$ 未満、総係数が $p_0$ 未満で変換長が許すときは $p_0=2^{64}-2^{32}+1$ を用いる。位数 $p_0-1$ の元を使えるので候補指数同士は衝突しない。境界を含め、この条件を満たさない場合は 69 ビット版のまま厳密に計算する。
4. 補間の前に、幅が候補数に比例する固定個数の表（奇数幅 6 種類と、分離率が高い場合の 2 冪幅 1 種類）で剰余を調べる。ある剰余に未確定候補が 1 つしかなければ、既知の係数を差し引いて読める。残る候補が少なければ、各指数 $e$ の係数を $i+j=e$ の両端走査で求める。追加走査の予算は $O(T)$。このどちらでも全ての係数を復元できない場合は、3 の補間に戻る。
5. 候補に比べて幅が狭ければ密な NTT、組数が少なければ昇順併合で直接解く。どちらも幅・組数が $O(T)$ と分かるときだけ使う。

全段をたどらずに済むこともある。まず、繰り上がりが起きないことを**全入力**で確かめた桁圧縮を試す。圧縮幅の上限は $8(n_a+n_b-1)$。これがなければ、最終指数を異なる固定幅の表に直接折り畳む。バケット内の重み付き分散が整数として 0 と証明できた項だけを確定し、保持中の全表から引く。**総係数の残りが 0 のときだけ**答えを採用する。最大 3 表で解けなければ途中結果を捨てて上の決定的経路へ進む。正の係数では $n_a+n_b-1\le T$ なので、試行全体の時間は $O(T\log T)$、領域は $O(T)$。どの幅で分離できるかを仮定した期待時間ではない。

各段の数値畳み込みでは、折り畳んだ配列 $X,Y$ の係数上界 $\min(\max X\cdot\sum Y,\max Y\cdot\sum X)$ を使い、上界より法の積が厳密に大きくなる 1・2・3 個の法を選ぶ。AVX2 ビルドでは剰余バタフライを 8 レーンずつ処理し、繰り返す変換では回転因子を再利用する。AVX2 なしでも同じ係数と同じ決定的上界を得る。 補間の 64 ビット有限体の積は 32 ビット部分積から組み立て、AVX2 で 4 点、AVX512F+DQ なら 8 点を同時処理する。命令セットはビルド時に選択する。汎用バイナリが自動で AVX512 命令を実行することはない。

一方の入力を各指数だけシフトした区間が互いに交わらない場合は、全 $n_an_b$ 個が異なることも走査だけで分かる。この場合に限り、上限不足なら積を作らずに返し、十分なら指数の昇順にそのまま列挙する。

この実装は [Bringmann–Fischer–Nakos, SODA 2022, §§3.1, 3.3](https://arxiv.org/abs/2107.07625) の既知の台での積・再帰的な台の絞り込みを、64 ビット指数向けに具体化したもの。各段の多項式積は NTT で $O(T\log T)$、積木・多点評価は $O(T\log^2 T)$。指数から点を作る費用 $O(TH)$ も時間に含めた。乱数の良い引きや、入力に特定の規則があることには依存しない。

[Jin–Xu, STOC 2024](https://arxiv.org/abs/2403.20326) の $O(T\log T)$ は Las Vegas 型の**期待**計算量であり、ここで実装した決定的上界とは別。$T$ は入力項数ではなく**出力**項数なので、各入力が 20 万項なら常に 1 秒以内という意味でもない。`benchmarks/sparse_nonnegative_guaranteed.cpp` では同じ入力・全係数について通常経路と強制した決定的経路を比較できる。後者は積木の定数が重いため、通常は 2 引数版を使う。

旧版（#421）の実測例（GCC 14.2、`-O3`、AVX2 指定なし）。両入力が 50,002 項で、それぞれ $di,di+5$ と $dj,dj+7$（$d=10^9+7$）に並ぶケース。出力 200,004 項を独立な閉形式で全件照合した。

| 同じ入力に対する呼び出し | 実時間（秒、各 1 回） |
|---|---:|
| 通常の 2 引数版（既存の高速経路） | 0.247 |
| `method=deterministic` 強制（27 段で剰余分離） | 118.36 |

定数の差が大きく、準線形は **20 万出力・1 秒以内の保証ではない**。この入力は `benchmarks/sparse_nonnegative_guaranteed.cpp` に引数 `25001` を指定すると再現できる。

### 決定的経路の高速化を再現する

以下は単一スレッド、Xeon Platinum 8573C / GCC 14.2、`-O3 -march=native`。指数に穴があり係数も一定でない斜交格子について、既知の低次元格子上で別実装の NTT を行い、0 の位置も含めて全係数を照合した。表は **`method=deterministic` を指定したときのプロセス CPU 秒**。通常の 2 引数版は先に別の経路で完了する場合がある。

| 斜交格子（次元・大きさ・seed） | 非零出力 | #421 | 新しい段ごとの計算のみ | 最終指数の直接復元も使用 |
|---|---:|---:|---:|---:|
| 2 次元・80・71 | 9,698 | 14.030 | 10.678 | 0.049 |
| 3 次元・8・99 | 29,022 | 100.897 | 3.904 | 0.072 |
| 2 次元・1,640・117 | 200,018 | — | 27.302 | 1.278 |
| 3 次元・52・117 | 199,304 | — | — | 1.220 |

真ん中の列は最終指数用の 3 表を無効にした中間実装。例えば 3 次元・8 では実際に 39 段を通った。右端はどちらかの入力の形を仮定せず、3 表で積の全質量を回収できた場合。負荷や入力で秒数は変わり、2 次元・1,640 の再計測では 5.489 CPU 秒だった。3 次元・52 の高係数版（総係数 $2^{64}-1$）は 1.816 CPU 秒。これらは一般の最悪経過時間ではない。

固定幅の効果を切り分ける別の対照として、各 2,116 項の斜交格子を 3 種類の幅全てで衝突させた。両版が**同じ 44 段**でビットごとの復元を行い、23.072 → 0.918 CPU 秒（25.1 倍）。準備した 3 表から完答できなかったため、上の表のように全段を省いた短縮ではない。非零 32,558 項を含む全 202,505 候補を順序付き 4,477,456 個の積と照合した。`tests/sparse_nonnegative_lift_kernels.cpp` に収録。

AVX を全て無効にしたビルドでも、2 次元・1,640・通常係数は 7.250 CPU 秒、3 次元・52・高係数は 5.896 CPU 秒で全出力が一致した。SIMD なしで同じ実時間を期待する必要はない。

再現: `benchmarks/sparse_nonnegative_oblique.cpp` をビルドし、例として `./bench 3 52 117 deterministic normal` を実行する。`normal` を `heavy` にすると総係数の上限、`deterministic` を `default` にすると通常 API で測れる。

補間そのものも独立に測れる。`benchmarks/sparse_nonnegative_interpolation.cpp` の `scattered` は偽候補を含み、`product` は全候補が非零、`proth` は指数範囲の両端を使って 69 ビット体を必須にする。検証用のこのベンチマークは通常 API の桁圧縮・モーメント表を使わない。ネイティブで $K=T=199{,}999$ の全係数を照合した例では、転置積木と 64 ビット体を同じに保ち、レーン積だけをスカラーから SIMD に替えて **16.29 → 4.28 CPU 秒**。ここでの 3.8 倍は SIMD 部分の有無を変えた比較で、上の 3 表による短縮とは別である。

一方、等間隔二列の特定例（各 50,000 項、出力 199,996 項）での強制経路は、同じ入力で 109.261 → 0.232 **実時間秒**。この大差は SIMD 単独の効果ではなく、入力全体で検証した桁圧縮によって 27 段の復元が不要になった効果が大きい。

### 指数集合が同じときの直接法

正規化後の指数の昇順列がどちらも $$e_0,\ldots,e_{n-1}$$ のとき、対 $$(i,j)$$ と $$(j,i)$$ は同じ指数 $$e_i+e_j$$ に寄与する。

係数まで同じなら非対角の積を 2 倍する。係数が異なる場合も、対角積 $$d_i=a_i b_i$$ を先に求めれば、$$i<j$$ の係数は一回の積で求められる。

$$a_i b_j+a_j b_i=(a_i+a_j)(b_i+b_j)-d_i-d_j.$$

括弧の積は入力係数の総和の積以下なので、途中でも 64 ビットに収まる。配列に両方向の組を置く代わりに、対角と非対角の片側だけを生成する。自動選択で既に選んだ密経路は変えず、従来折り畳みに進んでいた入力でもこの直接法が積演算上限に収まれば使う。

### 三桁・四桁への圧縮

一桁・二桁の圧縮で収まらなければ、二入力の指数列に繰り返し現れる大きな間隔から、最大四桁への分解を試す。
各基数 $R$ で、**二入力の下位桁の最大値の和が $R$ 未満**であることを全項について確認する。
下位部分も同じように確認し、上位桁には、詰めた下位部分の**積の指数幅**を掛けて配置する。
どの桁にも桁上がりがないため、詰めてから加算しても、元の指数の和を一意に復元できる。

候補や探索量には上限がある。成功する分解を必ず見つけるわけではない。
$N=n_a+n_b$ とすると、この追加探索は $O(N\log N)$ 時間・$O(N)$ 作業領域。
`automatic` で直接法を使えず、圧縮後の幅も `max_dense_span` 内に収まらなければ、従来どおり折り畳みを試す。
`method=folded` を指定した場合は、この圧縮を試さない。

### 不等間隔の短い区間に分かれる場合

大域的な桁詰めができなくても、各入力を**短い区間の集まり**に分けられることがある。区間の始点に共通の刻みは不要。
`automatic` では、直接法と全体の密経路を選ばなかった場合に限り、少数の短区間へ分けることを試す。
各区間で始点を引いて NTT し、区間対の積には両始点の和を戻す。同じ指数への部分積は加算する。重みは最大三つの法から整数として復元する。
`method=folded` を指定した場合は試さない。選んだ場合、戻り値の `method` は `dense`。

区間数を $$B_a,B_b$$、各区間対を計算する変換長を $$L$$、併合前の非零項数を $$R$$ とする。
入力整列後の計算量は $$O(N+(B_a+B_b+B_aB_b)L\log L+R\log R)$$ 時間、$$O((B_a+B_b)L+R)$$ 領域。
各入力の変換を使い回す。出力区間が互いに離れていれば、区間対だけを並べて項の再整列を省ける。
区間対の数・変換量・部分結果に上限を設け、疎に散った入力では折り畳みに戻る。

各区間の**内部だけに共通の刻み** $$d$$ がある場合も扱える。全入力の差の最大公約数が1でも、区間の始点を引いた差がすべて $$d$$ で割り切れればよい。
通常の短区間に分けられないときに限り、よく現れる隣接差とそれらの最大公約数から、少数の刻みを候補にする。
区間に入れる各項について、差が $$d$$ で割り切れることを確認してから局所添字を割り、部分積を結合するときは $$d$$ を掛け戻す。
適切な候補を必ず見つけるわけではなく、失敗時は従来の折り畳みを使う。

### 係数の倍率だけが異なる区間

短区間ごとに係数の最大公約数を除き、部分積を得た後で両区間の因子を掛け戻す。例えば、同じ並びの係数が区間ごとに別の倍率で繰り返されるとき、全体の最大公約数が1でも、局所的には小さい係数で変換できる。除いた後の係数上界から、使用する NTT の法を選ぶ。

始点を引いた各指数と、因子を除いた各係数を厳密に比較する。両方が一致する区間では、前向き変換を共有する。同じ区間形状の対が十分に多く、保存する係数が合計 $$2^{18}$$ 個以内に収まる場合は、その部分積も再利用する。始点・因子の異なるすべての区間対は個別に出力へ反映する。

実際に異なる形状数を $$U_a,U_b$$、区間対数を $$P=B_aB_b$$ とする。共有できた場合、NTT 部分は $$O((U_a+U_b+U_aU_b)L\log L)$$ 時間。保存を選ばない場合は $$U_aU_b$$ の代わりに $$P$$ とする。部分積の列挙・併合は別途 $$O(PL+P\log P+R\log R)$$ 時間。形状の比較に最悪 $$O((B_a+B_b)L\log(B_a+B_b))$$ 時間を加えるが、形状の整列を試すのは各入力について区間が4,096個以下の場合に限る。倍率や形状に繰り返しがなければ短縮は保証しない。

### 等間隔の列が交互に現れる場合

各入力の指数を、共通の刻み $$d$$ による余りで分ける。余りが異なる列は、元の昇順列では互いに混ざっていてよい。各入力で余りが8種類以下で、余りごとの指数を刻みで詰めると短い区間に収まる場合に使う。

例えば、刻み $$d$$ の二列が $$0$$ と $$r$$ に始まるとき、同じ余りの列ごとに畳み込む。部分積には両列の始点の和を戻す。余り同士の和が $$d$$ 以上でもよく、異なる部分積が同じ指数を作った場合は加算する。各列の係数の共通因子もその列だけから除ける。

よく現れる数項先との指数差を刻みの候補とし、すべての項について余り・列の幅・係数上界を確かめる。各側の列数を $$B_a,B_b$$、変換長を $$L$$、部分積を併合する前の項数を $$R$$ とすると、試した候補の数は定数で、入力整列後は $$O(N+(B_a+B_b+B_aB_b)L\log L+R\log R)$$ 時間。短い区間の経路と同じ NTT を使う。

### ほとんどの指数が一つの等間隔区間に入る場合

各入力から高々8項を除くと、残りの指数が一つの短い区間に同じ刻みで収まる場合も扱う。二つの区間内の項同士は、始点と刻み、係数の共通因子を除いて密な畳み込みをする。それ以外は、少数の例外項から直接積を求めて、同じ指数への寄与を加算する。

これらは `automatic` で既存の直接・全体密・短区間経路を選ばなかった場合にのみ試す。例外項を含む積の総数が `max_pair_products` と入力項数の和の4倍の両方を超えない場合に、二番目の経路を使う。`method=folded` はどちらも試さず、`max_pair_products=0` では例外項の直接積を使わない。新経路の戻り値の `method` は `dense`。

例外を除いた変換長を $$L$$、例外項を含む積の総数を $$P$$ とすると、入力整列後は $$O(N+L\log L+P\log P+T)$$ 時間、$$O(N+L+P+T)$$ 領域。適切な刻みや区間が見つからない場合は従来の折り畳みに戻る。

### 同じ短区間が繰り返され、始点の和も重複する場合

各入力で、始点と係数の共通因子を除くと、すべての短区間が同じ形になるとする。入力を「始点を指数、共通因子を係数にした多項式」と「共通の短区間の多項式」の積に分ける。

短区間対ごとに展開する代わりに、まず始点同士を畳み込んで、同じ始点の和をまとめる。その結果に、共通の短区間同士の積を掛ける。始点の和が重複する入力では、短区間の展開回数を減らせる。違う始点の和から同じ指数ができる場合も、最後に正確に加算する。

`automatic` がこれまでの経路では折り畳みを選ぶ場合に限り、全区間の相対指数・正規化係数の一致を確かめる。始点の直接積は `max_pair_products` と50万の両方を上限とし、展開する項数にも上限を設ける。採用時の `method` は `dense`。条件が合わなければ、元の折り畳みを使う。

始点の積の組数を $$H$$、短区間の変換長を $$L$$、展開した項数を $$R$$ とする。入力整列後は $$O(N+H\log H+L\log L+R\log R)$$ 時間、$$O(N+H+L+R)$$ 領域。展開区間が互いに離れていれば、展開後の再整列は不要で、この部分は $$O(R)$$ 時間。

折り畳みでは指数を小さな素数で割った余りに集め、係数の総和・指数の一次および二次モーメントを計算する。非負係数では加重分散が零のときだけ、零でない項が一つの指数に集まる。バケットの整数平均が分かった後は、その平均からの加重二乗偏差を確認する。整数上界を覆うだけの異なる NTT の法で零と確認し、復元済みの項は次の回から差し引く。非零項をすべて回収するまで、正確な全結果としては返さない。

### 前の折り畳みを再利用する

バケットの係数総和を $C$、商の整数平均を $q$、取り得る商の上限を $H$ とすると、加重二乗偏差は $Cq(H-q)$ 以下。これを覆うだけの法で二乗偏差が 0 なら、そのバケットは一つの指数だけを含む。平均が $0$ または $H$ なら、非負性と一次モーメントだけで分かる。

最大三回分のバケットを保持し、新たに確定した項をすべての保持表から差し引く。前の回では衝突していたバケットも、残り一項になれば追加の NTT なしで復元できる。

次の変換長と法は、各回を独立に復元する従来の手順に合わせる。その手順が復元済みの項を別に記録し、従来のバケット数から次の長さを選んだ後、実際には追加で復元済みの項も同じ表から差し引く。このため、同じ上限と seed で従来が完了できた入力が、この変更だけで `work_limit` になることはない。保持表のバケット総数は最大 $$640\times 1024$$。この上限とは別に、復元済みの列や変換用の作業領域を使う。大きな変換では従来の低メモリ経路に戻る。

### 係数がすべて 1 のときの二項復元

入力ごとの共通因子を除いたあと、両入力の係数がすべて 1 なら、係数の総和が 2 のバケットは「係数 2 の一項」か「係数 1 の二項」。二つの商を $$q_1,q_2$$ とし、同じ商を二度数える場合も含める。

一次モーメントから $$S=q_1+q_2$$ を得る。$$q_0=\lfloor S/2\rfloor$$、$$D=(q_1-q_0)^2+(q_2-q_0)^2$$ とすると、
$$(q_1-q_2)^2=2D-(S\bmod 2)^2.$$
取り得る商の上限から $$D$$ の範囲を決め、保持表の複数の法から整数として復元する。整数平方根と偶奇を確認して二項を求める。商が同じなら係数 2 の一項にする。

この経路は二入力が異なり、入力項数の積が `max_output` の 4 倍以下のときに試す。この判定は速度のための選択で、正しさの条件ではない。従来の折り畳み長の選択には一項として直接確認できたバケットだけを使い、二項復元は保持表を使う実際の復元にだけ加える。

### 自己畳み込みで偶数係数を利用する

共通因子を除いた係数がすべて 1 で、同じ多項式を二乗する場合は、対角以外の組 $$(i,j)$$ と $$(j,i)$$ が同じ指数に寄与する。対角の指数 $$2e_i$$ が一つも入らないバケットでは、各指数の係数が偶数になる。復元済みの項を差し引いても、この性質は変わらない。

このバケットの残りの係数総和が 4 なら、係数 4 の一項か、係数 2 の二項のどちらか。一次・二次モーメントの重みを 2 で割り、上の二項復元を適用する。法の選び方と試行上限は従来どおり。対角の有無はビット列に記録する。入力項数の積が `max_output` の 4 倍を超える場合や、共通因子を除いても係数が 1 にそろわない場合には、この経路を使わない。

### 基本の係数より大きい項が少数だけある場合

自動選択で折り畳みに進んだとき、係数をすべて 1 に置き換えた多項式を $$A_0,B_0$$ とする。正の係数しか持たないので、$$A_0B_0$$ と $$AB$$ の非零指数は同じ。

最小の係数をそれぞれ $$a_0,b_0$$ とすると、次の二つの補正だけを直接足せばよい。

$$AB=a_0b_0A_0B_0+(A-a_0A_0)B+a_0A_0(B-b_0B_0).$$

通常の折り畳みで使うバケットの選び方は非零指数で決まる。保持表の法は、復元が進んだ後の一項も判定できるだけ確保する。従来の経路で上限内に完了した入力について、折り畳み回数と最大変換長を増やさない。ただし各回に使う NTT の法の個数は変わり得る。

補正に必要な組数 $$P$$ が上限内に収まる場合だけ選ぶ。補正には $$O(P\log T)$$ 時間を加える。`max_pair_products=0` の場合や、折り畳みを明示指定した場合は従来の経路を使う。

$$T$$ は $$n_a n_b$$ になることがあり、全項を出すだけで $$\Omega(T)$$ 時間が必要。圧縮できる入力では約 20 万項を短時間で処理できるが、広い指数域に散って折り畳みを要する場合には同じ保証はない。この折り畳み段階は試行上限付きで、研究上の期待 $$O(T\log T)$$ を主張しない。

## 実測・検証

Xeon Platinum 8573C の 1 コア、GCC 14、`-O3 -march=native` の一例。整列・圧縮・復元を含む。

| 入力の形 | 非零出力 | 所要時間 |
|---|---:|---:|
| 連続した指数・係数 1 | 199,999 | 0.070〜0.097 秒（既存の 64 ビット剰余版は 0.191〜0.257 秒） |
| 大きく離れた二桁の格子 | 198,801 | 0.089 秒 |
| 一方が 1 項・他方が広い指数域 | 200,000 | 0.042 秒 |
| 広い指数域の独立した乱数揺らぎ、400 項 × 500 項 | 200,000 | 0.00093 秒（直接法） |
| 二桁では圧縮できない三桁の格子 | 197,823 | 三桁の圧縮後は 0.067 秒（下表の再計測） |
| 二桁の格子で折り畳みを強制 | 198,801 | 1.04 秒（AVX2）、同じ入力でスカラー版は 3.80 秒 |

### 三桁・四桁圧縮の再計測

GCC 14.2、`-O3 -march=native`、同じ Xeon Platinum 8573C のコアに固定し、版を交互に実行した。
比較元はヘッダ blob `b8fff730`（#399 公開版）。秒は整列・判定・畳み込み・出力を含むスレッド CPU 時間の中央値。
上から2行は7回ずつ、残りは5回ずつ。最大 RSS は入力と照合用データを含むプロセス全体の中央値。

| 入力（再現ケース） | 非零出力 | 旧版 → 今回の CPU 秒 | 旧版 → 今回の RSS (MiB) |
| --- | ---: | ---: | ---: |
| 旧版の三桁格子 (`general`) | 197,823 | 0.984 → 0.0674 | 38.5 → 13.5 |
| 別に作った四桁格子 (`four`) | 238,602 | 1.027 → 0.0699 | 37.6 → 14.3 |
| 同じ四桁格子、係数が大きい (`four-mass`) | 238,602 | 1.260 → 0.171 | 37.6 → 16.1 |
| 三桁格子の入力1項だけを移動 (`moved`) | 223,863 | 0.894 → 0.129 | 38.7 → 23.1 |
| 広い乱数指数・総係数がほぼ 64 ビット上限、直接法なし (`random-mass`) | 196,980 | 1.439 → 1.410 | 34.1 → 34.1 |
| 二桁格子で折り畳みを強制 (`forced`) | 198,801 | 0.537 → 0.559 | 32.6 → 32.8 |

再現コードは `benchmarks/sparse_nonnegative_mixed_radix.cpp`。たとえば引数 `general` で旧版の三桁格子を実行する。
最初の4行は折り畳みから密経路に変わった。最後の2行は引き続きそれぞれ14回・4回の折り畳みで、短縮は保証しない。
すべての出力項を、桁ごとの愚直な積や独立の直接積と照合した。

### 局所的に密な入力の再計測

GCC 14.2 `-O3 -march=native`、Xeon Platinum 8573C の同一コアで版を交互に5回ずつ実行した、関数全体の実時間中央値。
比較元は三・四桁対応版（ヘッダ blob `bd50ca75`）。入力生成と独立照合は計測外。

| 再現ケース | 非零出力 | 旧版 → 今回（秒） | 旧版 → 今回の RSS (MiB) |
| --- | ---: | ---: | ---: |
| 不等間隔の短区間（`jitter 202612230017`） | 199,584 | 1.086 → 0.0156 | 34.3 → 9.75 |
| 同じ区間、総係数が約 $$1.4\times 10^{19}$$（`mass 202612230017`） | 199,584 | 1.264 → 0.0316 | 34.3 → 9.75 |
| 別シードの短区間（`jitter 1107417826001`） | 199,584 | 0.963 → 0.0170 | 34.3 → 9.75 |
| 別シード、係数が大きい（`mass 178119071246`） | 199,584 | 1.304 → 0.0335 | 34.4 → 9.75 |
| 短区間を持たない散乱入力（`scatter 178119071246`） | 197,800 | 1.105 → 1.039 | 34.0 → 34.0 |

再現コードは `benchmarks/sparse_nonnegative_local_tiles.cpp`。最初の4行は従来の大域桁詰めで収まらず、折り畳みから短区間ごとの密経路に切り替わった例。
最後の行は両版とも同じ14回の折り畳みであり、短区間法による高速化ではない。結果を独立な区間内の愚直積と併合、または全対の愚直積で照合した。

### 区間ごとの刻みを除いた再計測

比較元は短区間対応版（ヘッダ blob `c6f8fa2e`）。同じコア・コンパイル条件で5回ずつ交互に実行した実時間の中央値。
開いた間隔の中では刻みが1,000,000,007。区間の始点は不等間隔で、全入力に共通の刻みはない。非零出力は各199,584項。

| 再現ケース | 旧版 → 今回（秒） |
| --- | ---: |
| `stride 202612230017` | 0.901 → 0.0155 |
| 別シード `stride 1107417826001` | 0.876 → 0.0159 |
| 係数が大きい `stride-mass 202612230017` | 1.128 → 0.0287 |
| 別シード・係数が大きい `stride-mass 178119071246` | 1.111 → 0.0292 |

同じ再現コードの散乱入力は両版とも14回の折り畳みで、短区間法による短縮はない。刻み1の既存の短区間経路はそのまま。

### 折り畳み自体の再計測

指数のバケット番号を各回で一度求め、NTT の複数の法で使い回す。AVX2 では、固定乗数との整数剰余積と小さな段をまとめて処理する。
逆変換の回転因子は前向き変換が済んだ領域を再利用する。カーネルだけを比較した下表では、折り畳みの法の選び方、試行回数の決め方、厳密な復元条件を変えていない。
下表は初期の AVX2 公開版（blob `b8fff730`）から、同じ Xeon コアで3回ずつ交互に実行した実時間の中央値。すべて `folded` を指定した。

| 再現ケース | 非零出力 | 旧版 → 今回（秒） | 折り畳み回数 |
| --- | ---: | ---: | ---: |
| 二桁の格子 `fold`（大きい方） | 198,801 | 0.521 → 0.351 | 4 → 4 |
| 三桁の格子 `general-forced` | 197,823 | 0.865 → 0.628 | 5 → 5 |
| 不等間隔の短区間 `jitter 202612230017 --folded` | 199,584 | 0.888 → 0.714 | 11 → 11 |
| 同じ区間、係数が大きい `mass 202612230017 --folded` | 199,584 | 1.152 → 0.984 | 11 → 11 |
| 初期の折り畳みの法に揃う入力 `primebad` | 200,000 | 0.774 → 0.519 | 3 → 3 |

`fold`・`general-forced` は `benchmarks/sparse_nonnegative_convolution.cpp`、それ以外は `benchmarks/sparse_nonnegative_local_tiles.cpp`。
出力を全項照合した。折り畳み一般に同じ倍率や時間を保証しない。

専用の疎畳み込みの Library Checker 問題ではなく、独立な愚直解との比較を主検証とする。公開されている通常畳み込みの入力のうち、総和制約を満たす 19 ケースも、3 経路すべてで公式出力のハッシュと一致した。法での折り返しを要し、総和制約を超えるケースは対象外。

### 保持表による復元の再計測

同じ Xeon コアで GCC 14.2、`-O3 -march=native`。比較元は #404 と同じ折り畳みカーネル（ヘッダ blob `8d4be9c4`）。全行で `method=folded` を指定し、版を交互に実行した。上から3行は5回ずつ、残りは3回ずつ。CPU 時間には正規化から整列済みの結果までを含み、入力生成と独立照合は含まない。

| 再現ケース | 非零出力 | 旧版 → 今回（CPU秒） | 折り畳み回数 | 最大 RSS (MiB) |
| --- | ---: | ---: | ---: | ---: |
| 広い乱数指数（`random`） | 196,980 | 0.879 → 0.432 | 14 → 8 | 34.4 → 38.0 |
| 別シード・より広い乱数指数（`random-fresh`） | 196,213 | 0.851 → 0.385 | 14 → 8 | 34.4 → 37.7 |
| 総係数がほぼ 64 ビット上限（`random-mass`） | 196,980 | 1.177 → 0.581 | 14 → 8 | 34.5 → 42.6 |
| 三桁格子を折り畳む（`general`） | 197,823 | 0.652 → 0.532 | 5 → 3 | 39.1 → 42.0 |
| 二桁格子を折り畳む（`forced`） | 198,801 | 0.460 → 0.406 | 4 → 3 | 33.2 → 38.3 |
| 初回の法に沿う指数が多い（`random-prime`） | 196,980 | 0.772 → 0.389 | 15 → 9 | 34.5 → 37.9 |
| 折り畳みで衝突しやすい短い出力（`aligned`） | 3,961 | 0.00669 → 0.00271 | 7 → 2 | 10.4 → 10.4 |
| 小さい入力（`random-tiny`） | 255 | 0.000456 → 0.000465 | 6 → 5 | 10.4 → 10.4 |

再現コードは `benchmarks/sparse_nonnegative_fold_retention.cpp`。広く散った約20万項の3例では約2倍だが、小さい例では短縮せず、二桁格子の差も小さい。RSS は照合用のデータを含むプロセス全体の中央値。全項を独立した直接積または桁ごとの積と照合した。

### 区間ごとの倍率・形状を再利用した再計測

比較元は保持表対応版（ヘッダ blob `697aad04`）。上と同じ Xeon コアと GCC 14.2 `-O3 -march=native` を使い、旧版・倍率除去のみ・形状の再利用も含む版を交互に実行した。関数全体の実時間で、上から4行は5回、残りは3回の中央値。生成と独立照合は計測外。

| 再現ケース | 非零出力 | 旧版 → 倍率除去のみ → 形状も再利用（秒） |
| --- | ---: | ---: |
| 係数が大きい、同じ形の短区間（`profile 202612230017`） | 199,500 | 0.460 → 0.00730 → 0.00298 |
| 別シード、局所刻みが1,000,000,007（`profile-stride 178119071246`） | 199,500 | 0.503 → 0.00937 → 0.00548 |
| 別シード、係数が大きい（`profile 1107417826001`） | 199,500 | 0.406 → 0.00580 → 0.00263 |
| 係数が小さい、旧版も短区間法（`profile-light 202612230017`） | 199,500 | 0.00813 → 0.00602 → 0.00270 |
| 形状の異なる短区間（`jitter 202612230017`） | 199,584 | 0.0148 → 0.0164 → 0.0151 |
| 広く散った入力、直接法なし（`scatter 178119071246`） | 197,800 | 0.324 → 0.362 → 0.327 |

最初の3行は入力1,100項と1,045項。倍率を除くだけでも単一法の短区間経路へ切り替わり、プロセス最大 RSS は約42〜43 MiB から10.8 MiBに減った。形状が異なる場合や散乱入力はほぼ変わらない。散乱入力では3版とも折り畳み8回。再現コードは `benchmarks/sparse_nonnegative_tile_profiles.cpp`。全項を独立な区間内の積と併合、または直接積により照合した。

### 係数 1 の二項復元の再計測

同じ Xeon コアで GCC 14.2、`-O3 -march=native`。保持表と同じ CPU 時間・RSS の測り方で、#405 と同じ折り畳み経路と交互に3回ずつ比較した。全行 `method=folded`。`benchmarks/sparse_nonnegative_fold_retention.cpp` に同じ引数を渡せる。

| 再現ケース | 非零出力 | 旧版 → 今回（CPU秒） | 折り畳み回数 | 最大 RSS (MiB) |
| --- | ---: | ---: | ---: | ---: |
| 広い乱数指数・係数 1（`random-unit`） | 196,980 | 0.353 → 0.180 | 8 → 7 | 37.2 → 21.7 |
| 別シード（`random-unit-fresh`） | 196,980 | 0.312 → 0.193 | 8 → 7 | 37.2 → 21.7 |
| 同じ多項式の積（`random-unit-square`） | 196,878 | 0.259 → 0.261 | 7 → 7 | 34.8 → 34.8 |
| 積の組数が多い二桁格子（`forced`） | 198,801 | 0.336 → 0.336 | 3 → 3 | 38.3 → 38.3 |
| 一般の係数（`random`） | 196,980 | 0.352 → 0.352 | 8 → 8 | 38.0 → 38.1 |

最初の2行が二項復元の対象。残りは従来の復元手順を使う。この二項復元だけでは、一般の係数や自己畳み込みに同じ短縮はない。すべての出力項を独立の積と照合した。

### 自己畳み込みの偶数係数を利用した再計測

同じ Xeon コア、GCC 14.2 の `-O3 -march=native`。二項復元版と比較し、版を交互に実行した。上から5行は3回ずつ、残りは7回ずつ。`auto-square` と `auto-square-fresh` は既定の `automatic` のまま。入力は各1,001項。当時の両版では順序付きの積1,002,001個が上限を超えて折り畳みを選んだ。現版では三角の直接法が501,501個で収まるため既定ではそちらを選ぶ。同じデータを折り畳むときはベンチマークに `--folded` を加える。残りの行では `folded` を指定した。

| 再現ケース | 非零出力 | 旧版 → 今回（CPU秒） | 折り畳み回数 | 最大 RSS (MiB) |
| --- | ---: | ---: | ---: | ---: |
| 既定の自己畳み込み（`auto-square`） | 501,501 | 1.407 → 0.336 | 12 → 7 | 68.2 → 41.3 |
| 別シード（`auto-square-fresh`） | 501,501 | 1.315 → 0.337 | 12 → 7 | 68.7 → 41.3 |
| 係数 1 を折り畳む（`random-unit-square`） | 196,878 | 0.225 → 0.150 | 7 → 6 | 34.8 → 24.9 |
| 別シード（`random-unit-square-fresh`） | 197,506 | 0.228 → 0.149 | 7 → 6 | 34.8 → 24.9 |
| 異なる二入力の係数 1（`random-unit`） | 196,980 | 0.166 → 0.165 | 7 → 7 | 21.7 → 21.7 |
| 一般の係数の自己畳み込み（`random-weighted-square`） | 196,878 | 0.246 → 0.245 | 7 → 7 | 33.4 → 33.4 |
| 積の組数が多い二桁格子（`forced`） | 198,801 | 0.305 → 0.300 | 3 → 3 | 38.3 → 38.3 |
| 一般の係数（`random`） | 196,980 | 0.318 → 0.309 | 8 → 8 | 38.1 → 38.1 |

再現コードは `benchmarks/sparse_nonnegative_fold_retention.cpp`。最初の2行では最大の変換長も1,048,576から524,288に縮んだ。すべての出力項を独立の積と照合した。その他の対照では回数や RSS はほぼ変わらず、同じ短縮は保証しない。

### 交互の等間隔列・少数の例外項の再計測

比較元は自己畳み込みの偶数復元版（ヘッダ blob `ce3ca225`）。同じ Xeon コアで GCC 14.2 `-O3 -march=native` を使い、版を交互に実行した。上から7行は3回ずつ、対照の2行は7回ずつの実時間中央値。入力生成と独立照合は計測外。

| 再現ケース | 非零出力 | 旧版 → 今回（秒） |
| --- | ---: | ---: |
| 等間隔区間に例外3項（`raw 202612230131`） | 200,008 | 0.369 → 0.0338 |
| 刻みあり・係数が大きい例外付き（`heavy-stride 178119071246`） | 200,008 | 0.519 → 0.0508 |
| 別シードの例外付き（`raw 1107417826001`） | 200,008 | 0.457 → 0.0382 |
| 二列が交互に現れ、繰り上がりあり（`carry 202612230321`） | 199,996 | 0.379 → 0.0589 |
| 別シード、広い刻み（`wide 178119071246`） | 199,996 | 0.542 → 0.0601 |
| 二列、係数が大きい（`mass 1107417826001`） | 199,996 | 0.504 → 0.0596 |
| 三列（`triple 178119071246`） | 199,989 | 0.286 → 0.0558 |
| 各入力に例外1項、従来も密経路（`one 202612230131`） | 200,000 | 0.123 → 0.128 |
| 広く散った指数、引き続き折り畳み（`scatter 202612230131`） | 196,249 | 0.168 → 0.168 |

上から7行は折り畳みから密経路へ切り替わった。例えば広い刻みの二列で、プロセス最大 RSS の中央値は約42.5 MiBから15.0 MiBに減った。他の形に同じ短縮は保証しない。全項を独立な区間内の積と併合、または直接積と照合した。

再現コードは `benchmarks/sparse_nonnegative_dense_outliers.cpp` と `benchmarks/sparse_nonnegative_residue_ladders.cpp`。

### 繰り返しの始点を先にまとめた再計測

比較元は等間隔列・例外項対応版（ヘッダ blob `360b65c5`）。同じ Xeon コア、GCC 14.2 `-O3 -march=native` で版を交互に3回ずつ実行した関数全体の実時間中央値。独立な始点の積・短区間の積を使って全項を照合した。

| 再現ケース | 非零出力 | 旧版 → 今回（秒） | 最大 RSS (MiB) |
| --- | ---: | ---: | ---: |
| 同じ形の短区間を510個前後並べる（`repeat 202612230506`） | 188,046 | 0.362 → 0.0242 | 45.4 → 16.6 |
| 別シード、さらに広い間隔（`far 178119071246`） | 174,654 | 0.292 → 0.0184 | 46.6 → 15.1 |
| 係数の大きい区間を含む（`mass 1107417826001`） | 188,046 | 0.363 → 0.0203 | 48.8 → 16.7 |
| 1項の係数を変更し形を崩した場合（`different 202612230506`） | 188,046 | 0.286 → 0.298 | 45.6 → 45.6 |

最初の3行だけが新経路を使う。最後の行は両版とも3回の折り畳みで、交互に実行した比の中央値は約0.98倍。再現コードは `benchmarks/sparse_nonnegative_factored_origins.cpp`。始点の和が広く散る入力や、形の異なる入力に同じ短縮はない。

### 指数集合が同じ直接法の再計測

Xeon Platinum 8573C の同一コア、GCC 14.2 の `-O3 -mavx2 -DNDEBUG`。比較元は #415 のヘッダ `dbd9e0fa`。版を交互に実行し、関数全体の CPU 時間の中央値を取った。入力生成・独立照合は計測外。

| ケース | 出力項数 | 旧版 → 三角の直接法（CPU秒） |
| --- | ---: | ---: |
| 同じ多項式、既定上限（3回ずつ） | 501,501 | 1.476 → 0.0407 |
| 同じ多項式、上限を緩めた旧直接法と比較（3回ずつ） | 501,501 | 0.0812 → 0.0392 |
| 指数集合は同じで係数が異なる、上限を緩めた旧直接法と比較（3回ずつ） | 501,501 | 0.0780 → 0.0384 |

再現コードは `benchmarks/sparse_nonnegative_fold_retention.cpp` の `triangle-sq` と `triangle-shared`。既定上限と区別して順序付きの直接法を比べるときは旧版にも `--direct-relaxed` を加える。既定の自己畳み込みで大きく短縮したのは、折り畳み12回から直接に切り替わったため。指数集合が異なる散乱入力は 0.350 → 0.358 秒（5回ずつ）で、同じ折り畳みだった。

`triangle-above-cap` は1,415項、積1,001,820個で上限を超えるため、この版でも折り畳み13回で998,660項を復元する。その他の小さい入力や密に詰められる入力に、同じ短縮は保証しない。すべての出力項を独立の順序付きの積と照合した。

### 係数の例外を分けた折り畳みの再計測

比較元は指数集合が同じときの直接法を加えた #416（ヘッダ `4495d466`）。GCC 14.2 の `-O3 -mavx2 -DNDEBUG`、同じ Xeon コアで二条件・二版を入れ替えながら各5回実行した関数全体の CPU 時間の中央値。入力生成と全項の独立照合は計測外。

| 入力（各1,421項、既定の自動選択） | 出力項数 | #416 → 係数補正対応（CPU秒） | 折り畳み回数 |
| --- | ---: | ---: | ---: |
| 一部だけ係数が大きい（`exception-cap`） | 195,748 | 0.494 → 0.390 | 6 → 6 |
| 総係数が64ビットの上限に近い（`exception-cap-mass`） | 195,748 | 0.727 → 0.363 | 7 → 6 |

指数は広い範囲に散らばり、積の組数は両入力が仮に同じ指数集合でも1,010,331で、直接法の既定上限を超える。両版とも実際に折り畳みを選んだ。再現コードは `benchmarks/sparse_nonnegative_fold_retention.cpp`。積演算上限を20,000に下げた散乱入力（`exception-varied`、200,256項）では補正を使わず、同じ8回の折り畳みで 0.358 → 0.343 秒だった（各3回）。`exception-distinct` も同じ20,000の設定であり、既定設定の比較ではない。

別の上限付き比較では2,149入力を独立な順序付きの積と照合した。#416で完了した589入力はすべて同じ出力で、折り畳み回数と最大変換長は増えなかった。

## 参考

- [Bringmann, Fischer, Nakos: Deterministic and Las Vegas Algorithms for Sparse Nonnegative Convolution](https://arxiv.org/abs/2107.07625) のモーメントによる 1 項の判定。
- [Jin, Xu: Shaving Logs via Large Sieve Inequality](https://arxiv.org/abs/2403.20326) は別の理論上のアルゴリズムで、word RAM における期待 $$O(T\log T)$$ を示す。
