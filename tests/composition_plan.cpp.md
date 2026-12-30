---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/fps/CompositionPlan.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u5408\u6210\u30FB\u51AA\u5C04\
      \u5F71\u30FB\u5408\u6210\u9006\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/CompositionPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/CompositionPlan.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nnamespace composition_detail {\ntemplate<class F,class\
    \ Conv>\nstd::vector<F> product(Conv& conv,const std::vector<F>& a,const std::vector<F>&\
    \ b) {\n    auto p = conv(a,b);\n    if (p.size() != a.size()+b.size()-1)\n  \
    \      throw std::invalid_argument(\"CompositionPlan product length\");\n    return\
    \ p;\n}\n} // namespace composition_detail\n\n// Composition with a fixed inner\
    \ g, and its exact transpose. The ring may\n// have positive characteristic or\
    \ zero divisors. g(0) must be zero.\ntemplate<class F,class Conv>\nclass CompositionPlan\
    \ {\n    static_assert(!std::is_same_v<F,bool>, \"use a ring type\");\n    using\
    \ Vec = std::vector<F>;\n    Conv conv_;\n    int n_, N_;\n    // At height h,\
    \ store Q = 1 + y*q with deg_x q < h and deg_y q < N/h.\n    // The coefficient\
    \ of x^i y^j in q lives at j*h+i.\n    std::vector<Vec> levels_;\n\n    Vec product(const\
    \ Vec& a,const Vec& b) {\n        return composition_detail::product(conv_,a,b);\n\
    \    }\n    // Split f(x,y) = e(x^2,y) + x*o(x^2,y). The y stride h prevents\n\
    \    // interference between coefficient rows in all products below.\n    Vec\
    \ parity(const Vec& f,int h,int bit) const {\n        Vec a(N_-h/2,F(0));\n  \
    \      for (int b=0; b<N_; b+=h)\n            for (int j=0; j<h/2; ++j) a[b+j]\
    \ = f[b+2*j+bit];\n        return a;\n    }\n    Vec reduce(const Vec& q,int h)\
    \ {\n        Vec e = parity(q,h,0), o = parity(q,h,1);\n        Vec a = product(e,e),\
    \ b = product(o,o);\n        Vec z(N_,F(0));\n        // (Q(x)Q(-x)-1)/y = 2e\
    \ + y(e^2-x^2 o^2).\n        for (int i=0; i<N_; i+=h/2) for (int j=0; j<h/2;\
    \ ++j) {\n            if (2*i<N_) z[i+j] = e[2*i+j]+e[2*i+j];\n            if\
    \ (i) {\n                int t = 2*i-h+j;\n                z[i+j] = z[i+j]+a[t];\n\
    \                if (j) z[i+j] = z[i+j]-b[t-1];\n            }\n        }\n  \
    \      return z;\n    }\n    Vec descend(const Vec& p,const Vec& q,int h) {\n\
    \        auto pe = parity(p,h,0), po = parity(p,h,1);\n        auto a = product(po,parity(q,h,0));\n\
    \        auto b = product(pe,parity(q,h,1));\n        Vec z(N_,F(0));\n      \
    \  // The odd part of P(x)Q(-x) is po + y(po*e - pe*o).\n        for (int i=0;\
    \ i<N_; i+=h/2) for (int j=0; j<h/2; ++j) {\n            if (2*i<N_) z[i+j] =\
    \ po[2*i+j];\n            if (i) {\n                int t = 2*i-h+j;\n       \
    \         z[i+j] = z[i+j]+a[t]-b[t];\n            }\n        }\n        return\
    \ z;\n    }\n    Vec ascend(const Vec& w,const Vec& q,int h) {\n        // Transpose\
    \ the product part: drop y^0, reverse the remaining\n        // weights in both\
    \ coordinates and convolve with the same kernels.\n        Vec rev(2*N_-h-h/2,F(0));\n\
    \        for (int i=h/2; i<N_; i+=h/2)\n            for (int j=0; j<h/2; ++j)\
    \ rev[2*N_-2*i-h/2-1-j] = w[i+j];\n        auto a = product(rev,parity(q,h,0));\n\
    \        auto b = product(rev,parity(q,h,1));\n        Vec z(N_,F(0));\n     \
    \   for (int i=0; i<N_; i+=h) for (int j=0; j<h/2; ++j) {\n            int t =\
    \ 2*N_-h-h/2-1-i-j;\n            z[i+2*j] = F(0)-b[t];\n            z[i+2*j+1]\
    \ = w[i/2+j]+a[t];\n        }\n        return z;\n    }\n\npublic:\n    CompositionPlan(const\
    \ Vec& inner, Conv convolution) : conv_(std::move(convolution)) {\n        if\
    \ (inner.size()>INT_MAX/8) throw std::length_error(\"CompositionPlan size\");\n\
    \        n_ = int(inner.size());\n        N_ = int(std::bit_ceil(unsigned(n_)));\n\
    \        if (n_ && !(inner[0] == F(0))) throw std::invalid_argument(\"CompositionPlan\
    \ constant\");\n        if (N_ == 1) return;\n        Vec q(N_,F(0));\n      \
    \  for (int i=0; i<n_; ++i) q[i] = F(0)-inner[i];\n        levels_.push_back(std::move(q));\n\
    \        for (int h=N_; h>2; h/=2) levels_.push_back(reduce(levels_.back(),h));\n\
    \    }\n    int size() const { return n_; }\n\n    // Output k is the dot product\
    \ of weight with g^k mod x^n.\n    Vec project(const Vec& weight) {\n        if\
    \ (weight.size()!=std::size_t(n_)) throw std::invalid_argument(\"CompositionPlan\
    \ weight\");\n        Vec p(N_,F(0));\n        std::reverse_copy(weight.begin(),weight.end(),p.end()-n_);\n\
    \        int h = N_;\n        for (const auto& q : levels_) {\n            p =\
    \ descend(p,q,h);\n            h /= 2;\n        }\n        return Vec(p.begin(),p.begin()+n_);\n\
    \    }\n    Vec compose(const Vec& outer) {\n        if (outer.size()!=std::size_t(n_))\
    \ throw std::invalid_argument(\"CompositionPlan outer\");\n        auto w = outer;\n\
    \        w.resize(N_,F(0));\n        int h = 1;\n        for (auto it=levels_.rbegin();\
    \ it!=levels_.rend(); ++it) {\n            h *= 2;\n            w = ascend(w,*it,h);\n\
    \        }\n        return Vec(w.rbegin(),w.rbegin()+n_);\n    }\n};\n\ntemplate<class\
    \ F,class Conv>\nCompositionPlan(const std::vector<F>&,Conv) -> CompositionPlan<F,Conv>;\n\
    \n// The caller supplies the inverse of f[1]. No division by a coefficient\n//\
    \ index, and no restriction on the characteristic, is needed.\ntemplate<class\
    \ F,class Conv>\nstd::vector<F> revert_series(const std::vector<F>& f, F inverse_linear,\
    \ Conv convolution) {\n    using Vec = std::vector<F>;\n    if (f.size()<2 ||\
    \ !(f[0] == F(0)) || !(f[1]*inverse_linear == F(1)))\n        throw std::invalid_argument(\"\
    revert_series linear term\");\n    if (f.size()>INT_MAX/8) throw std::length_error(\"\
    revert_series size\");\n    int n = int(f.size());\n    Vec g{F(0),inverse_linear};\n\
    \    for (int m=2; m<n; m*=2) {\n        int t = std::min(2*m,n);\n        g.resize(t,F(0));\n\
    \        Vec h = CompositionPlan(g,convolution).compose(Vec(f.begin(),f.begin()+t));\n\
    \        // H = f(g)-x = lambda*x^m + ... . By the chain rule, modulo x^m,\n \
    \       // 1/f'(g) = g'*(1-m*lambda*x^(m-1)). Keep that last correction.\n   \
    \     Vec dg;\n        dg.reserve(m-1);\n        for (int i=1; i<m; ++i) dg.push_back(g[i]*F(i));\n\
    \        Vec d = composition_detail::product(convolution,Vec(h.begin()+m,h.end()),dg);\n\
    \        for (int i=m; i<t && i-m<int(d.size()); ++i) g[i] = F(0)-d[i-m];\n  \
    \      if (t == 2*m) g[t-1] = g[t-1]+F(m)*h[m]*h[m]*g[1];\n    }\n    return g;\n\
    }\n\n} // namespace eez::fast\n#line 2 \"tests/composition_plan.cpp\"\n#include\
    \ <cassert>\n#include <random>\n#line 5 \"tests/composition_plan.cpp\"\ntemplate<int\
    \ M>\nstruct R {\n    int v;\n    explicit R(int x):v((x%M+M)%M){}\n    bool operator==(const\
    \ R&)const=default;\n    R operator+(R b)const{return R(v+b.v);}\n    R operator-(R\
    \ b)const{return R(v-b.v);}\n    R operator*(R b)const{return R(v*b.v);}\n};\n\
    const auto conv=[](const auto& a,const auto& b){\n    using F=typename std::decay_t<decltype(a)>::value_type;\n\
    \    std::vector<F> c(a.size()+b.size()-1,F(0));\n    for(size_t i=0;i<a.size();++i)for(size_t\
    \ j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n    return c;\n};\ntemplate<class\
    \ F>\nstd::vector<F> scalar(const std::vector<F>& f,const std::vector<F>& g){\n\
    \    int n=int(g.size());\n    std::vector<F> v(n,F(0));\n    for(auto it=f.rbegin();it!=f.rend();++it){\n\
    \        v=conv(v,g);\n        v.resize(n,F(0));\n        v[0]=v[0]+*it;\n   \
    \ }\n    return v;\n}\ntemplate<int M>\nvoid run(unsigned seed){\n    using F=R<M>;using\
    \ V=std::vector<F>;\n    std::mt19937 rng(seed);\n    for(int tc=0;tc<240;++tc){\n\
    \        int n=rng()%65;\n        V g(n,F(0)),a(n,F(0)),w(n,F(0));\n        for(int\
    \ i=1;i<n;++i)g[i]=F(rng()%M);\n        for(int i=0;i<n;++i){a[i]=F(rng()%M);w[i]=F(rng()%M);}\n\
    \        eez::fast::CompositionPlan p(g,conv);\n        assert(p.size()==n);\n\
    \        auto b=p.project(w),y=p.compose(a);\n        assert(y==scalar(a,g));\n\
    \        if(n){\n            V power(n,F(0));power[0]=F(1);\n            for(int\
    \ i=0;i<n;++i){\n                F x(0);for(int j=0;j<n;++j)x=x+w[j]*power[j];\n\
    \                assert(b[i]==x);\n                power=conv(power,g);\n    \
    \            power.resize(n,F(0));\n            }\n        }\n        assert(p.compose(w)==scalar(w,g));\n\
    \        if(n>=2){\n            // Units \xB11 exist for all tested rings, incl\
    \ characteristic 2.\n            F inv(tc%2?-1:1);g[1]=inv;\n            auto\
    \ q=eez::fast::revert_series(g,inv,conv);\n            V want(n,F(0));want[1]=F(1);\n\
    \            assert(scalar(g,q)==want&&scalar(q,g)==want);\n            if(n<=22){\n\
    \                V recurrence(n,F(0));\n                for(int i=1;i<n;++i){\n\
    \                    F b0=scalar(g,recurrence)[i];\n                    recurrence[i]=(want[i]-b0)*inv;\n\
    \                }\n                assert(q==recurrence);\n            }\n  \
    \      }\n    }\n}\nint main(){\n    run<2>(2641);run<4>(2642);run<8>(2643);run<9>(2644);run<101>(2645);\n\
    \    using F=R<8>;using V=std::vector<F>;\n    int bad=0;\n    try{(void)eez::fast::CompositionPlan(V{F(1)},conv);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    eez::fast::CompositionPlan\
    \ p(V{F(0),F(1)},conv);\n    try{(void)p.compose({});}catch(const std::invalid_argument&){++bad;}\n\
    \    try{(void)p.project({F(1)});}catch(const std::invalid_argument&){++bad;}\n\
    \    try{(void)eez::fast::revert_series(V{F(0),F(2)},F(1),conv);}\n    catch(const\
    \ std::invalid_argument&){++bad;}\n    auto wrong=[](const V&,const V&){return\
    \ V{};};\n    try{(void)eez::fast::CompositionPlan(V{F(0),F(1),F(0)},wrong);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    assert(bad==5);\n}\n"
  code: "#include \"../fast/fps/CompositionPlan.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <vector>\ntemplate<int M>\nstruct R {\n    int v;\n    explicit\
    \ R(int x):v((x%M+M)%M){}\n    bool operator==(const R&)const=default;\n    R\
    \ operator+(R b)const{return R(v+b.v);}\n    R operator-(R b)const{return R(v-b.v);}\n\
    \    R operator*(R b)const{return R(v*b.v);}\n};\nconst auto conv=[](const auto&\
    \ a,const auto& b){\n    using F=typename std::decay_t<decltype(a)>::value_type;\n\
    \    std::vector<F> c(a.size()+b.size()-1,F(0));\n    for(size_t i=0;i<a.size();++i)for(size_t\
    \ j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n    return c;\n};\ntemplate<class\
    \ F>\nstd::vector<F> scalar(const std::vector<F>& f,const std::vector<F>& g){\n\
    \    int n=int(g.size());\n    std::vector<F> v(n,F(0));\n    for(auto it=f.rbegin();it!=f.rend();++it){\n\
    \        v=conv(v,g);\n        v.resize(n,F(0));\n        v[0]=v[0]+*it;\n   \
    \ }\n    return v;\n}\ntemplate<int M>\nvoid run(unsigned seed){\n    using F=R<M>;using\
    \ V=std::vector<F>;\n    std::mt19937 rng(seed);\n    for(int tc=0;tc<240;++tc){\n\
    \        int n=rng()%65;\n        V g(n,F(0)),a(n,F(0)),w(n,F(0));\n        for(int\
    \ i=1;i<n;++i)g[i]=F(rng()%M);\n        for(int i=0;i<n;++i){a[i]=F(rng()%M);w[i]=F(rng()%M);}\n\
    \        eez::fast::CompositionPlan p(g,conv);\n        assert(p.size()==n);\n\
    \        auto b=p.project(w),y=p.compose(a);\n        assert(y==scalar(a,g));\n\
    \        if(n){\n            V power(n,F(0));power[0]=F(1);\n            for(int\
    \ i=0;i<n;++i){\n                F x(0);for(int j=0;j<n;++j)x=x+w[j]*power[j];\n\
    \                assert(b[i]==x);\n                power=conv(power,g);\n    \
    \            power.resize(n,F(0));\n            }\n        }\n        assert(p.compose(w)==scalar(w,g));\n\
    \        if(n>=2){\n            // Units \xB11 exist for all tested rings, incl\
    \ characteristic 2.\n            F inv(tc%2?-1:1);g[1]=inv;\n            auto\
    \ q=eez::fast::revert_series(g,inv,conv);\n            V want(n,F(0));want[1]=F(1);\n\
    \            assert(scalar(g,q)==want&&scalar(q,g)==want);\n            if(n<=22){\n\
    \                V recurrence(n,F(0));\n                for(int i=1;i<n;++i){\n\
    \                    F b0=scalar(g,recurrence)[i];\n                    recurrence[i]=(want[i]-b0)*inv;\n\
    \                }\n                assert(q==recurrence);\n            }\n  \
    \      }\n    }\n}\nint main(){\n    run<2>(2641);run<4>(2642);run<8>(2643);run<9>(2644);run<101>(2645);\n\
    \    using F=R<8>;using V=std::vector<F>;\n    int bad=0;\n    try{(void)eez::fast::CompositionPlan(V{F(1)},conv);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    eez::fast::CompositionPlan\
    \ p(V{F(0),F(1)},conv);\n    try{(void)p.compose({});}catch(const std::invalid_argument&){++bad;}\n\
    \    try{(void)p.project({F(1)});}catch(const std::invalid_argument&){++bad;}\n\
    \    try{(void)eez::fast::revert_series(V{F(0),F(2)},F(1),conv);}\n    catch(const\
    \ std::invalid_argument&){++bad;}\n    auto wrong=[](const V&,const V&){return\
    \ V{};};\n    try{(void)eez::fast::CompositionPlan(V{F(0),F(1),F(0)},wrong);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    assert(bad==5);\n}\n"
  dependsOn:
  - fast/fps/CompositionPlan.hpp
  isVerificationFile: false
  path: tests/composition_plan.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/composition_plan.cpp
layout: document
redirect_from:
- /library/tests/composition_plan.cpp
- /library/tests/composition_plan.cpp.html
title: tests/composition_plan.cpp
---
