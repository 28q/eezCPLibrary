---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/pell_orbits.cpp
    title: tests/pell_orbits.cpp
  - icon: ':warning:'
    path: verify/custom/pell_orbits.cpp
    title: verify/custom/pell_orbits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PellOrbits.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// The order Z[sqrt(D)],\
    \ not necessarily the maximal quadratic order.\ntemplate<class Int>\nclass PellOrbits\
    \ {\npublic:\n    struct Pair { Int x,y; };\nprivate:\n    using U=std::uint64_t;\n\
    \    U d_;\n    Pair epsilon_{1,0};\n    std::optional<Pair> negative_;\n\n  \
    \  static U sqrt_word(U d){\n        U l=0,r=U(1)<<32;\n        while(r-l>1){\n\
    \            const U m=l+(r-l)/2;\n            if(m<=d/m)l=m;else r=m;\n     \
    \   }\n        return l;\n    }\n    static Int sqrt_int(const Int& z){\n    \
    \    if(z<=1)return z;\n        std::size_t l=0,r=1;\n        while((z>>r)!=0){\n\
    \            if(r>std::numeric_limits<std::size_t>::max()/2)\n               \
    \ throw std::length_error(\"Pell square-root bit length\");\n            r*=2;\n\
    \        }\n        while(r-l>1){\n            const auto m=l+(r-l)/2;\n     \
    \       if((z>>m)==0)r=m;else l=m;\n        }\n        Int s=Int(1)<<(r/2+r%2);\n\
    \        for(;;){\n            Int t=(s+z/s)/2;\n            if(t>=s)return s;\n\
    \            s=std::move(t);\n        }\n    }\n    static int cmp_zero(const\
    \ Int& a){return (a>0)-(a<0);}\n\npublic:\n    explicit PellOrbits(U d,std::size_t\
    \ period_budget=100'000,std::size_t unit_bits=65'536):d_(d) {\n        const U\
    \ a0=sqrt_word(d);\n        if(a0*a0==d)throw std::invalid_argument(\"Pell radicand\
    \ must be positive and nonsquare\");\n        if(!unit_bits || !period_budget)throw\
    \ std::length_error(\"Pell unit budget exhausted\");\n        const Int limit=Int(1)<<unit_bits;\n\
    \        U m=0,den=1,a=a0;\n        Pair p{0,1},q{1,0};\n        for(std::size_t\
    \ i=0;i<period_budget;++i){\n            Pair next{a*q.x+p.x,a*q.y+p.y};\n   \
    \         if(next.x>=limit || next.y>=limit)throw std::length_error(\"Pell unit\
    \ bit budget exceeded\");\n            p=std::move(q);q=std::move(next);\n   \
    \         // m' is at most floor(sqrt(D)); widen the transient product.\n    \
    \        m=U(__uint128_t(den)*a-m);\n            den=(d_-m*m)/den;\n         \
    \   a=(a0+m)/den;\n            if(a==2*a0){\n                if((i&1)==0){\n \
    \                   epsilon_=multiply(q,q);\n                    if(epsilon_.x>=limit\
    \ || epsilon_.y>=limit)\n                        throw std::length_error(\"Pell\
    \ unit bit budget exceeded\");\n                    negative_=std::move(q);\n\
    \                }else epsilon_=std::move(q);\n                return;\n     \
    \       }\n        }\n        throw std::length_error(\"Pell continued fraction\
    \ period budget exceeded\");\n    }\n\n    U radicand() const {return d_;}\n \
    \   const Pair& positive_unit() const {return epsilon_;}\n    const std::optional<Pair>&\
    \ negative_unit() const {return negative_;}\n    Pair conjugate(const Pair& a)\
    \ const {return {a.x,-a.y};}\n    Pair multiply(const Pair& a,const Pair& b) const\
    \ {\n        return {a.x*b.x+(a.y*b.y)*d_,a.x*b.y+a.y*b.x};\n    }\n    Int norm(const\
    \ Pair& a) const {return a.x*a.x-(a.y*a.y)*d_;}\n    int sign(const Pair& a) const\
    \ {\n        const int x=cmp_zero(a.x),y=cmp_zero(a.y);\n        if(!x)return\
    \ y;\n        if(!y || x==y)return x;\n        return x*cmp_zero(norm(a));\n \
    \   }\n\n    // One positive embedding per orbit under multiplication by epsilon^k,\
    \ k in Z.\n    std::vector<Pair> representatives(const Int& n,U trial_budget)\
    \ const {\n        if(n==0)return {{0,0}};\n        const Int q=n<0?-n:n;\n  \
    \      if(!trial_budget)throw std::length_error(\"Pell orbit trial budget exceeded\"\
    );\n        const Int cap=(trial_budget-1)/2+1, radius2=2*q*epsilon_.x;\n    \
    \    if(radius2>=cap*cap*d_)throw std::length_error(\"Pell orbit trial budget\
    \ exceeded\");\n        const Int limit=sqrt_int(radius2/d_);\n        const Pair\
    \ upper=multiply(epsilon_,epsilon_);\n        const auto in_band=[&](const Pair&\
    \ a){\n            if(sign(a)<=0)return false;\n            const Pair z=multiply(epsilon_,multiply(a,a));\n\
    \            return sign({z.x-q,z.y})>=0 && sign({z.x-q*upper.x,z.y-q*upper.y})<0;\n\
    \        };\n        std::vector<Pair> out;\n        for(Int y=-limit;y<=limit;++y){\n\
    \            const Int square=n+(y*y)*d_;\n            if(square<0)continue;\n\
    \            const Int x=sqrt_int(square);\n            if(x*x!=square)continue;\n\
    \            if(in_band({x,y}))out.push_back({x,y});\n            if(x!=0 && in_band({-x,y}))out.push_back({-x,y});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// The order Z[sqrt(D)], not necessarily the maximal\
    \ quadratic order.\ntemplate<class Int>\nclass PellOrbits {\npublic:\n    struct\
    \ Pair { Int x,y; };\nprivate:\n    using U=std::uint64_t;\n    U d_;\n    Pair\
    \ epsilon_{1,0};\n    std::optional<Pair> negative_;\n\n    static U sqrt_word(U\
    \ d){\n        U l=0,r=U(1)<<32;\n        while(r-l>1){\n            const U m=l+(r-l)/2;\n\
    \            if(m<=d/m)l=m;else r=m;\n        }\n        return l;\n    }\n  \
    \  static Int sqrt_int(const Int& z){\n        if(z<=1)return z;\n        std::size_t\
    \ l=0,r=1;\n        while((z>>r)!=0){\n            if(r>std::numeric_limits<std::size_t>::max()/2)\n\
    \                throw std::length_error(\"Pell square-root bit length\");\n \
    \           r*=2;\n        }\n        while(r-l>1){\n            const auto m=l+(r-l)/2;\n\
    \            if((z>>m)==0)r=m;else l=m;\n        }\n        Int s=Int(1)<<(r/2+r%2);\n\
    \        for(;;){\n            Int t=(s+z/s)/2;\n            if(t>=s)return s;\n\
    \            s=std::move(t);\n        }\n    }\n    static int cmp_zero(const\
    \ Int& a){return (a>0)-(a<0);}\n\npublic:\n    explicit PellOrbits(U d,std::size_t\
    \ period_budget=100'000,std::size_t unit_bits=65'536):d_(d) {\n        const U\
    \ a0=sqrt_word(d);\n        if(a0*a0==d)throw std::invalid_argument(\"Pell radicand\
    \ must be positive and nonsquare\");\n        if(!unit_bits || !period_budget)throw\
    \ std::length_error(\"Pell unit budget exhausted\");\n        const Int limit=Int(1)<<unit_bits;\n\
    \        U m=0,den=1,a=a0;\n        Pair p{0,1},q{1,0};\n        for(std::size_t\
    \ i=0;i<period_budget;++i){\n            Pair next{a*q.x+p.x,a*q.y+p.y};\n   \
    \         if(next.x>=limit || next.y>=limit)throw std::length_error(\"Pell unit\
    \ bit budget exceeded\");\n            p=std::move(q);q=std::move(next);\n   \
    \         // m' is at most floor(sqrt(D)); widen the transient product.\n    \
    \        m=U(__uint128_t(den)*a-m);\n            den=(d_-m*m)/den;\n         \
    \   a=(a0+m)/den;\n            if(a==2*a0){\n                if((i&1)==0){\n \
    \                   epsilon_=multiply(q,q);\n                    if(epsilon_.x>=limit\
    \ || epsilon_.y>=limit)\n                        throw std::length_error(\"Pell\
    \ unit bit budget exceeded\");\n                    negative_=std::move(q);\n\
    \                }else epsilon_=std::move(q);\n                return;\n     \
    \       }\n        }\n        throw std::length_error(\"Pell continued fraction\
    \ period budget exceeded\");\n    }\n\n    U radicand() const {return d_;}\n \
    \   const Pair& positive_unit() const {return epsilon_;}\n    const std::optional<Pair>&\
    \ negative_unit() const {return negative_;}\n    Pair conjugate(const Pair& a)\
    \ const {return {a.x,-a.y};}\n    Pair multiply(const Pair& a,const Pair& b) const\
    \ {\n        return {a.x*b.x+(a.y*b.y)*d_,a.x*b.y+a.y*b.x};\n    }\n    Int norm(const\
    \ Pair& a) const {return a.x*a.x-(a.y*a.y)*d_;}\n    int sign(const Pair& a) const\
    \ {\n        const int x=cmp_zero(a.x),y=cmp_zero(a.y);\n        if(!x)return\
    \ y;\n        if(!y || x==y)return x;\n        return x*cmp_zero(norm(a));\n \
    \   }\n\n    // One positive embedding per orbit under multiplication by epsilon^k,\
    \ k in Z.\n    std::vector<Pair> representatives(const Int& n,U trial_budget)\
    \ const {\n        if(n==0)return {{0,0}};\n        const Int q=n<0?-n:n;\n  \
    \      if(!trial_budget)throw std::length_error(\"Pell orbit trial budget exceeded\"\
    );\n        const Int cap=(trial_budget-1)/2+1, radius2=2*q*epsilon_.x;\n    \
    \    if(radius2>=cap*cap*d_)throw std::length_error(\"Pell orbit trial budget\
    \ exceeded\");\n        const Int limit=sqrt_int(radius2/d_);\n        const Pair\
    \ upper=multiply(epsilon_,epsilon_);\n        const auto in_band=[&](const Pair&\
    \ a){\n            if(sign(a)<=0)return false;\n            const Pair z=multiply(epsilon_,multiply(a,a));\n\
    \            return sign({z.x-q,z.y})>=0 && sign({z.x-q*upper.x,z.y-q*upper.y})<0;\n\
    \        };\n        std::vector<Pair> out;\n        for(Int y=-limit;y<=limit;++y){\n\
    \            const Int square=n+(y*y)*d_;\n            if(square<0)continue;\n\
    \            const Int x=sqrt_int(square);\n            if(x*x!=square)continue;\n\
    \            if(in_band({x,y}))out.push_back({x,y});\n            if(x!=0 && in_band({-x,y}))out.push_back({-x,y});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PellOrbits.hpp
  requiredBy:
  - tests/pell_orbits.cpp
  - verify/custom/pell_orbits.cpp
  timestamp: '2026-12-16 04:37:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PellOrbits.hpp
layout: document
redirect_from:
- /library/daily/math/PellOrbits.hpp
- /library/daily/math/PellOrbits.hpp.html
title: daily/math/PellOrbits.hpp
---
