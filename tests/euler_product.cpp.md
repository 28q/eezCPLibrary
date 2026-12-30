---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/fps/EulerProduct.hpp
    title: "\u6709\u9650 Euler \u7A4D\u306E\u4FC2\u6570\u30FB\u6307\u6570\u611F\u5EA6\
      \u30FB\u9078\u629E\u500B\u6570\u306E\u7DCF\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/EulerProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/EulerProduct.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Capped Euler products G=product_i (1+z+...+z^cap)^multiplicity,\n//\
    \ z=x^weight, in an exact field with n! nonzero, modulo x^(n+1).\n// Conv computes\
    \ a full linear convolution of nonempty vectors.\ntemplate<class F,class Conv>\n\
    class EulerProduct {\npublic:\n    struct Factor { int weight; std::uint64_t cap;\
    \ F multiplicity; };\n    struct Response { F multiplicity, usage; };\n\nprivate:\n\
    \    using V=std::vector<F>;\n    int n_;\n    std::vector<Factor> factors_;\n\
    \    Conv conv_;\n    V inv_, g_;\n\n    static V inverses(int n) {\n        if\
    \ (n<0) throw std::invalid_argument(\"EulerProduct negative degree\");\n     \
    \   if (n>INT_MAX/4) throw std::length_error(\"EulerProduct degree\");\n     \
    \   V a(n+1,F(1));\n        for (int i=1;i<=n;++i) a[i]=a[i-1]*F(i);\n       \
    \ if (a[n]==F(0)) throw std::domain_error(\"EulerProduct characteristic\");\n\
    \        F x=a[n].inv();\n        for (int i=n;i>0;--i) {\n            a[i]=a[i-1]*x;\n\
    \            x=x*F(i);\n        }\n        return a;\n    }\n    static V product(const\
    \ V& a,const V& b,const Conv& conv) {\n        V c=conv(a,b);\n        if (c.size()!=a.size()+b.size()-1)\n\
    \            throw std::invalid_argument(\"EulerProduct convolution length\");\n\
    \        return c;\n    }\n    // Extend g*h=1 mod x^k to precision s<=2k.\n \
    \   static void extend(const V& g,V& h,int s,const Conv& conv) {\n        int\
    \ k=int(h.size());\n        V r=product(V(g.begin(),g.begin()+s),h,conv);\n  \
    \      V t=product(V(r.begin()+k,r.begin()+s),h,conv);\n        for (int i=0;i<s-k;++i)\
    \ h.push_back(F(0)-t[i]);\n    }\n    // Return 0 for a cutoff outside the truncation,\
    \ without overflowing cap+1.\n    int cutoff(const Factor& f) const {\n      \
    \  if (f.cap>=std::uint64_t(n_/f.weight)) return 0;\n        return f.weight*(int(f.cap)+1);\n\
    \    }\n    void build() {\n        V logd(n_+1,F(0));\n        for (const auto&\
    \ f : factors_) {\n            if (f.weight<=0) throw std::invalid_argument(\"\
    EulerProduct weight\");\n            if (f.weight>n_) continue;\n            int\
    \ b=cutoff(f);\n            logd[f.weight]=logd[f.weight]+f.multiplicity;\n  \
    \          if (b) logd[b]=logd[b]-f.multiplicity;\n        }\n        // Turn\
    \ unbounded exponents into x G'/G by a divisor sum.\n        for (int d=n_;d>0;--d)\
    \ {\n            F z=F(d)*logd[d];\n            logd[d]=z;\n            for (int\
    \ i=d+d;i<=n_;i+=d) logd[i]=logd[i]+z;\n        }\n        g_.assign(1,F(1));\n\
    \        V inverse(1,F(1));\n        for (int k=1;k<=n_;) {\n            int s=std::min(2*k,n_+1);\n\
    \            // Residual H*g-x*g' vanishes below k. Above k, g is\n          \
    \  // truncated, so the residual is exactly the tail of H*g.\n            V r=product(V(logd.begin(),logd.begin()+s),g_,conv_);\n\
    \            V delta=product(V(r.begin()+k,r.begin()+s),inverse,conv_);\n    \
    \        delta.resize(s-k,F(0));\n            for (int i=k;i<s;++i) delta[i-k]=delta[i-k]*inv_[i];\n\
    \            V tail=product(delta,g_,conv_);\n            g_.insert(g_.end(),tail.begin(),tail.begin()+(s-k));\n\
    \            if (s<=n_) extend(g_,inverse,s,conv_);\n            k=s;\n      \
    \  }\n    }\n\npublic:\n    EulerProduct(int n,std::vector<Factor> factors,Conv\
    \ conv)\n        : n_(n), factors_(std::move(factors)), conv_(std::move(conv)),\
    \ inv_(inverses(n)) {\n        build();\n    }\n\n    const V& coefficients()\
    \ const { return g_; }\n\n    // Derivatives of reward dot G w.r.t. each multiplicity\
    \ and each\n    // marking variable z -> t_i z evaluated at t_i=1, respectively.\n\
    \    std::vector<Response> pullback(const V& reward) const {\n        if (reward.size()!=g_.size())\
    \ throw std::invalid_argument(\"EulerProduct reward size\");\n        V corr=product(V(reward.rbegin(),reward.rend()),g_,conv_);\n\
    \        V count(n_+1,F(0)), log(n_+1,F(0));\n        for (int d=1;d<=n_;++d)\
    \ {\n            for (int j=1,i=d;i<=n_;i+=d,++j) {\n                const F&\
    \ z=corr[n_-i];\n                count[d]=count[d]+z;\n                log[d]=log[d]+z*inv_[j];\n\
    \            }\n        }\n        std::vector<Response> result;\n        result.reserve(factors_.size());\n\
    \        for (const auto& f : factors_) {\n            int w=f.weight;\n     \
    \       if (w>n_) {\n                result.push_back({F(0),F(0)});\n        \
    \        continue;\n            }\n            int b=cutoff(f);\n            result.push_back({log[w]-log[b],f.multiplicity*(count[w]-F(b/w)*count[b])});\n\
    \        }\n        return result;\n    }\n\n    // Normalized inverse transform:\
    \ G=product_d (1-x^d)^(-a[d]).\n    // Returns n+1 entries, including a[0]=0,\
    \ not the original capped list.\n    static V factorize(const V& g,const Conv&\
    \ conv) {\n        if (g.empty() || !(g[0]==F(1))) throw std::invalid_argument(\"\
    EulerProduct constant\");\n        if (g.size()-1>INT_MAX/4) throw std::length_error(\"\
    EulerProduct degree\");\n        int n=int(g.size())-1;\n        V inv=inverses(n);\n\
    \        V h(1,F(1));\n        for (int k=1;k<=n;k*=2) extend(g,h,std::min(2*k,n+1),conv);\n\
    \        V a=g;\n        for (int i=0;i<=n;++i) a[i]=a[i]*F(i);\n        a=product(a,h,conv);\n\
    \        a.resize(n+1,F(0));\n        for (int d=1;d<=n;++d) {\n            for\
    \ (int j=d+d;j<=n;j+=d) a[j]=a[j]-a[d];\n            a[d]=a[d]*inv[d];\n     \
    \   }\n        return a;\n    }\n};\n\n} // namespace eez::fast\n#line 2 \"tests/euler_product.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/euler_product.cpp\"\n#include <iostream>\n\
    #include <random>\n#line 8 \"tests/euler_product.cpp\"\ntemplate<int P>struct\
    \ F{\n int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F y)const{return a+y.a;}\
    \ F operator-(F y)const{return a-y.a;} F operator*(F y)const{return a*y.a;} bool\
    \ operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int i=1;i<P;++i)if(a*i%P==1)return\
    \ i;std::abort();}\n};\ntemplate<class Z>std::vector<Z> full(const std::vector<Z>&a,const\
    \ std::vector<Z>&b){\n if(a.empty()||b.empty())return {};\n std::vector<Z> c(a.size()+b.size()-1,Z(0));for(size_t\
    \ i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return\
    \ c;\n}\ntemplate<int P>void test(std::mt19937& g){\n using Z=F<P>;using V=std::vector<Z>;using\
    \ C=decltype(&full<Z>);using D=eez::fast::EulerProduct<Z,C>;using Factor=typename\
    \ D::Factor;\n for(int trial=0;trial<550;++trial){\n  int n=g()%std::min(P,trial%15?45:120),k=g()%7;std::vector<Factor>\
    \ factors;\n  for(int i=0;i<k;++i)factors.push_back({int(g()%(n+5))+1,g()%4?uint64_t(g()%8):UINT64_MAX,Z(g()%P)});\n\
    \  auto mul=[&](const V&a,const V&b){auto c=full(a,b);c.resize(n+1,Z(0));return\
    \ c;};\n  V all(n+1,Z(0));all[0]=Z(1);std::vector<V> log,usage;\n  for(auto [w,c,a]:factors){\n\
    \   V u(n+1,Z(0)),du(n+1,Z(0));\n   for(int j=1;j<=n/w&&uint64_t(j)<=c;++j){u[j*w]=Z(1);du[j*w]=Z(j);}\n\
    \   V p(n+1,Z(0)),s=p,l=p,q=p;p[0]=s[0]=Z(1);\n   Z b(1);\n   for(int j=1;j<=n/w;++j){\n\
    \    p=mul(p,u);b=b*(a-Z(j-1))*Z(j).inv();auto v=Z(j).inv()*Z(j%2?1:-1);\n   \
    \ for(int x=0;x<=n;++x){s[x]=s[x]+b*p[x];l[x]=l[x]+v*p[x];}\n   }\n   for(int\
    \ j=1;j<=n;++j){\n    auto z=du[j];for(int s=w;s<=j&&uint64_t(s/w)<=c;s+=w)z=z-q[j-s];q[j]=z;\n\
    \   }\n   for(auto&x:q)x=x*a;\n   all=mul(all,s);log.push_back(l);usage.push_back(q);\n\
    \  }\n  D d(n,factors,&full<Z>);assert(d.coefficients()==all);\n  V reward(n+1,Z(0));for(auto&x:reward)x=g()%P;\n\
    \  auto r=d.pullback(reward);assert(r.size()==factors.size());\n  for(int i=0;i<k;++i){auto\
    \ l=mul(all,log[i]),u=mul(all,usage[i]);Z a(0),b(0);for(int j=0;j<=n;++j){a=a+reward[j]*l[j];b=b+reward[j]*u[j];}assert(r[i].multiplicity==a&&r[i].usage==b);}\n\
    \  auto f=D::factorize(all,&full<Z>);\n  assert(f.size()==all.size()&&f[0]==Z(0));\n\
    \  std::vector<Factor> e;for(int i=1;i<=n;++i)e.push_back({i,UINT64_MAX,f[i]});\n\
    \  assert(D(n,e,&full<Z>).coefficients()==all);\n }\n}\nvoid errors(){\n using\
    \ Z=F<17>;using D=eez::fast::EulerProduct<Z,decltype(&full<Z>)>;\n auto fail=[]<class\
    \ E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<std::invalid_argument>([]{D\
    \ d(-1,{},&full<Z>);});\n fail.operator()<std::invalid_argument>([]{D d(0,{{0,0,Z(0)}},&full<Z>);});\n\
    \ fail.operator()<std::invalid_argument>([]{(void)D::factorize({},&full<Z>);});\n\
    \ fail.operator()<std::invalid_argument>([]{(void)D::factorize({Z(2)},&full<Z>);});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(0,{},&full<Z>);(void)d.pullback({});});\n\
    \ fail.operator()<std::domain_error>([]{D d(17,{},&full<Z>);});\n fail.operator()<std::length_error>([]{D\
    \ d(INT32_MAX,{},&full<Z>);});\n auto bad=[](const std::vector<Z>&,const std::vector<Z>&){return\
    \ std::vector<Z>{};};\n using E=eez::fast::EulerProduct<Z,decltype(bad)>;\n fail.operator()<std::invalid_argument>([&]{E\
    \ d(10,{{1,1,Z(1)}},bad);});\n}\nint main(){errors();std::mt19937 g(785514);test<2>(g);test<3>(g);test<17>(g);test<257>(g);std::cout<<\"\
    passed\\n\";}\n"
  code: "#include \"../fast/fps/EulerProduct.hpp\"\n#include <cassert>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <iostream>\n#include <random>\n#include <vector>\n\
    template<int P>struct F{\n int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F\
    \ y)const{return a+y.a;} F operator-(F y)const{return a-y.a;} F operator*(F y)const{return\
    \ a*y.a;} bool operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int\
    \ i=1;i<P;++i)if(a*i%P==1)return i;std::abort();}\n};\ntemplate<class Z>std::vector<Z>\
    \ full(const std::vector<Z>&a,const std::vector<Z>&b){\n if(a.empty()||b.empty())return\
    \ {};\n std::vector<Z> c(a.size()+b.size()-1,Z(0));for(size_t i=0;i<a.size();++i)for(size_t\
    \ j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return c;\n}\ntemplate<int P>void\
    \ test(std::mt19937& g){\n using Z=F<P>;using V=std::vector<Z>;using C=decltype(&full<Z>);using\
    \ D=eez::fast::EulerProduct<Z,C>;using Factor=typename D::Factor;\n for(int trial=0;trial<550;++trial){\n\
    \  int n=g()%std::min(P,trial%15?45:120),k=g()%7;std::vector<Factor> factors;\n\
    \  for(int i=0;i<k;++i)factors.push_back({int(g()%(n+5))+1,g()%4?uint64_t(g()%8):UINT64_MAX,Z(g()%P)});\n\
    \  auto mul=[&](const V&a,const V&b){auto c=full(a,b);c.resize(n+1,Z(0));return\
    \ c;};\n  V all(n+1,Z(0));all[0]=Z(1);std::vector<V> log,usage;\n  for(auto [w,c,a]:factors){\n\
    \   V u(n+1,Z(0)),du(n+1,Z(0));\n   for(int j=1;j<=n/w&&uint64_t(j)<=c;++j){u[j*w]=Z(1);du[j*w]=Z(j);}\n\
    \   V p(n+1,Z(0)),s=p,l=p,q=p;p[0]=s[0]=Z(1);\n   Z b(1);\n   for(int j=1;j<=n/w;++j){\n\
    \    p=mul(p,u);b=b*(a-Z(j-1))*Z(j).inv();auto v=Z(j).inv()*Z(j%2?1:-1);\n   \
    \ for(int x=0;x<=n;++x){s[x]=s[x]+b*p[x];l[x]=l[x]+v*p[x];}\n   }\n   for(int\
    \ j=1;j<=n;++j){\n    auto z=du[j];for(int s=w;s<=j&&uint64_t(s/w)<=c;s+=w)z=z-q[j-s];q[j]=z;\n\
    \   }\n   for(auto&x:q)x=x*a;\n   all=mul(all,s);log.push_back(l);usage.push_back(q);\n\
    \  }\n  D d(n,factors,&full<Z>);assert(d.coefficients()==all);\n  V reward(n+1,Z(0));for(auto&x:reward)x=g()%P;\n\
    \  auto r=d.pullback(reward);assert(r.size()==factors.size());\n  for(int i=0;i<k;++i){auto\
    \ l=mul(all,log[i]),u=mul(all,usage[i]);Z a(0),b(0);for(int j=0;j<=n;++j){a=a+reward[j]*l[j];b=b+reward[j]*u[j];}assert(r[i].multiplicity==a&&r[i].usage==b);}\n\
    \  auto f=D::factorize(all,&full<Z>);\n  assert(f.size()==all.size()&&f[0]==Z(0));\n\
    \  std::vector<Factor> e;for(int i=1;i<=n;++i)e.push_back({i,UINT64_MAX,f[i]});\n\
    \  assert(D(n,e,&full<Z>).coefficients()==all);\n }\n}\nvoid errors(){\n using\
    \ Z=F<17>;using D=eez::fast::EulerProduct<Z,decltype(&full<Z>)>;\n auto fail=[]<class\
    \ E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<std::invalid_argument>([]{D\
    \ d(-1,{},&full<Z>);});\n fail.operator()<std::invalid_argument>([]{D d(0,{{0,0,Z(0)}},&full<Z>);});\n\
    \ fail.operator()<std::invalid_argument>([]{(void)D::factorize({},&full<Z>);});\n\
    \ fail.operator()<std::invalid_argument>([]{(void)D::factorize({Z(2)},&full<Z>);});\n\
    \ fail.operator()<std::invalid_argument>([]{D d(0,{},&full<Z>);(void)d.pullback({});});\n\
    \ fail.operator()<std::domain_error>([]{D d(17,{},&full<Z>);});\n fail.operator()<std::length_error>([]{D\
    \ d(INT32_MAX,{},&full<Z>);});\n auto bad=[](const std::vector<Z>&,const std::vector<Z>&){return\
    \ std::vector<Z>{};};\n using E=eez::fast::EulerProduct<Z,decltype(bad)>;\n fail.operator()<std::invalid_argument>([&]{E\
    \ d(10,{{1,1,Z(1)}},bad);});\n}\nint main(){errors();std::mt19937 g(785514);test<2>(g);test<3>(g);test<17>(g);test<257>(g);std::cout<<\"\
    passed\\n\";}\n"
  dependsOn:
  - fast/fps/EulerProduct.hpp
  isVerificationFile: false
  path: tests/euler_product.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/euler_product.cpp
layout: document
redirect_from:
- /library/tests/euler_product.cpp
- /library/tests/euler_product.cpp.html
title: tests/euler_product.cpp
---
