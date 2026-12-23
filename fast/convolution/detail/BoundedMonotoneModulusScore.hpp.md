---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
    title: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneModulusScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneModulusScore.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneModulusScore.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneModulusScore.hpp.html\n\
    #line 2 \"fast/convolution/detail/BoundedMonotonePaperCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <type_traits>\n\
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
    \ wider field has 2^32-roots (7 is a generator).\nusing F998=Field<998244353ULL,3,U32>;\n\
    using FGold=Field<0xffffffff00000001ULL,7,U64>;\n\ninline Counts direct(const\
    \ std::vector<U32>& a,const std::vector<U32>& b,const Targets& target) {\n   \
    \ Counts ans(target.size());\n    for(Size i=0;i<a.size();++i) for(Size j=0;j<b.size();++j)\
    \ {\n        const U64 e=U64(a[i])+b[j];\n        for(Size t=0;t<6;++t) if(target[i+j][t]>=0\
    \ && e==U64(target[i+j][t])) ++ans[i+j][t];\n    }\n    return ans;\n}\n\ninline\
    \ Counts flat(const std::vector<U32>& a,const std::vector<U32>& b,\n         \
    \          const Targets& target,Size width) {\n    const Size n=std::bit_ceil(target.size()*width);\n\
    \    std::vector<U32> x(n),y(n);\n    for(Size i=0;i<a.size();++i) x[i*width+a[i]]=1;\n\
    \    for(Size j=0;j<b.size();++j) y[j*width+b[j]]=1;\n    F998::Plan plan(n);\
    \ plan.product(x,y);\n    Counts ans(target.size());\n    for(Size k=0;k<target.size();++k)\
    \ for(Size t=0;t<6;++t)\n        if(target[k][t]>=0 && U64(target[k][t])<width)\n\
    \            ans[k][t]=x[k*width+Size(target[k][t])];\n    return ans;\n}\n\n\
    // Interpolate only the queried coefficients in the value variable. A complete\n\
    // row of the 2-D transform never has to be saved across evaluations.\ntemplate<class\
    \ K,class F>\nCounts streamed(const std::vector<U32>& a,const std::vector<U32>&\
    \ b,const Targets& target,\n                Size width) {\n    const Size n=std::bit_ceil(target.size()),\
    \ d=std::bit_ceil(width), mask=d-1;\n    typename K::Plan plan(n);\n    std::vector<F>\
    \ tw(d),x(n),y(n);\n    const F root=K::root(d);\n    tw[0]=1;\n    for(Size j=1;j<d;++j)\
    \ tw[j]=K::mul(tw[j-1],root);\n    std::vector<std::array<F,6>> acc(target.size());\n\
    \    for(Size t=0;t<d;++t) {\n        for(Size i=0;i<a.size();++i) x[i]=tw[(U64(t)*a[i])&mask];\n\
    \        for(Size j=0;j<b.size();++j) y[j]=tw[(U64(t)*b[j])&mask];\n        std::fill(x.begin()+a.size(),x.end(),F(0));\n\
    \        std::fill(y.begin()+b.size(),y.end(),F(0));\n        plan.product(x,y);\n\
    \        for(Size k=0;k<target.size();++k) for(Size s=0;s<6;++s) {\n         \
    \   if(target[k][s]<0 || U64(target[k][s])>=width) continue;\n            const\
    \ Size phase=Size((U64(0)-U64(t)*U64(target[k][s]))&mask);\n            acc[k][s]=K::add(acc[k][s],K::mul(x[k],tw[phase]));\n\
    \        }\n    }\n    const F scale_d=K::inverse_size(d);\n    for(auto& row:acc)\
    \ for(F& v:row) v=K::mul(v,scale_d);\n    if constexpr (std::is_same_v<F,U32>)\
    \ return acc;\n    else {\n        Counts ans(target.size());\n        for(Size\
    \ k=0;k<ans.size();++k) for(Size t=0;t<6;++t) ans[k][t]=U32(acc[k][t]);\n    \
    \    return ans;\n    }\n}\n} // namespace coefficient_detail\n\n// [k][t] counts\
    \ i+j=k with ra[i]+rb[j]=target[k][t]. Negative targets are ignored.\n// Time\
    \ O~((n+m)(max(ra)+max(rb)+1)),\n// workspace O(n+m+max(ra)+max(rb)); every coefficient\
    \ is at most min(n,m).\ninline coefficient_detail::Counts count_exact(const std::vector<std::uint32_t>&\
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
    \    return streamed<FGold,U64>(ra,rb,target,Size(width));\n}\n} // namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n#line 9 \"fast/convolution/detail/BoundedMonotoneModulusScore.hpp\"\
    \n#include <utility>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\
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
    \    const Size q=Size(v.q),s=2*q-1,t=std::bit_ceil(s*v.out);\n    K::Plan plan(t);\n\
    \    std::vector<U32> x(t),y(t),all;\n    for(Size i=0;i<v.n;++i)x[s*i+v.a[i]]=1;\n\
    \    for(Size j=0;j<v.m;++j)y[s*j+v.b[j]]=1;\n    plan.product(x,y);\n    all=std::move(x);x.assign(t,0);std::fill(y.begin(),y.end(),0);\n\
    \    for(Size i=0;i<v.n;++i)if(!v.fa[i])x[s*i+v.a[i]]=1;\n    for(Size j=0;j<v.m;++j)if(!v.fb[j])y[s*j+v.b[j]]=1;\n\
    \    plan.product(x,y);\n    U64 ret=0;\n    std::vector<U32> pref(q+1);\n   \
    \ for(Size k=0;k<v.out;++k) {\n        const Size off=k*s;\n        for(Size e=0;e<q;++e)\
    \ {\n            U32 f=all[off+e]-x[off+e];\n            if(e+q<s)f+=all[off+e+q]-x[off+e+q];\n\
    \            pref[e+1]=pref[e]+f;\n        }\n        Size L=Size(v.l[k]);\n \
    \       for(int c=0;c<3;++c) {\n            const Size u=L+Size(v.rem);\n    \
    \        ret+=u<=q ? pref[u]-pref[L] : pref[q]-pref[L]+pref[u-q];\n          \
    \  if(++L==q)L=0;\n        }\n    }\n    return ret;\n}\n\n// At a value-axis\
    \ root y, weight[y,L] is the sum of inverse-DFT factors\n// y^(-e) over e with\
    \ e mod q in the three requested intervals starting at\n// L,L+1,L+2. This folds\
    \ the residue axis without requiring a q-th root.\ntemplate<class K,class F> U64\
    \ streamed_remainder(const Data& v) {\n    const Size q=Size(v.q), d=std::bit_ceil(2*q-1),\
    \ mask=d-1;\n    const Size z=std::bit_ceil(v.out);\n    typename K::Plan plan(z);\n\
    \    std::vector<F> tw(d),x(z),y(z),all(v.out),acc(v.out),pref(q+1),weights(q);\n\
    \    const F root=K::root(d);\n    tw[0]=1;\n    for(Size j=1;j<d;++j)tw[j]=K::mul(tw[j-1],root);\n\
    \    for(Size h=0;h<d;++h) {\n        for(Size i=0;i<v.n;++i)x[i]=tw[(h*v.a[i])&mask];\n\
    \        std::fill(x.begin()+v.n,x.end(),F(0));\n        for(Size j=0;j<v.m;++j)y[j]=tw[(h*v.b[j])&mask];\n\
    \        std::fill(y.begin()+v.m,y.end(),F(0));\n        plan.product(x,y);std::copy_n(x.begin(),v.out,all.begin());\n\
    \        for(Size i=0;i<v.n;++i)x[i]=v.fa[i]?F(0):tw[(h*v.a[i])&mask];\n     \
    \   std::fill(x.begin()+v.n,x.end(),F(0));\n        for(Size j=0;j<v.m;++j)y[j]=v.fb[j]?F(0):tw[(h*v.b[j])&mask];\n\
    \        std::fill(y.begin()+v.m,y.end(),F(0));\n        plan.product(x,y);\n\
    \        for(Size e=0;e<q;++e){\n            F u=tw[(U64(0)-U64(h)*e)&mask];\n\
    \            if(e+q<2*q-1)u=K::add(u,tw[(U64(0)-U64(h)*(e+q))&mask]);\n      \
    \      pref[e+1]=K::add(pref[e],u);\n        }\n        auto window=[&](Size L){\n\
    \            const Size u=L+Size(v.rem);\n            return u<=q ? K::sub(pref[u],pref[L])\
    \ : K::add(K::sub(pref[q],pref[L]),pref[u-q]);\n        };\n        F p0=window(0),\
    \ p1=window(1%q);\n        for(Size L=0;L<q;++L){const F p2=window((L+2)%q);\n\
    \            weights[L]=K::add(K::add(p0,p1),p2);p0=p1;p1=p2;}\n        for(Size\
    \ k=0;k<v.out;++k)\n            acc[k]=K::add(acc[k],K::mul(K::sub(all[k],x[k]),weights[Size(v.l[k])]));\n\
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
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneModulusScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneModulusScore.hpp.html\n\
    #include \"BoundedMonotonePaperCounts.hpp\"\n#include <array>\n#include <bit>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <vector>\n#include <utility>\n\
    \nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus {\nnamespace\
    \ score_detail {\nusing coefficient_detail::Size;\nusing coefficient_detail::U32;\n\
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
    \    const Size q=Size(v.q),s=2*q-1,t=std::bit_ceil(s*v.out);\n    K::Plan plan(t);\n\
    \    std::vector<U32> x(t),y(t),all;\n    for(Size i=0;i<v.n;++i)x[s*i+v.a[i]]=1;\n\
    \    for(Size j=0;j<v.m;++j)y[s*j+v.b[j]]=1;\n    plan.product(x,y);\n    all=std::move(x);x.assign(t,0);std::fill(y.begin(),y.end(),0);\n\
    \    for(Size i=0;i<v.n;++i)if(!v.fa[i])x[s*i+v.a[i]]=1;\n    for(Size j=0;j<v.m;++j)if(!v.fb[j])y[s*j+v.b[j]]=1;\n\
    \    plan.product(x,y);\n    U64 ret=0;\n    std::vector<U32> pref(q+1);\n   \
    \ for(Size k=0;k<v.out;++k) {\n        const Size off=k*s;\n        for(Size e=0;e<q;++e)\
    \ {\n            U32 f=all[off+e]-x[off+e];\n            if(e+q<s)f+=all[off+e+q]-x[off+e+q];\n\
    \            pref[e+1]=pref[e]+f;\n        }\n        Size L=Size(v.l[k]);\n \
    \       for(int c=0;c<3;++c) {\n            const Size u=L+Size(v.rem);\n    \
    \        ret+=u<=q ? pref[u]-pref[L] : pref[q]-pref[L]+pref[u-q];\n          \
    \  if(++L==q)L=0;\n        }\n    }\n    return ret;\n}\n\n// At a value-axis\
    \ root y, weight[y,L] is the sum of inverse-DFT factors\n// y^(-e) over e with\
    \ e mod q in the three requested intervals starting at\n// L,L+1,L+2. This folds\
    \ the residue axis without requiring a q-th root.\ntemplate<class K,class F> U64\
    \ streamed_remainder(const Data& v) {\n    const Size q=Size(v.q), d=std::bit_ceil(2*q-1),\
    \ mask=d-1;\n    const Size z=std::bit_ceil(v.out);\n    typename K::Plan plan(z);\n\
    \    std::vector<F> tw(d),x(z),y(z),all(v.out),acc(v.out),pref(q+1),weights(q);\n\
    \    const F root=K::root(d);\n    tw[0]=1;\n    for(Size j=1;j<d;++j)tw[j]=K::mul(tw[j-1],root);\n\
    \    for(Size h=0;h<d;++h) {\n        for(Size i=0;i<v.n;++i)x[i]=tw[(h*v.a[i])&mask];\n\
    \        std::fill(x.begin()+v.n,x.end(),F(0));\n        for(Size j=0;j<v.m;++j)y[j]=tw[(h*v.b[j])&mask];\n\
    \        std::fill(y.begin()+v.m,y.end(),F(0));\n        plan.product(x,y);std::copy_n(x.begin(),v.out,all.begin());\n\
    \        for(Size i=0;i<v.n;++i)x[i]=v.fa[i]?F(0):tw[(h*v.a[i])&mask];\n     \
    \   std::fill(x.begin()+v.n,x.end(),F(0));\n        for(Size j=0;j<v.m;++j)y[j]=v.fb[j]?F(0):tw[(h*v.b[j])&mask];\n\
    \        std::fill(y.begin()+v.m,y.end(),F(0));\n        plan.product(x,y);\n\
    \        for(Size e=0;e<q;++e){\n            F u=tw[(U64(0)-U64(h)*e)&mask];\n\
    \            if(e+q<2*q-1)u=K::add(u,tw[(U64(0)-U64(h)*(e+q))&mask]);\n      \
    \      pref[e+1]=K::add(pref[e],u);\n        }\n        auto window=[&](Size L){\n\
    \            const Size u=L+Size(v.rem);\n            return u<=q ? K::sub(pref[u],pref[L])\
    \ : K::add(K::sub(pref[q],pref[L]),pref[u-q]);\n        };\n        F p0=window(0),\
    \ p1=window(1%q);\n        for(Size L=0;L<q;++L){const F p2=window((L+2)%q);\n\
    \            weights[L]=K::add(K::add(p0,p1),p2);p0=p1;p1=p2;}\n        for(Size\
    \ k=0;k<v.out;++k)\n            acc[k]=K::add(acc[k],K::mul(K::sub(all[k],x[k]),weights[Size(v.l[k])]));\n\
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
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n"
  dependsOn:
  - fast/convolution/detail/BoundedMonotonePaperCounts.hpp
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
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
  - fast/convolution/detail/BoundedMonotonePaper.hpp
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_periods.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-23 21:24:55+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneModulusScore.hpp
- /library/fast/convolution/detail/BoundedMonotoneModulusScore.hpp.html
title: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
---
