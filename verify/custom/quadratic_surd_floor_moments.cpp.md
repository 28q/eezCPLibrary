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
  bundledCode: "#line 1 \"verify/custom/quadratic_surd_floor_moments.cpp\"\n#include\
    \ <cstdint>\n#include <iostream>\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #line 2 \"daily/math/QuadraticSurdFloorMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSurdFloorMoments.hpp.html\n\
    // Exact non-modular floor moments over Q(sqrt(D)) with caller-chosen integer\
    \ storage.\n\n#include <cstddef>\n#line 7 \"daily/math/QuadraticSurdFloorMoments.hpp\"\
    \n#include <limits>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Int>\nclass QuadraticSurdFloorMoments {\npublic:\n    struct\
    \ Surd { Int a,b,c; };\n    struct Result { Int sum,index_weighted,binomial,squares;\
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
    \        };\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"verify/custom/quadratic_surd_floor_moments.cpp\"\
    \n\nint main() {\n    using Z=boost::multiprecision::cpp_int;\n    using Plan=eez::daily::QuadraticSurdFloorMoments<Z>;\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::uint64_t\
    \ n;\n    Z d;\n    Plan::Surd a,b;\n    while (std::cin>>n>>d>>a.a>>a.b>>a.c>>b.a>>b.b>>b.c)\
    \ {\n        const auto r=Plan(d).moments(n,a,b);\n        std::cout<<r.sum<<'\
    \ '<<r.index_weighted<<' '<<r.binomial<<' '<<r.squares<<'\\n';\n    }\n}\n"
  code: "#include <cstdint>\n#include <iostream>\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #include \"../../daily/math/QuadraticSurdFloorMoments.hpp\"\n\nint main() {\n\
    \    using Z=boost::multiprecision::cpp_int;\n    using Plan=eez::daily::QuadraticSurdFloorMoments<Z>;\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::uint64_t\
    \ n;\n    Z d;\n    Plan::Surd a,b;\n    while (std::cin>>n>>d>>a.a>>a.b>>a.c>>b.a>>b.b>>b.c)\
    \ {\n        const auto r=Plan(d).moments(n,a,b);\n        std::cout<<r.sum<<'\
    \ '<<r.index_weighted<<' '<<r.binomial<<' '<<r.squares<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/math/QuadraticSurdFloorMoments.hpp
  isVerificationFile: false
  path: verify/custom/quadratic_surd_floor_moments.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/quadratic_surd_floor_moments.cpp
layout: document
redirect_from:
- /library/verify/custom/quadratic_surd_floor_moments.cpp
- /library/verify/custom/quadratic_surd_floor_moments.cpp.html
title: verify/custom/quadratic_surd_floor_moments.cpp
---
