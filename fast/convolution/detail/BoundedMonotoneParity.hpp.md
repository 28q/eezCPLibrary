---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneWork.hpp
    title: fast/convolution/detail/BoundedMonotoneWork.hpp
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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneParity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneParity.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneParity.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneParity.hpp.html\n\
    \n#line 2 \"fast/convolution/detail/BoundedMonotoneWork.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneWork.hpp.html\n\
    #include <cstdint>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail {\n\
    // Per-call watchdog for heuristic tree searches. Charge expanded dyadic\n// nodes\
    \ once per completed diagonal (or a fixed-size SIMD packet). Every\n// internal\
    \ node has two children, every leaf tests a fixed number of pairs,\n// and root/edge\
    \ work is O(log L) per output. The last group's overshoot is\n// O(min(n,m)).\
    \ No partial output is usable; the public caller starts a fresh\n// exact computation\
    \ if this particular signal is raised.\nstruct TreeBudgetExceeded {};\nstruct\
    \ TreeBudget {\n    std::uint64_t remaining;\n    void charge(std::uint64_t expanded)\
    \ {\n        if (expanded > remaining) throw TreeBudgetExceeded{};\n        remaining\
    \ -= expanded;\n    }\n};\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n\
    #line 5 \"fast/convolution/detail/BoundedMonotoneParity.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#line 9 \"fast/convolution/detail/BoundedMonotoneParity.hpp\"\
    \n#include <limits>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::fast::bounded_monotone_min_plus_detail::parity_band {\nusing I=__int128_t;\n\
    using U=std::uint64_t;\nusing Span=std::span<const std::int64_t>;\nstruct Shape\
    \ { U lower_high=std::numeric_limits<U>::max(),upper_low=0; };\ninline Shape phase(Span\
    \ x) {\n    Shape out;\n    for(std::size_t i=1;i<x.size();++i){\n        const\
    \ U delta=U(x[i])-U(x[i-1]);\n        if(i&1)out.lower_high=std::min(out.lower_high,delta);\n\
    \        else out.upper_low=std::max(out.upper_low,delta);\n    }\n    return\
    \ out;\n}\n\ninline Shape phase_sample(Span a){\n    const int hi=int(a.size()/2),lo=int((a.size()-1)/2);\n\
    \    Shape w;\n    constexpr int probes=12;\n    for(int i=0;i<probes;++i){\n\
    \        const int x=2*int(std::int64_t(i)*(hi-1)/(probes-1))+1;\n        w.lower_high=std::min(w.lower_high,U(a[x])-U(a[x-1]));\n\
    \        if(lo){\n            const int y=2*int(std::int64_t(i)*(lo-1)/(probes-1))+2;\n\
    \            w.upper_low=std::max(w.upper_low,U(a[y])-U(a[y-1]));\n        }\n\
    \    }\n    return w;\n}\n\ninline std::vector<I> product(Span a,Span b,int floor=8192,TreeBudget*\
    \ budget=nullptr){\n    if(std::min(a.size(),b.size())<std::size_t(std::max(floor,2)))return\
    \ {};\n    const auto ap=phase_sample(a),bp=phase_sample(b);\n    if(ap.lower_high<bp.upper_low\
    \ || bp.lower_high<ap.upper_low)return {};\n    // An odd/odd pair can move the\
    \ coordinate with a successor\n    // forward to its next even index and the other\
    \ one backward.\n    // Only the double odd terminal pair has neither move available.\n\
    \    const auto sa=phase(a),sb=phase(b);\n    if(sa.lower_high<sb.upper_low ||\
    \ sb.lower_high<sa.upper_low)return {};\n    const int n=int((a.size()+1)/2),m=int((b.size()+1)/2);\n\
    \    if(std::min(n,m)<16)return {};\n    const int original=int(a.size()+b.size()-1),odd_n=original/2;\n\
    \    const I den=n+(m-2);\n    const I p=(I(a[2*(n-1)])-a[0]+I(b[2*(m-1)])-b[0]+den/2)/den;\n\
    \    const auto bounds=[&](Span x,int len){\n        I lo=x[0],hi=lo;\n      \
    \  for(int i=1;i<len;++i) {\n            const I value=I(x[2*i])-p*i;\n      \
    \      lo=std::min(lo,value);hi=std::max(hi,value);\n        }\n        return\
    \ std::pair{lo,hi};\n    };\n    const auto [alo,ahi]=bounds(a,n);\n    const\
    \ auto [blo,bhi]=bounds(b,m);\n    const U low=std::min(sa.lower_high,sb.lower_high);\n\
    \    U high=low;\n    for(std::size_t i=1;i<a.size();i+=2)high=std::max(high,U(a[i])-U(a[i-1]));\n\
    \    for(std::size_t j=1;j<b.size();j+=2)high=std::max(high,U(b[j])-U(b[j-1]));\n\
    \    using T=std::uint32_t;\n    constexpr T missing=std::numeric_limits<T>::max();\n\
    \    if(ahi-alo+bhi-blo+I(high-low)>=missing)return {};\n    std::vector<T> a0(n),b0(m),ea(n,missing),eb(m,missing);\n\
    \    for(int i=0;i<n;++i){\n        a0[i]=T(I(a[2*i])-p*i-alo);\n        if(2*std::size_t(i)+1<a.size())ea[i]=T(U(a[2*i+1])-U(a[2*i])-low);\n\
    \    }\n    for(int j=0;j<m;++j){\n        b0[m-1-j]=T(I(b[2*j])-p*j-blo);\n \
    \       if(2*std::size_t(j)+1<b.size())eb[m-1-j]=T(U(b[2*j+1])-U(b[2*j])-low);\n\
    \    }\n    constexpr int lg=4,W=1<<lg;\n    const int levels=int(std::bit_width(unsigned(std::min(n,m))))-lg;\n\
    \    std::vector<std::vector<T>> am(levels),bm(levels);\n    am[0].resize(n/W);bm[0].resize(m-W+1);\n\
    \    for(int i=0;i<n/W;++i)am[0][i]=*std::min_element(a0.begin()+i*W,a0.begin()+(i+1)*W);\n\
    \    std::vector<T> tmp(m);\n    T v=missing;\n    for(int j=0;j<m;++j){\n   \
    \     if(j%W==0)v=missing;\n        tmp[j]=v=std::min(v,b0[j]);\n    }\n    for(int\
    \ j=m-1;j>=0;--j){\n        if(j==m-1 || j%W==W-1)v=missing;\n        v=std::min(v,b0[j]);\n\
    \        if(j<=m-W)bm[0][j]=std::min(v,tmp[j+W-1]);\n    }\n    for(int t=1;t<levels;++t){\n\
    \        const int width=W<<t,half=width/2;\n        am[t].resize(n/width);bm[t].resize(m-width+1);\n\
    \        for(int i=0;i<n/width;++i)am[t][i]=std::min(am[t-1][2*i],am[t-1][2*i+1]);\n\
    \        for(int j=0;j<=m-width;++j)bm[t][j]=std::min(bm[t-1][j],bm[t-1][j+half]);\n\
    \    }\n    std::vector<I> out(original);\n    if(a.size()%2==0 && b.size()%2==0)out.back()=I(a.back())+b.back();\n\
    \    int prev_even=0,prev_odd=0;\n    for(int k=0;k<n+(m-1);++k){\n        const\
    \ int offset=m-1-k,l=std::max(0,-offset),r=std::min(n,k+1);\n        const bool\
    \ odd=k<odd_n;\n        const I base=alo+blo+p*k;\n        T ev=missing,od=missing;\n\
    \        int ei=std::clamp(prev_even,l,r-1),oi=std::clamp(prev_odd,l,r-1);\n \
    \       const auto even_term=[&](int i){return T(a0[i]+b0[i+offset]);};\n    \
    \    // On any real odd diagonal, at least one odd variant exists\n        //\
    \ for every pair; the only double-missing pair is the final\n        // even diagonal\
    \ in the both-odd case, which is not visited here.\n        const auto odd_term=[&](int\
    \ i){return T(even_term(i)+std::min(ea[i],eb[i+offset]));};\n        const auto\
    \ visit=[&](int i) {\n            const T x=even_term(i);\n            if(x<ev){ev=x;ei=i;}\n\
    \            if(odd){\n                const T y=T(x+std::min(ea[i],eb[i+offset]));\n\
    \                if(y<od){od=y;oi=i;}\n            }\n        };\n        visit(ei);visit(oi);visit(l);visit(r-1);\n\
    \        if(ei+1<r)visit(ei+1);\n        unsigned expanded=0;\n        const auto\
    \ lower=[&](int t,int i){return T(am[t][i>>(lg+t)]+bm[t][i+offset]);};\n     \
    \   const auto search=[&](auto&& self,int t,int i,T bound)->void {\n         \
    \   if(bound>=ev && (!odd || bound>=od))return;\n            ++expanded;\n   \
    \         if(t==0) {\n                T ne=ev,no=od;\n                if(!odd\
    \ || bound>=od) {\n                    for(int x=i;x<i+W;++x)ne=std::min(ne,even_term(x));\n\
    \                }else if(bound>=ev){\n                    for(int x=i;x<i+W;++x)no=std::min(no,odd_term(x));\n\
    \                }else{\n                    for(int x=i;x<i+W;++x){\n       \
    \                 const T v=even_term(x);\n                        ne=std::min(ne,v);\n\
    \                        no=std::min(no,T(v+std::min(ea[x],eb[x+offset])));\n\
    \                    }\n                }\n                if(ne<ev){\n      \
    \              ev=ne;int j=i;while(even_term(j)!=ne)++j;ei=j;\n              \
    \  }\n                if(no<od){\n                    od=no;int j=i;while(odd_term(j)!=no)++j;oi=j;\n\
    \                }\n                return;\n            }\n            const\
    \ int j=i+(W<<(t-1));\n            const T a_bound=lower(t-1,i),b_bound=lower(t-1,j);\n\
    \            if(a_bound<=b_bound){self(self,t-1,i,a_bound);self(self,t-1,j,b_bound);}\n\
    \            else{self(self,t-1,j,b_bound);self(self,t-1,i,a_bound);}\n      \
    \  };\n        int i=l;\n        for(;i<r && i%W!=0;++i)visit(i);\n        while(r-i>=W){\n\
    \            const int lg_width=int(std::bit_width(unsigned(r-i)))-1;\n      \
    \      const int align=i?int(std::countr_zero(unsigned(i))):lg_width;\n      \
    \      const int t=std::min(align,lg_width)-lg;\n            search(search,t,i,lower(t,i));\n\
    \            i+=W<<t;\n        }\n        for(;i<r;++i)visit(i);\n        prev_even=ei;prev_odd=oi;\n\
    \        if(budget)budget->charge(expanded);\n        out[2*k]=base+ev;\n    \
    \    if(odd)out[2*k+1]=base+I(low)+od;\n    }\n    return out;\n}\n} // namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::parity_band\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneParity.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneParity.hpp.html\n\
    \n#include \"BoundedMonotoneWork.hpp\"\n#include <algorithm>\n#include <bit>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::parity_band\
    \ {\nusing I=__int128_t;\nusing U=std::uint64_t;\nusing Span=std::span<const std::int64_t>;\n\
    struct Shape { U lower_high=std::numeric_limits<U>::max(),upper_low=0; };\ninline\
    \ Shape phase(Span x) {\n    Shape out;\n    for(std::size_t i=1;i<x.size();++i){\n\
    \        const U delta=U(x[i])-U(x[i-1]);\n        if(i&1)out.lower_high=std::min(out.lower_high,delta);\n\
    \        else out.upper_low=std::max(out.upper_low,delta);\n    }\n    return\
    \ out;\n}\n\ninline Shape phase_sample(Span a){\n    const int hi=int(a.size()/2),lo=int((a.size()-1)/2);\n\
    \    Shape w;\n    constexpr int probes=12;\n    for(int i=0;i<probes;++i){\n\
    \        const int x=2*int(std::int64_t(i)*(hi-1)/(probes-1))+1;\n        w.lower_high=std::min(w.lower_high,U(a[x])-U(a[x-1]));\n\
    \        if(lo){\n            const int y=2*int(std::int64_t(i)*(lo-1)/(probes-1))+2;\n\
    \            w.upper_low=std::max(w.upper_low,U(a[y])-U(a[y-1]));\n        }\n\
    \    }\n    return w;\n}\n\ninline std::vector<I> product(Span a,Span b,int floor=8192,TreeBudget*\
    \ budget=nullptr){\n    if(std::min(a.size(),b.size())<std::size_t(std::max(floor,2)))return\
    \ {};\n    const auto ap=phase_sample(a),bp=phase_sample(b);\n    if(ap.lower_high<bp.upper_low\
    \ || bp.lower_high<ap.upper_low)return {};\n    // An odd/odd pair can move the\
    \ coordinate with a successor\n    // forward to its next even index and the other\
    \ one backward.\n    // Only the double odd terminal pair has neither move available.\n\
    \    const auto sa=phase(a),sb=phase(b);\n    if(sa.lower_high<sb.upper_low ||\
    \ sb.lower_high<sa.upper_low)return {};\n    const int n=int((a.size()+1)/2),m=int((b.size()+1)/2);\n\
    \    if(std::min(n,m)<16)return {};\n    const int original=int(a.size()+b.size()-1),odd_n=original/2;\n\
    \    const I den=n+(m-2);\n    const I p=(I(a[2*(n-1)])-a[0]+I(b[2*(m-1)])-b[0]+den/2)/den;\n\
    \    const auto bounds=[&](Span x,int len){\n        I lo=x[0],hi=lo;\n      \
    \  for(int i=1;i<len;++i) {\n            const I value=I(x[2*i])-p*i;\n      \
    \      lo=std::min(lo,value);hi=std::max(hi,value);\n        }\n        return\
    \ std::pair{lo,hi};\n    };\n    const auto [alo,ahi]=bounds(a,n);\n    const\
    \ auto [blo,bhi]=bounds(b,m);\n    const U low=std::min(sa.lower_high,sb.lower_high);\n\
    \    U high=low;\n    for(std::size_t i=1;i<a.size();i+=2)high=std::max(high,U(a[i])-U(a[i-1]));\n\
    \    for(std::size_t j=1;j<b.size();j+=2)high=std::max(high,U(b[j])-U(b[j-1]));\n\
    \    using T=std::uint32_t;\n    constexpr T missing=std::numeric_limits<T>::max();\n\
    \    if(ahi-alo+bhi-blo+I(high-low)>=missing)return {};\n    std::vector<T> a0(n),b0(m),ea(n,missing),eb(m,missing);\n\
    \    for(int i=0;i<n;++i){\n        a0[i]=T(I(a[2*i])-p*i-alo);\n        if(2*std::size_t(i)+1<a.size())ea[i]=T(U(a[2*i+1])-U(a[2*i])-low);\n\
    \    }\n    for(int j=0;j<m;++j){\n        b0[m-1-j]=T(I(b[2*j])-p*j-blo);\n \
    \       if(2*std::size_t(j)+1<b.size())eb[m-1-j]=T(U(b[2*j+1])-U(b[2*j])-low);\n\
    \    }\n    constexpr int lg=4,W=1<<lg;\n    const int levels=int(std::bit_width(unsigned(std::min(n,m))))-lg;\n\
    \    std::vector<std::vector<T>> am(levels),bm(levels);\n    am[0].resize(n/W);bm[0].resize(m-W+1);\n\
    \    for(int i=0;i<n/W;++i)am[0][i]=*std::min_element(a0.begin()+i*W,a0.begin()+(i+1)*W);\n\
    \    std::vector<T> tmp(m);\n    T v=missing;\n    for(int j=0;j<m;++j){\n   \
    \     if(j%W==0)v=missing;\n        tmp[j]=v=std::min(v,b0[j]);\n    }\n    for(int\
    \ j=m-1;j>=0;--j){\n        if(j==m-1 || j%W==W-1)v=missing;\n        v=std::min(v,b0[j]);\n\
    \        if(j<=m-W)bm[0][j]=std::min(v,tmp[j+W-1]);\n    }\n    for(int t=1;t<levels;++t){\n\
    \        const int width=W<<t,half=width/2;\n        am[t].resize(n/width);bm[t].resize(m-width+1);\n\
    \        for(int i=0;i<n/width;++i)am[t][i]=std::min(am[t-1][2*i],am[t-1][2*i+1]);\n\
    \        for(int j=0;j<=m-width;++j)bm[t][j]=std::min(bm[t-1][j],bm[t-1][j+half]);\n\
    \    }\n    std::vector<I> out(original);\n    if(a.size()%2==0 && b.size()%2==0)out.back()=I(a.back())+b.back();\n\
    \    int prev_even=0,prev_odd=0;\n    for(int k=0;k<n+(m-1);++k){\n        const\
    \ int offset=m-1-k,l=std::max(0,-offset),r=std::min(n,k+1);\n        const bool\
    \ odd=k<odd_n;\n        const I base=alo+blo+p*k;\n        T ev=missing,od=missing;\n\
    \        int ei=std::clamp(prev_even,l,r-1),oi=std::clamp(prev_odd,l,r-1);\n \
    \       const auto even_term=[&](int i){return T(a0[i]+b0[i+offset]);};\n    \
    \    // On any real odd diagonal, at least one odd variant exists\n        //\
    \ for every pair; the only double-missing pair is the final\n        // even diagonal\
    \ in the both-odd case, which is not visited here.\n        const auto odd_term=[&](int\
    \ i){return T(even_term(i)+std::min(ea[i],eb[i+offset]));};\n        const auto\
    \ visit=[&](int i) {\n            const T x=even_term(i);\n            if(x<ev){ev=x;ei=i;}\n\
    \            if(odd){\n                const T y=T(x+std::min(ea[i],eb[i+offset]));\n\
    \                if(y<od){od=y;oi=i;}\n            }\n        };\n        visit(ei);visit(oi);visit(l);visit(r-1);\n\
    \        if(ei+1<r)visit(ei+1);\n        unsigned expanded=0;\n        const auto\
    \ lower=[&](int t,int i){return T(am[t][i>>(lg+t)]+bm[t][i+offset]);};\n     \
    \   const auto search=[&](auto&& self,int t,int i,T bound)->void {\n         \
    \   if(bound>=ev && (!odd || bound>=od))return;\n            ++expanded;\n   \
    \         if(t==0) {\n                T ne=ev,no=od;\n                if(!odd\
    \ || bound>=od) {\n                    for(int x=i;x<i+W;++x)ne=std::min(ne,even_term(x));\n\
    \                }else if(bound>=ev){\n                    for(int x=i;x<i+W;++x)no=std::min(no,odd_term(x));\n\
    \                }else{\n                    for(int x=i;x<i+W;++x){\n       \
    \                 const T v=even_term(x);\n                        ne=std::min(ne,v);\n\
    \                        no=std::min(no,T(v+std::min(ea[x],eb[x+offset])));\n\
    \                    }\n                }\n                if(ne<ev){\n      \
    \              ev=ne;int j=i;while(even_term(j)!=ne)++j;ei=j;\n              \
    \  }\n                if(no<od){\n                    od=no;int j=i;while(odd_term(j)!=no)++j;oi=j;\n\
    \                }\n                return;\n            }\n            const\
    \ int j=i+(W<<(t-1));\n            const T a_bound=lower(t-1,i),b_bound=lower(t-1,j);\n\
    \            if(a_bound<=b_bound){self(self,t-1,i,a_bound);self(self,t-1,j,b_bound);}\n\
    \            else{self(self,t-1,j,b_bound);self(self,t-1,i,a_bound);}\n      \
    \  };\n        int i=l;\n        for(;i<r && i%W!=0;++i)visit(i);\n        while(r-i>=W){\n\
    \            const int lg_width=int(std::bit_width(unsigned(r-i)))-1;\n      \
    \      const int align=i?int(std::countr_zero(unsigned(i))):lg_width;\n      \
    \      const int t=std::min(align,lg_width)-lg;\n            search(search,t,i,lower(t,i));\n\
    \            i+=W<<t;\n        }\n        for(;i<r;++i)visit(i);\n        prev_even=ei;prev_odd=oi;\n\
    \        if(budget)budget->charge(expanded);\n        out[2*k]=base+ev;\n    \
    \    if(odd)out[2*k+1]=base+I(low)+od;\n    }\n    return out;\n}\n} // namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::parity_band\n"
  dependsOn:
  - fast/convolution/detail/BoundedMonotoneWork.hpp
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneParity.hpp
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
  timestamp: '2026-12-23 21:24:55+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneParity.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneParity.hpp
- /library/fast/convolution/detail/BoundedMonotoneParity.hpp.html
title: fast/convolution/detail/BoundedMonotoneParity.hpp
---
