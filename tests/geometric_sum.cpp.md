---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/fps/GeometricSum.hpp
    title: "\u6307\u6570\u91CD\u307F\u4ED8\u304D\u591A\u9805\u5F0F\u306E\u7D2F\u7A4D\
      \u548C\u30FB\u5DEE\u5206\u65B9\u7A0B\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/fps/GeometricSum.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/GeometricSum.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Weighted discrete antiderivatives over an exact field, in sample or\n\
    // coefficient form. A table of m consecutive samples needs m! nonzero.\ntemplate<class\
    \ F>\nclass GeometricSum {\n    using V = std::vector<F>;\n    F ratio_, constant_\
    \ = F(0);\n    V partial_, weight_;\n\n    static F pow(F x,std::uint64_t k) {\n\
    \        F v(1);\n        for (;k;k>>=1,x=x*x) if (k&1) v=v*x;\n        return\
    \ v;\n    }\n    static F integer(std::uint64_t n) {\n        F v(0),b(1);\n \
    \       for (;n;n>>=1,b=b+b) if (n&1) v=v+b;\n        return v;\n    }\n    static\
    \ int size(std::size_t m) {\n        if (!m) throw std::invalid_argument(\"GeometricSum\
    \ samples\");\n        if (m>INT_MAX/2) throw std::length_error(\"GeometricSum\
    \ degree\");\n        return int(m);\n    }\n    static V invfact(int m,F& fact)\
    \ {\n        fact=F(1);\n        for (int i=1;i<=m;++i) fact=fact*F(i);\n    \
    \    if (fact==F(0)) throw std::domain_error(\"GeometricSum characteristic\");\n\
    \        V t(m+1,F(0));\n        t[m]=fact.inv();\n        for (int i=m;i>0;--i)\
    \ t[i-1]=t[i]*F(i);\n        return t;\n    }\n\npublic:\n    // f(0),...,f(m-1),\
    \ deg f < m. The scaled Lagrange table at 0,...,m\n    // interpolates ratio^(m-i)*(S(i)-constant),\
    \ even for zero ratio.\n    GeometricSum(F ratio,const V& samples):ratio_(ratio)\
    \ {\n        int m=size(samples.size());\n        F fact(1),mult(1);\n       \
    \ weight_=invfact(m,fact);\n        for (int i=0;i<=m/2;++i) {\n            F\
    \ w=weight_[i]*weight_[m-i];\n            weight_[i]=w;\n            weight_[m-i]=w;\n\
    \        }\n        partial_.assign(m+1,F(0));\n        for (int i=0;i<m;++i)\
    \ {\n            partial_[i+1]=partial_[i]+mult*samples[i];\n            mult=mult*ratio;\n\
    \        }\n        mult=F(1);\n        F acc(0);\n        for (int i=m;i>=0;--i)\
    \ {\n            F w=mult*weight_[i];\n            acc=acc+w*partial_[i];\n  \
    \          weight_[i]=w;\n            mult=mult*(F(0)-ratio);\n        }\n   \
    \     if (!(ratio==F(1))) constant_=fact*acc*pow(F(1)-ratio,m).inv();\n      \
    \  for (int i=0;i<=m;++i) weight_[i]=weight_[i]*(partial_[i]-constant_);\n   \
    \ }\n\n    // Power samples i^degree by a multiplicative linear sieve. 0^0=1.\n\
    \    static GeometricSum power(F r,int degree) {\n        if (degree<0) throw\
    \ std::invalid_argument(\"GeometricSum negative exponent\");\n        int m=size(std::size_t(degree)+1);\n\
    \        V samples(m,F(1));\n        if (degree) samples[0]=F(0);\n        {\n\
    \            std::vector<int> primes;\n            std::vector<unsigned char>\
    \ composite(m,0);\n            for (int i=2;i<m;++i) {\n                if (!composite[i])\
    \ {\n                    primes.push_back(i);\n                    samples[i]=pow(F(i),degree);\n\
    \                }\n                int top=(m-1)/i;\n                for (int\
    \ p : primes) {\n                    if (p>top) break;\n                    composite[i*p]=1;\n\
    \                    samples[i*p]=samples[i]*samples[p];\n                   \
    \ if (i%p==0) break;\n                }\n            }\n        }\n        return\
    \ GeometricSum(r,samples);\n    }\n\n    // Sum_{0<=i<n} ratio^i f(i). No divisions\
    \ depending on the query,\n    // including when n reduces to one of the sample\
    \ nodes.\n    F prefix(std::uint64_t n) const {\n        if (n<partial_.size())\
    \ return partial_[std::size_t(n)];\n        int m=int(partial_.size())-1;\n  \
    \      F x=integer(n), value(0), product(1);\n        for (int i=0;i<=m;++i) {\n\
    \            F t=x-F(i);\n            value=value*t+product*weight_[i];\n    \
    \        product=product*t;\n        }\n        return constant_+pow(ratio_,n-m)*value;\n\
    \    }\n    // Rational generating function evaluated at ratio (not convergence).\n\
    \    F limit() const {\n        if (ratio_==F(1)) throw std::domain_error(\"GeometricSum\
    \ ratio one\");\n        return constant_;\n    }\n\n    // Ascending coefficients\
    \ of g such that r*g(X+h)-g(X)=f(X).\n    // Return m+1 entries; normalize g(0)=0\
    \ for r=1. The convolution\n    // callback returns the full linear product of\
    \ nonempty vectors.\n    template<class Conv>\n    static V antidifference(F r,F\
    \ h,const V& coeff,Conv conv) {\n        int m=size(coeff.size());\n        bool\
    \ integrate=r==F(1);\n        if (integrate && h==F(0)) throw std::domain_error(\"\
    GeometricSum zero step\");\n        F fact(1);\n        V inv=invfact(m,fact);\n\
    \        V a(m,F(0)),b(m,F(0));\n        F power=integrate ? h : r;\n        fact=F(1);\n\
    \        for (int i=0;i<m;++i) {\n            // a is the symbol of r exp(h D)\
    \ - 1 (divided by D for r=1).\n            a[i]=power*inv[i+int(integrate)];\n\
    \            power=power*h;\n            b[m-1-i]=coeff[i]*fact;\n           \
    \ fact=fact*F(i+1);\n        }\n        if (!integrate) a[0]=a[0]-F(1);\n    \
    \    auto multiply=[&](const V& x,const V& y) {\n            V z=conv(x,y);\n\
    \            if (z.size()!=x.size()+y.size()-1)\n                throw std::invalid_argument(\"\
    GeometricSum convolution length\");\n            return z;\n        };\n     \
    \   V inverse(1,a[0].inv());\n        for (int k=1;k<m;) {\n            int s=std::min(2*k,m);\n\
    \            V error=multiply(V(a.begin(),a.begin()+s),inverse);\n           \
    \ // The first k coefficients of a*inverse are 1,0,...,0.\n            V tail=multiply(V(error.begin()+k,error.begin()+s),inverse);\n\
    \            for (int i=0;i<s-k;++i) inverse.push_back(F(0)-tail[i]);\n      \
    \      k=s;\n        }\n        b=multiply(inverse,b);\n        V answer(m+1,F(0));\n\
    \        for (int i=0;i<m;++i) {\n            int j=i+int(integrate);\n      \
    \      answer[j]=b[m-1-i]*inv[j];\n        }\n        return answer;\n    }\n\
    };\n\n} // namespace eez::fast\n#line 2 \"tests/geometric_sum.cpp\"\n#include\
    \ <cassert>\n#line 4 \"tests/geometric_sum.cpp\"\n#include <random>\n#line 6 \"\
    tests/geometric_sum.cpp\"\n#include <iostream>\ntemplate<int P>struct F{\n int\
    \ a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F y)const{return a+y.a;} F\
    \ operator-(F y)const{return a-y.a;} F operator*(F y)const{return a*y.a;} bool\
    \ operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int i=1;i<P;++i)if(a*i%P==1)return\
    \ i;std::abort();}\n};\ntemplate<int P>void test(std::mt19937_64& g){\n using\
    \ Z=F<P>;using G=eez::fast::GeometricSum<Z>;using V=std::vector<Z>;\n auto eval=[](const\
    \ V& a,Z x){Z v(0);for(auto i=a.rbegin();i!=a.rend();++i)v=v*x+*i;return v;};\n\
    \ auto conv=[](const V& a,const V& b){V c(a.size()+b.size()-1,Z(0));for(size_t\
    \ i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return\
    \ c;};\n auto pow=[](Z x,uint64_t a){Z r(1);for(;a;a>>=1,x=x*x)if(a&1)r=r*x;return\
    \ r;};\n auto pref=[&](const V& a,Z r,uint64_t n){\n if(r==Z(0))return n?a.front():Z(0);\n\
    \ uint64_t period=P*(P-1),rest=n%period;Z part(0),all(0),f(1);\n for(uint64_t\
    \ i=0;i<period;++i){auto t=f*eval(a,Z(i%P));all=all+t;if(i<rest)part=part+t;f=f*r;}\n\
    \ return all*Z((n/period)%P)+part;};\n for(int j=0;j<250;++j){\n  int n=1+g()%std::min(P-1,130);V\
    \ a(n,Z(0)),s(n,Z(0));for(auto&x:a)x=g()%P;\n  for(int i=0;i<n;++i)s[i]=eval(a,Z(i));\n\
    \  Z r(g()%P),h(g()%P);G f(r,s);\n  for(auto k:{uint64_t(0),uint64_t(1),uint64_t(UINT64_MAX),uint64_t(g())})assert(f.prefix(k)==pref(a,r,k));\n\
    \  if(!(r==Z(1)&&h==Z(0))){\n   auto b=G::antidifference(r,h,a,conv);\n   assert(b.size()==a.size()+1);\n\
    \   for(int i=0;i<P;++i)assert(r*eval(b,Z(i)+h)-eval(b,Z(i))==eval(a,Z(i)));\n\
    \   if(r==Z(1))assert(b.front()==Z(0));\n   else{assert(b.back()==Z(0));assert(f.limit()==Z(0)-G::antidifference(r,Z(1),a,conv).front());}\n\
    \  }\n  int d=g()%std::min(P-1,120);V mon(d+1,Z(0));mon[d]=Z(1);auto u=G::power(r,d);auto\
    \ k=g();\n  assert(u.prefix(k)==pref(mon,r,k));assert(u.prefix(7)-u.prefix(6)==pow(r,6)*pow(Z(6),d));\n\
    \ }\n}\nvoid invalids(){\n using Z=F<137>;using G=eez::fast::GeometricSum<Z>;\n\
    \ auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<std::invalid_argument>([]{G\
    \ g(Z(1),{});});\n fail.operator()<std::invalid_argument>([]{(void)G::power(Z(1),-1);});\n\
    \ fail.operator()<std::domain_error>([]{G g(Z(2),std::vector<Z>(137,Z(0)));});\n\
    \ fail.operator()<std::domain_error>([]{G g(Z(1),{Z(0)});(void)g.limit();});\n\
    \ auto bad=[](const auto&,const auto&){return std::vector<Z>{};};\n fail.operator()<std::domain_error>([&]{(void)G::antidifference(Z(1),Z(0),{Z(1)},bad);});\n\
    \ fail.operator()<std::invalid_argument>([&]{(void)G::antidifference(Z(1),Z(1),std::vector<Z>(100,Z(1)),bad);});\n\
    }\nint main(){invalids();std::mt19937_64 g(8230493);test<2>(g);test<3>(g);test<11>(g);test<137>(g);std::cout<<\"\
    passed\\n\";}\n"
  code: "#include \"../fast/fps/GeometricSum.hpp\"\n#include <cassert>\n#include <cstdint>\n\
    #include <random>\n#include <vector>\n#include <iostream>\ntemplate<int P>struct\
    \ F{\n int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F y)const{return a+y.a;}\
    \ F operator-(F y)const{return a-y.a;} F operator*(F y)const{return a*y.a;} bool\
    \ operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int i=1;i<P;++i)if(a*i%P==1)return\
    \ i;std::abort();}\n};\ntemplate<int P>void test(std::mt19937_64& g){\n using\
    \ Z=F<P>;using G=eez::fast::GeometricSum<Z>;using V=std::vector<Z>;\n auto eval=[](const\
    \ V& a,Z x){Z v(0);for(auto i=a.rbegin();i!=a.rend();++i)v=v*x+*i;return v;};\n\
    \ auto conv=[](const V& a,const V& b){V c(a.size()+b.size()-1,Z(0));for(size_t\
    \ i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return\
    \ c;};\n auto pow=[](Z x,uint64_t a){Z r(1);for(;a;a>>=1,x=x*x)if(a&1)r=r*x;return\
    \ r;};\n auto pref=[&](const V& a,Z r,uint64_t n){\n if(r==Z(0))return n?a.front():Z(0);\n\
    \ uint64_t period=P*(P-1),rest=n%period;Z part(0),all(0),f(1);\n for(uint64_t\
    \ i=0;i<period;++i){auto t=f*eval(a,Z(i%P));all=all+t;if(i<rest)part=part+t;f=f*r;}\n\
    \ return all*Z((n/period)%P)+part;};\n for(int j=0;j<250;++j){\n  int n=1+g()%std::min(P-1,130);V\
    \ a(n,Z(0)),s(n,Z(0));for(auto&x:a)x=g()%P;\n  for(int i=0;i<n;++i)s[i]=eval(a,Z(i));\n\
    \  Z r(g()%P),h(g()%P);G f(r,s);\n  for(auto k:{uint64_t(0),uint64_t(1),uint64_t(UINT64_MAX),uint64_t(g())})assert(f.prefix(k)==pref(a,r,k));\n\
    \  if(!(r==Z(1)&&h==Z(0))){\n   auto b=G::antidifference(r,h,a,conv);\n   assert(b.size()==a.size()+1);\n\
    \   for(int i=0;i<P;++i)assert(r*eval(b,Z(i)+h)-eval(b,Z(i))==eval(a,Z(i)));\n\
    \   if(r==Z(1))assert(b.front()==Z(0));\n   else{assert(b.back()==Z(0));assert(f.limit()==Z(0)-G::antidifference(r,Z(1),a,conv).front());}\n\
    \  }\n  int d=g()%std::min(P-1,120);V mon(d+1,Z(0));mon[d]=Z(1);auto u=G::power(r,d);auto\
    \ k=g();\n  assert(u.prefix(k)==pref(mon,r,k));assert(u.prefix(7)-u.prefix(6)==pow(r,6)*pow(Z(6),d));\n\
    \ }\n}\nvoid invalids(){\n using Z=F<137>;using G=eez::fast::GeometricSum<Z>;\n\
    \ auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<std::invalid_argument>([]{G\
    \ g(Z(1),{});});\n fail.operator()<std::invalid_argument>([]{(void)G::power(Z(1),-1);});\n\
    \ fail.operator()<std::domain_error>([]{G g(Z(2),std::vector<Z>(137,Z(0)));});\n\
    \ fail.operator()<std::domain_error>([]{G g(Z(1),{Z(0)});(void)g.limit();});\n\
    \ auto bad=[](const auto&,const auto&){return std::vector<Z>{};};\n fail.operator()<std::domain_error>([&]{(void)G::antidifference(Z(1),Z(0),{Z(1)},bad);});\n\
    \ fail.operator()<std::invalid_argument>([&]{(void)G::antidifference(Z(1),Z(1),std::vector<Z>(100,Z(1)),bad);});\n\
    }\nint main(){invalids();std::mt19937_64 g(8230493);test<2>(g);test<3>(g);test<11>(g);test<137>(g);std::cout<<\"\
    passed\\n\";}\n"
  dependsOn:
  - fast/fps/GeometricSum.hpp
  isVerificationFile: false
  path: tests/geometric_sum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/geometric_sum.cpp
layout: document
redirect_from:
- /library/tests/geometric_sum.cpp
- /library/tests/geometric_sum.cpp.html
title: tests/geometric_sum.cpp
---
