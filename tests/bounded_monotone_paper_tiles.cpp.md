---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
    title: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/bounded_monotone_paper_tiles.cpp\"\n// Independent\
    \ small oracle for exact single- and multi-bit refinements.\n#line 2 \"fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <utility>\n#include <bit>\n#include\
    \ <cstdint>\n#include <limits>\n#include <vector>\n#if !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\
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
    #ifdef EEZ_MONOTONE_TILE_AVX2\n# undef EEZ_MONOTONE_TILE_AVX2\n#endif\n#line 4\
    \ \"tests/bounded_monotone_paper_tiles.cpp\"\n#include <cstdio>\n#include <cstdlib>\n\
    #line 7 \"tests/bounded_monotone_paper_tiles.cpp\"\n#include <random>\nusing namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail;\nstd::mt19937_64\
    \ rng(7); unsigned cases,yes,no,limited;\nV brute(const V&a,const V&b,unsigned\
    \ step){V c(a.size()+b.size()-1,~U(0));for(unsigned i=0;i<a.size();i++)for(unsigned\
    \ j=0;j<b.size();j++)c[i+j]=std::min(c[i+j],(a[i]/step)+(b[j]/step));return c;}\n\
    void ck(bool b,const char*s){if(!b){std::fprintf(stderr,\"failed %s t=%u\\n\"\
    ,s,cases);std::abort();}}\nvoid check(const V&a,const V&b,bool both=true){\n unsigned\
    \ step = 1u << (1+(cases%10)); auto prev=brute(a,b,step),ref=brute(a,b,1);\n auto\
    \ vp=run(a,b,prev,~U(0),portable,step);ck(vp.empty()||vp==ref,\"portable\");\n\
    \ auto vd=run(a,b,prev,~U(0),kernel(),step);ck(vp==vd,\"native\");if(vp.empty()){++no;}else{++yes;\n\
    \   if(both){auto vr=run(b,a,prev,~U(0),kernel(),step);ck(vr==vp,\"swap\");}}\n\
    \ for(auto w:{U(0),U(1),U(2),U(32),U(111),U(2222),U(rng()%40000)}){auto zw=run(a,b,prev,w,portable,step);ck(zw.empty()||zw==ref,\"\
    work\");if(!zw.empty())++limited;}\n ++cases;\n}\nint main(){static constexpr\
    \ int ns[]={1,8,15,16,17,31,32,33,47,48,63,64,65,95,96,127,128,129,159,255};\n\
    \ for(int t=0;t<1100;t++){int n=ns[rng()%20],m=ns[rng()%20],s=t%10;\n auto gen=[&](int\
    \ n){V a(n);for(int i=1;i<n;i++)a[i]=a[i-1]+rng()%(1+(s%5+1)*3)*(s==6?U(1)<<32:s==8?U(1)<<18:U(1));if(s==2||s==3)a.back()+=rng()%(U(1)<<s);if(s==4)a.back()+=((U(1)<<30)+rng()%2048)-1024;if(s==9)a.back()+=U(1)<<50;return\
    \ a;};check(gen(n),gen(m));}\n for(int n:ns)for(int m:ns){V a(n),b(m);for(int\
    \ i=0;i<n;i++)a[i]=(U(1)<<40)*i;for(int j=0;j<m;j++)b[j]=(U(1)<<40)*j;check(a,b,false);}\n\
    \ ck(yes>500&&no>500&&limited>0,\"coverage\");\n V x{0}, y(16), prev(16);ck(run(x,y,prev,~U(0),portable,0).empty(),\"\
    invalid zero step\");\n V x2(32),y2(40),p2(71);for (const U z:{U(0),U(1),U(1025),~U(0)})\n\
    \     ck(run(x2,y2,p2,~U(0),portable,z).empty(),\"invalid step\");\n std::printf(\"\
    tile-audit cases=%u accepted=%u declined=%u limited return=%u\\n\",cases,yes,no,limited);}\n"
  code: "// Independent small oracle for exact single- and multi-bit refinements.\n\
    #include \"fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\"\n#include\
    \ <bit>\n#include <cstdio>\n#include <cstdlib>\n#include <limits>\n#include <random>\n\
    using namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail;\n\
    std::mt19937_64 rng(7); unsigned cases,yes,no,limited;\nV brute(const V&a,const\
    \ V&b,unsigned step){V c(a.size()+b.size()-1,~U(0));for(unsigned i=0;i<a.size();i++)for(unsigned\
    \ j=0;j<b.size();j++)c[i+j]=std::min(c[i+j],(a[i]/step)+(b[j]/step));return c;}\n\
    void ck(bool b,const char*s){if(!b){std::fprintf(stderr,\"failed %s t=%u\\n\"\
    ,s,cases);std::abort();}}\nvoid check(const V&a,const V&b,bool both=true){\n unsigned\
    \ step = 1u << (1+(cases%10)); auto prev=brute(a,b,step),ref=brute(a,b,1);\n auto\
    \ vp=run(a,b,prev,~U(0),portable,step);ck(vp.empty()||vp==ref,\"portable\");\n\
    \ auto vd=run(a,b,prev,~U(0),kernel(),step);ck(vp==vd,\"native\");if(vp.empty()){++no;}else{++yes;\n\
    \   if(both){auto vr=run(b,a,prev,~U(0),kernel(),step);ck(vr==vp,\"swap\");}}\n\
    \ for(auto w:{U(0),U(1),U(2),U(32),U(111),U(2222),U(rng()%40000)}){auto zw=run(a,b,prev,w,portable,step);ck(zw.empty()||zw==ref,\"\
    work\");if(!zw.empty())++limited;}\n ++cases;\n}\nint main(){static constexpr\
    \ int ns[]={1,8,15,16,17,31,32,33,47,48,63,64,65,95,96,127,128,129,159,255};\n\
    \ for(int t=0;t<1100;t++){int n=ns[rng()%20],m=ns[rng()%20],s=t%10;\n auto gen=[&](int\
    \ n){V a(n);for(int i=1;i<n;i++)a[i]=a[i-1]+rng()%(1+(s%5+1)*3)*(s==6?U(1)<<32:s==8?U(1)<<18:U(1));if(s==2||s==3)a.back()+=rng()%(U(1)<<s);if(s==4)a.back()+=((U(1)<<30)+rng()%2048)-1024;if(s==9)a.back()+=U(1)<<50;return\
    \ a;};check(gen(n),gen(m));}\n for(int n:ns)for(int m:ns){V a(n),b(m);for(int\
    \ i=0;i<n;i++)a[i]=(U(1)<<40)*i;for(int j=0;j<m;j++)b[j]=(U(1)<<40)*j;check(a,b,false);}\n\
    \ ck(yes>500&&no>500&&limited>0,\"coverage\");\n V x{0}, y(16), prev(16);ck(run(x,y,prev,~U(0),portable,0).empty(),\"\
    invalid zero step\");\n V x2(32),y2(40),p2(71);for (const U z:{U(0),U(1),U(1025),~U(0)})\n\
    \     ck(run(x2,y2,p2,~U(0),portable,z).empty(),\"invalid step\");\n std::printf(\"\
    tile-audit cases=%u accepted=%u declined=%u limited return=%u\\n\",cases,yes,no,limited);}\n"
  dependsOn:
  - fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  isVerificationFile: false
  path: tests/bounded_monotone_paper_tiles.cpp
  requiredBy: []
  timestamp: '2026-12-23 22:44:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_monotone_paper_tiles.cpp
layout: document
redirect_from:
- /library/tests/bounded_monotone_paper_tiles.cpp
- /library/tests/bounded_monotone_paper_tiles.cpp.html
title: tests/bounded_monotone_paper_tiles.cpp
---
