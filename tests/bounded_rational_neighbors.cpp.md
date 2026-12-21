---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/BoundedRationalNeighbors.hpp
    title: "\u5206\u5B50\u30FB\u5206\u6BCD\u306E\u72EC\u7ACB\u4E0A\u9650\u306E\u3082\
      \u3068\u3067\u6709\u7406\u6570\u3092\u631F\u3080 (BoundedRationalNeighbors)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/BoundedRationalNeighbors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BoundedRationalNeighbors.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily {\n\nstruct RationalFraction {\n    std::uint64_t numerator,denominator;\n\
    \    friend bool operator==(RationalFraction,RationalFraction)=default;\n};\n\
    struct BoundedRationalNeighbors { RationalFraction lower,upper; };\n\n// Floor\
    \ and ceiling among positive reduced fractions with independent caps.\n// A missing\
    \ lower/upper neighbor is represented by 0/1 or 1/0 respectively.\ninline BoundedRationalNeighbors\
    \ bounded_rational_neighbors(\n    std::uint64_t x,std::uint64_t y,std::uint64_t\
    \ max_p,std::uint64_t max_q) {\n    if(!x || !y || !max_p || !max_q)\n       \
    \ throw std::invalid_argument(\"positive target and bounds required\");\n    RationalFraction\
    \ lower{0,1},upper{1,0};\n    // Errors x*b-y*a and y*c-x*d for the current adjacent\
    \ a/b and c/d.\n    // Batched subtraction never increases either error or forms\
    \ a cross product.\n    auto left_error=x,right_error=y;\n    while(lower.numerator<=max_p-upper.numerator\
    \ &&\n          lower.denominator<=max_q-upper.denominator) {\n        const bool\
    \ go_right=left_error>=right_error;\n        auto& moving=go_right?lower:upper;\n\
    \        const auto& fixed=go_right?upper:lower;\n        auto& error=go_right?left_error:right_error;\n\
    \        const auto other=go_right?right_error:left_error;\n        auto k=error/other;\n\
    \        if(fixed.numerator)\n            k=std::min(k,(max_p-moving.numerator)/fixed.numerator);\n\
    \        if(fixed.denominator)\n            k=std::min(k,(max_q-moving.denominator)/fixed.denominator);\n\
    \        moving.numerator+=k*fixed.numerator;\n        moving.denominator+=k*fixed.denominator;\n\
    \        error-=k*other;\n        if(!error) return {moving,moving};\n    }\n\
    \    // Every fraction strictly between adjacent bounds has numerator and\n  \
    \  // denominator at least those of their mediant.\n    return {lower,upper};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/bounded_rational_neighbors.cpp\"\
    \n\n#line 4 \"tests/bounded_rational_neighbors.cpp\"\n#include <cassert>\n#include\
    \ <limits>\n#include <numeric>\n#include <random>\n#include <tuple>\n\nusing U=std::uint64_t;\n\
    using Wide=__uint128_t;\nusing Frac=eez::daily::RationalFraction;\nusing eez::daily::bounded_rational_neighbors;\n\
    static bool less(Frac a,Frac b) {\n    return Wide(a.numerator)*b.denominator<Wide(b.numerator)*a.denominator;\n\
    }\nstatic void brute(U x,U y,U P,U Q) {\n    auto got=bounded_rational_neighbors(x,y,P,Q);\n\
    \    Frac lo{0,1},hi{1,0},target{x,y};\n    for(U p=1;p<=P;++p) for(U q=1;q<=Q;++q)\
    \ if(std::gcd(p,q)==1) {\n        Frac a{p,q};\n        if(!less(target,a) &&\
    \ less(lo,a)) lo=a;\n        if(!less(a,target) && less(a,hi)) hi=a;\n    }\n\
    \    assert(got.lower==lo && got.upper==hi);\n}\nstatic void certify(U x,U y,U\
    \ P,U Q) {\n    auto [lo,hi]=bounded_rational_neighbors(x,y,P,Q);\n    Frac target{x,y};\n\
    \    auto valid=[&](Frac f) {\n        return f.numerator<=P && f.denominator<=Q\
    \ &&\n               std::gcd(f.numerator,f.denominator)==1;\n    };\n    assert(valid(lo)\
    \ && valid(hi));\n    if(lo==hi) {\n        assert(lo.numerator && lo.denominator);\n\
    \        assert(!less(target,lo) && !less(lo,target));\n    } else {\n       \
    \ assert(lo.denominator && hi.numerator);\n        assert(less(lo,target) && less(target,hi));\n\
    \        assert(Wide(lo.denominator)*hi.numerator-Wide(lo.numerator)*hi.denominator==1);\n\
    \        assert(Wide(lo.numerator)+hi.numerator>P || Wide(lo.denominator)+hi.denominator>Q);\n\
    \    }\n}\nint main() {\n    for(U x=1;x<=22;++x) for(U y=1;y<=22;++y)\n     \
    \   for(U P=1;P<=10;++P) for(U Q=1;Q<=10;++Q) brute(x,y,P,Q);\n    constexpr U\
    \ max=std::numeric_limits<U>::max();\n    for(U x:{U(1),U(2),max-1,max}) for(U\
    \ y:{U(1),U(2),max-1,max})\n        for(U P:{U(1),max-1,max}) for(U Q:{U(1),max-1,max})\
    \ certify(x,y,P,Q);\n    U a=1,b=1;\n    while(max-a>=b) {\n        U c=a+b;\n\
    \        certify(c,b,c-1,b);\n        certify(b,c,b,c-1);\n        a=b;b=c;\n\
    \    }\n    std::mt19937_64 rng(54018);\n    auto not_zero=[&]{return std::max<U>(1,rng());};\n\
    \    for(int i=0;i<40000;++i) {\n        U x=not_zero(),y=not_zero(),p=not_zero(),q=not_zero();\n\
    \        if(i%5==0) p=p%20+1;\n        if(i%5==1) q=q%20+1;\n        certify(x,y,p,q);\n\
    \        if(i%7==0) {\n            U g=std::gcd(x,y);\n            auto z=bounded_rational_neighbors(x,y,x/g,y/g);\n\
    \            assert(z.lower==z.upper);\n        }\n    }\n    for(auto [x,y,p,q]\
    \ : {std::tuple<U,U,U,U>{0,1,1,1},{1,0,1,1},{1,1,0,1},{1,1,1,0}}) {\n        bool\
    \ rejected=false;\n        try { bounded_rational_neighbors(x,y,p,q); }\n    \
    \    catch(const std::invalid_argument&) {rejected=true;}\n        assert(rejected);\n\
    \    }\n}\n"
  code: "#include \"../daily/math/BoundedRationalNeighbors.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <tuple>\n\nusing U=std::uint64_t;\nusing Wide=__uint128_t;\nusing Frac=eez::daily::RationalFraction;\n\
    using eez::daily::bounded_rational_neighbors;\nstatic bool less(Frac a,Frac b)\
    \ {\n    return Wide(a.numerator)*b.denominator<Wide(b.numerator)*a.denominator;\n\
    }\nstatic void brute(U x,U y,U P,U Q) {\n    auto got=bounded_rational_neighbors(x,y,P,Q);\n\
    \    Frac lo{0,1},hi{1,0},target{x,y};\n    for(U p=1;p<=P;++p) for(U q=1;q<=Q;++q)\
    \ if(std::gcd(p,q)==1) {\n        Frac a{p,q};\n        if(!less(target,a) &&\
    \ less(lo,a)) lo=a;\n        if(!less(a,target) && less(a,hi)) hi=a;\n    }\n\
    \    assert(got.lower==lo && got.upper==hi);\n}\nstatic void certify(U x,U y,U\
    \ P,U Q) {\n    auto [lo,hi]=bounded_rational_neighbors(x,y,P,Q);\n    Frac target{x,y};\n\
    \    auto valid=[&](Frac f) {\n        return f.numerator<=P && f.denominator<=Q\
    \ &&\n               std::gcd(f.numerator,f.denominator)==1;\n    };\n    assert(valid(lo)\
    \ && valid(hi));\n    if(lo==hi) {\n        assert(lo.numerator && lo.denominator);\n\
    \        assert(!less(target,lo) && !less(lo,target));\n    } else {\n       \
    \ assert(lo.denominator && hi.numerator);\n        assert(less(lo,target) && less(target,hi));\n\
    \        assert(Wide(lo.denominator)*hi.numerator-Wide(lo.numerator)*hi.denominator==1);\n\
    \        assert(Wide(lo.numerator)+hi.numerator>P || Wide(lo.denominator)+hi.denominator>Q);\n\
    \    }\n}\nint main() {\n    for(U x=1;x<=22;++x) for(U y=1;y<=22;++y)\n     \
    \   for(U P=1;P<=10;++P) for(U Q=1;Q<=10;++Q) brute(x,y,P,Q);\n    constexpr U\
    \ max=std::numeric_limits<U>::max();\n    for(U x:{U(1),U(2),max-1,max}) for(U\
    \ y:{U(1),U(2),max-1,max})\n        for(U P:{U(1),max-1,max}) for(U Q:{U(1),max-1,max})\
    \ certify(x,y,P,Q);\n    U a=1,b=1;\n    while(max-a>=b) {\n        U c=a+b;\n\
    \        certify(c,b,c-1,b);\n        certify(b,c,b,c-1);\n        a=b;b=c;\n\
    \    }\n    std::mt19937_64 rng(54018);\n    auto not_zero=[&]{return std::max<U>(1,rng());};\n\
    \    for(int i=0;i<40000;++i) {\n        U x=not_zero(),y=not_zero(),p=not_zero(),q=not_zero();\n\
    \        if(i%5==0) p=p%20+1;\n        if(i%5==1) q=q%20+1;\n        certify(x,y,p,q);\n\
    \        if(i%7==0) {\n            U g=std::gcd(x,y);\n            auto z=bounded_rational_neighbors(x,y,x/g,y/g);\n\
    \            assert(z.lower==z.upper);\n        }\n    }\n    for(auto [x,y,p,q]\
    \ : {std::tuple<U,U,U,U>{0,1,1,1},{1,0,1,1},{1,1,0,1},{1,1,1,0}}) {\n        bool\
    \ rejected=false;\n        try { bounded_rational_neighbors(x,y,p,q); }\n    \
    \    catch(const std::invalid_argument&) {rejected=true;}\n        assert(rejected);\n\
    \    }\n}\n"
  dependsOn:
  - daily/math/BoundedRationalNeighbors.hpp
  isVerificationFile: false
  path: tests/bounded_rational_neighbors.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_rational_neighbors.cpp
layout: document
redirect_from:
- /library/tests/bounded_rational_neighbors.cpp
- /library/tests/bounded_rational_neighbors.cpp.html
title: tests/bounded_rational_neighbors.cpp
---
