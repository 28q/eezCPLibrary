---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/QuadraticSurdFloorMoments.hpp
    title: "\u4E8C\u6B21\u7121\u7406\u6570\u306E\u5E8A\u95A2\u6570\u30E2\u30FC\u30E1\
      \u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/quadratic_surd_floor_moments.cpp\"\n#include <array>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <random>\n#include <stdexcept>\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #line 2 \"daily/math/QuadraticSurdFloorMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSurdFloorMoments.hpp.html\n\
    // Exact non-modular floor moments over Q(sqrt(D)) with caller-chosen integer\
    \ storage.\n\n#include <cstddef>\n#line 9 \"daily/math/QuadraticSurdFloorMoments.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class Int>\nclass QuadraticSurdFloorMoments\
    \ {\npublic:\n    struct Surd { Int a,b,c; };\n    struct Result { Int sum,index_weighted,binomial,squares;\
    \ };\n\n    explicit QuadraticSurdFloorMoments(Int radicand) : d_(std::move(radicand)),\
    \ root_(0) {\n        if (d_<0) throw std::invalid_argument(\"negative quadratic\
    \ radicand\");\n        root_=isqrt(d_);\n        rational_=root_*root_==d_;\n\
    \    }\n\n    [[nodiscard]] Int floor(const Surd& x) const { return floor_normal(input(x));\
    \ }\n\n    [[nodiscard]] Result moments(std::uint64_t n,const Surd& alpha,const\
    \ Surd& beta) const {\n        const Surd a=input(alpha), b=input(beta);\n   \
    \     const Three t=recurse(n,a,b);\n        return {t.sum,t.weighted,t.binomial,2*t.binomial+t.sum};\n\
    \    }\n\nprivate:\n    struct Three { Int sum,weighted,binomial; };\n    Int\
    \ d_,root_;\n    bool rational_;\n\n    static Int gcd(Int a,Int b) {\n      \
    \  if (a<0) a=-a;\n        if (b<0) b=-b;\n        while (b!=0) {\n          \
    \  Int r=a%b;\n            a=std::move(b);\n            b=std::move(r);\n    \
    \    }\n        return a;\n    }\n\n    static Int isqrt(const Int& x) {\n   \
    \     if (x<2) return x;\n        // Locate the bit length with logarithmically\
    \ many exact shifts.\n        std::size_t lo=0,hi=1;\n        while ((x>>hi)!=0)\
    \ {\n            if (hi>std::numeric_limits<std::size_t>::max()/2)\n         \
    \       throw std::length_error(\"quadratic integer bit length\");\n         \
    \   hi*=2;\n        }\n        while (hi-lo>1) {\n            const auto m=lo+(hi-lo)/2;\n\
    \            if ((x>>m)!=0) lo=m;\n            else hi=m;\n        }\n       \
    \ Int r=Int(1)<<((hi/2)+(hi%2));\n        for (;;) {\n            Int s=(r+x/r)/2;\n\
    \            if (s>=r) return r;\n            r=std::move(s);\n        }\n   \
    \ }\n\n    Surd input(Surd x) const {\n        if (x.c<=0) throw std::invalid_argument(\"\
    nonpositive quadratic denominator\");\n        if (rational_) {\n            x.a+=x.b*root_;\n\
    \            x.b=0;\n        }\n        return reduce(std::move(x));\n    }\n\n\
    \    static Surd reduce(Surd x) {\n        if (x.c<0) { x.a=-x.a; x.b=-x.b; x.c=-x.c;\
    \ }\n        const Int div=gcd(gcd(x.a,x.b),x.c);\n        x.a/=div;\n       \
    \ x.b/=div;\n        x.c/=div;\n        return x;\n    }\n\n    Int floor_normal(const\
    \ Surd& x) const {\n        Int a=x.a;\n        if (x.b!=0) {\n            const\
    \ Int rad=x.b*x.b*d_, r=isqrt(rad);\n            if (x.b>0) a+=r;\n          \
    \  else {\n                a-=r;\n                if (r*r!=rad) --a;\n       \
    \     }\n        }\n        Int q=a/x.c;\n        if (a%x.c<0) --q;\n        return\
    \ q;\n    }\n\n    Surd inverse(const Surd& x) const {\n        if (x.b==0) return\
    \ reduce({x.c,0,x.a});\n        return reduce({x.c*x.a,-x.c*x.b,x.a*x.a-d_*x.b*x.b});\n\
    \    }\n\n    Surd product(const Surd& x,const Surd& y) const {\n        return\
    \ reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});\n    }\n\n    static Int\
    \ choose2(const Int& x) { return x*(x-1)/2; }\n\n    Three recurse(std::uint64_t\
    \ n,Surd a,Surd b) const {\n        if (!n) return {0,0,0};\n        const Int\
    \ A=floor_normal(a), B=floor_normal(b);\n        a.a-=A*a.c;\n        b.a-=B*b.c;\n\
    \        const Int nn=n, last=n-1;\n        const Int H=floor_normal({a.a*last*b.c+b.a*a.c,a.b*last*b.c+b.b*a.c,a.c*b.c});\n\
    \        const Int n2=choose2(nn);\n        Three y{0,0,0};\n        if (H!=0)\
    \ {\n            // z_j is the negative first index reaching layer H-j.\n    \
    \        const Surd inv=inverse(a);\n            b.a-=H*b.c;\n            const\
    \ Three z=recurse(static_cast<std::uint64_t>(H),inv,product(b,inv));\n       \
    \     y={nn*H+z.sum,H*n2-z.binomial-z.sum,nn*choose2(H)+(H-1)*z.sum-z.weighted};\n\
    \        }\n        if (A==0 && B==0) return y;\n        const Int n3=n2*(nn-2)/3;\n\
    \        return {\n            y.sum+A*n2+B*nn,\n            y.weighted+A*(2*n3+n2)+B*n2,\n\
    \            y.binomial+A*y.weighted+B*y.sum+A*A*n3+(choose2(A)+A*B)*n2+nn*choose2(B)\n\
    \        };\n    }\n};\n\n} // namespace eez::daily\n#line 10 \"tests/quadratic_surd_floor_moments.cpp\"\
    \n\nusing Z=boost::multiprecision::cpp_int;\nusing Plan=eez::daily::QuadraticSurdFloorMoments<Z>;\n\
    using X=Plan::Surd;\nusing U=std::uint64_t;\n\n// Compare against k by signs and\
    \ a single exact square comparison.\nbool ge(const X& x,const Z& d,const Z& k)\
    \ {\n    const Z a=x.a-k*x.c, b=x.b;\n    if (d==0 || b==0) return a>=0;\n   \
    \ if (a>=0 && b>0) return true;\n    if (a<0 && b<0) return false;\n    if (b>0)\
    \ return b*b*d>=a*a;\n    return a*a>=b*b*d;\n}\n\nZ floor_scan(const X& x,const\
    \ Z& d) {\n    Z l=-1,r=1;\n    while (!ge(x,d,l)) l*=2;\n    while (ge(x,d,r))\
    \ r*=2;\n    while (r-l>1) {\n        const Z m=l+(r-l)/2;\n        if (ge(x,d,m))\
    \ l=m;\n        else r=m;\n    }\n    return l;\n}\n\nX at(const X& a,const X&\
    \ b,U i) {\n    return {a.a*b.c*i+b.a*a.c,a.b*b.c*i+b.b*a.c,a.c*b.c};\n}\n\nvoid\
    \ trial(const Plan& plan,const Z& d,const X& a,const X& b,U n) {\n    Z s=0,g=0,c=0,q=0;\n\
    \    for (U i=0;i<n;++i) {\n        const X x=at(a,b,i);\n        const Z y=floor_scan(x,d);\n\
    \        assert(plan.floor(x)==y);\n        s+=y; g+=i*y; c+=y*(y-1)/2; q+=y*y;\n\
    \    }\n    const auto r=plan.moments(n,a,b);\n    assert(r.sum==s && r.index_weighted==g\
    \ && r.binomial==c && r.squares==q);\n}\n\nint main() {\n    std::mt19937_64 rng(6643);\n\
    \    U scanned=0;\n    for (int d=0;d<=120;++d) {\n        const Plan plan(d);\n\
    \        for(int rep=0;rep<80;++rep) {\n            const auto gen=[&](){return\
    \ X{int(rng()%25)-12,int(rng()%25)-12,1+rng()%20};};\n            const U n=rng()%25;\n\
    \            trial(plan,d,gen(),gen(),n);\n            scanned+=n;\n        }\n\
    \    }\n    for (int r=0;r<240;++r) {\n        const Z x=(Z(1)<<172)+rng(), d=x*x+(r%3-1);\n\
    \        const Z c=(Z(1)<<192)+rng();\n        const Plan plan(d);\n        const\
    \ U n=5+rng()%12;\n        trial(plan,d,{-x,1,c},{3*x,-3,c},n);\n        trial(plan,d,{x,-1,3},{-x,1,5},n);\n\
    \        scanned+=2*n;\n    }\n\n    const U n=std::numeric_limits<U>::max();\n\
    \    const Z half=n/2, c=Z(1)<<140;\n    // alpha is just above 1/2; beta lies\
    \ between -1/2 and 0.\n    // y[2j]=j-1 and y[2j+1]=j at every U64 index.\n  \
    \  const Plan sqrt2(2);\n    const auto r=sqrt2.moments(n,{c,2,2*c},{0,-1,8});\n\
    \    const Z j1=half*(half-1)/2, j2=half*(half-1)*(2*half-1)/6;\n    const Z tail=half-1,\
    \ s=2*j1-half+tail;\n    const Z weighted=4*j2-j1+2*half*tail, sq=2*j2-2*j1+half+tail*tail;\n\
    \    assert(r.sum==s && r.index_weighted==weighted && r.squares==sq);\n    assert(r.binomial==(sq-s)/2);\n\
    \    const auto zero=sqrt2.moments(0,{0,1,1},{1,-1,1});\n    assert(zero.sum==0\
    \ && zero.index_weighted==0 && zero.binomial==0 && zero.squares==0);\n    for\
    \ (const Z& denom:std::array<Z,2>{0,-1}) {\n        try { (void)sqrt2.floor({3,2,denom});\
    \ assert(false); }\n        catch (const std::invalid_argument&) {}\n    }\n \
    \   try { (void)Plan(-1); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    std::cout<<scanned<<\" exact square-comparison floor checks\\n\";\n\
    }\n"
  code: "#include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <random>\n#include <stdexcept>\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #include \"../daily/math/QuadraticSurdFloorMoments.hpp\"\n\nusing Z=boost::multiprecision::cpp_int;\n\
    using Plan=eez::daily::QuadraticSurdFloorMoments<Z>;\nusing X=Plan::Surd;\nusing\
    \ U=std::uint64_t;\n\n// Compare against k by signs and a single exact square\
    \ comparison.\nbool ge(const X& x,const Z& d,const Z& k) {\n    const Z a=x.a-k*x.c,\
    \ b=x.b;\n    if (d==0 || b==0) return a>=0;\n    if (a>=0 && b>0) return true;\n\
    \    if (a<0 && b<0) return false;\n    if (b>0) return b*b*d>=a*a;\n    return\
    \ a*a>=b*b*d;\n}\n\nZ floor_scan(const X& x,const Z& d) {\n    Z l=-1,r=1;\n \
    \   while (!ge(x,d,l)) l*=2;\n    while (ge(x,d,r)) r*=2;\n    while (r-l>1) {\n\
    \        const Z m=l+(r-l)/2;\n        if (ge(x,d,m)) l=m;\n        else r=m;\n\
    \    }\n    return l;\n}\n\nX at(const X& a,const X& b,U i) {\n    return {a.a*b.c*i+b.a*a.c,a.b*b.c*i+b.b*a.c,a.c*b.c};\n\
    }\n\nvoid trial(const Plan& plan,const Z& d,const X& a,const X& b,U n) {\n   \
    \ Z s=0,g=0,c=0,q=0;\n    for (U i=0;i<n;++i) {\n        const X x=at(a,b,i);\n\
    \        const Z y=floor_scan(x,d);\n        assert(plan.floor(x)==y);\n     \
    \   s+=y; g+=i*y; c+=y*(y-1)/2; q+=y*y;\n    }\n    const auto r=plan.moments(n,a,b);\n\
    \    assert(r.sum==s && r.index_weighted==g && r.binomial==c && r.squares==q);\n\
    }\n\nint main() {\n    std::mt19937_64 rng(6643);\n    U scanned=0;\n    for (int\
    \ d=0;d<=120;++d) {\n        const Plan plan(d);\n        for(int rep=0;rep<80;++rep)\
    \ {\n            const auto gen=[&](){return X{int(rng()%25)-12,int(rng()%25)-12,1+rng()%20};};\n\
    \            const U n=rng()%25;\n            trial(plan,d,gen(),gen(),n);\n \
    \           scanned+=n;\n        }\n    }\n    for (int r=0;r<240;++r) {\n   \
    \     const Z x=(Z(1)<<172)+rng(), d=x*x+(r%3-1);\n        const Z c=(Z(1)<<192)+rng();\n\
    \        const Plan plan(d);\n        const U n=5+rng()%12;\n        trial(plan,d,{-x,1,c},{3*x,-3,c},n);\n\
    \        trial(plan,d,{x,-1,3},{-x,1,5},n);\n        scanned+=2*n;\n    }\n\n\
    \    const U n=std::numeric_limits<U>::max();\n    const Z half=n/2, c=Z(1)<<140;\n\
    \    // alpha is just above 1/2; beta lies between -1/2 and 0.\n    // y[2j]=j-1\
    \ and y[2j+1]=j at every U64 index.\n    const Plan sqrt2(2);\n    const auto\
    \ r=sqrt2.moments(n,{c,2,2*c},{0,-1,8});\n    const Z j1=half*(half-1)/2, j2=half*(half-1)*(2*half-1)/6;\n\
    \    const Z tail=half-1, s=2*j1-half+tail;\n    const Z weighted=4*j2-j1+2*half*tail,\
    \ sq=2*j2-2*j1+half+tail*tail;\n    assert(r.sum==s && r.index_weighted==weighted\
    \ && r.squares==sq);\n    assert(r.binomial==(sq-s)/2);\n    const auto zero=sqrt2.moments(0,{0,1,1},{1,-1,1});\n\
    \    assert(zero.sum==0 && zero.index_weighted==0 && zero.binomial==0 && zero.squares==0);\n\
    \    for (const Z& denom:std::array<Z,2>{0,-1}) {\n        try { (void)sqrt2.floor({3,2,denom});\
    \ assert(false); }\n        catch (const std::invalid_argument&) {}\n    }\n \
    \   try { (void)Plan(-1); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    std::cout<<scanned<<\" exact square-comparison floor checks\\n\";\n\
    }\n"
  dependsOn:
  - daily/math/QuadraticSurdFloorMoments.hpp
  isVerificationFile: false
  path: tests/quadratic_surd_floor_moments.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/quadratic_surd_floor_moments.cpp
layout: document
redirect_from:
- /library/tests/quadratic_surd_floor_moments.cpp
- /library/tests/quadratic_surd_floor_moments.cpp.html
title: tests/quadratic_surd_floor_moments.cpp
---
