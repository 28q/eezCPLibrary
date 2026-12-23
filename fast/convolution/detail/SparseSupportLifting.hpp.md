---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/convolution/detail/SparseProthPolynomial.hpp
    title: fast/convolution/detail/SparseProthPolynomial.hpp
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
    path: benchmarks/sparse_nonnegative_residue_ladders.cpp
    title: benchmarks/sparse_nonnegative_residue_ladders.cpp
  - icon: ':warning:'
    path: benchmarks/sparse_nonnegative_tile_profiles.cpp
    title: benchmarks/sparse_nonnegative_tile_profiles.cpp
  - icon: ':warning:'
    path: fast/convolution/SparseNonnegativeConvolution.hpp
    title: "\u975E\u8CA0\u6574\u6570\u4FC2\u6570\u306E\u758E\u306A\u7573\u307F\u8FBC\
      \u307F"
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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseSupportLifting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/SparseSupportLifting.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/SparseSupportLifting.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseSupportLifting.hpp.html\n\
    // Deterministic output-sensitive multiplication; BFN, SODA 2022, sections 3.1\
    \ and 3.3.\n#line 2 \"fast/convolution/detail/SparseProthPolynomial.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseProthPolynomial.hpp.html\n\
    // Internal arithmetic for deterministic interpolation on arbitrary uint64_t indices.\n\
    // Coefficients of every polynomial are stored in ascending degree.\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::fast::sparse_proth_detail {\n\
    using U128 = __uint128_t;\nstruct F {\n    static constexpr U128 P = (U128(25)\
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
    \        return raw(x>=P ? x-P : x);\n    }\n    constexpr F& operator+=(F b)\
    \ { return *this=*this+b; }\n    constexpr F& operator-=(F b) { return *this=*this-b;\
    \ }\n    constexpr F& operator*=(F b) { return *this=*this*b; }\n    constexpr\
    \ F pow(U128 n) const {\n        F x=*this, y(1);\n        while(n) { if(n & 1)\
    \ y*=x; n>>=1; if(n) x*=x; }\n        return y;\n    }\n    constexpr F inv()\
    \ const {\n        if(!v) throw std::domain_error(\"zero has no inverse\");\n\
    \        return pow(P-2);\n    }\n};\nstatic_assert(F(3).pow((F::P-1)/2) == -F(1));\n\
    static_assert(F::root().pow(U128(1)<<63) == -F(1));\nusing Poly=std::vector<F>;\n\
    \ninline const Poly& ntt_roots(std::size_t n) {\n    // Bit-reversal DIF/DIT twiddles,\
    \ shared within one thread. Cache grows only\n    // to the largest transform\
    \ length this thread has actually requested.\n    static thread_local Poly roots{F(0),F(1)};\n\
    \    if(roots.size()<n) {\n        const std::size_t old=roots.size();\n     \
    \   roots.resize(n);\n        for(std::size_t m=old;m<n;m*=2) {\n            const\
    \ unsigned lg=unsigned(std::bit_width(m));\n            const F w=F::root().pow(U128(1)<<(64-lg));\n\
    \            for(std::size_t j=m/2;j<m;++j) {\n                roots[2*j]=roots[j];\
    \ roots[2*j+1]=roots[j]*w;\n            }\n        }\n    }\n    return roots;\n\
    }\n\ninline void ntt(Poly& a, bool inverse) {\n    const std::size_t n=a.size();\n\
    \    if(!std::has_single_bit(n)) throw std::invalid_argument(\"expected a power\
    \ of two\");\n    if(n==1) return;\n    const auto& r=ntt_roots(n);\n    if(inverse)\
    \ std::reverse(a.begin()+1,a.end());\n    for(std::size_t i=1,j=0;i<n;++i) {\n\
    \        std::size_t k=n/2;\n        for(;j&k;k/=2) j^=k;\n        j^=k;\n   \
    \     if(i<j) std::swap(a[i],a[j]);\n    }\n    for(std::size_t m=1;m<n;m*=2)\
    \ {\n        for(std::size_t i=0;i<n;i+=2*m)\n            for(std::size_t j=0;j<m;++j)\
    \ {\n                F x=a[i+j],y=a[i+j+m]*r[m+j];\n                a[i+j]=x+y;\
    \ a[i+j+m]=x-y;\n            }\n    }\n    if(inverse) {\n        const F inv_n=F::raw(F::P-(F::P-1)/n);\n\
    \        for(F& x:a) x*=inv_n;\n    }\n}\n\ninline Poly mul(const Poly& a, const\
    \ Poly& b) {\n    if(a.empty() || b.empty()) return {};\n    const std::size_t\
    \ mx=a.max_size();\n    if(a.size()>mx-(b.size()-1)) throw std::length_error(\"\
    polynomial too long\");\n    const std::size_t k=a.size()+b.size()-1;\n    if(std::min(a.size(),b.size())<=20)\
    \ {\n        Poly c(k);\n        for(std::size_t i=0;i<a.size();++i)\n       \
    \     for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n        return c;\n\
    \    }\n    // vector<F>::max_size is well below the highest representable bit.\n\
    \    const std::size_t n=std::bit_ceil(k);\n    if(n>mx) throw std::length_error(\"\
    transform too long\");\n    Poly x=a,y=b; x.resize(n); y.resize(n);\n    ntt(x,false);\
    \ ntt(y,false);\n    for(std::size_t i=0;i<n;++i) x[i]*=y[i];\n    ntt(x,true);\
    \ x.resize(k); return x;\n}\n\n// Return the first n coefficients of 1/f. n=0\
    \ is allowed.\ninline Poly inv_series(const Poly& f, std::size_t n) {\n    if(!n)\
    \ return {};\n    if(f.empty() || !f[0].v) throw std::domain_error(\"series inverse\
    \ needs an invertible constant\");\n    Poly g{f[0]==F(1)?F(1):f[0].inv()};\n\
    \    while(g.size()<n) {\n        const auto m=std::min(n,2*g.size());\n     \
    \   Poly prefix(f.begin(),f.begin()+std::min(f.size(),m));\n        Poly err=mul(prefix,g);\
    \ err.resize(m);\n        // Only the high half of 2-f*g is needed; the low half\
    \ is exactly 1.\n        Poly e(err.begin()+g.size(),err.end());\n        Poly\
    \ high=mul(g,e);\n        const auto old=g.size(); g.resize(m);\n        for(std::size_t\
    \ i=old;i<m;++i) g[i]=-high[i-old];\n    }\n    return g;\n}\n\n// a modulo a\
    \ monic b; the returned vector has degree < deg(b) (not trimmed).\ninline Poly\
    \ rem(const Poly& a, const Poly& b) {\n    if(b.empty() || b.back()!=F(1)) throw\
    \ std::invalid_argument(\"expected a monic divisor\");\n    if(a.size()<b.size())\
    \ return a;\n    const std::size_t d=b.size()-1;\n    if(!d) return {};\n    const\
    \ auto qn=a.size()-d;\n    if(d<=20 || qn<=20) {\n        Poly r=a;\n        for(std::size_t\
    \ i=r.size();i-- > d;) {\n            const F q=r[i];\n            for(std::size_t\
    \ j=0;j<d;++j) r[i-d+j]-=q*b[j];\n        }\n        r.resize(d); return r;\n\
    \    }\n    Poly ar(a.rbegin(),a.rbegin()+qn);\n    Poly br(b.rbegin(),b.rbegin()+std::min(qn,b.size()));\n\
    \    Poly q=mul(ar,inv_series(br,qn));\n    q.resize(qn); std::reverse(q.begin(),q.end());\n\
    \    Poly r=mul(q,b); r.resize(d);\n    for(std::size_t i=0;i<d;++i) r[i]=a[i]-r[i];\n\
    \    return r;\n}\n} // namespace eez::fast::sparse_proth_detail\n#line 6 \"fast/convolution/detail/SparseSupportLifting.hpp\"\
    \n#include <array>\n#line 10 \"fast/convolution/detail/SparseSupportLifting.hpp\"\
    \n#include <limits>\n#include <queue>\n#include <utility>\n#line 14 \"fast/convolution/detail/SparseSupportLifting.hpp\"\
    \n\nnamespace eez::fast::sparse_lift_detail {\nusing sparse_proth_detail::F;\n\
    using sparse_proth_detail::Poly;\nusing sparse_proth_detail::mul;\nusing sparse_proth_detail::rem;\n\
    using sparse_proth_detail::inv_series;\nusing S = std::size_t;\nusing U = std::uint64_t;\n\
    using W = __uint128_t;\n\ninline F node(U e) {\n    static const auto powers=[]\
    \ {\n        std::array<F,64> v{}; v[0]=F::root();\n        for(S i=1;i<v.size();++i)\
    \ v[i]=v[i-1]*v[i-1];\n        return v;\n    }();\n    F r(1);\n    while(e)\
    \ { r*=powers[std::countr_zero(e)]; e&=e-1; }\n    return r;\n}\n\ntemplate<class\
    \ Term>\nstd::pair<Poly,Poly> generating(const std::vector<Term>& xs,S l,S r)\
    \ {\n    // numerator / denominator = sum c_i / (1 - root^i X).\n    if(r-l==1)\
    \ return {{F(xs[l].coefficient)}, {F(1),-node(xs[l].exponent)}};\n    const S\
    \ m=l+(r-l)/2;\n    auto [al,bl]=generating(xs,l,m);\n    auto [ar,br]=generating(xs,m,r);\n\
    \    Poly a=mul(al,br),b=mul(ar,bl);\n    for(S i=0;i<a.size();++i) a[i]+=b[i];\
    \ // both lengths are r-l\n    return {std::move(a),mul(bl,br)};\n}\n\ntemplate<class\
    \ Term>\nPoly moments(const std::vector<Term>& xs,S n) {\n    auto [a,b]=generating(xs,0,xs.size());\n\
    \    Poly f=mul(a,inv_series(b,n)); f.resize(n);\n    return f;\n}\n\n// Monic\
    \ product tree for P=prod(X-r_i), shared by numerator and P' evaluation.\nstruct\
    \ Tree {\n    static constexpr S leaf=16;\n    struct Block { S l,r,left=0,right=0;\
    \ Poly p; };\n    const Poly& roots;\n    std::vector<Block> blocks;\n    explicit\
    \ Tree(const Poly& rs) : roots(rs) { build(0,rs.size()); }\n    S build(S l,S\
    \ r) {\n        const S at=blocks.size();\n        blocks.push_back({l,r,0,0,{}});\n\
    \        if(r-l<=leaf) {\n            Poly p{F(1)};\n            for(S i=l;i<r;++i)\
    \ p=mul(p,Poly{-roots[i],F(1)});\n            blocks[at].p=std::move(p);\n   \
    \     } else {\n            const S m=l+(r-l)/2;\n            const S a=build(l,m),\
    \ b=build(m,r);\n            blocks[at].left=a; blocks[at].right=b;\n        \
    \    blocks[at].p=mul(blocks[a].p,blocks[b].p);\n        }\n        return at;\n\
    \    }\n    static F horner(const Poly& p,F x) {\n        F v(0);\n        for(S\
    \ i=p.size();i-->0;) v=v*x+p[i];\n        return v;\n    }\n    void eval(S at,const\
    \ Poly& f,const Poly& d,Poly& vals,Poly& deriv) const {\n        const auto& b=blocks[at];\n\
    \        if(b.r-b.l<=leaf) {\n            for(S i=b.l;i<b.r;++i) { vals[i]=horner(f,roots[i]);\
    \ deriv[i]=horner(d,roots[i]); }\n        } else {\n            for(S j:{b.left,b.right})\
    \ eval(j,rem(f,blocks[j].p),rem(d,blocks[j].p),vals,deriv);\n        }\n    }\n\
    };\n\ntemplate<class Term>\nstd::vector<Term> interpolate(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                              const std::vector<U>&\
    \ support) {\n    const S n=support.size();\n    Poly c=moments(a,n), v=moments(b,n);\n\
    \    for(S i=0;i<n;++i) c[i]*=v[i]; // (A*B)(g^i)\n    for(S i=0;i<n;++i) v[i]=node(support[i]);\n\
    \    Tree tree(v);\n    const auto& p=tree.blocks.front().p;\n    Poly q=mul(c,Poly(p.rbegin(),p.rend()));\
    \ q.resize(n);\n    std::reverse(q.begin(),q.end());\n    Poly d(n); for(S i=1;i<=n;++i)\
    \ d[i-1]=F(U(i))*p[i];\n    Poly den(n);\n    tree.eval(0,q,d,c,den);\n    //\
    \ Each desired coefficient is q(r_i) / P'(r_i); use one field inverse.\n    Poly\
    \ prefix(n);\n    F product(1);\n    for(S i=0;i<n;++i) { prefix[i]=product; product*=den[i];\
    \ }\n    F inv=product.inv();\n    for(S i=n;i-->0;) {\n        c[i]*=inv*prefix[i];\
    \ inv*=den[i];\n    }\n    std::vector<Term> out;\n    for(S i=0;i<n;++i) if(c[i].v)\
    \ {\n        // Nonnegative coefficients sum to at most UINT64_MAX < P.\n    \
    \    if(c[i].v>std::numeric_limits<U>::max()) throw std::logic_error(\"sparse\
    \ support lift coefficient\");\n        out.push_back({support[i],U(c[i].v)});\n\
    \    }\n    return out;\n}\n\ntemplate<class Term>\nstd::vector<Term> shifted(const\
    \ std::vector<Term>& a,unsigned h) {\n    std::vector<Term> v; v.reserve(a.size());\n\
    \    for(auto x:a) {\n        x.exponent>>=h;\n        if(!v.empty() && v.back().exponent==x.exponent)\
    \ v.back().coefficient+=x.coefficient;\n        else v.push_back(x);\n    }\n\
    \    return v;\n}\n\ntemplate<class Term>\nstd::vector<Term> dense(const std::vector<Term>&\
    \ a,const std::vector<Term>& b) {\n    Poly x(S(a.back().exponent)+1),y(S(b.back().exponent)+1);\n\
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
    \ a,const std::vector<Term>& b,\n                  const std::vector<U>& support,Convolve\
    \ convolve,std::vector<Term>& z) {\n    const S k=support.size();\n    if(k<512\
    \ || k>(S(1)<<20)) return false;\n    std::vector<unsigned char> phase(k,0);\n\
    \    S missing=k;\n    std::vector<S> widths;\n    for(S scale:{S(1),S(5),S(9),S(3),S(13),S(7)})\
    \ {\n        const S m=(k+k*scale/8+11*scale)|S(1);\n        if(2*m-1>(S(1)<<23))\
    \ continue;\n        std::vector<unsigned char> count(m,0);\n        for(S i=0;i<k;++i)\
    \ if(!phase[i]) {\n            auto& x=count[support[i]%m]; if(x<2) ++x;\n   \
    \     }\n        const S before=missing;\n        for(S i=0;i<k;++i) if(!phase[i]\
    \ && count[support[i]%m]==1) {\n            phase[i]=static_cast<unsigned char>(widths.size()+1);\
    \ --missing;\n        }\n        if(before!=missing) widths.push_back(m);\n  \
    \      if(!missing) break;\n    }\n    if(missing) return false;\n    std::vector<U>\
    \ values(k);\n    for(S j=0;j<widths.size();++j) {\n        const S m=widths[j];\n\
    \        std::vector<U> x(m),y(m);\n        for(const auto t:a) x[t.exponent%m]+=t.coefficient;\n\
    \        for(const auto t:b) y[t.exponent%m]+=t.coefficient;\n        auto v=convolve(x,y);\n\
    \        for(S i=m;i<v.size();++i) v[i-m]+=v[i];\n        for(S i=0;i<k;++i) if(phase[i]<j+1)\
    \ v[support[i]%m]-=values[i];\n        for(S i=0;i<k;++i) if(phase[i]==j+1) values[i]=v[support[i]%m];\n\
    \    }\n    z.clear();\n    for(S i=0;i<k;++i) if(values[i]) z.push_back({support[i],values[i]});\n\
    \    return true;\n}\n\n// Preconditions: sorted positive inputs, no duplicates,\
    \ exponent sum and total mass fit U.\n// Intermediate cardinality may exceed the\
    \ actual output by up to a factor of two.\ntemplate<class Term,class Convolve>\n\
    bool solve(const std::vector<Term>& a,const std::vector<Term>& b,S cap,\n    \
    \       std::vector<Term>& z,unsigned& interpolations,unsigned& buckets,Convolve\
    \ convolve) {\n    const U high=a.back().exponent+b.back().exponent;\n    const\
    \ W pairs=W(a.size())*b.size();\n    const W initial=W(a.size())+b.size()-1;\n\
    \    // Each positive level sum s is floor(e/2^h) or floor(e/2^h)-1\n    // for\
    \ some true output exponent e, hence at most 2T, NOT necessarily T.\n    std::vector<Term>\
    \ prev{{0,1}};\n    for(unsigned remaining=std::max(1u,unsigned(std::bit_width(high)));remaining;--remaining)\
    \ {\n        const unsigned h=remaining-1;\n        const W bound=std::max(initial,W(prev.size()));\n\
    \        if(pairs<=8*bound) return enumerate(a,b,cap,z);\n        if(W(high)+1<=4*bound\
    \ && W(high)+1<=Poly{}.max_size()) {\n            z=dense(a,b); if(z.size()<=cap)\
    \ return true; z.clear(); return false;\n        }\n        const auto x=shifted(a,h),\
    \ y=shifted(b,h);\n        const U mx=x.back().exponent+y.back().exponent;\n \
    \       const W k=std::max(W(x.size())+y.size()-1,W(prev.size()));\n        if(W(mx)+1<=4*k\
    \ && W(mx)+1<=Poly{}.max_size()) prev=dense(x,y);\n        else if(W(x.size())*y.size()<=8*k)\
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
    \ return true;\n}\n} // namespace eez::fast::sparse_lift_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/SparseSupportLifting.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseSupportLifting.hpp.html\n\
    // Deterministic output-sensitive multiplication; BFN, SODA 2022, sections 3.1\
    \ and 3.3.\n#include \"SparseProthPolynomial.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::sparse_lift_detail\
    \ {\nusing sparse_proth_detail::F;\nusing sparse_proth_detail::Poly;\nusing sparse_proth_detail::mul;\n\
    using sparse_proth_detail::rem;\nusing sparse_proth_detail::inv_series;\nusing\
    \ S = std::size_t;\nusing U = std::uint64_t;\nusing W = __uint128_t;\n\ninline\
    \ F node(U e) {\n    static const auto powers=[] {\n        std::array<F,64> v{};\
    \ v[0]=F::root();\n        for(S i=1;i<v.size();++i) v[i]=v[i-1]*v[i-1];\n   \
    \     return v;\n    }();\n    F r(1);\n    while(e) { r*=powers[std::countr_zero(e)];\
    \ e&=e-1; }\n    return r;\n}\n\ntemplate<class Term>\nstd::pair<Poly,Poly> generating(const\
    \ std::vector<Term>& xs,S l,S r) {\n    // numerator / denominator = sum c_i /\
    \ (1 - root^i X).\n    if(r-l==1) return {{F(xs[l].coefficient)}, {F(1),-node(xs[l].exponent)}};\n\
    \    const S m=l+(r-l)/2;\n    auto [al,bl]=generating(xs,l,m);\n    auto [ar,br]=generating(xs,m,r);\n\
    \    Poly a=mul(al,br),b=mul(ar,bl);\n    for(S i=0;i<a.size();++i) a[i]+=b[i];\
    \ // both lengths are r-l\n    return {std::move(a),mul(bl,br)};\n}\n\ntemplate<class\
    \ Term>\nPoly moments(const std::vector<Term>& xs,S n) {\n    auto [a,b]=generating(xs,0,xs.size());\n\
    \    Poly f=mul(a,inv_series(b,n)); f.resize(n);\n    return f;\n}\n\n// Monic\
    \ product tree for P=prod(X-r_i), shared by numerator and P' evaluation.\nstruct\
    \ Tree {\n    static constexpr S leaf=16;\n    struct Block { S l,r,left=0,right=0;\
    \ Poly p; };\n    const Poly& roots;\n    std::vector<Block> blocks;\n    explicit\
    \ Tree(const Poly& rs) : roots(rs) { build(0,rs.size()); }\n    S build(S l,S\
    \ r) {\n        const S at=blocks.size();\n        blocks.push_back({l,r,0,0,{}});\n\
    \        if(r-l<=leaf) {\n            Poly p{F(1)};\n            for(S i=l;i<r;++i)\
    \ p=mul(p,Poly{-roots[i],F(1)});\n            blocks[at].p=std::move(p);\n   \
    \     } else {\n            const S m=l+(r-l)/2;\n            const S a=build(l,m),\
    \ b=build(m,r);\n            blocks[at].left=a; blocks[at].right=b;\n        \
    \    blocks[at].p=mul(blocks[a].p,blocks[b].p);\n        }\n        return at;\n\
    \    }\n    static F horner(const Poly& p,F x) {\n        F v(0);\n        for(S\
    \ i=p.size();i-->0;) v=v*x+p[i];\n        return v;\n    }\n    void eval(S at,const\
    \ Poly& f,const Poly& d,Poly& vals,Poly& deriv) const {\n        const auto& b=blocks[at];\n\
    \        if(b.r-b.l<=leaf) {\n            for(S i=b.l;i<b.r;++i) { vals[i]=horner(f,roots[i]);\
    \ deriv[i]=horner(d,roots[i]); }\n        } else {\n            for(S j:{b.left,b.right})\
    \ eval(j,rem(f,blocks[j].p),rem(d,blocks[j].p),vals,deriv);\n        }\n    }\n\
    };\n\ntemplate<class Term>\nstd::vector<Term> interpolate(const std::vector<Term>&\
    \ a,const std::vector<Term>& b,\n                              const std::vector<U>&\
    \ support) {\n    const S n=support.size();\n    Poly c=moments(a,n), v=moments(b,n);\n\
    \    for(S i=0;i<n;++i) c[i]*=v[i]; // (A*B)(g^i)\n    for(S i=0;i<n;++i) v[i]=node(support[i]);\n\
    \    Tree tree(v);\n    const auto& p=tree.blocks.front().p;\n    Poly q=mul(c,Poly(p.rbegin(),p.rend()));\
    \ q.resize(n);\n    std::reverse(q.begin(),q.end());\n    Poly d(n); for(S i=1;i<=n;++i)\
    \ d[i-1]=F(U(i))*p[i];\n    Poly den(n);\n    tree.eval(0,q,d,c,den);\n    //\
    \ Each desired coefficient is q(r_i) / P'(r_i); use one field inverse.\n    Poly\
    \ prefix(n);\n    F product(1);\n    for(S i=0;i<n;++i) { prefix[i]=product; product*=den[i];\
    \ }\n    F inv=product.inv();\n    for(S i=n;i-->0;) {\n        c[i]*=inv*prefix[i];\
    \ inv*=den[i];\n    }\n    std::vector<Term> out;\n    for(S i=0;i<n;++i) if(c[i].v)\
    \ {\n        // Nonnegative coefficients sum to at most UINT64_MAX < P.\n    \
    \    if(c[i].v>std::numeric_limits<U>::max()) throw std::logic_error(\"sparse\
    \ support lift coefficient\");\n        out.push_back({support[i],U(c[i].v)});\n\
    \    }\n    return out;\n}\n\ntemplate<class Term>\nstd::vector<Term> shifted(const\
    \ std::vector<Term>& a,unsigned h) {\n    std::vector<Term> v; v.reserve(a.size());\n\
    \    for(auto x:a) {\n        x.exponent>>=h;\n        if(!v.empty() && v.back().exponent==x.exponent)\
    \ v.back().coefficient+=x.coefficient;\n        else v.push_back(x);\n    }\n\
    \    return v;\n}\n\ntemplate<class Term>\nstd::vector<Term> dense(const std::vector<Term>&\
    \ a,const std::vector<Term>& b) {\n    Poly x(S(a.back().exponent)+1),y(S(b.back().exponent)+1);\n\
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
    \ a,const std::vector<Term>& b,\n                  const std::vector<U>& support,Convolve\
    \ convolve,std::vector<Term>& z) {\n    const S k=support.size();\n    if(k<512\
    \ || k>(S(1)<<20)) return false;\n    std::vector<unsigned char> phase(k,0);\n\
    \    S missing=k;\n    std::vector<S> widths;\n    for(S scale:{S(1),S(5),S(9),S(3),S(13),S(7)})\
    \ {\n        const S m=(k+k*scale/8+11*scale)|S(1);\n        if(2*m-1>(S(1)<<23))\
    \ continue;\n        std::vector<unsigned char> count(m,0);\n        for(S i=0;i<k;++i)\
    \ if(!phase[i]) {\n            auto& x=count[support[i]%m]; if(x<2) ++x;\n   \
    \     }\n        const S before=missing;\n        for(S i=0;i<k;++i) if(!phase[i]\
    \ && count[support[i]%m]==1) {\n            phase[i]=static_cast<unsigned char>(widths.size()+1);\
    \ --missing;\n        }\n        if(before!=missing) widths.push_back(m);\n  \
    \      if(!missing) break;\n    }\n    if(missing) return false;\n    std::vector<U>\
    \ values(k);\n    for(S j=0;j<widths.size();++j) {\n        const S m=widths[j];\n\
    \        std::vector<U> x(m),y(m);\n        for(const auto t:a) x[t.exponent%m]+=t.coefficient;\n\
    \        for(const auto t:b) y[t.exponent%m]+=t.coefficient;\n        auto v=convolve(x,y);\n\
    \        for(S i=m;i<v.size();++i) v[i-m]+=v[i];\n        for(S i=0;i<k;++i) if(phase[i]<j+1)\
    \ v[support[i]%m]-=values[i];\n        for(S i=0;i<k;++i) if(phase[i]==j+1) values[i]=v[support[i]%m];\n\
    \    }\n    z.clear();\n    for(S i=0;i<k;++i) if(values[i]) z.push_back({support[i],values[i]});\n\
    \    return true;\n}\n\n// Preconditions: sorted positive inputs, no duplicates,\
    \ exponent sum and total mass fit U.\n// Intermediate cardinality may exceed the\
    \ actual output by up to a factor of two.\ntemplate<class Term,class Convolve>\n\
    bool solve(const std::vector<Term>& a,const std::vector<Term>& b,S cap,\n    \
    \       std::vector<Term>& z,unsigned& interpolations,unsigned& buckets,Convolve\
    \ convolve) {\n    const U high=a.back().exponent+b.back().exponent;\n    const\
    \ W pairs=W(a.size())*b.size();\n    const W initial=W(a.size())+b.size()-1;\n\
    \    // Each positive level sum s is floor(e/2^h) or floor(e/2^h)-1\n    // for\
    \ some true output exponent e, hence at most 2T, NOT necessarily T.\n    std::vector<Term>\
    \ prev{{0,1}};\n    for(unsigned remaining=std::max(1u,unsigned(std::bit_width(high)));remaining;--remaining)\
    \ {\n        const unsigned h=remaining-1;\n        const W bound=std::max(initial,W(prev.size()));\n\
    \        if(pairs<=8*bound) return enumerate(a,b,cap,z);\n        if(W(high)+1<=4*bound\
    \ && W(high)+1<=Poly{}.max_size()) {\n            z=dense(a,b); if(z.size()<=cap)\
    \ return true; z.clear(); return false;\n        }\n        const auto x=shifted(a,h),\
    \ y=shifted(b,h);\n        const U mx=x.back().exponent+y.back().exponent;\n \
    \       const W k=std::max(W(x.size())+y.size()-1,W(prev.size()));\n        if(W(mx)+1<=4*k\
    \ && W(mx)+1<=Poly{}.max_size()) prev=dense(x,y);\n        else if(W(x.size())*y.size()<=8*k)\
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
    \ return true;\n}\n} // namespace eez::fast::sparse_lift_detail\n"
  dependsOn:
  - fast/convolution/detail/SparseProthPolynomial.hpp
  isVerificationFile: false
  path: fast/convolution/detail/SparseSupportLifting.hpp
  requiredBy:
  - fast/convolution/SparseNonnegativeConvolution.hpp
  - benchmarks/sparse_nonnegative_guaranteed.cpp
  - benchmarks/sparse_nonnegative_convolution.cpp
  - benchmarks/sparse_nonnegative_factored_origins.cpp
  - benchmarks/sparse_nonnegative_mixed_radix.cpp
  - benchmarks/sparse_nonnegative_local_tiles.cpp
  - benchmarks/sparse_nonnegative_fold_retention.cpp
  - benchmarks/sparse_nonnegative_residue_ladders.cpp
  - benchmarks/sparse_nonnegative_tile_profiles.cpp
  - benchmarks/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_guaranteed.cpp
  - tests/sparse_nonnegative_convolution.cpp
  - tests/sparse_nonnegative_factored_origins.cpp
  - tests/sparse_nonnegative_unit_pairs.cpp
  - tests/sparse_nonnegative_mixed_radix.cpp
  - tests/sparse_nonnegative_local_tiles.cpp
  - tests/sparse_nonnegative_retained_folds.cpp
  - tests/sparse_nonnegative_residue_ladders.cpp
  - tests/sparse_nonnegative_fold_kernel.cpp
  - tests/sparse_nonnegative_tile_profiles.cpp
  - tests/sparse_nonnegative_dense_outliers.cpp
  - tests/sparse_nonnegative_strided_tiles.cpp
  timestamp: '2026-12-23 21:10:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/SparseSupportLifting.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/SparseSupportLifting.hpp
- /library/fast/convolution/detail/SparseSupportLifting.hpp.html
title: fast/convolution/detail/SparseSupportLifting.hpp
---
