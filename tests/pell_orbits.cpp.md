---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/PellOrbits.hpp
    title: "Pell \u65B9\u7A0B\u5F0F\u306E\u5358\u6570\u3068\u8ECC\u9053"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/pell_orbits.cpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <limits>\n#include <set>\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #line 2 \"daily/math/PellOrbits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PellOrbits.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#line 6 \"daily/math/PellOrbits.hpp\"\n\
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
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n#line 7\
    \ \"tests/pell_orbits.cpp\"\nusing Z=boost::multiprecision::cpp_int;\nusing P=eez::daily::PellOrbits<Z>;\n\
    using I=std::int64_t;\nI isqrt(I x){\n    I l=0,r=x+1;\n    while(r-l>1){const\
    \ I m=l+(r-l)/2;if(m<=x/m)l=m;else r=m;}\n    return l;\n}\nint main(){\n    int\
    \ direct=0,reps=0;\n    for(I d=2;d<=290;++d){\n        if(isqrt(d)*isqrt(d)==d)continue;\n\
    \        const P p(d);\n        const auto unit=p.positive_unit();\n        assert(p.norm(unit)==1\
    \ && p.sign(unit)>0 && unit.y>0);\n        if(const auto neg=p.negative_unit()){\n\
    \            const auto sq=p.multiply(*neg,*neg);\n            assert(p.norm(*neg)==-1\
    \ && sq.x==unit.x && sq.y==unit.y);\n        }\n        bool got_pos=false,got_neg=false;\n\
    \        for(I y=1;y<=1300;++y)for(I n:{-1,1}){\n            const I z=d*y*y+n,x=isqrt(z);\n\
    \            if(x*x!=z)continue;\n            if(n==1 && !got_pos){assert(unit.x==x\
    \ && unit.y==y);got_pos=true;++direct;}\n            if(n==-1 && !got_neg){\n\
    \                const auto neg=p.negative_unit();\n                assert(neg\
    \ && neg->x==x && neg->y==y);got_neg=true;++direct;\n            }\n        }\n\
    \        if(unit.x>1000) continue;\n        const auto e=unit.x.convert_to<I>(),f=unit.y.convert_to<I>();\n\
    \        for(I n=-18;n<=18;++n)if(n){\n            // Independent reduction via\
    \ repeatedly moving between orbit neighbors.\n            const I q=n<0?-n:n,\
    \ Y=isqrt(2*q*e/d);\n            const auto raw_sign=[&](I x,I y){\n         \
    \       if(x>=0 && y>=0)return x||y?1:0;\n                if(x<=0 && y<=0)return\
    \ -1;\n                const I norm=x*x-d*y*y;\n                return x>0?(norm>0)-(norm<0):(norm<0)-(norm>0);\n\
    \            };\n            std::set<std::pair<I,I>> expected;\n            for(I\
    \ y=-Y;y<=Y;++y){\n                const I s=n+d*y*y;\n                if(s<0)continue;\n\
    \                const I z=isqrt(s);\n                if(z*z!=s)continue;\n  \
    \              for(I x:{z,-z})if(raw_sign(x,y)>0){\n                    const\
    \ I a=x*x+d*y*y,b=2*x*y;\n                    // Equivalent bounds: |conjugate(alpha)|/alpha\
    \ in (eps^-1,eps].\n                    if(raw_sign(a*e+b*d*f-q,a*f+b*e)>=0 &&\n\
    \                       raw_sign(q*e-a,q*f-b)>0) expected.emplace(x,y);\n    \
    \            }\n            }\n            auto list=p.representatives(n,2*Y+1);\n\
    \            assert(list.size()==expected.size());\n            for(const auto&\
    \ a:list){\n                assert(expected.erase({a.x.convert_to<I>(),a.y.convert_to<I>()})==1);\n\
    \                assert(p.norm(a)==n);\n                auto b=a;\n          \
    \      for(int j=0;j<6;++j){\n                    b=p.multiply(b,unit);assert(p.norm(b)==n\
    \ && p.sign(b)>0);\n                }\n                ++reps;\n            }\n\
    \        }\n    }\n    assert(direct>100 && reps>800);\n    const P d61(61),d109(109),d661(661);\n\
    \    assert(d61.positive_unit().x==1766319049 && d61.negative_unit()->x==29718);\n\
    \    assert(d109.positive_unit().x==Z(\"158070671986249\"));\n    assert(d661.positive_unit().x==Z(\"\
    16421658242965910275055840472270471049\"));\n    const auto max=std::numeric_limits<std::uint64_t>::max();\n\
    \    const P wide(max);\n    assert(wide.positive_unit().x==Z(1)<<32);\n    assert(wide.representatives(1,1).size()==1\
    \ && wide.representatives(0,0).size()==1);\n    assert(P(2).representatives(-1,25).front().y!=0);\n\
    \    for(auto d:{0,1,4,36})try{(void)P(d);assert(false);}catch(const std::invalid_argument&){}\n\
    \    try{(void)P(61,1);assert(false);}catch(const std::length_error&){}\n    try{(void)P(61,100,12);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)d61.representatives(Z(1)<<400,100);assert(false);}catch(const\
    \ std::length_error&){}\n}\n"
  code: "#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <set>\n\
    #include <boost/multiprecision/cpp_int.hpp>\n#include \"../daily/math/PellOrbits.hpp\"\
    \nusing Z=boost::multiprecision::cpp_int;\nusing P=eez::daily::PellOrbits<Z>;\n\
    using I=std::int64_t;\nI isqrt(I x){\n    I l=0,r=x+1;\n    while(r-l>1){const\
    \ I m=l+(r-l)/2;if(m<=x/m)l=m;else r=m;}\n    return l;\n}\nint main(){\n    int\
    \ direct=0,reps=0;\n    for(I d=2;d<=290;++d){\n        if(isqrt(d)*isqrt(d)==d)continue;\n\
    \        const P p(d);\n        const auto unit=p.positive_unit();\n        assert(p.norm(unit)==1\
    \ && p.sign(unit)>0 && unit.y>0);\n        if(const auto neg=p.negative_unit()){\n\
    \            const auto sq=p.multiply(*neg,*neg);\n            assert(p.norm(*neg)==-1\
    \ && sq.x==unit.x && sq.y==unit.y);\n        }\n        bool got_pos=false,got_neg=false;\n\
    \        for(I y=1;y<=1300;++y)for(I n:{-1,1}){\n            const I z=d*y*y+n,x=isqrt(z);\n\
    \            if(x*x!=z)continue;\n            if(n==1 && !got_pos){assert(unit.x==x\
    \ && unit.y==y);got_pos=true;++direct;}\n            if(n==-1 && !got_neg){\n\
    \                const auto neg=p.negative_unit();\n                assert(neg\
    \ && neg->x==x && neg->y==y);got_neg=true;++direct;\n            }\n        }\n\
    \        if(unit.x>1000) continue;\n        const auto e=unit.x.convert_to<I>(),f=unit.y.convert_to<I>();\n\
    \        for(I n=-18;n<=18;++n)if(n){\n            // Independent reduction via\
    \ repeatedly moving between orbit neighbors.\n            const I q=n<0?-n:n,\
    \ Y=isqrt(2*q*e/d);\n            const auto raw_sign=[&](I x,I y){\n         \
    \       if(x>=0 && y>=0)return x||y?1:0;\n                if(x<=0 && y<=0)return\
    \ -1;\n                const I norm=x*x-d*y*y;\n                return x>0?(norm>0)-(norm<0):(norm<0)-(norm>0);\n\
    \            };\n            std::set<std::pair<I,I>> expected;\n            for(I\
    \ y=-Y;y<=Y;++y){\n                const I s=n+d*y*y;\n                if(s<0)continue;\n\
    \                const I z=isqrt(s);\n                if(z*z!=s)continue;\n  \
    \              for(I x:{z,-z})if(raw_sign(x,y)>0){\n                    const\
    \ I a=x*x+d*y*y,b=2*x*y;\n                    // Equivalent bounds: |conjugate(alpha)|/alpha\
    \ in (eps^-1,eps].\n                    if(raw_sign(a*e+b*d*f-q,a*f+b*e)>=0 &&\n\
    \                       raw_sign(q*e-a,q*f-b)>0) expected.emplace(x,y);\n    \
    \            }\n            }\n            auto list=p.representatives(n,2*Y+1);\n\
    \            assert(list.size()==expected.size());\n            for(const auto&\
    \ a:list){\n                assert(expected.erase({a.x.convert_to<I>(),a.y.convert_to<I>()})==1);\n\
    \                assert(p.norm(a)==n);\n                auto b=a;\n          \
    \      for(int j=0;j<6;++j){\n                    b=p.multiply(b,unit);assert(p.norm(b)==n\
    \ && p.sign(b)>0);\n                }\n                ++reps;\n            }\n\
    \        }\n    }\n    assert(direct>100 && reps>800);\n    const P d61(61),d109(109),d661(661);\n\
    \    assert(d61.positive_unit().x==1766319049 && d61.negative_unit()->x==29718);\n\
    \    assert(d109.positive_unit().x==Z(\"158070671986249\"));\n    assert(d661.positive_unit().x==Z(\"\
    16421658242965910275055840472270471049\"));\n    const auto max=std::numeric_limits<std::uint64_t>::max();\n\
    \    const P wide(max);\n    assert(wide.positive_unit().x==Z(1)<<32);\n    assert(wide.representatives(1,1).size()==1\
    \ && wide.representatives(0,0).size()==1);\n    assert(P(2).representatives(-1,25).front().y!=0);\n\
    \    for(auto d:{0,1,4,36})try{(void)P(d);assert(false);}catch(const std::invalid_argument&){}\n\
    \    try{(void)P(61,1);assert(false);}catch(const std::length_error&){}\n    try{(void)P(61,100,12);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)d61.representatives(Z(1)<<400,100);assert(false);}catch(const\
    \ std::length_error&){}\n}\n"
  dependsOn:
  - daily/math/PellOrbits.hpp
  isVerificationFile: false
  path: tests/pell_orbits.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/pell_orbits.cpp
layout: document
redirect_from:
- /library/tests/pell_orbits.cpp
- /library/tests/pell_orbits.cpp.html
title: tests/pell_orbits.cpp
---
