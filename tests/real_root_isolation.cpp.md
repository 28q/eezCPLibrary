---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RealRootIsolation.hpp
    title: "\u6574\u6570\u4FC2\u6570\u591A\u9805\u5F0F\u306E\u5B9F\u6839\u5206\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/real_root_isolation.cpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <boost/multiprecision/cpp_int.hpp>\n#line 2 \"daily/math/RealRootIsolation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/RealRootIsolation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ntemplate<class\
    \ Int>\nclass RealRootIsolation {\npublic:\n    struct Rational { Int numerator,denominator;\
    \ };\n    // An exact singleton or a half-open interval (left,right].\n    struct\
    \ Root { Rational left,right; std::size_t multiplicity; bool exact; };\nprivate:\n\
    \    using Poly=std::vector<Int>;\n    using Sequence=std::vector<Poly>;\n   \
    \ struct Factor { Sequence sturm; std::size_t multiplicity; };\n    Poly original_;\n\
    \    Sequence sturm_;\n    std::vector<Factor> factors_;\n    Int bound_=1;\n\n\
    \    static Int absval(Int a){if(a<0)a=-a;return a;}\n    static Int gcd_int(Int\
    \ a,Int b){\n        a=absval(std::move(a));b=absval(std::move(b));\n        while(b!=0){Int\
    \ r=a%b;a=std::move(b);b=std::move(r);}\n        return a;\n    }\n    static\
    \ void trim(Poly& p){while(!p.empty() && p.back()==0)p.pop_back();}\n    static\
    \ void primitive(Poly& p,bool positive=false){\n        trim(p);\n        if(p.empty())return;\n\
    \        Int c=0;\n        for(const auto& x:p){c=gcd_int(c,x);if(c==1)break;}\n\
    \        if(positive && p.back()<0)c=-c;\n        if(c!=1)for(auto& x:p)x/=c;\n\
    \    }\n    static Poly derivative(const Poly& p){\n        Poly q;\n        for(std::size_t\
    \ j=1;j<p.size();++j)q.push_back(p[j]*Int(j));\n        return q;\n    }\n   \
    \ static Poly prem(Poly a,const Poly& b){\n        const Int scale=absval(b.back());\n\
    \        while(!a.empty() && a.size()>=b.size()){\n            const std::size_t\
    \ shift=a.size()-b.size();\n            Int lead=a.back();\n            if(b.back()<0)lead=-lead;\n\
    \            for(auto& x:a)x*=scale;\n            for(std::size_t i=0;i<b.size();++i)a[i+shift]-=lead*b[i];\n\
    \            primitive(a);\n        }\n        return a;\n    }\n    static Poly\
    \ gcd_poly(Poly a,Poly b){\n        primitive(a,true);primitive(b,true);\n   \
    \     while(!b.empty()){\n            auto r=prem(std::move(a),b);\n         \
    \   a=std::move(b);b=std::move(r);\n            if(!b.empty() && b.back()<0)for(auto&\
    \ x:b)x=-x;\n        }\n        return a;\n    }\n    static Poly divide_exact(Poly\
    \ a,const Poly& b){\n        if(b.empty() || a.size()<b.size())throw std::logic_error(\"\
    invalid exact polynomial quotient\");\n        Poly q(a.size()-b.size()+1,Int(0));\n\
    \        for(std::size_t k=q.size();k--!=0;){\n            const Int lead=a[k+b.size()-1];\n\
    \            if(lead%b.back()!=0)throw std::logic_error(\"nonintegral polynomial\
    \ quotient\");\n            q[k]=lead/b.back();\n            for(std::size_t j=0;j<b.size();++j)a[k+j]-=q[k]*b[j];\n\
    \        }\n        trim(a);\n        if(!a.empty())throw std::logic_error(\"\
    nonzero exact polynomial remainder\");\n        trim(q);\n        return q;\n\
    \    }\n    static Sequence sturm(Poly p){\n        Sequence seq;\n        seq.push_back(std::move(p));\n\
    \        if(seq.front().size()<=1)return seq;\n        seq.push_back(derivative(seq.front()));\n\
    \        primitive(seq.back());\n        while(seq.back().size()>1){\n       \
    \     Poly r=prem(seq[seq.size()-2],seq.back());\n            if(r.empty())break;\n\
    \            for(auto& x:r)x=-x;\n            seq.push_back(std::move(r));\n \
    \       }\n        return seq;\n    }\n    static int sign(const Poly& p,const\
    \ Rational& x){\n        Int h=p.back(),scale=1;\n        for(std::size_t k=p.size()-1;k--!=0;){\n\
    \            scale*=x.denominator;\n            h=h*x.numerator+p[k]*scale;\n\
    \        }\n        return (h>0)-(h<0);\n    }\n    static std::size_t variation(const\
    \ Sequence& seq,const Rational& x){\n        std::size_t n=0;\n        int last=0;\n\
    \        for(const auto& p:seq)if(int v=sign(p,x);v){\n            n+=last!=0\
    \ && last!=v;\n            last=v;\n        }\n        return n;\n    }\n    static\
    \ Rational normalize(Rational x){\n        if(x.denominator<=0)throw std::invalid_argument(\"\
    nonpositive root endpoint denominator\");\n        const Int g=gcd_int(x.numerator,x.denominator);\n\
    \        x.numerator/=g;x.denominator/=g;\n        return x;\n    }\n    static\
    \ Rational midpoint(const Rational& a,const Rational& b){\n        const Int g=gcd_int(a.denominator,b.denominator);\n\
    \        const Int x=a.denominator/g,y=b.denominator/g;\n        return normalize({a.numerator*y+b.numerator*x,2*a.denominator*y});\n\
    \    }\n    std::size_t multiplicity(const Rational& a,const Rational& b,bool\
    \ exact) const {\n        for(const auto& f:factors_){\n            if(exact ?\
    \ sign(f.sturm.front(),b)==0 : variation(f.sturm,a)>variation(f.sturm,b))\n  \
    \              return f.multiplicity;\n        }\n        throw std::logic_error(\"\
    missing root multiplicity\");\n    }\npublic:\n    explicit RealRootIsolation(std::span<const\
    \ Int> coefficients,std::size_t degree_budget=256){\n        std::size_t n=coefficients.size();\n\
    \        while(n && coefficients[n-1]==0)--n;\n        if(!n)throw std::invalid_argument(\"\
    zero polynomial has infinitely many roots\");\n        if(n-1>degree_budget)throw\
    \ std::length_error(\"root degree budget exceeded\");\n        original_.assign(coefficients.begin(),coefficients.begin()+n);\n\
    \        primitive(original_);\n        if(n==1){sturm_=sturm(original_);return;}\n\
    \        const Int lead=absval(original_.back());\n        for(std::size_t i=0;i+1<n;++i){\n\
    \            const Int t=(absval(original_[i])+lead-1)/lead+1;\n            if(t>bound_)bound_=t;\n\
    \        }\n        Poly positive=original_;\n        primitive(positive,true);\n\
    \        Poly c=gcd_poly(positive,derivative(positive));\n        Poly w=divide_exact(positive,c);\n\
    \        sturm_=sturm(w);\n        for(std::size_t multiplicity=1;w.size()>1;++multiplicity){\n\
    \            auto y=gcd_poly(w,c);\n            auto z=divide_exact(w,y);\n  \
    \          if(z.size()>1)factors_.push_back({sturm(std::move(z)),multiplicity});\n\
    \            c=divide_exact(std::move(c),y);\n            w=std::move(y);\n  \
    \      }\n    }\n    int sign_at(const Rational& x) const {return sign(original_,normalize(x));}\n\
    \    std::size_t count(const Rational& a,const Rational& b) const {\n        const\
    \ auto x=normalize(a),y=normalize(b);\n        if(x.numerator*y.denominator>y.numerator*x.denominator)\n\
    \            throw std::invalid_argument(\"inverted root interval\");\n      \
    \  return variation(sturm_,x)-variation(sturm_,y);\n    }\n    std::vector<Root>\
    \ isolate(std::size_t precision=0,std::size_t probe_budget=1'000'000,\n      \
    \                        std::size_t precision_budget=4096) const {\n        if(precision>precision_budget)throw\
    \ std::length_error(\"root precision budget exceeded\");\n        if(original_.size()==1)return\
    \ {};\n        const Int scale=Int(1)<<precision;\n        struct Frame{Rational\
    \ a,b;std::size_t va,vb;};\n        Rational a{-bound_,1},b{bound_,1};\n     \
    \   std::vector<Frame> pending{{a,b,variation(sturm_,a),variation(sturm_,b)}};\n\
    \        std::vector<Root> out;\n        while(!pending.empty()){\n          \
    \  auto [l,r,vl,vr]=std::move(pending.back());pending.pop_back();\n          \
    \  if(vl==vr)continue;\n            if(vl-vr==1){\n                const bool\
    \ exact=sign(sturm_.front(),r)==0;\n                if(exact || (r.numerator*l.denominator-l.numerator*r.denominator)*scale\n\
    \                             <= l.denominator*r.denominator){\n             \
    \       const auto mult=multiplicity(l,r,exact);\n                    out.push_back({exact?r:l,r,mult,exact});\n\
    \                    continue;\n                }\n            }\n           \
    \ if(!probe_budget)throw std::length_error(\"root bisection probe budget exceeded\"\
    );\n            --probe_budget;\n            auto mid=midpoint(l,r);\n       \
    \     const auto vm=variation(sturm_,mid);\n            if(vm!=vr)pending.push_back({mid,std::move(r),vm,vr});\n\
    \            if(vl!=vm)pending.push_back({std::move(l),std::move(mid),vl,vm});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n#line 5\
    \ \"tests/real_root_isolation.cpp\"\n\nusing Z=boost::multiprecision::cpp_int;\n\
    using R=eez::daily::RealRootIsolation<Z>;\nusing Q=R::Rational;\nusing P=std::vector<Z>;\n\
    P mul(const P& a,const P& b){\n    P z(a.size()+b.size()-1);\n    for(std::size_t\
    \ i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)z[i+j]+=a[i]*b[j];\n \
    \   return z;\n}\nint cmp(const Q& a,const Q& b){\n    const Z x=a.numerator*b.denominator-b.numerator*a.denominator;\n\
    \    return (x>0)-(x<0);\n}\nint surd_cmp(int side,const Q& q){\n    if(side==1\
    \ && q.numerator<0)return 1;\n    if(side==-1 && q.numerator>=0)return -1;\n \
    \   const Z x=2*q.denominator*q.denominator-q.numerator*q.numerator;\n    return\
    \ side*((x>0)-(x<0));\n}\nint main(){\n    std::mt19937 rng(5003);\n    for(int\
    \ rep=0;rep<1250;++rep){\n        const int den=1+rng()%7,irr=rng()%4;\n     \
    \   std::vector<std::pair<Q,std::size_t>> roots;\n        P p{rep%2?-4:5};\n \
    \       for(int k=-8;k<=8;++k)if(rng()%5==0){\n            const unsigned m=1+rng()%3;\n\
    \            roots.push_back({{k,den},m});\n            for(unsigned j=0;j<m;++j)p=mul(p,{-k,den});\n\
    \        }\n        for(int i=0;i<irr;++i)p=mul(p,{-2,0,1});\n        if(rep%2)p=mul(p,{1,0,1});\n\
    \        const R idx(p);\n        const auto expect=[&](Q a,Q b,bool exact=false){\n\
    \            std::vector<std::size_t> result;\n            for(auto [v,m]:roots)if(exact?cmp(v,b)==0:cmp(v,a)>0&&cmp(v,b)<=0)result.push_back(m);\n\
    \            if(irr)for(int s:{-1,1})if(!exact && surd_cmp(s,a)>0&&surd_cmp(s,b)<=0)\n\
    \                result.push_back(irr);\n            return result;\n        };\n\
    \        for(int j=0;j<24;++j){\n            Q a{int(rng()%41)-20,den},b{int(rng()%41)-20,den};\n\
    \            if(cmp(a,b)>0) std::swap(a,b);\n            assert(idx.count(a,b)==expect(a,b).size());\n\
    \            Z direct=0,an=1,bd=1;\n            for(std::size_t k=1;k<p.size();++k)bd*=a.denominator;\n\
    \            for(const auto& c:p){direct+=c*an*bd;an*=a.numerator;bd/=a.denominator;}\n\
    \            assert(idx.sign_at(a)==(direct>0)-(direct<0));\n        }\n     \
    \   const auto found=idx.isolate(11);\n        assert(found.size()==roots.size()+(irr?2:0));\n\
    \        for(std::size_t i=0;i<found.size();++i){\n            const auto& r=found[i];\n\
    \            const auto want=expect(r.left,r.right,r.exact);\n            assert(want.size()==1\
    \ && want[0]==r.multiplicity);\n            if(i)assert(cmp(found[i-1].right,r.left)<=0);\n\
    \        }\n    }\n    const Z scale=Z(1)<<200;\n    const R close(mul({-1,1},{-(scale+1),scale}));\n\
    \    const auto roots=close.isolate(210);\n    assert(roots.size()==2 && close.count({1,1},{scale+1,scale})==1);\n\
    \    assert(roots[0].exact || cmp(roots[0].right,{1,1})>=0);\n    P a{1},b{0,1};\n\
    \    for(int i=2;i<=70;++i){\n        P c(b.size()+1);\n        for(std::size_t\
    \ k=0;k<b.size();++k)c[k+1]=2*b[k];\n        for(std::size_t k=0;k<a.size();++k)c[k]-=a[k];\n\
    \        a=std::move(b);b=std::move(c);\n    }\n    const R cheb(b);\n    assert(cheb.count({-1,1},{1,1})==70\
    \ && cheb.isolate(12).size()==70);\n    try{(void)R(P{0});assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)close.count({1,0},{2,1});assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)close.count({2,1},{1,1});assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)close.isolate(210,0);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)close.isolate(4097);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)R(b,12);assert(false);}catch(const std::length_error&){}\n\
    }\n"
  code: "#include <cassert>\n#include <random>\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #include \"../daily/math/RealRootIsolation.hpp\"\n\nusing Z=boost::multiprecision::cpp_int;\n\
    using R=eez::daily::RealRootIsolation<Z>;\nusing Q=R::Rational;\nusing P=std::vector<Z>;\n\
    P mul(const P& a,const P& b){\n    P z(a.size()+b.size()-1);\n    for(std::size_t\
    \ i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)z[i+j]+=a[i]*b[j];\n \
    \   return z;\n}\nint cmp(const Q& a,const Q& b){\n    const Z x=a.numerator*b.denominator-b.numerator*a.denominator;\n\
    \    return (x>0)-(x<0);\n}\nint surd_cmp(int side,const Q& q){\n    if(side==1\
    \ && q.numerator<0)return 1;\n    if(side==-1 && q.numerator>=0)return -1;\n \
    \   const Z x=2*q.denominator*q.denominator-q.numerator*q.numerator;\n    return\
    \ side*((x>0)-(x<0));\n}\nint main(){\n    std::mt19937 rng(5003);\n    for(int\
    \ rep=0;rep<1250;++rep){\n        const int den=1+rng()%7,irr=rng()%4;\n     \
    \   std::vector<std::pair<Q,std::size_t>> roots;\n        P p{rep%2?-4:5};\n \
    \       for(int k=-8;k<=8;++k)if(rng()%5==0){\n            const unsigned m=1+rng()%3;\n\
    \            roots.push_back({{k,den},m});\n            for(unsigned j=0;j<m;++j)p=mul(p,{-k,den});\n\
    \        }\n        for(int i=0;i<irr;++i)p=mul(p,{-2,0,1});\n        if(rep%2)p=mul(p,{1,0,1});\n\
    \        const R idx(p);\n        const auto expect=[&](Q a,Q b,bool exact=false){\n\
    \            std::vector<std::size_t> result;\n            for(auto [v,m]:roots)if(exact?cmp(v,b)==0:cmp(v,a)>0&&cmp(v,b)<=0)result.push_back(m);\n\
    \            if(irr)for(int s:{-1,1})if(!exact && surd_cmp(s,a)>0&&surd_cmp(s,b)<=0)\n\
    \                result.push_back(irr);\n            return result;\n        };\n\
    \        for(int j=0;j<24;++j){\n            Q a{int(rng()%41)-20,den},b{int(rng()%41)-20,den};\n\
    \            if(cmp(a,b)>0) std::swap(a,b);\n            assert(idx.count(a,b)==expect(a,b).size());\n\
    \            Z direct=0,an=1,bd=1;\n            for(std::size_t k=1;k<p.size();++k)bd*=a.denominator;\n\
    \            for(const auto& c:p){direct+=c*an*bd;an*=a.numerator;bd/=a.denominator;}\n\
    \            assert(idx.sign_at(a)==(direct>0)-(direct<0));\n        }\n     \
    \   const auto found=idx.isolate(11);\n        assert(found.size()==roots.size()+(irr?2:0));\n\
    \        for(std::size_t i=0;i<found.size();++i){\n            const auto& r=found[i];\n\
    \            const auto want=expect(r.left,r.right,r.exact);\n            assert(want.size()==1\
    \ && want[0]==r.multiplicity);\n            if(i)assert(cmp(found[i-1].right,r.left)<=0);\n\
    \        }\n    }\n    const Z scale=Z(1)<<200;\n    const R close(mul({-1,1},{-(scale+1),scale}));\n\
    \    const auto roots=close.isolate(210);\n    assert(roots.size()==2 && close.count({1,1},{scale+1,scale})==1);\n\
    \    assert(roots[0].exact || cmp(roots[0].right,{1,1})>=0);\n    P a{1},b{0,1};\n\
    \    for(int i=2;i<=70;++i){\n        P c(b.size()+1);\n        for(std::size_t\
    \ k=0;k<b.size();++k)c[k+1]=2*b[k];\n        for(std::size_t k=0;k<a.size();++k)c[k]-=a[k];\n\
    \        a=std::move(b);b=std::move(c);\n    }\n    const R cheb(b);\n    assert(cheb.count({-1,1},{1,1})==70\
    \ && cheb.isolate(12).size()==70);\n    try{(void)R(P{0});assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)close.count({1,0},{2,1});assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)close.count({2,1},{1,1});assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{(void)close.isolate(210,0);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)close.isolate(4097);assert(false);}catch(const\
    \ std::length_error&){}\n    try{(void)R(b,12);assert(false);}catch(const std::length_error&){}\n\
    }\n"
  dependsOn:
  - daily/math/RealRootIsolation.hpp
  isVerificationFile: false
  path: tests/real_root_isolation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/real_root_isolation.cpp
layout: document
redirect_from:
- /library/tests/real_root_isolation.cpp
- /library/tests/real_root_isolation.cpp.html
title: tests/real_root_isolation.cpp
---
