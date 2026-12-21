---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SummatoryDeconvolution.hpp
    title: "Dirichlet \u7573\u307F\u8FBC\u307F\u304B\u3089\u7DCF\u548C\u3092\u5FA9\
      \u5143 (SummatoryDeconvolution)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/SummatoryDeconvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SummatoryDeconvolution.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// small[x] = sum_{i<=x} f(i),\
    \ g_sum and h_sum are prefix sums of\n// g and g*f (Dirichlet convolution), where\
    \ g(1) is the ring identity.\ntemplate<class T,class G,class H>\nT summatory_deconvolution(std::uint64_t\
    \ n,std::span<const T> small,G g_sum,H h_sum) {\n    using U=std::uint64_t;\n\
    \    if (small.empty()) throw std::invalid_argument(\"empty prefix table\");\n\
    \    const U b=small.size()-1;\n    if (n<=b) return small[n];\n    const U d_max=n/(b+1);\n\
    \    if (b+1<=d_max) throw std::invalid_argument(\"need floor(sqrt(n)) prefixes\"\
    );\n    std::vector<T> high;\n    if (d_max>=high.max_size()) throw std::length_error(\"\
    too many quotient states\");\n    high.assign(std::size_t(d_max)+1,small[0]);\n\
    \    for (U d=d_max;d;--d) {\n        const U x=n/d;\n        T value=h_sum(x);\n\
    \        for (U i=2;i<=x;) {\n            const U q=x/i,j=x/q;\n            //\
    \ floor(floor(n/d)/i)=floor(n/(d*i)). If q>b, d*i<=d_max.\n            const T&\
    \ f=q<=b ? small[q] : high[d*i];\n            value=value-(g_sum(j)-g_sum(i-1))*f;\n\
    \            if (j==x) break; // avoid overflowing j+1 when x=UINT64_MAX\n   \
    \         i=j+1;\n        }\n        high[d]=value;\n    }\n    return high[1];\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/summatory_deconvolution.cpp\"\n\
    \n#include <array>\n#include <cassert>\n#include <limits>\n#include <random>\n\
    #line 8 \"tests/summatory_deconvolution.cpp\"\n\nusing eez::daily::summatory_deconvolution;\n\
    using U=std::uint64_t;\nusing V=long long;\n\nstruct Matrix {\n    std::array<V,4>\
    \ a{};\n    friend Matrix operator+(Matrix x,Matrix y) {\n        for(int i=0;i<4;++i)\
    \ x.a[i]+=y.a[i];\n        return x;\n    }\n    friend Matrix operator-(Matrix\
    \ x,Matrix y) {\n        for(int i=0;i<4;++i) x.a[i]-=y.a[i];\n        return\
    \ x;\n    }\n    friend Matrix operator*(Matrix x,Matrix y) {\n        return\
    \ Matrix{{x.a[0]*y.a[0]+x.a[1]*y.a[2],x.a[0]*y.a[1]+x.a[1]*y.a[3],\n         \
    \              x.a[2]*y.a[0]+x.a[3]*y.a[2],x.a[2]*y.a[1]+x.a[3]*y.a[3]}};\n  \
    \  }\n    friend bool operator==(const Matrix&,const Matrix&)=default;\n};\nint\
    \ main() {\n    std::mt19937 rng(6874311);\n    for (int t=0;t<1800;++t) {\n \
    \       int n=t<512?t:int(rng()%700);\n        int b=0;\n        while((b+1)*(b+1)<=n)\
    \ ++b;\n        if(t%3==1) b+=rng()%(n-b+1);\n        if(t%3==2) b=n;\n      \
    \  std::vector<V> f(n+1),g(n+1),h(n+1),F(n+1),G(n+1),H(n+1);\n        for(int\
    \ i=1;i<=n;++i) {\n            f[i]=int(rng()%21)-10;\n            g[i]=i==1?1:int(rng()%37)-18;\n\
    \        }\n        for(int i=1;i<=n;++i) for(int j=1;i*j<=n;++j) h[i*j]+=f[i]*g[j];\n\
    \        for(int i=1;i<=n;++i) {\n            F[i]=F[i-1]+f[i]; G[i]=G[i-1]+g[i];\
    \ H[i]=H[i-1]+h[i];\n        }\n        auto gsum=[&](U i){ assert(i<=U(n)); return\
    \ G[i]; };\n        auto hsum=[&](U i){ assert(i<=U(n)); return H[i]; };\n   \
    \     assert(summatory_deconvolution(n,std::span<const V>(F.data(),b+1),gsum,hsum)==F[n]);\n\
    \        if(b && b*b<=n) {\n            bool rejected=false;\n            try\
    \ { summatory_deconvolution(n,std::span<const V>(F.data(),b),gsum,hsum); }\n \
    \           catch(const std::invalid_argument&) { rejected=true; }\n         \
    \   assert(rejected);\n        }\n    }\n\n    for(int t=0;t<70;++t) {\n     \
    \   constexpr int n=64,b=8;\n        std::vector<Matrix> f(n+1),g(n+1),h(n+1),F(n+1),G(n+1),H(n+1);\n\
    \        for(int i=1;i<=n;++i) {\n            for(auto& x:f[i].a) x=int(rng()%11)-5;\n\
    \            for(auto& x:g[i].a) x=int(rng()%17)-8;\n        }\n        g[1]=Matrix{{1,0,0,1}};\n\
    \        for(int i=1;i<=n;++i) for(int j=1;i*j<=n;++j)\n            h[i*j]=h[i*j]+g[i]*f[j];\n\
    \        for(int i=1;i<=n;++i) {\n            F[i]=F[i-1]+f[i]; G[i]=G[i-1]+g[i];\
    \ H[i]=H[i-1]+h[i];\n        }\n        assert(summatory_deconvolution(n,std::span<const\
    \ Matrix>(F.data(),b+1),\n            [&](U x){return G[x];},[&](U x){return H[x];})==F[n]);\n\
    \    }\n\n    // f=mu, g=1 gives h=delta_1. Compute each mu independently by factoring.\n\
    \    constexpr U n=1000000,b=1000;\n    std::vector<V> mobius(n+1);\n    for (U\
    \ i=1;i<=n;++i) {\n        U x=i; V mu=1;\n        for(U p=2;p<=x/p;++p) if(x%p==0)\
    \ {\n            x/=p;\n            if(x%p==0) {mu=0;break;}\n            mu=-mu;\n\
    \        }\n        if(x>1) mu=-mu;\n        mobius[i]=mobius[i-1]+mu;\n    }\n\
    \    auto G=[](U x){return V(x);};\n    auto H=[](U x){return V(x>0);};\n    assert(summatory_deconvolution(n,std::span<const\
    \ V>(mobius.data(),b+1),G,H)==mobius[n]);\n    bool rejected=false;\n    try {\
    \ summatory_deconvolution(0,std::span<const V>(),G,H); }\n    catch(const std::invalid_argument&)\
    \ { rejected=true; }\n    assert(rejected);\n    rejected=false;\n    try { summatory_deconvolution(std::numeric_limits<U>::max(),std::span<const\
    \ V>(mobius.data(),b+1),G,H); }\n    catch(const std::invalid_argument&) { rejected=true;\
    \ }\n    assert(rejected);\n}\n"
  code: "#include \"../daily/math/SummatoryDeconvolution.hpp\"\n\n#include <array>\n\
    #include <cassert>\n#include <limits>\n#include <random>\n#include <vector>\n\n\
    using eez::daily::summatory_deconvolution;\nusing U=std::uint64_t;\nusing V=long\
    \ long;\n\nstruct Matrix {\n    std::array<V,4> a{};\n    friend Matrix operator+(Matrix\
    \ x,Matrix y) {\n        for(int i=0;i<4;++i) x.a[i]+=y.a[i];\n        return\
    \ x;\n    }\n    friend Matrix operator-(Matrix x,Matrix y) {\n        for(int\
    \ i=0;i<4;++i) x.a[i]-=y.a[i];\n        return x;\n    }\n    friend Matrix operator*(Matrix\
    \ x,Matrix y) {\n        return Matrix{{x.a[0]*y.a[0]+x.a[1]*y.a[2],x.a[0]*y.a[1]+x.a[1]*y.a[3],\n\
    \                       x.a[2]*y.a[0]+x.a[3]*y.a[2],x.a[2]*y.a[1]+x.a[3]*y.a[3]}};\n\
    \    }\n    friend bool operator==(const Matrix&,const Matrix&)=default;\n};\n\
    int main() {\n    std::mt19937 rng(6874311);\n    for (int t=0;t<1800;++t) {\n\
    \        int n=t<512?t:int(rng()%700);\n        int b=0;\n        while((b+1)*(b+1)<=n)\
    \ ++b;\n        if(t%3==1) b+=rng()%(n-b+1);\n        if(t%3==2) b=n;\n      \
    \  std::vector<V> f(n+1),g(n+1),h(n+1),F(n+1),G(n+1),H(n+1);\n        for(int\
    \ i=1;i<=n;++i) {\n            f[i]=int(rng()%21)-10;\n            g[i]=i==1?1:int(rng()%37)-18;\n\
    \        }\n        for(int i=1;i<=n;++i) for(int j=1;i*j<=n;++j) h[i*j]+=f[i]*g[j];\n\
    \        for(int i=1;i<=n;++i) {\n            F[i]=F[i-1]+f[i]; G[i]=G[i-1]+g[i];\
    \ H[i]=H[i-1]+h[i];\n        }\n        auto gsum=[&](U i){ assert(i<=U(n)); return\
    \ G[i]; };\n        auto hsum=[&](U i){ assert(i<=U(n)); return H[i]; };\n   \
    \     assert(summatory_deconvolution(n,std::span<const V>(F.data(),b+1),gsum,hsum)==F[n]);\n\
    \        if(b && b*b<=n) {\n            bool rejected=false;\n            try\
    \ { summatory_deconvolution(n,std::span<const V>(F.data(),b),gsum,hsum); }\n \
    \           catch(const std::invalid_argument&) { rejected=true; }\n         \
    \   assert(rejected);\n        }\n    }\n\n    for(int t=0;t<70;++t) {\n     \
    \   constexpr int n=64,b=8;\n        std::vector<Matrix> f(n+1),g(n+1),h(n+1),F(n+1),G(n+1),H(n+1);\n\
    \        for(int i=1;i<=n;++i) {\n            for(auto& x:f[i].a) x=int(rng()%11)-5;\n\
    \            for(auto& x:g[i].a) x=int(rng()%17)-8;\n        }\n        g[1]=Matrix{{1,0,0,1}};\n\
    \        for(int i=1;i<=n;++i) for(int j=1;i*j<=n;++j)\n            h[i*j]=h[i*j]+g[i]*f[j];\n\
    \        for(int i=1;i<=n;++i) {\n            F[i]=F[i-1]+f[i]; G[i]=G[i-1]+g[i];\
    \ H[i]=H[i-1]+h[i];\n        }\n        assert(summatory_deconvolution(n,std::span<const\
    \ Matrix>(F.data(),b+1),\n            [&](U x){return G[x];},[&](U x){return H[x];})==F[n]);\n\
    \    }\n\n    // f=mu, g=1 gives h=delta_1. Compute each mu independently by factoring.\n\
    \    constexpr U n=1000000,b=1000;\n    std::vector<V> mobius(n+1);\n    for (U\
    \ i=1;i<=n;++i) {\n        U x=i; V mu=1;\n        for(U p=2;p<=x/p;++p) if(x%p==0)\
    \ {\n            x/=p;\n            if(x%p==0) {mu=0;break;}\n            mu=-mu;\n\
    \        }\n        if(x>1) mu=-mu;\n        mobius[i]=mobius[i-1]+mu;\n    }\n\
    \    auto G=[](U x){return V(x);};\n    auto H=[](U x){return V(x>0);};\n    assert(summatory_deconvolution(n,std::span<const\
    \ V>(mobius.data(),b+1),G,H)==mobius[n]);\n    bool rejected=false;\n    try {\
    \ summatory_deconvolution(0,std::span<const V>(),G,H); }\n    catch(const std::invalid_argument&)\
    \ { rejected=true; }\n    assert(rejected);\n    rejected=false;\n    try { summatory_deconvolution(std::numeric_limits<U>::max(),std::span<const\
    \ V>(mobius.data(),b+1),G,H); }\n    catch(const std::invalid_argument&) { rejected=true;\
    \ }\n    assert(rejected);\n}\n"
  dependsOn:
  - daily/math/SummatoryDeconvolution.hpp
  isVerificationFile: false
  path: tests/summatory_deconvolution.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/summatory_deconvolution.cpp
layout: document
redirect_from:
- /library/tests/summatory_deconvolution.cpp
- /library/tests/summatory_deconvolution.cpp.html
title: tests/summatory_deconvolution.cpp
---
